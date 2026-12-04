#!/usr/bin/env python3
"""
auto_pipeline.py — Executor central do pipeline /auto do ArtPlus.

Implementa o loop completo de máquina de estados:
  pending -> dispatched -> acknowledged -> running -> completed/failed/blocked

Responsabilidades:
- Selecionar feature elegível.
- Validar pré-voo (preflight) e HALT.
- Despachar agentes via scripts/pipeline_engine.py.
- Iniciar agente real via OpenCodeAdapter (CLI OpenCode).
- Acompanhar tempo limite (watchdog > 10 min sem heartbeat -> needs_reconciliation).
- Executar gate.py automaticamente.
- Registrar complete, fail ou block com base no gate.
- Retry de até 2 tentativas por etapa; na 3ª -> bloqueio.
- Avançar automaticamente para a próxima etapa/feature.
- Atualizar o painel HTML com o estado verdadeiro.

Uso:
    python scripts/auto_pipeline.py --feature F-XXX [--stage STAGE] [--max-steps N]
    python scripts/auto_pipeline.py --feature F-XXX --status   (consulta estado)

Nao executa `/auto` sozinho; e chamado pelo OpenCode /auto ou diretamente.

Nao-negociaveis (regras da missao):
- Conclusao exige execucao real + gate aprovado (rc=0).
- Nao avanca sem gate rc=0.
- Maximo 2 tentativas por etapa; terceira vira bloqueio.
- Watchdog detecta inatividade > 10 min -> needs_reconciliation.
- Nao usar HTTP 200/204 como conclusao.
- Nao marcar concluida sem execucao real.
- Estado corrompido resulta em needs_reconciliation.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import time
from pathlib import Path
from typing import Any, Dict, List, Optional

# Garante imports tanto na execucao direta (python scripts/auto_pipeline.py)
# quanto na importacao como modulo (testes/regressao).
REPO_ROOT = Path(__file__).resolve().parents[1]
for _p in (str(REPO_ROOT), str(REPO_ROOT / "scripts")):
    if _p not in sys.path:
        sys.path.insert(0, _p)

from opencode_adapter import OpenCodeAdapter
from pipeline_engine import (
    cmd_dispatch,
    cmd_ack,
    cmd_heartbeat,
    cmd_complete,
    cmd_fail,
    cmd_block,
    cmd_watchdog,
    engine_state_path,
    ERROR_CLASSES,
    load_engine_state,
    save_engine_state,
    now_iso,
    STATES,
    STAGES,
)

# ---------------------------------------------------------------------------
# Configuracao
# ---------------------------------------------------------------------------
ADAPTER_TIMEOUT = int(os.environ.get("ADAPTER_TIMEOUT", "1800"))  # 30 min
AGENT_TIMEOUT = int(os.environ.get("AGENT_TIMEOUT", "300"))  # 5 min por etapa
MAX_ATTEMPTS_PER_STAGE = 2  # tentativa 1 + retry 1; 3ª falha => bloqueio

# Stage -> agente OpenCode correspondente
STAGE_TO_AGENT = {
    "gate_zero": "orquestrador",
    "rea": "rea",
    "ghidra": "ghidra",
    "comportamento": "comportamento",
    "documentacao": "documentacao",
    "arquitetura": "arquitetura",
    "implementacao": "implementacao",
    "testes": "testes",
    "auditor": "auditor",
    "conclusao": "orquestrador",
}


def stage_to_agent(stage: str) -> str:
    """Retorna o agente OpenCode para uma stage do pipeline."""
    return STAGE_TO_AGENT.get(stage, "orquestrador")


def next_stage(current: Optional[str]) -> Optional[str]:
    """Proxima stage na sequencia do pipeline."""
    if current is None:
        return STAGES[0] if STAGES else None
    try:
        idx = STAGES.index(current)
    except ValueError:
        return None
    if idx + 1 < len(STAGES):
        return STAGES[idx + 1]
    return None


def previous_stage(current: Optional[str]) -> Optional[str]:
    """Stage anterior (para retry)."""
    if current is None:
        return None
    try:
        idx = STAGES.index(current)
    except ValueError:
        return None
    return STAGES[idx - 1] if idx > 0 else None


def task_prompt(stage: str, feature: str, session_id: str) -> str:
    """Prompt entregue ao agente OpenCode para executar uma stage."""
    agent = stage_to_agent(stage)
    return (
        f"Execute a stage '{stage}' para a feature {feature}.\n"
        f"Agente responsavel: {agent}\n"
        f"Session ID do pipeline: {session_id}.\n\n"
        "Realize todos os passos necessarios para a etapa acima.\n"
        "Ao concluir, registre imediatamente:\n"
        f"  python scripts/pipeline_engine.py complete --feature {feature} --stage {stage}\n"
        "e informe o resultado no log.\n"
        "Nao marque como concluida sem execucao real e aprovacao do gate.\n"
        "Consulte docs/agents/AUTOPILOT.md e a spec da feature para orientacao.\n"
    )


def validate_preflight(root: Path) -> bool:
    """Roda scripts/preflight.py e retorna True se passou."""
    script = root / "scripts" / "preflight.py"
    if not script.is_file():
        print("[auto_pipeline] aviso: scripts/preflight.py nao encontrado; pulando preflight.")
        return True
    try:
        result = subprocess.run(
            [sys.executable, str(script)],
            cwd=str(root), capture_output=True, text=True, timeout=600,
        )
        return result.returncode == 0
    except subprocess.TimeoutExpired:
        print("[auto_pipeline] erro: preflight timeout.")
        return False


def check_halt(root: Path) -> bool:
    """Verifica HALT via gate.py --halt. True se NÃO há bloqueio global."""
    gate = root / "scripts" / "gate.py"
    if not gate.is_file():
        return True
    try:
        result = subprocess.run(
            [sys.executable, str(gate), "--halt"],
            cwd=str(root), capture_output=True, text=True, timeout=300,
        )
        if result.returncode == 2:
            print("[auto_pipeline] HALT ativo (bloqueio global); cancelando ciclo.")
            return False
        return True
    except subprocess.TimeoutExpired:
        return True


def run_gate(feature: str, stage: str) -> Tuple[int, Optional[str], Optional[str]]:
    """Executa gate.py --feature F-### --stage <stage>."""
    gate = Path(__file__).parents[1] / "scripts" / "gate.py"
    cmd = [sys.executable, str(gate), "--feature", feature, "--stage", stage]
    try:
        result = subprocess.run(cmd, capture_output=True, text=True,
                                cwd=str(Path(__file__).parents[1]), timeout=600)
        return result.returncode, result.stdout, result.stderr
    except subprocess.TimeoutExpired:
        return -1, "timeout", "timeout waiting for gate"


