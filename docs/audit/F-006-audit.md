# F-006 — ponteiro de arquivo (laudo de 2026-11-21 arquivado)

O conteúdo histórico do laudo de **2026-11-21** (o primeiro laudo de F-006, então **reprovado**)
não está mais neste caminho. Ele foi preservado, sem alteração, em:

- `docs/audit/F-006-REPROVADO-20261121.md`

Motivo do arquivamento: `scripts/gate.py:672-675` escolhe o laudo de **maior mtime** entre os
arquivos que casam com `docs/audit/F-006-audit*.md` e este caminho estava com mtime mais novo
que o laudo vigente, fazendo o gate reprovar F-006 pela decisão de 2026-11-21. O nome novo
sai do glob (`F-006-REPROVADO-20261121.md`). Este arquivo permanece apenas como ponteiro e
não carrega decisão de auditoria.

Laudo vigente: `docs/audit/F-006-audit-20261128.md`.
