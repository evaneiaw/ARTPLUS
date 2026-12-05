#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
pipeline_engine.py — Motor central de máquina de estados, transições,
despacho, ACK, heartbeat, reconciliação e watchdog do pipeline ArtPlus.
"""

from __future__ import annotations

import argparse
import json
import os
import sys
import time
from datetime import datetime
from pathlib import Path


# Estados controlados do pipeline
STATES = {
    "pending",
    "dispatched",
    "acknowledged",
    "running",
    "completed",
    "failed",
    "blocked",
    "stale",
    "needs_reconciliation"
}


# Classificações de erro obrigatórias
ERROR_CLASSES = {
    "dispatch_no_ack",
    "timeout",
    "session_lost",
    "permission_error",
    "mcp_error",
    "ghidra_import_conflict",
    "missing_artifact",
    "manifest_invalid",
    "gate_failed",
    "unknown_error"
}


STAGES = [
    "gate_zero", "rea", "ghidra", "comportamento", "documentacao",
    "arquitetura", "implementacao", "testes", "auditor", "conclusao"
]

# Mapeamento explícito pipeline stage -> gate stage aceito por gate.py.
# gate.py aceita: evidence, spec, adr, code, test, audit
PIPELINE_STAGE_TO_GATE_STAGE = {
    "gate_zero": "evidence",
    "rea": "evidence",
    "ghidra": "evidence",
    "comportamento": "evidence",
    "documentacao": "spec",
    "arquitetura": "adr",
    "implementacao": "code",
    "testes": "test",
    "auditor": "audit",
    "conclusao": "audit",
}

GATE_STAGES = {"evidence", "spec", "adr", "code", "test", "audit"}


def gate_stage_for_pipeline_stage(stage: str) -> str | None:
    """Traduz um estágio do pipeline para o estágio aceito por gate.py.

    Retorna None quando não há gate automático aplicável (não deve ocorrer
    para os 10 estágios canônicos). Levanta ValueError para stage desconhecido.
    """
    if stage not in STAGES:
        raise ValueError(f"Stage de pipeline desconhecido: {stage!r}")
    return PIPELINE_STAGE_TO_GATE_STAGE.get(stage)


def validate_stage_contract() -> tuple[bool, list[str]]:
    """Valida que todos os STAGES do pipeline têm mapeamento para gate.py."""
    errors = []
    for s in STAGES:
        mapped = PIPELINE_STAGE_TO_GATE_STAGE.get(s)
        if mapped is None:
            errors.append(f"stage '{s}' sem mapeamento para gate")
        elif mapped not in GATE_STAGES:
            errors.append(f"stage '{s}' mapeado para '{mapped}' inválido (gate aceita {sorted(GATE_STAGES)})")
    for s, mapped in PIPELINE_STAGE_TO_GATE_STAGE.items():
        if s not in STAGES:
            errors.append(f"mapeamento contém stage desconhecido '{s}'")
    return (len(errors) == 0, errors)


def stage_index(stage: str) -> int:
    """Indice do estagio na sequencia canonica de 10 estagios."""
    return STAGES.index(stage)


def next_stage_name(stage: str) -> str | None:
    """Estagio seguinte na sequencia canonica, ou None no ultimo."""
    idx = stage_index(stage)
    return STAGES[idx + 1] if idx + 1 < len(STAGES) else None


def is_valid_stage_transition(from_stage: str | None, to_stage: str) -> bool:
    """True se a transicao respeita a ordem canonica dos 10 estagios.

    Somente e permitido: inicio (from_stage None -> STAGES[0]) ou avanco para o
    estagio imediatamente seguinte. Retomar o mesmo estagio NAO e uma transicao
    de avanco e deve ser feito via retry/resume, nao por salto.
    """
    if to_stage not in STAGES:
        return False
    if from_stage is None:
        return to_stage == STAGES[0]
    if from_stage not in STAGES:
        return False
    nxt = next_stage_name(from_stage)
    return nxt is not None and to_stage == nxt


def now_iso() -> str:
    return datetime.now().strftime("%Y-%m-%d %H:%M:%S")


def engine_state_path(root: Path) -> Path:
    return root / "logs" / "auto" / "pipeline-engine-state.json"


def _atomic_write(path: Path, text: str) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    tmp.write_text(text, encoding="utf-8")
    os.replace(tmp, path)


def load_engine_state(root: Path) -> dict:
    p = engine_state_path(root)
    if p.is_file():
        try:
            data = json.loads(p.read_text(encoding="utf-8"))
            if isinstance(data, dict):
                return data
        except (OSError, json.JSONDecodeError):
            pass
    return {
        "version": 1,
        "feature": None,
        "stage": None,
        "status": "pending",
        "agent": None,
        "session_id": None,
        "real_session_id": None,  # ID real do OpenCode capturado pelos eventos JSON
        "attempt": 0,
        "dispatched_at": None,
        "acknowledged_at": None,
        "last_heartbeat": None,
        "completed_at": None,
        "gate_command": None,
        "exit_code": None,
        "log_path": None,
        "artifacts": [],
        "error_class": None,
        "error_message": None,
        "block_id": None,
        "block_reason": None,
        "last_result": None,
        "history": [],
        "updated_at": now_iso()
    }


def save_engine_state(root: Path, state: dict) -> None:
    state["updated_at"] = now_iso()
    _atomic_write(engine_state_path(root), json.dumps(state, ensure_ascii=False, indent=2) + "\n")


def cmd_dispatch(root: Path, feature: str, stage: str, agent: str, session_id: str | None = None) -> int:
    state = load_engine_state(root)
    # Não permite sobrescrever execucao ativa, bloqueada ou pendente de reconciliacao.
    # Isso impede rodar a mesma etapa duas vezes por concorrencia/recuperacao.
    if state["status"] in (
        "running", "dispatched", "acknowledged", "blocked",
        "needs_reconciliation", "stale",
    ):
        print(f"[engine] erro: dispatch ignorado - estado ativo '{state['status']}' prevalece")
        return 1
    state["feature"] = feature
    state["stage"] = stage
    state["agent"] = agent
    state["session_id"] = session_id
    state["attempt"] = int(state.get("attempt", 0)) + 1
    state["status"] = "dispatched"
    state["dispatched_at"] = now_iso()
    state["acknowledged_at"] = None
    state["last_heartbeat"] = now_iso()
    state["completed_at"] = None
    state["error_class"] = None
    state["error_message"] = None
    
    state["history"].append({
        "time": now_iso(),
        "action": "dispatch",
        "feature": feature,
        "stage": stage,
        "agent": agent,
        "session_id": session_id,
        "attempt": state["attempt"]
    })
    save_engine_state(root, state)
    print(f"[engine] dispatches {feature}@{stage} to @{agent} (session: {session_id}, attempt: {state['attempt']}) -> dispatched")
    return 0


def cmd_ack(root: Path, session_id: str | None = None,
            real_session_id: str | None = None,
            agent: str | None = None) -> int:
    state = load_engine_state(root)
    if state["status"] not in ("dispatched", "running"):
        print(f"[engine] erro: ACK invalido no estado '{state['status']}'")
        return 1
    registered_session = state.get("session_id")
    if registered_session is not None:
        if session_id is None:
            print(f"[engine] erro: ACK sem session_id para sessao registrada '{registered_session}'")
            return 1
        if session_id != registered_session:
            print(f"[engine] erro: session_id divergente ({session_id} != {registered_session}) - rejeitado")
            return 1
    state["status"] = "acknowledged"
    state["acknowledged_at"] = now_iso()
    state["last_heartbeat"] = now_iso()
    if real_session_id:
        state["real_session_id"] = real_session_id
    if agent:
        state["agent"] = agent
    state["history"].append({
        "time": now_iso(),
        "action": "acknowledge",
        "session_id": session_id or state["session_id"],
        "real_session_id": real_session_id or state.get("real_session_id"),
        "agent": agent or state.get("agent"),
    })
    save_engine_state(root, state)
    print(f"[engine] acknowledged {state['feature']}@{state['stage']}")
    return 0


def cmd_heartbeat(root: Path) -> int:
    state = load_engine_state(root)
    if state["status"] not in ("dispatched", "acknowledged", "running"):
        print(f"[engine] aviso: heartbeat recebido em estado inativo '{state['status']}'")
    state["status"] = "running"
    state["last_heartbeat"] = now_iso()
    state["history"].append({
        "time": now_iso(),
        "action": "heartbeat"
    })
    save_engine_state(root, state)
    print(f"[engine] heartbeat recorded for {state['feature']}@{state['stage']}")
    return 0


def cmd_complete(root: Path, artifacts: list[str] | None = None, log_path: str | None = None) -> int:
    state = load_engine_state(root)
    state["status"] = "completed"
    state["completed_at"] = now_iso()
    if artifacts:
        state["artifacts"] = list(set(state.get("artifacts", []) + artifacts))
    if log_path:
        state["log_path"] = log_path
    state["history"].append({
        "time": now_iso(),
        "action": "complete",
        "artifacts": state["artifacts"]
    })
    save_engine_state(root, state)
    print(f"[engine] completed {state['feature']}@{state['stage']}")
    return 0


def cmd_fail(root: Path, error_class: str, error_message: str, gate_command: str | None = None, exit_code: int = 1) -> int:
    if error_class not in ERROR_CLASSES:
        print(f"[engine] erro: classe de erro invalida '{error_class}'. Permitidas: {sorted(ERROR_CLASSES)}")
        return 2
    state = load_engine_state(root)
    state["status"] = "failed"
    state["error_class"] = error_class
    state["error_message"] = error_message
    state["gate_command"] = gate_command
    state["exit_code"] = exit_code
    state["history"].append({
        "time": now_iso(),
        "action": "fail",
        "error_class": error_class,
        "error_message": error_message,
        "exit_code": exit_code
    })
    save_engine_state(root, state)
    print(f"[engine] failed {state['feature']}@{state['stage']} [{error_class}]: {error_message} (exit: {exit_code})")
    return 0


def cmd_block(root: Path, block_id: str, reason: str,
              error_class: str | None = None) -> int:
    """Marca a etapa como bloqueada.

    Preserva a classificacao de erro real que levou ao bloqueio (ex.: timeout,
    session_lost, mcp_error). ``gate_failed`` e usado apenas quando nao ha
    classificacao anterior nem explicitamente informada. O motivo operacional
    fica em ``block_id``/``block_reason`` e na mensagem.
    """
    state = load_engine_state(root)
    previous_error_class = state.get("error_class")
    state["status"] = "blocked"
    state["block_id"] = block_id
    state["block_reason"] = reason
    if error_class:
        state["error_class"] = error_class
    elif previous_error_class:
        state["error_class"] = previous_error_class
    else:
        state["error_class"] = "gate_failed"
    state["error_message"] = f"Bloqueio {block_id}: {reason}"
    state["history"].append({
        "time": now_iso(),
        "action": "block",
        "block_id": block_id,
        "reason": reason,
        "error_class": state.get("error_class"),
    })
    save_engine_state(root, state)
    print(f"[engine] blocked {state['feature']}@{state['stage']} [{block_id}]: {reason}")
    return 0


def cmd_watchdog(root: Path, timeout_min: int = 10) -> int:
    state = load_engine_state(root)
    status = state.get("status")
    if status in ("completed", "failed", "blocked", "pending", "idle"):
        print(f"[watchdog] estado atual '{status}' — sem acao necessaria.")
        return 0

    last_hb = state.get("last_heartbeat") or state.get("dispatched_at")
    if not last_hb:
        print("[watchdog] sem timestamp de atividade — marcando como stale")
        state["status"] = "stale"
        state["error_class"] = "session_lost"
        state["error_message"] = "Sem heartbeat ou dispatched_at registrado"
        save_engine_state(root, state)
        return 1

    try:
        dt = datetime.strptime(last_hb, "%Y-%m-%d %H:%M:%S")
        diff_min = (datetime.now() - dt).total_seconds() / 60.0
    except Exception:
        diff_min = 0.0

    if diff_min > timeout_min and status in ("dispatched", "acknowledged", "running"):
        print(f"[watchdog] ALERTA: etapa {state['feature']}@{state['stage']} sem atividade ha {diff_min:.1f} min (limite {timeout_min} min)")
        state["status"] = "needs_reconciliation"
        state["error_class"] = "timeout"
        state["error_message"] = f"Inatividade detectada por {diff_min:.1f} minutos"
        state["history"].append({
            "time": now_iso(),
            "action": "watchdog_timeout",
            "inactive_min": diff_min
        })
        save_engine_state(root, state)
        return 1

    print(f"[watchdog] saudavel: {state['feature']}@{state['stage']} em '{status}' (ultima atividade ha {diff_min:.1f} min)")
    return 0


def main() -> int:
    p = argparse.ArgumentParser(description="Motor de estado e watchdog do pipeline ArtPlus")
    p.add_argument("--root", default=None)
    sub = p.add_subparsers(dest="command")

    # dispatch
    d = sub.add_parser("dispatch")
    d.add_argument("--feature", required=True)
    d.add_argument("--stage", required=True, choices=[s for s in ["gate_zero", "rea", "ghidra", "comportamento", "documentacao", "arquitetura", "implementacao", "testes", "auditor", "conclusao"]])
    d.add_argument("--agent", required=True)
    d.add_argument("--session-id", default=None)

    # ack
    ack = sub.add_parser("ack")
    ack.add_argument("--session-id", default=None)
    ack.add_argument("--real-session-id", default=None)
    ack.add_argument("--agent", default=None)

    # heartbeat
    sub.add_parser("heartbeat")

    # complete
    comp = sub.add_parser("complete")
    comp.add_argument("--artifact", action="append", default=[])
    comp.add_argument("--log-path", default=None)

    # fail
    f = sub.add_parser("fail")
    f.add_argument("--error-class", required=True, choices=ERROR_CLASSES)
    f.add_argument("--message", required=True)
    f.add_argument("--gate-command", default=None)
    f.add_argument("--exit-code", type=int, default=1)

    # block
    b = sub.add_parser("block")
    b.add_argument("--block-id", required=True)
    b.add_argument("--reason", required=True)

    # watchdog
    w = sub.add_parser("watchdog")
    w.add_argument("--timeout-min", type=int, default=10)

    # status
    sub.add_parser("status")

    args = p.parse_args()
    root = Path(args.root).resolve() if args.root else Path(__file__).resolve().parents[1]

    if args.command == "dispatch":
        return cmd_dispatch(root, args.feature, args.stage, args.agent, args.session_id)
    elif args.command == "ack":
        return cmd_ack(root, args.session_id, args.real_session_id, args.agent)
    elif args.command == "heartbeat":
        return cmd_heartbeat(root)
    elif args.command == "complete":
        return cmd_complete(root, args.artifact, args.log_path)
    elif args.command == "fail":
        return cmd_fail(root, args.error_class, args.message, args.gate_command, args.exit_code)
    elif args.command == "block":
        return cmd_block(root, args.block_id, args.reason)
    elif args.command == "watchdog":
        return cmd_watchdog(root, args.timeout_min)
    elif args.command == "status":
        print(json.dumps(load_engine_state(root), ensure_ascii=False, indent=2))
        return 0
    else:
        p.print_help()
        return 2


if __name__ == "__main__":
    sys.exit(main())