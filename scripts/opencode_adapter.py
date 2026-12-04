#!/usr/bin/env python3
"""
opencode_adapter.py — Adaptador entre o executor ArtPlus e o OpenCode CLI real.

Responsabilidades:
- Iniciar sessoes OpenCode reais (CLI `opencode run --format json ...`) para
  agentes designados (rea, ghidra, comportamento, documentacao, arquitetura,
  implementacao, testes, auditor, orquestrador).
- Acompanhar processos, capturar saida JSON de eventos e detectar falhas.
- Integrar com scripts/pipeline_engine.py para transicoes reais de estado
  (dispatch, ack, heartbeat, complete, fail, block).

Nao inventa APIs do OpenCode: usa apenas o `opencode` CLI instalado
(C:\\Users\\Evanei\\AppData\\Roaming\\npm\\opencode.ps1), que delega para o
binario Node do pacote `opencode-ai` (mesmo caminho usado por
scripts/auto_batch.ps1).

Nao cria simulações para fazer testes passarem.
"""

from __future__ import annotations

import json
import os
import subprocess
import sys
import time
from pathlib import Path
from typing import Any, Dict, Optional, Tuple


# Caminho do shim .ps1 do OpenCode (npm) — mesmo usado por auto_batch.ps1.
OPENCODE_PS1 = Path(
    os.environ.get(
        "OPENCODE_PS1",
        r"C:\Users\Evanei\AppData\Roaming\npm\opencode.ps1",
    )
)


