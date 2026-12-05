#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
test_pipeline_stage_contract.py — Testes do contrato pipeline→gate e --root do pré-voo.

Cobrem:
1. Mapeamento pipeline stage -> gate stage (`PIPELINE_STAGE_TO_GATE_STAGE`,
   `gate_stage_for_pipeline_stage`, `validate_stage_contract`).
2. Normalização de stage em `gate.py` (`_PIPELINE_TO_GATE` / `GATE_STAGE_CHOICES`).
3. Integração do `auto_pipeline.run_gate` com root e stage traduzido.
4. Aceitação do argumento `--root` no `preflight.py`.

Sem simulação de APIs: valida contratos internos já implementados e o parser.
"""

from __future__ import annotations

import io
import sys
import tempfile
import unittest
from contextlib import redirect_stdout
from pathlib import Path

REPO_ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO_ROOT / "scripts"))

import pipeline_engine
import gate as gate_mod
import preflight as preflight_mod
import auto_pipeline


class TestStageContract(unittest.TestCase):
    def test_validate_stage_contract_returns_ok(self):
        ok, errors = pipeline_engine.validate_stage_contract()
        self.assertTrue(ok, f"Contrato stage inválido: {errors}")

    def test_gate_stage_for_each_pipeline_stage(self):
        expected = {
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
        self.assertEqual(pipeline_engine.PIPELINE_STAGE_TO_GATE_STAGE, expected)
        for stage, gate_stage in expected.items():
            self.assertEqual(
                pipeline_engine.gate_stage_for_pipeline_stage(stage), gate_stage,
                f"Stage pipeline '{stage}' deveria mapear para '{gate_stage}'",
            )

    def test_gate_stage_for_unknown_stage_raises(self):
        with self.assertRaises(ValueError):
            pipeline_engine.gate_stage_for_pipeline_stage("stage_inexistente")

    def test_gate_module_pipeline_to_gate_mapping_consistent(self):
        self.assertEqual(gate_mod._PIPELINE_TO_GATE, pipeline_engine.PIPELINE_STAGE_TO_GATE_STAGE)
        for stage, gate_stage in gate_mod._PIPELINE_TO_GATE.items():
            self.assertIn(gate_stage, gate_mod.GATE_STAGE_CHOICES)


class TestPreflightRootArg(unittest.TestCase):
    def test_preflight_accepts_root_argument(self):
        """preflight.main deve aceitar --root sem erro de argparse (exit 2)."""
        with tempfile.TemporaryDirectory() as tmp:
            old_argv = sys.argv
            sys.argv = ["preflight.py", "--root", tmp]
            try:
                buf = io.StringIO()
                with redirect_stdout(buf):
                    # main deve prosseguir (mesmo que retorne 1 por falta de git no tmp);
                    # erro de argparse lançaria SystemExit(2) e o teste falharia.
                    rc = preflight_mod.main()
                self.assertIn("RESULTADO:", buf.getvalue())
            finally:
                sys.argv = old_argv


class TestAutoPipelineRunGate(unittest.TestCase):
    def test_run_gate_translates_stage_and_uses_root(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "scripts").mkdir(parents=True, exist_ok=True)
            # grava um "gate.py" fake dentro do root para validar o caminho
            (root / "scripts" / "gate.py").write_text("# fake gate\n", encoding="utf-8")

            captured = {}

            class FakeResult:
                returncode = 0
                stdout = ""
                stderr = ""

            def fake_run(cmd, capture_output=False, text=False, cwd=None, timeout=None):
                captured["cmd"] = cmd
                captured["cwd"] = cwd
                return FakeResult()

            orig_run = auto_pipeline.subprocess.run
            auto_pipeline.subprocess.run = fake_run
            try:
                rc, out, err = auto_pipeline.run_gate("F-999", "gate_zero", root=root)
            finally:
                auto_pipeline.subprocess.run = orig_run

            cmd = captured["cmd"]
            # O stage deve ter sido traduzido para 'evidence' antes de chamar o gate.
            self.assertIn("--stage", cmd)
            stage_idx = cmd.index("--stage")
            self.assertEqual(cmd[stage_idx + 1], "evidence")
            # O gate.py é o segundo argumento (cmd[1]) e deve conter o root informado.
            self.assertIn(str(root), cmd[1])
            # O working directory deve ser o root informado.
            self.assertEqual(captured["cwd"], str(root))

            # Testa a transição de estágio: gate_zero (evidence) -> rea
            rc, out, err = auto_pipeline.run_gate("F-999", "rea", root=root)
            cmd = captured["cmd"]
            stage_idx = cmd.index("--stage")
            self.assertEqual(cmd[stage_idx + 1], "evidence")  # stage ainda é evidence


class TestStageTimeouts(unittest.TestCase):
    def test_implementacao_has_specific_timeout(self):
        """implementacao usa timeout proprio; demais etapas mantem AGENT_TIMEOUT."""
        self.assertGreaterEqual(auto_pipeline.stage_timeout("implementacao"), 600)
        self.assertGreater(auto_pipeline.stage_timeout("implementacao"),
                           auto_pipeline.AGENT_TIMEOUT)
        for stage in ("gate_zero", "rea", "ghidra", "comportamento", "documentacao",
                      "arquitetura", "testes", "auditor", "conclusao"):
            self.assertEqual(auto_pipeline.stage_timeout(stage),
                             auto_pipeline.AGENT_TIMEOUT, stage)


if __name__ == "__main__":
    unittest.main()
