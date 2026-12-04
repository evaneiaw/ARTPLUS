#!/usr/bin/env python3
"""
opencode_adapter.py - Adaptador entre o executor ArtPlus e o OpenCode CLI real.

Responsabilidades:
- Iniciar sessoes OpenCode reais (CLI `opencode run --format json ...`) para
  agentes designados (rea, ghidra, comportamento, documentacao, arquitetura,
  implementacao, testes, auditor, orquestrador).
- Acompanhar processos, capturar saida JSON de eventos e detectar falhas.
- Integrar com scripts/pipeline_engine.py para transicoes reais de estado
  (dispatch, ack, heartbeat, complete, fail, block).

Nao inventa APIs do OpenCode: usa apenas o `opencode` CLI instalado
(C:/Users/Evanei/AppData/Roaming/npm/opencode.ps1), que delega para o
binario Node do pacote `opencode-ai` (mesmo caminho usado por
scripts/auto_batch.ps1).

Nao cria simulacoes para fazer testes passarem.
"""

from __future__ import annotations

import json
import os
import queue
import subprocess
import sys
import threading
import time
from pathlib import Path
from typing import Any, Dict, List, Optional, Tuple


# Caminho do shim .ps1 do OpenCode (npm) - mesmo usado por auto_batch.ps1.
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
        self._session_id: Optional[str] = None  # id interno de rastreamento do pipeline
        self._resume_real_session_id: Optional[str] = None  # sessao OpenCode real (retomada)
        self._last_result: Optional[Dict[str, Any]] = None
        self._last_exit: Optional[int] = None
        self._started_at: Optional[float] = None
        self._stdout_lines: List[str] = []
        self._stderr_lines: List[str] = []
        self._reader_threads: List[threading.Thread] = []
        self._line_queue: "queue.Queue[str]" = queue.Queue()

    # -----------------------------------------------------------------
    # API de sessao
    # -----------------------------------------------------------------

    def _build_args(self, agent_name: str, prompt: str, command_name: Optional[str] = None) -> list:
        """Argumentos para `opencode run --format json`."""
        args = [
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
        ]
        # --command e para slash-commands nomeados; prompt livre vai como mensagem posicional.
        if command_name:
            args.extend(["--command", command_name])
            if prompt:
                args.append(prompt)
        else:
            args.append(prompt)
        return args

    def _start_reader(self, stream, sink: List[str]) -> threading.Thread:
        def _read():
            try:
                for line in iter(stream.readline, ""):
                    sink.append(line)
                    self._line_queue.put(line)
            except Exception:
                pass
            finally:
                try:
                    stream.close()
                except Exception:
                    pass

        t = threading.Thread(target=_read, daemon=True)
        t.start()
        return t

    @staticmethod
    def _parse_json_line(raw: str) -> Optional[Dict[str, Any]]:
        raw = (raw or "").strip()
        if not raw.startswith("{"):
            return None
        try:
            obj = json.loads(raw)
        except json.JSONDecodeError:
            return None
        return obj if isinstance(obj, dict) else None

    @staticmethod
    def _extract_session_id(event: Dict[str, Any]) -> Optional[str]:
        sid = event.get("sessionID") or event.get("sessionId")
        if isinstance(sid, str) and sid.strip():
            return sid.strip()
        return None

    def start_agent(
        self,
        agent_name: str,
        command: str,
        session_id: Optional[str] = None,
        command_name: Optional[str] = None,
        startup_timeout: int = 120,
        resume_real_session_id: Optional[str] = None,
    ) -> Tuple[bool, Optional[str], Optional[str]]:
        """
        Inicia uma sessao OpenCode real com o agente designado.

        Contrato explicito entre dois identificadores distintos:

        - ``session_id``: ID **interno** de rastreamento do pipeline (feature,
          etapa, tentativa). NUNCA e enviado ao CLI como ``--session``; serve
          apenas para correlacionar dispatch/ACK/estado.
        - ``resume_real_session_id``: ID **real** do OpenCode (capturado de um
          evento JSON anterior) usado exclusivamente para retomar uma sessao
          ja confirmada. Sem este argumento, o adapter sempre cria uma sessao
          nova.

        Args:
            agent_name: agente do OpenCode (ex: "rea", "ghidra", "orquestrador").
            command: mensagem/explicacao da tarefa para o agente (prompt livre).
            session_id: id interno do pipeline (rastreabilidade; nao vira --session).
            command_name: nome de comando slash do OpenCode (opcional).
            resume_real_session_id: sessao OpenCode real para retomada (opcional).

        Returns:
            (sucesso, session_id_interno_do_pipeline, session_id_real_do_opencode)
        """
        if self._proc is not None and self._proc.poll() is None:
            print("[opencode_adapter] erro: ha uma sessao em andamento; finalize antes de iniciar outra")
            return False, None, None

        if not OPENCODE_PS1.is_file():
            print(f"[opencode_adapter] erro: shim do OpenCode nao encontrado em {OPENCODE_PS1}")
            return False, None, None

        # Contrato: so uma sessao real e' valida para retomada. Um id interno do
        # pipeline nunca pode ser reutilizado como sessao OpenCode existente.
        if resume_real_session_id is not None:
            if not resume_real_session_id.strip().startswith("ses_"):
                print(
                    "[opencode_adapter] erro: resume_real_session_id invalido "
                    f"({resume_real_session_id!r}); esperado id real 'ses_...'"
                )
                return False, session_id, None
            if session_id is not None and resume_real_session_id == session_id:
                print(
                    "[opencode_adapter] erro: id interno do pipeline nao pode ser "
                    f"usado como sessao real de retomada ({session_id!r})"
                )
                return False, session_id, None

        self._agent = agent_name
        self._session_id = session_id
        self._resume_real_session_id = resume_real_session_id
        self._stdout_lines = []
        self._stderr_lines = []
        self._line_queue = queue.Queue()
        self._last_result = None
        self._last_exit = None

        args = self._build_args(agent_name, command, command_name=command_name)
        if resume_real_session_id:
            # Retomada SOMENTE com sessao OpenCode real previamente confirmada.
            # O id interno do pipeline (session_id) nunca entra aqui.
            args.extend(["--session", resume_real_session_id])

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
        except OSError as exc:
            print(f"[opencode_adapter] erro ao iniciar agente {agent_name}: {exc}")
            self._proc = None
            return False, None, None

        assert self._proc.stdout is not None
        assert self._proc.stderr is not None
        self._reader_threads = [
            self._start_reader(self._proc.stdout, self._stdout_lines),
            self._start_reader(self._proc.stderr, self._stderr_lines),
        ]

        # Confirma inicio real: aguarda primeiro evento JSON com sessionID ou falha precoce.
        real_session_id = self._wait_for_session_start(startup_timeout=startup_timeout)
        if real_session_id is None:
            # Se o processo ja morreu, falha de inicializacao/execucao precoce.
            if self._proc.poll() is not None:
                self._last_exit = self._proc.returncode
                self._last_result = self._parse_events("".join(self._stdout_lines), "".join(self._stderr_lines))
                print(
                    f"[opencode_adapter] erro: processo terminou antes de emitir sessionID (exit={self._last_exit})"
                )
                return False, session_id, None
            # Processo vivo mas sem sessionID: nao inventa ID. Encerra a arvore do
            # processo para nao vazar sessoes orfas e permitir retry limpo.
            print("[opencode_adapter] aviso: processo ativo sem sessionID no timeout de inicio; encerrando")
            self._last_exit = 0
            self._last_result = self._parse_events(
                "".join(self._stdout_lines), "".join(self._stderr_lines))
            self.terminate()
            return False, session_id, None

        return True, session_id, real_session_id

    def _wait_for_session_start(self, startup_timeout: int) -> Optional[str]:
        deadline = time.time() + max(1, int(startup_timeout))
        while time.time() < deadline:
            drained = False
            while True:
                try:
                    line = self._line_queue.get_nowait()
                except queue.Empty:
                    break
                drained = True
                ev = self._parse_json_line(line)
                if isinstance(ev, dict):
                    sid = self._extract_session_id(ev)
                    if sid:
                        return sid
            # processo morreu antes de emitir evento
            if self._proc is not None and self._proc.poll() is not None:
                # drena restante ja lido
                for line in list(self._stdout_lines) + list(self._stderr_lines):
                    ev = self._parse_json_line(line)
                    if isinstance(ev, dict):
                        sid = self._extract_session_id(ev)
                        if sid:
                            return sid
                return None
            if not drained:
                time.sleep(0.2)
        return None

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
            # Pode ja ter terminado/colhido no start
            if self._last_result is not None:
                return self._last_result, "completed"
            return None, "no_process"

        timeout = self.timeout if timeout is None else int(timeout)
        start = time.time()
        while self._proc.poll() is None:
            if time.time() - start > timeout:
                self.terminate()
                self._last_exit = -1
                self._last_result = self._parse_events("".join(self._stdout_lines), "".join(self._stderr_lines))
                self._last_result["timed_out"] = True
                return self._last_result, "timed_out"
            time.sleep(0.2)

        # garante que threads de leitura drenaram
        for t in self._reader_threads:
            t.join(timeout=2)
        self._last_exit = self._proc.returncode
        self._last_result = self._parse_events("".join(self._stdout_lines), "".join(self._stderr_lines))
        self._proc = None
        return self._last_result, "completed"

    def _parse_events(self, stdout: str, stderr: str) -> Dict[str, Any]:
        """Extrai eventos JSON relevantes da saida do opencode run --format json."""
        events: List[Dict[str, Any]] = []
        for raw in ((stdout or "") + "\n" + (stderr or "")).splitlines():
            ev = self._parse_json_line(raw)
            if ev is not None:
                events.append(ev)

        # Procura sessionID real nos eventos
        real_session_id = None
        for ev in events:
            sid = self._extract_session_id(ev)
            if sid:
                real_session_id = sid
                break

        return {
            "events": events,
            "session_id": real_session_id,  # ID real do OpenCode, ou None se nao encontrado
            "exit_code": self._last_exit,
            "has_error": any(ev.get("type") == "error" for ev in events),
            "stdout": stdout or "",
            "stderr": stderr or "",
        }

    def get_session_info(self) -> Dict[str, Any]:
        """Informacoes da sessao atual (ou ultima)."""
        return {
            "session_id": self._session_id,  # id interno de rastreamento do pipeline
            "resume_real_session_id": self._resume_real_session_id,
            "real_session_id": self._last_result.get("session_id") if self._last_result else None,
            "agent": self._agent,
            "root": str(self.root),
            "proc_id": self._proc.pid if self._proc else None,
            "timeout": self.timeout,
            "last_exit": self._last_exit,
        }

    @staticmethod
    def classify_error(result: Optional[Dict[str, Any]]) -> Optional[Dict[str, str]]:
        """Classifica erro real a partir do resultado parseado.

        Retorna dict {class, message} ou None se nao houver erro classificavel.
        Regras (evidencia JSON real da CLI OpenCode):
        - 401 / auth => auth_error
        - modelo/provider indisponivel => model_unavailable
        - timeout => timeout
        - exit 0/None sem nenhum evento JSON => session_lost (sessao nunca criada)
        - demais => mcp_error (generico de execucao)
        """
        if result is None:
            return {"class": "mcp_error", "message": "resultado ausente"}

        if result.get("timed_out"):
            return {"class": "timeout", "message": "timeout aguardando conclusao do agente"}

        events = result.get("events") or []
        for ev in events:
            if not isinstance(ev, dict) or ev.get("type") != "error":
                continue
            err = ev.get("error") or {}
            data = err.get("data") or {}
            msg = str(data.get("message") or err.get("message") or "")
            name = str(err.get("name") or "")
            status = data.get("statusCode") or data.get("status") or data.get("code")
            status_s = str(status) if status is not None else ""
            msg_low = msg.lower()
            # 401 auth
            if status_s == "401" or (("401" in status_s or "401" in msg_low) and ("user not found" in msg_low or "unauthorized" in msg_low or "auth" in msg_low)):
                return {"class": "auth_error", "message": msg or "HTTP 401 auth error"}
            low = (name + " " + msg).lower()
            if "providermodelnotfound" in low or "model not found" in low or ("provider" in low and "not found" in low and "model" in low):
                return {"class": "model_unavailable", "message": msg or name}
            # fallback: erro de API com status conhecido
            if status_s.startswith("4") or status_s.startswith("5"):
                return {"class": "mcp_error", "message": f"HTTP {status_s}: {msg}".strip()}
            return {"class": "mcp_error", "message": msg or name or "erro desconhecido no evento"}

        exit_code = result.get("exit_code")
        # Exit 0/None SEM sessionID real: a sessao OpenCode nunca foi estabelecida.
        # Exit 0 aqui NAO e sucesso (ex.: CLI rejeitou --session inexistente).
        if exit_code in (None, 0) and not result.get("session_id"):
            return {"class": "session_lost",
                    "message": "sessionID real ausente; sessao OpenCode nao estabelecida"}

        # exit code != 0 sem evento de erro estruturado
        if exit_code not in (None, 0):
            stderr = str(result.get("stderr") or "")
            stdout = str(result.get("stdout") or "")
            blob = (stderr + "\n" + stdout).lower()
            if "providermodelnotfound" in blob or "model not found" in blob:
                return {"class": "model_unavailable", "message": "Model/provider not found (exit != 0)"}
            if "401" in blob and ("unauthorized" in blob or "user not found" in blob):
                return {"class": "auth_error", "message": "HTTP 401 auth error (exit != 0)"}
            return {"class": "mcp_error", "message": f"processo terminou com exit_code={exit_code}"}

        return None

    def detect_failure(self, result: Optional[Dict[str, Any]]) -> bool:
        """
        Detecta se a sessao terminou com falha.

        Criterios reais:
        - resultado ausente;
        - exit_code != 0;
        - eventos do tipo "error" (has_error);
        - timeout;
        - exit 0/None sem nenhum evento JSON (sessao OpenCode nunca criada).
        Exit code 0 SOZINHO nao e prova de sucesso quando ha erro.
        """
        if result is None:
            return True
        if result.get("timed_out"):
            return True
        if result.get("has_error"):
            return True
        if result.get("exit_code", 0) != 0:
            return True
        # Exit 0 sem sessionID real nao e sucesso: a sessao nunca foi estabelecida.
        if not result.get("session_id"):
            return True
        return False

    def check_health(self) -> bool:
        """True se a sessao ainda esta viva."""
        return self._proc is not None and self._proc.poll() is None

    def terminate(self) -> None:
        """Encerra a sessao atual, se viva (arvore de processos no Windows)."""
        if self._proc is not None and self._proc.poll() is None:
            if os.name == "nt":
                try:
                    subprocess.run(
                        ["taskkill", "/PID", str(self._proc.pid), "/T", "/F"],
                        capture_output=True, timeout=15)
                except Exception:
                    pass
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
        return self._engine_cmd(
            "dispatch",
            "--feature",
            feature,
            "--stage",
            stage,
            "--agent",
            agent,
            *([ "--session-id", session_id ] if session_id else []),
        )

    def engine_ack(self, session_id: str | None = None) -> int:
        return self._engine_cmd("ack", *([ "--session-id", session_id ] if session_id else []))

    def engine_heartbeat(self) -> int:
        return self._engine_cmd("heartbeat")

    def engine_complete(self, artifacts: list[str] | None = None, log_path: str | None = None) -> int:
        args = ["complete"]
        for a in artifacts or []:
            args += ["--artifact", a]
        if log_path:
            args += ["--log-path", log_path]
        return self._engine_cmd(*args)

    def engine_fail(
        self,
        error_class: str,
        error_message: str,
        gate_command: str | None = None,
        exit_code: int = 1,
    ) -> int:
        args = ["fail", "--error-class", error_class, "--message", error_message, "--exit-code", str(exit_code)]
        if gate_command:
            args += ["--gate-command", gate_command]
        return self._engine_cmd(*args)

    def engine_block(self, block_id: str, reason: str) -> int:
        return self._engine_cmd("block", "--block-id", block_id, "--reason", reason)

    def engine_status(self) -> Dict[str, Any]:
        cmd = [sys.executable, str(self.root / "scripts" / "pipeline_engine.py"), "status"]
        try:
            result = subprocess.run(cmd, capture_output=True, text=True, cwd=str(self.root), timeout=30)
            return json.loads(result.stdout)
        except Exception:
            return {}

    def close(self) -> None:
        self.terminate()
        self._agent = None
        self._session_id = None
        self._resume_real_session_id = None
        self._last_result = None
