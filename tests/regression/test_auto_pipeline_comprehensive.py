#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
test_auto_pipeline_comprehensive.py — Regressao completa do /auto.

Cobre os 12 cenarios obrigatorios da missao de correcao:
 1. sessao real criada e agente iniciado
 2. sessao inexistente
 3. finish=None nunca sucesso
 4. resposta vazia
 5. exit code 0 sem conclusao
 6. timeout
 7. falha de especialista
 8. retomada de etapa interrompida
 9. bloqueio global e especifico
10. concorrencia e lock
11. transicoes dos dez estagios
12. recuperacao apos reinicio do processo

O duble (StubAdapter) delega `detect_failure`/`classify_error` para a
implementacao REAL de OpenCodeAdapter, para que a classificacao testada seja a
de producao — nao uma reimplementacao no teste.
"""

from __future__ import annotations

import json
import sys
import tempfile
import unittest
from pathlib import Path
from unittest import mock

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT / "scripts"))

import auto_pipeline
from auto_pipeline import (
    run, STAGES, MAX_ATTEMPTS_PER_STAGE, select_next_feature,
    acquire_executor_lock, release_executor_lock, is_executor_active,
    executor_lock_path,
)
from pipeline_engine import (
    load_engine_state, save_engine_state,
    cmd_dispatch, cmd_fail, cmd_block, cmd_heartbeat,
)
from opencode_adapter import OpenCodeAdapter


_UNSET = object()


class StubAdapter:
    """Duble do OpenCodeAdapter: nao inicia agentes reais.

    Usa a classificacao/deteccao REAIS de OpenCodeAdapter para nao mascarar
    regressao na logica de producao.
    """

    def __init__(self, result=_UNSET, fail_start=False,
                 real_session_id="ses_opencode_real_123"):
        # _UNSET permite distinguir "nao informado" de "resultado None".
        self.result = (
            {"exit_code": 0, "events": [{"type": "step_finish"}],
             "has_error": False, "session_id": real_session_id}
            if result is _UNSET else result
        )
        self.fail_start = fail_start
        self.real_session_id = real_session_id
        self.calls = []

    def start_agent(self, agent_name, command, session_id=None):
        self.calls.append({"agent": agent_name, "session_id": session_id})
        if self.fail_start:
            return False, None, None
        return True, session_id, self.real_session_id

    def wait_completion(self, timeout=None):
        return self.result, "completed"

    def detect_failure(self, result):
        return OpenCodeAdapter.detect_failure(self, result)

    def classify_error(self, result):
        return OpenCodeAdapter.classify_error(result)

    def get_session_info(self):
        return {"agent": "stub"}

    def close(self):
        pass


def _set_gate(rc_by_stage=None, default_rc=0):
    """Substitui auto_pipeline.run_gate por rc controlado por stage."""
    rc_by_stage = rc_by_stage or {}

    def fake_run_gate(feature, stage):
        return rc_by_stage.get(stage, default_rc), "", ""

    auto_pipeline.run_gate = fake_run_gate


def _dispatch_and_fail(root, feature, stage, err_class="mcp_error"):
    """Simula interrupcao: dispatch + falha registrada no motor."""
    cmd_dispatch(root, feature, stage, stage, session_id=f"ses_{feature}_{stage}_0")
    cmd_fail(root, err_class, "interrupcao simulada", exit_code=1)


def _dispatch_and_run(root, feature, stage):
    """Simula processo interrompido: dispatch + heartbeat (running)."""
    cmd_dispatch(root, feature, stage, stage, session_id=f"ses_{feature}_{stage}_0")
    cmd_heartbeat(root)


class TestAutoPipelineComprehensive(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp.name)
        (self.root / "logs" / "auto").mkdir(parents=True, exist_ok=True)
        self._orig_run_gate = auto_pipeline.run_gate

    def tearDown(self):
        auto_pipeline.run_gate = self._orig_run_gate
        try:
            release_executor_lock(self.root)
        except Exception:
            pass
        self.tmp.cleanup()

    # 1 ---------------------------------------------------------------- #
    def test_01_sessao_real_criada_e_agent_iniciado(self):
        _set_gate()
        adapter = StubAdapter(real_session_id="ses_real_opencode_123")
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "completed")
        self.assertEqual(state["status"], "completed")
        self.assertEqual(state["real_session_id"], "ses_real_opencode_123")
        self.assertTrue(state["session_id"].startswith("ses_F-TEST_"))

    # 2 ---------------------------------------------------------------- #
    def test_02_sessao_inexistente(self):
        _set_gate()
        adapter = StubAdapter(result=None)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertGreaterEqual(state["attempt"], MAX_ATTEMPTS_PER_STAGE)
        self.assertEqual(state["error_class"], "mcp_error")

    # 3 ---------------------------------------------------------------- #
    def test_03_finish_none_nunca_sucesso(self):
        _set_gate()
        result_payload = {
            "exit_code": 0, "has_error": False, "timed_out": False,
            "events": [], "session_id": None, "finish": None,
        }
        adapter = StubAdapter(result=result_payload)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["error_class"], "session_lost")

    def test_03b_finish_none_com_sessao_e_falha(self):
        _set_gate()
        result_payload = {
            "exit_code": 1, "has_error": True, "timed_out": False,
            "events": [{"type": "text", "part": {"text": "trabalho parcial"}}],
            "session_id": "ses_x", "finish": None,
        }
        adapter = StubAdapter(result=result_payload)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["error_class"], "mcp_error")

    # 4 ---------------------------------------------------------------- #
    def test_04_resposta_vazia_sem_sessao(self):
        _set_gate()
        result_payload = {
            "exit_code": 0, "has_error": False, "timed_out": False,
            "events": [], "session_id": None, "stdout": "", "stderr": "",
        }
        adapter = StubAdapter(result=result_payload)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["error_class"], "session_lost")

    def test_04b_resposta_vazia_com_sessao_e_falha(self):
        _set_gate()
        result_payload = {
            "exit_code": 0, "has_error": False, "timed_out": False,
            "events": [], "session_id": "ses_x", "text": "", "finish": "stop",
        }
        adapter = StubAdapter(result=result_payload)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["error_class"], "mcp_error")

    # 5 ---------------------------------------------------------------- #
    def test_05_exit_zero_sem_conclusao(self):
        _set_gate()
        result_payload = {
            "exit_code": 0, "has_error": False, "timed_out": False,
            "events": [], "session_id": None,
        }
        adapter = StubAdapter(result=result_payload)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["error_class"], "session_lost")

    # 6 ---------------------------------------------------------------- #
    def test_06_timeout(self):
        _set_gate()
        result_payload = {
            "exit_code": 0, "has_error": False, "timed_out": True,
            "events": [], "session_id": "ses_test",
        }
        adapter = StubAdapter(result=result_payload)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["error_class"], "timeout")

    # 7 ---------------------------------------------------------------- #
    def test_07_falha_de_especialista(self):
        _set_gate()
        result_payload = {
            "exit_code": 0, "has_error": True, "timed_out": False,
            "events": [], "session_id": "ses_test",
        }
        adapter = StubAdapter(result=result_payload)
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertEqual(state["error_class"], "mcp_error")

    # 8 ---------------------------------------------------------------- #
    def test_08_retomada_de_etapa_interrompida(self):
        _set_gate()
        _dispatch_and_fail(self.root, "F-RESUME", "rea")
        self.assertEqual(load_engine_state(self.root)["status"], "failed")

        adapter = StubAdapter()
        result = run("F-RESUME", self.root, adapter, max_steps=100, resume=True)
        state = load_engine_state(self.root)
        self.assertEqual(result, "completed")
        self.assertEqual(state["status"], "completed")
        # A etapa retomada precisa aparecer no historico novamente.
        resumed = [
            h for h in state.get("history", [])
            if h.get("action") == "dispatch" and h.get("stage") == "rea"
        ]
        self.assertGreaterEqual(len(resumed), 2)

    # 9 ---------------------------------------------------------------- #
    def test_09a_bloqueio_global(self):
        _set_gate()
        cmd_block(self.root, "BLO-999", "Bloqueio global ativo")
        adapter = StubAdapter()
        result = run("F-TEST", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertEqual(state["block_id"], "BLO-999")
        self.assertIn("BLO-999", state["error_message"])

    def test_09b_bloqueio_especifico(self):
        _set_gate()
        cmd_block(self.root, "BLO-012", "Licenca nao adquirida")
        adapter = StubAdapter()
        result = run("F-012", self.root, adapter, max_steps=50)
        state = load_engine_state(self.root)
        self.assertEqual(result, "blocked")
        self.assertEqual(state["status"], "blocked")
        self.assertEqual(state["block_id"], "BLO-012")
        self.assertIn("BLO-012", state["error_message"])

    def test_09c_resume_nao_desbloqueia(self):
        _set_gate()
        cmd_block(self.root, "BLO-012", "Licenca nao adquirida")
        adapter = StubAdapter()
        result = run("F-012", self.root, adapter, max_steps=50, resume=True)
        self.assertEqual(result, "blocked")
        self.assertEqual(load_engine_state(self.root)["status"], "blocked")

    # 10 --------------------------------------------------------------- #
    def test_10_concorrencia_e_lock(self):
        self.assertFalse(is_executor_active(self.root))
        self.assertTrue(acquire_executor_lock(self.root, "F-LOCK1"))
        self.assertTrue(is_executor_active(self.root))
        # Segundo executor nao pode adquirir enquanto o PID dono esta vivo.
        self.assertFalse(acquire_executor_lock(self.root, "F-LOCK2"))
        release_executor_lock(self.root)
        self.assertFalse(is_executor_active(self.root))
        # Lock stale (PID morto) pode ser substituido.
        executor_lock_path(self.root).write_text(
            json.dumps({"pid": 999999, "feature": "F-STALE"}),
            encoding="utf-8",
        )
        self.assertTrue(acquire_executor_lock(self.root, "F-LOCK3"))
        self.assertTrue(is_executor_active(self.root))
        release_executor_lock(self.root)
        self.assertFalse(is_executor_active(self.root))

    # 11 --------------------------------------------------------------- #
    def test_11_transicoes_dos_dez_estagios(self):
        _set_gate()
        adapter = StubAdapter()
        result = run("F-TEST", self.root, adapter, max_steps=200)
        state = load_engine_state(self.root)
        self.assertEqual(result, "completed")
        self.assertEqual(state["status"], "completed")
        self.assertIsNone(state["stage"])
        dispatched = [
            h["stage"] for h in state.get("history", [])
            if h.get("action") == "dispatch"
        ]
        self.assertEqual(dispatched, STAGES,
                         f"sequencia de estagios divergente: {dispatched}")

    # 12 --------------------------------------------------------------- #
    def test_12_recuperacao_apos_reinicio_do_processo(self):
        _set_gate()
        # Primeiro "processo": dispatch + heartbeat e morre (running no disco).
        _dispatch_and_run(self.root, "F-RESTART", "documentacao")
        persisted = load_engine_state(self.root)
        self.assertEqual(persisted["status"], "running")
        self.assertEqual(persisted["stage"], "documentacao")

        # Novo "processo" (nova instancia do mesmo executor) retoma do disco.
        adapter = StubAdapter()
        result = run("F-RESTART", self.root, adapter, max_steps=100, resume=True)
        state = load_engine_state(self.root)
        self.assertEqual(result, "completed")
        self.assertEqual(state["status"], "completed")
        redispatch = [
            h for h in state.get("history", [])
            if h.get("action") == "dispatch" and h.get("stage") == "documentacao"
        ]
        self.assertGreaterEqual(len(redispatch), 2)

    # 13 --------------------------------------------------------------- #
    def test_13_proxima_feature_elegivel_pula_bloqueada_e_tentadas(self):
        """--next deve pular bloqueadas e ids ja tentados, sem repetir."""
        import pipeline_status
        features = [
            {"id": "F-901", "state": "testado"},
            {"id": "F-902", "state": "testado"},
            {"id": "F-903", "state": "testado"},
        ]
        (self.root / "docs" / "agents").mkdir(parents=True, exist_ok=True)
        (self.root / "docs" / "agents" / "BLOQUEIOS.md").write_text(
            "F-901 esta bloqueada por BLO-001\n", encoding="utf-8")
        with mock.patch.object(pipeline_status, "derive_features",
                               return_value=features):
            first = select_next_feature(self.root)
            self.assertEqual(first, "F-902")
            second = select_next_feature(self.root, exclude={"F-901", "F-902"})
            self.assertEqual(second, "F-903")
            third = select_next_feature(self.root,
                                        exclude={"F-901", "F-902", "F-903"})
            self.assertIsNone(third)


if __name__ == "__main__":
    unittest.main()