class OpenCodeAdapter:
    """Ponteia scripts Python (auto_pipeline, pipeline_engine) com o OpenCode CLI real."""

    def __init__(self, root: Path, timeout: int = 1800, powershell: str = "powershell.exe"):
        self.root = Path(root).resolve()
        self.timeout = int(timeout)
        self.powershell = powershell
        self._proc: Optional[subprocess.Popen] = None
        self._agent: Optional[str] = None
        self._session_id: Optional[str] = None
        self._last_result: Optional[Dict[str, Any]] = None
        self._last_exit: Optional[int] = None
        self._started_at: Optional[float] = None

    # -----------------------------------------------------------------
    # API de sessao
    # -----------------------------------------------------------------

    def _build_args(self, agent_name: str, command: str) -> list:
        """Argumentos para `opencode run --format json`."""
        return [
            self.powershell,
            "-NoProfile",
            "-ExecutionPolicy",
            "Bypass",
            "-File",
            str(OPENCODE_PS1),
            "run",
            "--format",
            "json",
            "--dir",
            str(self.root),
            "--agent",
            agent_name,
            "--command",
            command,
        ]

    def start_agent(
        self,
        agent_name: str,
        command: str,
        session_id: Optional[str] = None,
    ) -> Tuple[bool, Optional[str], Optional[str]]:
        """
        Inicia uma sessao OpenCode real com o agente designado.

        Args:
            agent_name: agente do OpenCode (ex: "rea", "ghidra", "orquestrador").
            command: mensagem/explicacao da tarefa para o agente.
            session_id: session ID da sessao para retomada (opcional).

        Returns:
            (sucesso, session_id_interno_do_pipeline, session_id_real_do_opencode)
            - session_id_interno_do_pipeline: o ID que o motor usa para rastrear (fornecido ou gerado)
            - session_id_real_do_opencode: ID real retornado pelos eventos JSON do OpenCode,
              ou None se nao encontrado/descoberto (nao inventa ID)
        """
        if self._proc is not None and self._proc.poll() is None:
            print("[opencode_adapter] erro: ha uma sessao em andamento; finalize antes de iniciar outra")
            return False, None, None

        if not OPENCODE_PS1.is_file():
            print(f"[opencode_adapter] erro: shim do OpenCode nao encontrado em {OPENCODE_PS1}")
            return False, None, None

        self._agent = agent_name
        self._session_id = session_id
        args = self._build_args(agent_name, command)
        if session_id:
            args.extend(["--session", session_id, "--continue"])

        try:
            self._proc = subprocess.Popen(
                args,
                cwd=str(self.root),
                stdout=subprocess.PIPE,
                stderr=subprocess.PIPE,
                stdin=subprocess.DEVNULL,
                encoding="utf-8",
                errors="replace",
                creationflags=getattr(subprocess, "CREATE_NO_WINDOW", 0),
            )
            self._started_at = time.time()
            self._last_result = None
            self._last_exit = None
            # Retorna (sucesso, session_id_interno, real_session_id_a_definir_depois)
            return True, session_id, None
        except OSError as exc:
            print(f"[opencode_adapter] erro ao iniciar agente {agent_name}: {exc}")
            self._proc = None
            return False, None, None

    def wait_completion(
        self, timeout: Optional[int] = None
    ) -> Tuple[Optional[Dict[str, Any]], Optional[str]]:
        """
        Aguarda a sessao atual terminar e captura a saida JSON.

        Returns:
            (resultado, status) onde status e um de:
            "completed" (processo terminou), "timed_out", "no_process".
        """
        if self._proc is None:
            return None, "no_process"

        timeout = self.timeout if timeout is None else int(timeout)
        start = time.time()
        while self._proc.poll() is None:
            if time.time() - start > timeout:
                self.terminate()
                self._last_exit = -1
                return None, "timed_out"
            time.sleep(0.2)

        stdout, stderr = self._proc.communicate()
        self._last_exit = self._proc.returncode
        self._last_result = self._parse_events(stdout, stderr)
        self._proc = None
        return self._last_result, "completed"

    def _parse_events(self, stdout: str, stderr: str) -> Dict[str, Any]:
        """Extrai eventos JSON relevantes da saida do opencode run --format json."""
        events = []
        for raw in ((stdout or "") + "\n" + (stderr or "")).splitlines():
            raw = raw.strip()
            if not raw.startswith("{"):
                continue
            try:
                events.append(json.loads(raw))
            except json.JSONDecodeError:
                continue

        # Procura sessionID real nos eventos (primeiro evento com sessionID, ou primeiro start/stop)
        real_session_id = None
        for ev in events:
            if isinstance(ev, dict) and ev.get("sessionID"):
                real_session_id = ev.get("sessionID")
                break

        # Se nao encontrou sessionID em eventos, mas houve start_event, tenta extrair de ahi
        if real_session_id is None:
            for ev in events:
                if isinstance(ev, dict) and ev.get("type") == "start_event":
                    real_session_id = ev.get("sessionID")
                    break

        return {
            "events": events,
            "session_id": real_session_id,  # ID real do OpenCode, ou None se nao encontrado
            "exit_code": self._last_exit,
            "has_error": any(
                isinstance(ev, dict) and ev.get("type") == "error" for ev in events
            ),
        }

    def get_session_info(self) -> Dict[str, Any]:
        """Informacoes da sessao atual (ou ultima)."""
        return {
            "session_id": self._session_id,
            "real_session_id": self._last_result.get("session_id") if self._last_result else None,
            "agent": self._agent,
            "root": str(self.root),
            "proc_id": self._proc.pid if self._proc else None,
            "timed_out": self.timeout,
            "last_exit": self._last_exit,
        }

    def detect_failure(self, result: Optional[Dict[str, Any]]) -> bool:
        """
        Detecta se a sessao terminou com falha.

        Criterios reais:
        - processo nao terminou ou retornou exit != 0;
        - eventos do tipo "error";
        - sem resultado.
        """
        if result is None:
            return True
        if result.get("exit_code", 0) != 0:
            return True
        if result.get("has_error"):
            return True
        return False

    def check_health(self) -> bool:
        """True se a sessao ainda esta viva."""
        return self._proc is not None and self._proc.poll() is None

    def terminate(self) -> None:
        """Encerra a sessao atual, se viva."""
        if self._proc is not None and self._proc.poll() is None:
            self._proc.terminate()
            try:
                self._proc.wait(timeout=5)
            except subprocess.TimeoutExpired:
                self._proc.kill()
        self._proc = None

    # -----------------------------------------------------------------
    # Wrappers reais de scripts/pipeline_engine.py
    # -----------------------------------------------------------------

    def _engine_cmd(self, *args: str) -> int:
        cmd = [sys.executable, str(self.root / "scripts" / "pipeline_engine.py"), *args]
        try:
            result = subprocess.run(
                cmd,
                capture_output=True,
                text=True,
                cwd=str(self.root),
                timeout=30,
            )
            return result.returncode
        except (OSError, subprocess.TimeoutExpired) as exc:
            print(f"[opencode_adapter] engine_cmd erro: {exc}")
            return 1

    def engine_dispatch(self, feature: str, stage: str, agent: str, session_id: str | None = None) -> int:
        return self._engine_cmd("dispatch", "--feature", feature, "--stage", stage,
                                "--agent", agent, *(["--session-id", session_id] if session_id else []))

    def engine_ack(self, session_id: str | None = None) -> int:
        return self._engine_cmd("ack", *(["--session-id", session_id] if session_id else []))

    def engine_heartbeat(self) -> int:
        return self._engine_cmd("heartbeat")

    def engine_complete(self, artifacts: list[str] | None = None, log_path: str | None = None) -> int:
        args = ["complete"]
        for a in artifacts or []:
            args += ["--artifact", a]
        if log_path:
            args += ["--log-path", log_path]
        return self._engine_cmd(*args)

    def engine_fail(self, error_class: str, error_message: str,
                    gate_command: str | None = None, exit_code: int = 1) -> int:
        args = ["fail", "--error-class", error_class, "--message", error_message,
                "--exit-code", str(exit_code)]
        if gate_command:
            args += ["--gate-command", gate_command]
        return self._engine_cmd(*args)

    def engine_block(self, block_id: str, reason: str) -> int:
        return self._engine_cmd("block", "--block-id", block_id, "--reason", reason)

    def engine_status(self) -> Dict[str, Any]:
        cmd = [sys.executable, str(self.root / "scripts" / "pipeline_engine.py"), "status"]
        try:
            result = subprocess.run(cmd, capture_output=True, text=True,
                                    cwd=str(self.root), timeout=30)
            return json.loads(result.stdout)
        except Exception:
            return {}

    def close(self) -> None:
        self.terminate()
        self._agent = None
        self._session_id = None
        self._last_result = None