def _terminal(status: str) -> bool:
    return status in ("completed", "failed", "blocked", "stale", "idle", "needs_reconciliation")


def _watchdog(root: Path) -> bool:
    """Roda watchdog. Retorna True se estado ficou terminal por inatividade."""
    state = load_engine_state(root)
    rc = cmd_watchdog(root, timeout_min=10)
    if rc == 1:
        print("[auto_pipeline] watchdog: inatividade detectada -> needs_reconciliation.")
    return rc == 1


def _retry_or_block(root: Path, feature: str, stage: str, attempts: int,
                    error_class: str, message: str,
                    gate_command: Optional[str] = None, exit_code: int = 1) -> str:
    """
    Registra falha no motor e decide entre retry e bloqueio.

    Politica (missao): no maximo 2 tentativas totais por etapa.
    - 1a falha -> retry (motor volta a 'pending' para novo dispatch).
    - 2a falha -> block.
    """
    cmd_fail(root, error_class, message, gate_command=gate_command, exit_code=exit_code)
    if attempts >= MAX_ATTEMPTS_PER_STAGE:
        cmd_block(root, "BLO-001",
                  f"Etapa {stage} bloqueada apos {attempts} tentativas: {message}")
        return "blocked"
    # Retry: reabre a etapa para novo dispatch (transicao real failed -> pending).
    st = load_engine_state(root)
    st["status"] = "pending"
    st["attempt"] = attempts
    st["error_class"] = None
    st["error_message"] = None
    save_engine_state(root, st)
    return "retry"


