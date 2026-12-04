#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
test_auto_pipeline_integration.py — Testes de integracao do executor
auto_pipeline.py com o pipeline_engine.py (maquina de estados) e gates.

Utiliza um duble (stub) do OpenCodeAdapter para controlar o ambiente dos testes;
NAO simula a API do OpenCode, apenas substitui a camada de sessao para validar
a orquestracao do executor (dispatch -> ack -> heartbeat -> gate -> complete/
fail/block -> retry -> proxima etapa).
"""

from __future__ import annotations

import json
import sys
import tempfile
import unittest
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT / "scripts"))

import auto_pipeline
from auto_pipeline import run, MAX_ATTEMPTS_PER_STAGE, STAGE_TO_AGENT
from pipeline_engine import load_engine_state


class StubAdapter:
    """Duble do OpenCodeAdapter: nao inicia agentes reais."""

    def __init__(self, result=None, fail_start=False, real_session_id="ses_opencode_real_123"):
        self.result = result if result is not None else {"exit_code": 0, "events": [], "has_error": False, "session_id": real_session_id}
        self.fail_start = fail_start
        self.real_session_id = real_session_id
        self.calls = []

    def start_agent(self, agent_name, command, session_id=None):
        self.calls.append({"agent": agent_name, "session_id": session_id})
        if self.fail_start:
            return False, None, None
        # Retorna (sucesso, session_id_do_pipeline, session_id_real_do_opencode)
        return True, session_id, self.real_session_id

    def wait_completion(self, timeout=None):
        return self.result, "completed"

    def detect_failure(self, result):
        if result is None:
            return True
        if result.get("exit_code", 0) != 0:
            return True
        if result.get("has_error"):
            return True
        return False

    def get_session_info(self):
        return {"agent": "stub"}

    def close(self):
        pass


def _set_gate(root: Path, rc_by_stage: dict, default_rc: int = 0):
    """Substitui auto_pipeline.run_gate para devolver rc controlado por stage."""
    def fake_run_gate(feature, stage):
        rc = rc_by_stage.get(stage, default_rc)
        return rc, "", ""
    auto_pipeline.run_gate = fake_run_gate


class TestAutoPipelineIntegration(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "logs" / "auto").mkdir(parents=True, exist_ok=True)
        # Salva a funcao real para restaurar no tearDown.
        self._orig_run_gate = auto_pipeline.run_gate

    def tearDown(self):
        auto_pipeline.run_gate = self._orig_run_gate
        self.tmp.cleanup()

    # ---------------------------------------------------------------- #
    # 1. Gate aprovado provoca avanco automatico ate o fim
    # ---------------------------------------------------------------- #
    def test_gate_zero_approve_advances_to_completed(self):
        """Gate rc=0 em todas as etapas -> pipeline completa."""
        _set_gate(self.root, {}, default_rc=0)
        adapter = StubAdapter()
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "completed")
        self.assertEqual(state["status"], "completed")
        self.assertIsNone(state["stage"])
        self.assertEqual(state["error_class"], None)

    # ---------------------------------------------------------------- #
    # 2. Gate reprovado (1) -> retry uma vez; 2a falha -> bloqueio
    # ---------------------------------------------------------------- #
    def test_gate_failed_then_retry_then_block(self):
        """Gate rc=1 sempre -> 1 tentativa de retry; na 2a falha bloqueia."""
        _set_gate(self.root, {"gate_zero": 1}, default_rc=0)
        adapter = StubAdapter()
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertEqual(state["stage"], "gate_zero")
        # Deve ter ocorrido tentativa 1 e 2 (bloqueio na 2a)
        self.assertGreaterEqual(state.get("attempt", 0), MAX_ATTEMPTS_PER_STAGE)

    # ---------------------------------------------------------------- #
    # 3. Falha do agente -> retry -> bloqueio (2 tentativas totais)
    # ---------------------------------------------------------------- #
    def test_agent_failure_then_retry_then_block(self):
        """Agente falha (exit != 0) -> retry; 2a falha -> bloqueio."""
        _set_gate(self.root, {}, default_rc=0)
        adapter = StubAdapter(result={"exit_code": 1, "has_error": True})
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertGreaterEqual(state.get("attempt", 0), MAX_ATTEMPTS_PER_STAGE)

    # ---------------------------------------------------------------- #
    # 4. Falha ao iniciar agente -> retry -> bloqueio
    # ---------------------------------------------------------------- #
    def test_agent_start_failure_then_block(self):
        """Falha ao iniciar agente -> retry; 2a falha -> bloqueio."""
        _set_gate(self.root, {}, default_rc=0)
        adapter = StubAdapter(fail_start=True)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertGreaterEqual(state.get("attempt", 0), MAX_ATTEMPTS_PER_STAGE)

    # ---------------------------------------------------------------- #
    # 5. Gate bloqueado (rc=2) -> bloqueio imediato (sem retry)
    # ---------------------------------------------------------------- #
    def test_gate_blocked_rc2_blocks_immediately(self):
        """Gate rc=2 -> bloqueio imediato, sem tentativa de retry."""
        _set_gate(self.root, {"gate_zero": 2}, default_rc=0)
        adapter = StubAdapter()
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        # Sem retry: attempt deve ser 1 (primeira falha)
        self.assertEqual(state.get("attempt"), 1)

    # ---------------------------------------------------------------- #
    # 6. Watchdog detecta sessao parada -> needs_reconciliation
    # ---------------------------------------------------------------- #
    def test_watchdog_needs_reconciliation(self):
        """Sessao sem heartbeat (>10 min) -> needs_reconciliation."""
        from pipeline_engine import cmd_dispatch, save_engine_state
        cmd_dispatch(self.root, "F-TEST", "gate_zero", "orquestrador",
                     session_id="ses_test")
        state = load_engine_state(self.root)
        state["last_heartbeat"] = "2026-01-01 00:00:00"  # ha muito tempo
        save_engine_state(self.root, state)

        _set_gate(self.root, {}, default_rc=0)
        adapter = StubAdapter()
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "needs_reconciliation")
        self.assertEqual(state["status"], "needs_reconciliation")
        self.assertEqual(state["error_class"], "timeout")

    # ---------------------------------------------------------------- #
    # 7. Estado bloqueado nao e sobrescrito por novo dispatch
    # ---------------------------------------------------------------- #
    def test_blocked_state_not_overridden(self):
        """Feature bloqueada (BLO-012) nao deve avancar."""
        from pipeline_engine import cmd_dispatch, cmd_block
        cmd_dispatch(self.root, "F-026", "auditor", "auditor", session_id="ses_1")
        cmd_block(self.root, "BLO-012", "Licenca nao adquirida")
        _set_gate(self.root, {}, default_rc=0)
        adapter = StubAdapter()
        result = run("F-026", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertIn("BLO-012", state.get("error_message", ""))

    # ---------------------------------------------------------------- #
    # 8. Historico imutavel e sessoes isoladas
    # ---------------------------------------------------------------- #
    def test_history_and_session_isolation(self):
        """Historico de eventos e session_id da etapa correta."""
        _set_gate(self.root, {"gate_zero": 1}, default_rc=0)
        adapter = StubAdapter()
        run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        # Deve haver eventos de dispatch, fail e block.
        actions = [h.get("action") for h in state.get("history", [])]
        self.assertIn("dispatch", actions)
        self.assertIn("fail", actions)
        self.assertIn("block", actions)
        # Sessao deve existir e pertencer a gate_zero.
        self.assertTrue(state.get("session_id", "").startswith("ses_F-TEST_gate_zero_"))


if __name__ == "__main__":
    unittest.main()
