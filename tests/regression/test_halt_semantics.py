import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "scripts"))

import halt_scope  # noqa: E402
import auto_pipeline  # noqa: E402

GENERIC_HALT = "# HALT\nAtivo.\n"
GLOBAL_HALT = "# HALT\nSUSPENSAO GLOBAL ativa.\n"
REDUCED_HALT = """# HALT

**Estado: ATIVO com escopo reduzido**

## Bloqueado (nao avancar)

| Item | Motivo |
|---|---|
| F-777 - fixture | bloqueio de teste |
"""

# Formato alternativo (sandbox): sem heading "## Bloqueado", ID BLO-* na 1a
# coluna e a feature em outra coluna.
SANDBOX_HALT = """# HALT - sandbox

Estado: escopo reduzido (nao e mais uma parada global).

| ID | Item | Estado |
|---|---|---|
| BLO-SBX-01 | F-777 | bloqueado |
"""


def _write(root: Path, rel: str, text: str):
    p = root / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_text(text, encoding="utf-8", newline="\n")


def _run_gate(root: Path, *args: str):
    env = dict(os.environ, ARTPLUS_GATE_REPO=str(root), PYTHONIOENCODING="utf-8")
    return subprocess.run(
        [sys.executable, str(REPO / "scripts" / "gate.py"), *args],
        cwd=str(root), env=env, capture_output=True, text=True, timeout=120,
    )


class TestHaltSemantics(unittest.TestCase):
    def test_halt_mode_none(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.assertEqual(halt_scope.halt_mode(tmp), "none")
            self.assertEqual(halt_scope.blocked_features(tmp), set())

    def test_halt_mode_generic_is_global(self):
        with tempfile.TemporaryDirectory() as tmp:
            _write(Path(tmp), "docs/agents/HALT.md", GENERIC_HALT)
            self.assertEqual(halt_scope.halt_mode(tmp), "global")

    def test_halt_mode_explicit_global(self):
        with tempfile.TemporaryDirectory() as tmp:
            _write(Path(tmp), "docs/agents/HALT.md", GLOBAL_HALT)
            self.assertEqual(halt_scope.halt_mode(tmp), "global")

    def test_halt_mode_reduced_and_blocked_features(self):
        with tempfile.TemporaryDirectory() as tmp:
            _write(Path(tmp), "docs/agents/HALT.md", REDUCED_HALT)
            self.assertEqual(halt_scope.halt_mode(tmp), "reduced")
            self.assertEqual(halt_scope.blocked_features(tmp), {"F-777"})

    def test_halt_reduced_without_blocked_heading_and_blo_id(self):
        with tempfile.TemporaryDirectory() as tmp:
            _write(Path(tmp), "docs/agents/HALT.md", SANDBOX_HALT)
            self.assertEqual(halt_scope.halt_mode(tmp), "reduced")
            self.assertEqual(halt_scope.blocked_features(tmp), {"F-777"})
            self.assertFalse(auto_pipeline.check_halt(Path(tmp), "F-777"))
            self.assertTrue(auto_pipeline.check_halt(Path(tmp), "F-999"))


class TestAutoPipelineCheckHaltConsistency(unittest.TestCase):
    def test_absent_halt_allows(self):
        with tempfile.TemporaryDirectory() as tmp:
            self.assertTrue(auto_pipeline.check_halt(Path(tmp), "F-999"))

    def test_generic_halt_blocks_any_feature(self):
        with tempfile.TemporaryDirectory() as tmp:
            _write(Path(tmp), "docs/agents/HALT.md", GENERIC_HALT)
            self.assertFalse(auto_pipeline.check_halt(Path(tmp), "F-999"))

    def test_reduced_halt_blocks_only_listed_feature(self):
        with tempfile.TemporaryDirectory() as tmp:
            _write(Path(tmp), "docs/agents/HALT.md", REDUCED_HALT)
            self.assertFalse(auto_pipeline.check_halt(Path(tmp), "F-777"))
            self.assertTrue(auto_pipeline.check_halt(Path(tmp), "F-999"))


class TestGateHaltConsistency(unittest.TestCase):
    def _fixture(self, tmp: str):
        root = Path(tmp)
        # check_version precisa passar para os caminhos que o executam.
        _write(root, "scripts/check_version.py", "import sys\nsys.exit(0)\n")
        return root

    def test_gate_without_halt(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._fixture(tmp)
            r = _run_gate(root, "--halt")
            self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

    def test_gate_generic_halt_returns_2(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._fixture(tmp)
            _write(root, "docs/agents/HALT.md", GENERIC_HALT)
            r = _run_gate(root, "--halt")
            self.assertEqual(r.returncode, 2, r.stdout + r.stderr)

    def test_gate_reduced_halt_per_feature_semantics(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._fixture(tmp)
            _write(root, "docs/agents/HALT.md", REDUCED_HALT)
            # --halt continua 2 ("existe escopo declarado").
            self.assertEqual(_run_gate(root, "--halt").returncode, 2)
            # feature bloqueada: 2 (bloqueio escopado), nao 1.
            blocked = _run_gate(root, "--feature", "F-777", "--stage", "evidence")
            self.assertEqual(blocked.returncode, 2, blocked.stdout + blocked.stderr)
            # feature fora do escopo: avalia a etapa (sem artefatos => 1), nunca 2.
            free = _run_gate(root, "--feature", "F-999", "--stage", "evidence")
            self.assertEqual(free.returncode, 1, free.stdout + free.stderr)
            # inventario permitido sob HALT escopado.
            inv = _run_gate(root, "--inventory")
            self.assertEqual(inv.returncode, 0, inv.stdout + inv.stderr)

    def test_gate_global_halt_blocks_stage(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = self._fixture(tmp)
            _write(root, "docs/agents/HALT.md", GLOBAL_HALT)
            r = _run_gate(root, "--feature", "F-999", "--stage", "evidence")
            self.assertEqual(r.returncode, 2, r.stdout + r.stderr)


if __name__ == "__main__":
    unittest.main()
