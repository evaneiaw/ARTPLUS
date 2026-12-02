---
name: ui-git-isolation
description: Higiene de git aplicável ao núcleo ArtPlus (sem repositório UI separado).
metadata:
  version: "2"
---

# Git e Publicação (núcleo)

**Quando usar:** Antes de commits/push no repositório do núcleo `H:\Desktop\ArtPlus`.

**Contexto:** A UI faz parte do núcleo (`src/ui/`); não existe repositório separado. A higiene segue o `github-workflow` e o `AGENTS.md §10.4`.

**Procedimento:**
1. `git add` apenas por caminhos explícitos do escopo (nunca `git add -A`).
2. Mensagem descritiva referenciando F-### quando aplicável.
3. Nunca `git reset --hard`, `git clean -fdx` ou `push --force`.
4. Preservar WIP alheio (§10.4).

**Critérios de conclusão:** Alterações commitadas por escopo, `git status` limpo para o escopo.

**Verificações:** `git log --oneline -1`; `git ls-remote origin` confere SHA.

**Erros a evitar:** Commitar `build/`, `dossiers/`, `ghidra_projects/`; `--force`; descartar trabalho alheio.
