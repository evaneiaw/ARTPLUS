#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""halt_scope.py — interpretacao unica de HALT para pipeline e gate.

Remove a divergencia entre `auto_pipeline.check_halt` (que assumia escopo
reduzido por padrao) e `gate.py` (que tratava qualquer HALT.md como ativo).

Semantica:
- `none`    : nao existe docs/agents/HALT.md.
- `global`  : suspensao global explicita, OU HALT.md sem marcador de escopo
              reduzido (conservador: qualquer HALT nao classificado bloqueia).
- `reduced` : HALT.md declara explicitamente "escopo reduzido"; apenas as
              features listadas em HALT.md/BLOQUEIOS.md ficam bloqueadas.

O parser de features bloqueadas reproduz a logica ja usada pelo gate.py,
para que pipeline e gate enxerguem o mesmo conjunto.
"""

from __future__ import annotations

import re
from pathlib import Path
from typing import Set

_GLOBAL_MARKERS = ("SUSPENSÃO GLOBAL", "SUSPENSAO GLOBAL")
_REDUCED_MARKERS = (
    "ESCOPO REDUZIDO",
    "NÃO É MAIS UMA PARADA GLOBAL",
    "NAO E MAIS UMA PARADA GLOBAL",
)
_FID_RE = re.compile(r"\bF-\d{3}[a-z]?\b", re.IGNORECASE)


def _read(path: Path) -> str:
    try:
        return path.read_text(encoding="utf-8", errors="replace")
    except OSError:
        return ""


def halt_mode(root) -> str:
    """Retorna 'none' | 'global' | 'reduced' para a raiz informada."""
    root = Path(root)
    halt_file = root / "docs" / "agents" / "HALT.md"
    if not halt_file.is_file():
        return "none"
    upper = _read(halt_file).upper()
    if any(m in upper for m in _GLOBAL_MARKERS):
        return "global"
    if any(m in upper for m in _REDUCED_MARKERS):
        return "reduced"
    # HALT sem marcador explicito -> conservador: bloqueio global.
    return "global"


def blocked_features(root) -> Set[str]:
    """Conjunto de F-### bloqueadas por HALT.md e BLOQUEIOS.md.

    Aceita os dois formatos usados no projeto:
    - tabela sob a secao "## Bloqueado" (producao), com F-### na 1a coluna;
    - tabela com ID BLO-* e a feature em outra coluna, mesmo sem heading
      "## Bloqueado" (fixtures/sandbox), marcada como bloqueada na linha.
    """
    root = Path(root)
    halt_file = root / "docs" / "agents" / "HALT.md"
    bloqueios = root / "docs" / "agents" / "BLOQUEIOS.md"
    result: Set[str] = set()

    def _add_from_cells(cells):
        for cell in cells[:3]:
            for m in _FID_RE.findall(cell):
                result.add(m.upper())

    def _is_separator(cells):
        return not cells or "---" in cells[0]

    # --- BLOQUEIOS.md: tabela ativa com IDs BLO-* e F-### nas primeiras colunas ---
    if bloqueios.is_file():
        in_active = False
        for line in _read(bloqueios).splitlines():
            stripped = line.strip()
            if re.match(r"\|\s*ID\s*\|", stripped, re.I):
                in_active = True
                continue
            if in_active and stripped.startswith("##"):
                in_active = False
                continue
            if not in_active or not stripped.startswith("|"):
                continue
            cells = [c.strip() for c in stripped.strip("|").split("|")]
            if _is_separator(cells):
                continue
            if not re.match(r"BLO-[\w.-]+", cells[0], re.I):
                continue
            row_text = " ".join(cells).upper()
            if "RESOLVIDO" in row_text or "SUPERADO" in row_text:
                continue
            _add_from_cells(cells)

    # --- HALT.md ---
    if halt_file.is_file():
        halt_txt = _read(halt_file)

        # 1) tabela sob "## Bloqueado" (formato de producao)
        in_blocked = False
        for line in halt_txt.splitlines():
            stripped = line.strip()
            upper = stripped.upper()
            if "## BLOQUEADO" in upper:
                in_blocked = True
                continue
            if in_blocked and stripped.startswith("|"):
                cells = [c.strip() for c in stripped.strip("|").split("|")]
                if not _is_separator(cells):
                    _add_from_cells(cells)
            if in_blocked and stripped.startswith("##") and "BLOQUEADO" not in upper:
                break

        # 2) linhas de tabela marcadas como bloqueadas em qualquer secao
        #    (cobre fixtures sem heading "## Bloqueado").
        for line in halt_txt.splitlines():
            stripped = line.strip()
            if not stripped.startswith("|"):
                continue
            cells = [c.strip() for c in stripped.strip("|").split("|")]
            if _is_separator(cells):
                continue
            row_text = " ".join(cells).upper()
            if "BLOQUEADO" not in row_text:
                continue
            if any(x in row_text for x in ("LIBERADO", "RESOLVIDO", "SUPERADO")):
                continue
            _add_from_cells(cells)

    return result