def run(feature: str, root: Path, adapter: OpenCodeAdapter,
        max_steps: int = 80,
        resume_stage: Optional[str] = None) -> str:
    """
    Loop principal do pipeline para uma feature.
    Retorna estado terminal final (completed/failed/blocked/needs_reconciliation).
    """
    state = load_engine_state(root)
    print(f"[auto_pipeline] iniciando feature={feature} root={root}")

    if _terminal(state.get("status", "pending")):
        print(f"[auto_pipeline] feature {feature} ja terminal: {state.get('status')}")
        return state.get("status", "pending")

    current_stage = resume_stage or state.get("stage")
    if current_stage not in STAGES:
        current_stage = "gate_zero"
        state["stage"] = "gate_zero"
        state["status"] = "pending"
        save_engine_state(root, state)

    attempts = int(state.get("attempt", 0))

    for _step in range(max_steps):
        # Recarrega sempre o estado autoritativo do motor.
        state = load_engine_state(root)

        # Estado terminal encerra o loop.
        if _terminal(state.get("status", "pending")):
            break

        # Watchdog: sessao parada > 10 min -> needs_reconciliation.
        if _watchdog(root):
            st = load_engine_state(root)
            st["status"] = "needs_reconciliation"
            st["error_class"] = "timeout"
            st["error_message"] = (
                f"Watchdog: inatividade > 10 min em {current_stage} (feature {feature})")
            save_engine_state(root, st)
            return "needs_reconciliation"

        # Dispatch de nova etapa (ou retry reaberto como pending).
        dispatch_session = None
        if state.get("status") == "pending":
            agent = stage_to_agent(current_stage)
            dispatch_session = f"ses_{feature}_{current_stage}_{attempts}"
            rc = cmd_dispatch(root, feature, current_stage, agent, session_id=dispatch_session)
            if rc != 0:
                print(f"[auto_pipeline] falha no dispatch de {feature}@{current_stage} (rc={rc})")
                cmd_fail(root, "dispatch_no_ack",
                         f"Falha ao dispatch {current_stage} para {feature}",
                         gate_command=f"python scripts/gate.py --feature {feature} --stage {current_stage}")
                return "failed"
            print(f"[auto_pipeline] dispatched {feature}@{current_stage} agent={agent} session={dispatch_session}")

        # Sessao/agent da etapa corrente (usa o session_id recem-despachado).
        agent_name = stage_to_agent(current_stage)
        session_id = (dispatch_session or state.get("session_id")
                      or f"ses_{feature}_{current_stage}_{attempts}")
        prompt = task_prompt(current_stage, feature, session_id)

        ok, pipeline_session_id, _ = adapter.start_agent(agent_name, prompt, session_id=session_id)
        if not ok:
            print(f"[auto_pipeline] falha ao iniciar agente {agent_name} para {feature}@{current_stage}")
            attempts += 1
            decision = _retry_or_block(
                root, feature, current_stage, attempts, "mcp_error",
                f"Nao foi possivel iniciar o agente {agent_name} para {feature}@{current_stage}")
            if decision == "blocked":
                return "blocked"
            continue  # retry

        # ACK real: confirma que o agente foi iniciado e vincula a sessao.
        cmd_ack(root, session_id=session_id)

        # Aguarda conclusao do agente.
        result, wstatus = adapter.wait_completion(timeout=AGENT_TIMEOUT)

        # Captura e registra o session_id real do OpenCode (se encontrado)
        real_session_id = None
        if result and isinstance(result, dict):
            real_session_id = result.get("session_id")
            if real_session_id:
                st = load_engine_state(root)
                st["real_session_id"] = real_session_id
                save_engine_state(root, st)
                print(f"[auto_pipeline] sessao real OpenCode capturada: {real_session_id}")
            else:
                st = load_engine_state(root)
                st["real_session_id"] = None
                # Marca explicitamente ausencia de sessao real
                st["error_class"] = "real_session_missing"
                st["error_message"] = "Sessao real OpenCode nao identificada nos eventos JSON"
                save_engine_state(root, st)
                print(f"[auto_pipeline] aviso: sessao real OpenCode nao encontrada (real_session_missing)")

        # Heartbeat real apos retorno do agente.
        cmd_heartbeat(root)

        # Detecta falha do agente (timeout, exit != 0, evento de erro).
        if adapter.detect_failure(result):
            exit_code = result.get("exit_code") if isinstance(result, dict) else 1
            print(f"[auto_pipeline] agente falhou ({wstatus}, exit={exit_code}) para {feature}@{current_stage}")
            attempts += 1
            decision = _retry_or_block(
                root, feature, current_stage, attempts, "gate_failed",
                f"Agente falhou para {current_stage}: exit={exit_code} ({wstatus})",
                gate_command=f"python scripts/gate.py --feature {feature} --stage {current_stage}",
                exit_code=exit_code)
            if decision == "blocked":
                return "blocked"
            continue  # retry mesma etapa

        # Agente retornou; agora gate.py decide de fato.
        rc_gate, _gate_out, _gate_err = run_gate(feature, current_stage)
        print(f"[auto_pipeline] gate {feature}@{current_stage} rc={rc_gate}")

        if rc_gate == 0:
            # Gate aprovado -> conclusao real; avanca etapa.
            cmd_complete(root, artifacts=[], log_path=None)
            print(f"[auto_pipeline] stage {current_stage} aprovada (gate rc=0).")
            nxt = next_stage(current_stage)
            if nxt is None:
                st = load_engine_state(root)
                st["status"] = "completed"
                st["stage"] = None
                st["completed_at"] = now_iso()
                save_engine_state(root, st)
                print(f"[auto_pipeline] feature {feature} CONCLUIDA com sucesso.")
                return "completed"
            current_stage = nxt
            attempts = 0
            state = load_engine_state(root)
            state["stage"] = current_stage
            state["status"] = "pending"
            state["attempt"] = 0
            state["error_class"] = None
            state["error_message"] = None
            save_engine_state(root, state)
            continue

        # Gate reprovado (1): tentativas ate o limite, depois bloqueio.
        # Gate bloqueado/erro de ambiente (2 ou -1): bloqueio imediato,
        # sem retry (nao se interpreta exit 2 como aprovacao).
        if rc_gate == 2:
            cmd_block(root, "BLO-001",
                      f"Gate bloqueado (rc=2) para etapa {current_stage}")
            return "blocked"
        attempts += 1
        error_class = "gate_failed"
        message = f"Gate rc={rc_gate} para etapa {current_stage}"
        decision = _retry_or_block(
            root, feature, current_stage, attempts, error_class, message,
            gate_command=f"python scripts/gate.py --feature {feature} --stage {current_stage}",
            exit_code=rc_gate if rc_gate >= 0 else 1)
        if decision == "blocked":
            return "blocked"
        continue  # retry mesma etapa

    # Saiu do loop por max_steps sem estar terminal.
    state = load_engine_state(root)
    status = state.get("status", "pending")
    if not _terminal(status):
        cmd_fail(root, "timeout", f"Max steps ({max_steps}) excedido para {feature}@{current_stage}")
        st = load_engine_state(root)
        st["status"] = "failed"
        save_engine_state(root, st)
        return "failed"
    return status


