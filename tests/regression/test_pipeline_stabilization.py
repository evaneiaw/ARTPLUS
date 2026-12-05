#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
test_pipeline_stabilization.py — Testes de regressão da infraestrutura
de pipeline, máquina de estados, watchdog e recuperação (Fase 11 do plano).
"""

from __future__ import annotations

import json
import os
import sys
import tempfile
import unittest
from pathlib import Path

# Adiciona scripts/ ao path
REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT / "scripts"))

from pipeline_engine import (
    load_engine_state, save_engine_state, cmd_dispatch, cmd_ack,
    cmd_heartbeat, cmd_complete, cmd_fail, cmd_block, cmd_watchdog,
    engine_state_path, ERROR_CLASSES
)

import pipeline_status


class TestPipelineStabilization(unittest.TestCase):
    def setUp(self):
        self.tmp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp_dir.name)
        (self.root / "logs" / "auto").mkdir(parents=True, exist_ok=True)

    def tearDown(self):
        self.tmp_dir.cleanup()

    def test_01_successful_pipeline_flow(self):
        """1. Pipeline concluído com sucesso."""
        rc = cmd_dispatch(self.root, "F-999", "documentacao", "documentacao", session_id="ses_123")
        self.assertEqual(rc, 0)
        
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "dispatched")
        self.assertEqual(state["session_id"], "ses_123")

        rc = cmd_ack(self.root, session_id="ses_123")
        self.assertEqual(rc, 0)
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "acknowledged")

        rc = cmd_heartbeat(self.root)
        self.assertEqual(rc, 0)
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "running")

        rc = cmd_complete(self.root, artifacts=["docs/features/F-999.md"], log_path="logs/auto/test.log")
        self.assertEqual(rc, 0)
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "completed")
        self.assertIn("docs/features/F-999.md", state["artifacts"])

    def test_02_error_classification_and_fail(self):
        """2. Classificação de erros e falhas controladas."""
        for err_cls in ERROR_CLASSES:
            with self.subTest(err_cls=err_cls):
                # Necessario limpar estado entre iteracoes
                engine_file = self.root / "logs" / "auto" / "pipeline-engine-state.json"
                if engine_file.exists():
                    engine_file.unlink()
                    
                rc = cmd_dispatch(self.root, "F-998", "implementacao", "implementacao")
                self.assertEqual(rc, 0)
                rc = cmd_fail(self.root, err_cls, f"Simulated error: {err_cls}", gate_command="python scripts/gate.py --build", exit_code=1)
                self.assertEqual(rc, 0)
                state = load_engine_state(self.root)
                self.assertEqual(state["status"], "failed")
                self.assertEqual(state["error_class"], err_cls)

    def test_03_watchdog_timeout_detection(self):
        """3. Watchdog detectando inatividade (timeout)."""
        rc = cmd_dispatch(self.root, "F-997", "ghidra", "ghidra")
        self.assertEqual(rc, 0)
        
        # Simula tempo passado modificando dispatched_at / last_heartbeat para 15 minutos atrás
        state = load_engine_state(self.root)
        state["last_heartbeat"] = "2026-01-01 00:00:00"  # Muito antigo
        save_engine_state(self.root, state)

        # Roda watchdog com timeout de 10 min
        rc = cmd_watchdog(self.root, timeout_min=10)
        self.assertEqual(rc, 1)  # Retorna 1 indicando anomalia detectada

        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "needs_reconciliation")
        self.assertEqual(state["error_class"], "timeout")

    def test_04_blocking_mechanism(self):
        """4. Mecanismo de bloqueio explícito (ex: BLO-012)."""
        rc = cmd_dispatch(self.root, "F-026", "implementacao", "implementacao")
        self.assertEqual(rc, 0)
        rc = cmd_block(self.root, "BLO-012", "Licença ArtPro+ Advanced/Layout não adquirida")
        self.assertEqual(rc, 0)
        
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "blocked")
        self.assertIn("BLO-012", state["error_message"])

    def test_05_atomic_write_and_restart_recovery(self):
        """5. Escrita atômica e persistência após reinicialização (recuperação)."""
        rc = cmd_dispatch(self.root, "F-996", "testes", "testes", session_id="ses_abc")
        self.assertEqual(rc, 0)
        rc = cmd_heartbeat(self.root)
        self.assertEqual(rc, 0)

        # Simula reinicialização recarregando do disco
        reloaded_state = load_engine_state(self.root)
        self.assertEqual(reloaded_state["feature"], "F-996")
        self.assertEqual(reloaded_state["stage"], "testes")
        self.assertEqual(reloaded_state["session_id"], "ses_abc")
        self.assertEqual(reloaded_state["status"], "running")
        self.assertTrue(len(reloaded_state["history"]) >= 2)


class TestSessionIsolation(unittest.TestCase):
    """Testes de isolamento de sessões - sessão não pode alterar execucao de outra."""
    
    def setUp(self):
        self.tmp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp_dir.name)
        (self.root / "logs" / "auto").mkdir(parents=True, exist_ok=True)

    def tearDown(self):
        self.tmp_dir.cleanup()

    def test_01_ack_with_correct_session_id(self):
        """ACK com session_id correto deve ser aceito."""
        rc = cmd_dispatch(self.root, "F-100", "documentacao", "documentacao", session_id="ses_correct")
        self.assertEqual(rc, 0)
        
        # ACK com session_id correto deve retornar 0 (sucesso)
        rc = cmd_ack(self.root, session_id="ses_correct")
        self.assertEqual(rc, 0)
        
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "acknowledged")

    def test_02_ack_with_divergent_session_id(self):
        """ACK com session_id divergente deve ser REJEITADO."""
        rc = cmd_dispatch(self.root, "F-101", "documentacao", "documentacao", session_id="ses_original")
        self.assertEqual(rc, 0)
        
        # ACK com session_id divergente deve retornar 1 (erro)
        rc = cmd_ack(self.root, session_id="ses_wrong")
        self.assertEqual(rc, 1)
        
        # Estado não deve mudar
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "dispatched", "Estado nao deve mudar com ACK divergente")

    def test_03_ack_without_session_id_when_registered(self):
        """ACK sem session_id quando existe sessao registrada deve ser REJEITADO."""
        rc = cmd_dispatch(self.root, "F-102", "documentacao", "documentacao", session_id="ses_registered")
        self.assertEqual(rc, 0)
        
        # ACK sem session_id deve retornar 1 (erro)
        rc = cmd_ack(self.root, session_id=None)
        self.assertEqual(rc, 1)
        
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "dispatched", "Estado nao deve mudar sem session_id")

    def test_04_ack_without_session_id_when_none_registered(self):
        """ACK sem session_id quando nenhum session_id registrado deve funcionar."""
        rc = cmd_dispatch(self.root, "F-103", "documentacao", "documentacao", session_id=None)
        self.assertEqual(rc, 0)
        
        # ACK sem session_id quando nenhum registrado deve funcionar
        rc = cmd_ack(self.root, session_id=None)
        self.assertEqual(rc, 0)
        
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "acknowledged")

    def test_05_dispatch_cannot_override_active_session(self):
        """Novo dispatch nao pode sobrescrever execucao ativa."""
        # Primeiro dispatch
        rc = cmd_dispatch(self.root, "F-104", "documentacao", "documentacao", session_id="ses_active")
        self.assertEqual(rc, 0)
        
        # Heartbeat para mudar para running
        rc = cmd_heartbeat(self.root)
        self.assertEqual(rc, 0)
        
        # Tentativa de novo dispatch no mesmo estado deve ser rejeitada
        rc = cmd_dispatch(self.root, "F-105", "ghidra", "ghidra", session_id="ses_new")
        self.assertEqual(rc, 1, "Dispatch sobre estado ativo deve ser rejeitado")
        
        state = load_engine_state(self.root)
        self.assertEqual(state["feature"], "F-104", "Feature original deve ser preservado")

    def test_06_different_sessions_isolated(self):
        """Duas sessoes diferentes nao podem interferir."""
        # Primeira sessao
        rc = cmd_dispatch(self.root, "F-106", "documentacao", "documentacao", session_id="ses_A")
        self.assertEqual(rc, 0)
        
        # Tentativa de ACK com sessao B sobrescrever estado A
        rc = cmd_ack(self.root, session_id="ses_B")
        self.assertEqual(rc, 1, "ACK com sessao B nao deve alterar estado de sessao A")
        
        # ACK correto com sessao A
        rc = cmd_ack(self.root, session_id="ses_A")
        self.assertEqual(rc, 0)
        
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "acknowledged")
        self.assertEqual(state["session_id"], "ses_A")


class TestEngineStateLoad(unittest.TestCase):
    """Testes de carregamento e recuperacao de estado quando o arquivo esta corrompido."""
    
    def setUp(self):
        self.tmp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp_dir.name)
        (self.root / "logs" / "auto").mkdir(parents=True, exist_ok=True)

    def tearDown(self):
        self.tmp_dir.cleanup()

    def test_01_engine_file_valid(self):
        """Estado valido em pipeline-engine-state.json deve ser carregado."""
        data = {
            "version": 1,
            "feature": "F-200",
            "status": "running",
            "session_id": "ses_valid",
            "stages": [{"id": "test", "status": "running", "detail": "", "updated_at": None}]
        }
        engine_path = self.root / "logs" / "auto" / "pipeline-engine-state.json"
        engine_path.write_text(json.dumps(data) + "\n", encoding="utf-8")
        
        state = pipeline_status.load_state(self.root)
        self.assertEqual(state["feature"], "F-200")
        self.assertEqual(state["status"], "running")
        self.assertEqual(state["session_id"], "ses_valid")

    def test_02_engine_file_corrupted(self):
        """Estado corrompido em pipeline-engine-state.json deve gerar needs_reconciliation."""
        engine_path = self.root / "logs" / "auto" / "pipeline-engine-state.json"
        engine_path.write_text("INVALID JSON {{{", encoding="utf-8")
        
        state = pipeline_status.load_state(self.root)
        self.assertEqual(state["status"], "needs_reconciliation")
        self.assertEqual(state["error_class"], "invalid_state")
        self.assertIn("corrompido", state["error_message"].lower())

    def test_03_engine_file_missing_uses_legacy(self):
        """Sem pipeline-engine-state.json, deve usar pipeline-state.json legado."""
        # Criar arquivo legado
        legacy_data = {
            "feature": "F-201",
            "status": "pending",
            "stages": [{"id": "test", "status": "pending", "detail": "", "updated_at": None}]
        }
        legacy_path = self.root / "logs" / "auto" / "pipeline-state.json"
        legacy_path.write_text(json.dumps(legacy_data) + "\n", encoding="utf-8")
        
        state = pipeline_status.load_state(self.root)
        self.assertEqual(state["feature"], "F-201")
        self.assertEqual(state["status"], "pending")

    def test_04_legacy_file_missing_returns_empty(self):
        """Sem nenhum arquivo, deve retornar estado vazio."""
        state = pipeline_status.load_state(self.root)
        self.assertEqual(state["status"], "idle")
        self.assertIsNone(state["feature"])

    def test_05_no_fallback_to_corrupted_legacy(self):
        """NÃO deve fazer fallback para legacy corrompido quando engine esta presente."""
        # Criar engine valida
        engine_data = {"version": 1, "feature": "F-202", "status": "running"}
        engine_path = self.root / "logs" / "auto" / "pipeline-engine-state.json"
        engine_path.write_text(json.dumps(engine_data) + "\n", encoding="utf-8")
        
        # Criar legacy corrompido
        legacy_path = self.root / "logs" / "auto" / "pipeline-state.json"
        legacy_path.write_text("CORRUPTED {{{", encoding="utf-8")
        
        state = pipeline_status.load_state(self.root)
        # Deve usar o engine valido, ignorando o legacy corrompido
        self.assertEqual(state["feature"], "F-202")
        self.assertEqual(state["status"], "running")


class TestBlockPreservesErrorAndTransitions(unittest.TestCase):
    """Bloqueio preserva a causa real; transicoes seguem os 10 estagios."""

    def setUp(self):
        self.tmp_dir = tempfile.TemporaryDirectory()
        self.root = Path(self.tmp_dir.name)
        (self.root / "logs" / "auto").mkdir(parents=True, exist_ok=True)

    def tearDown(self):
        self.tmp_dir.cleanup()

    def test_block_preserves_previous_error_class(self):
        from pipeline_engine import is_valid_stage_transition, next_stage_name, STAGES

        cmd_dispatch(self.root, "F-300", "testes", "testes", session_id="ses_1")
        cmd_fail(self.root, "timeout", "estourou", exit_code=1)
        cmd_block(self.root, "BLO-001", "2 tentativas")
        state = load_engine_state(self.root)
        self.assertEqual(state["status"], "blocked")
        self.assertEqual(state["error_class"], "timeout")
        self.assertEqual(state["block_id"], "BLO-001")
        self.assertIn("BLO-001", state["error_message"])

    def test_block_explicit_error_class(self):
        cmd_dispatch(self.root, "F-301", "auditor", "auditor", session_id="ses_2")
        cmd_block(self.root, "BLO-002", "motivo", error_class="session_lost")
        state = load_engine_state(self.root)
        self.assertEqual(state["error_class"], "session_lost")

    def test_stage_transition_helpers(self):
        from pipeline_engine import (
            is_valid_stage_transition, next_stage_name, STAGES,
        )
        self.assertEqual(STAGES[0], "gate_zero")
        self.assertEqual(STAGES[-1], "conclusao")
        self.assertTrue(is_valid_stage_transition(None, "gate_zero"))
        self.assertFalse(is_valid_stage_transition(None, "rea"))
        for i in range(len(STAGES) - 1):
            self.assertEqual(next_stage_name(STAGES[i]), STAGES[i + 1])
            self.assertTrue(is_valid_stage_transition(STAGES[i], STAGES[i + 1]))
            self.assertFalse(is_valid_stage_transition(STAGES[i], STAGES[i]))
        self.assertIsNone(next_stage_name("conclusao"))
        self.assertFalse(is_valid_stage_transition("gate_zero", "conclusao"))


if __name__ == "__main__":
    unittest.main()