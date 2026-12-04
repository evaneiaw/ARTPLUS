import unittest
from pathlib import Path
import re

REPO = Path(__file__).resolve().parents[2]
AGENTS_DIR = REPO / ".opencode" / "agents"

class TestNoPerAgentModel(unittest.TestCase):
    def test_no_model_or_provider_in_agent_frontmatter(self):
        """Nenhum agente deve declarar model/provider próprio; herdam config global."""
        agents = sorted(AGENTS_DIR.glob("*.md"))
        self.assertGreaterEqual(len(agents), 9, "esperava >=9 agentes")
        offenders = []
        for p in agents:
            t = p.read_text(encoding="utf-8", errors="replace")
            if not t.startswith("---"):
                continue
            end = t.find("---", 3)
            if end == -1:
                continue
            fm = t[3:end]
            for line in fm.splitlines():
                s = line.strip()
                if re.match(r"^(model|provider)\s*:", s, re.I):
                    offenders.append(f"{p.name}: {s}")
        self.assertEqual(offenders, [], f"Agentes com model/provider individual: {offenders}")

    def test_expected_agents_exist(self):
        expected = {"orquestrador.md","rea.md","ghidra.md","comportamento.md","documentacao.md","arquitetura.md","implementacao.md","testes.md","auditor.md"}
        found = {p.name for p in AGENTS_DIR.glob("*.md")}
        missing = expected - found
        self.assertFalse(missing, f"Agentes faltando: {missing}")


if __name__ == "__main__":
    unittest.main()