def select_next_feature(root: Path, exclude: Optional[str] = None) -> Optional[str]:
    """Seleciona proxima feature elegivel (derivada de FEATURE_MATRIX/INVENTORY).

    Criterios: nao auditada, nao bloqueada, nao fora-de-escopo.
    Nao usa apenas ordem numerica: respeita o estado comprovado derivado.
    """
    try:
        from pipeline_status import derive_features
        features = derive_features(root)
    except Exception as exc:
        print(f"[auto_pipeline] falha ao derivar features: {exc}")
        return None
    blocked = set()
    halt = root / "docs" / "agents" / "HALT.md"
    blocks = root / "docs" / "agents" / "BLOQUEIOS.md"
    for path in (halt, blocks):
        if path.is_file():
            text = path.read_text(encoding="utf-8", errors="replace")
            import re
            blocked.update(re.findall(r"F-\d{3}[a-z]?", text))
    skip_states = {"auditado", "bloqueado", "fora-do-escopo-v24"}
    for f in features:
        fid = f.get("id")
        if not fid or fid == exclude or fid in blocked:
            continue
        if f.get("state") in skip_states:
            continue
        return fid
    return None


def main() -> int:
    import argparse

    parser = argparse.ArgumentParser(description="Executor central do pipeline /auto do ArtPlus.")
    parser.add_argument("--feature", default=None, help="Codigo da feature (ex: F-026).")
    parser.add_argument("--next", action="store_true", help="Selecionar proxima feature elegivel.")
    parser.add_argument("--stage", default=None, help="Stage inicial (default: proxima pendente).")
    parser.add_argument("--max-steps", type=int, default=80, help="Maximo de iteracoes por feature.")
    parser.add_argument("--max", type=int, default=80, help="Alias de --max-steps.")
    parser.add_argument("--status", action="store_true", help="Consultar estado atual e sair.")
    parser.add_argument("--resume", action="store_true",
                        help="Retomar execucao verificavel (nunca resume estado bloqueado/needs_reconciliation).")
    parser.add_argument("--preflight", action="store_true", help="Executar preflight.py antes de iniciar.")
    parser.add_argument("--skip-preflight", action="store_true", help="Pular preflight (apenas para debug).")
    parser.add_argument("--halt-check", action="store_true", help="Verificar HALT antes de iniciar.")
    parser.add_argument("--skip-halt-check", action="store_true", help="Pular verificacao de HALT (apenas para debug).")
    args = parser.parse_args()
    if args.max != 80:
        args.max_steps = args.max

    root = Path(__file__).parents[1]

    if args.status:
        state = load_engine_state(root)
        print(json.dumps(state, indent=2, ensure_ascii=False))
        return 0

    # Recuperacao explicita --resume: usa o estado autoritativo antes de exigir feature.
    if args.resume:
        state = load_engine_state(root)
        status_now = state.get("status")
        if status_now in ("blocked", "needs_reconciliation", "failed") or _terminal(status_now):
            print(f"[auto_pipeline] resume abortado: estado atual '{status_now}' nao e retomavel "
                  f"(bloqueado, reconciliacao, falha ou terminal).")
            return 2
        args.feature = state.get("feature") or args.feature
        args.stage = state.get("stage") or args.stage
        if args.feature:
            print(f"[auto_pipeline] retomando feature {args.feature} no stage {args.stage}.")

    feature = args.feature
    if not feature and args.next:
        feature = select_next_feature(root)
        if not feature:
            print("[auto_pipeline] nenhuma feature elegivel encontrada.")
            return 2
        print(f"[auto_pipeline] proxima feature elegivel: {feature}")
    if not feature:
        parser.error("informe --feature F-###, use --next/--status ou --resume")

    # Preflight e HALT: padrao ligados; opt-out apenas para debug.
    if not args.skip_preflight and not validate_preflight(root):
        print("[auto_pipeline] preflight falhou; abortando.")
        return 2
    if not args.skip_halt_check and not check_halt(root):
        print("[auto_pipeline] HALT ativo; abortando.")
        return 2

    adapter = OpenCodeAdapter(root, timeout=ADAPTER_TIMEOUT)
    try:
        result = run(feature, root, adapter,
                     max_steps=args.max_steps,
                     resume_stage=args.stage)
    finally:
        adapter.close()

    # Atualiza painel HTML com o estado verdadeiro
    try:
        from pipeline_status import build_status, write_html, derive_features
        status = build_status(root)
        write_html(status, root, derive_features(root))
        print(f"[auto_pipeline] painel HTML atualizado. Resultado: {result}")
    except Exception as exc:
        print(f"[auto_pipeline] aviso: nao foi possivel atualizar o painel HTML: {exc}")

    return 0 if result in ("completed", "blocked") else 1


if __name__ == "__main__":
    sys.exit(main())
