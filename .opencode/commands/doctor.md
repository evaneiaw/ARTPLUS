---
description: Snapshot determinístico do harness (git, versão, skills/commands, gate) em uma passada
agent: orquestrador
---

Snapshot gerado por comandos, não por exploração. Use quando o pedido for "verifique o projeto",
"como está o harness", "está tudo ok?" ou antes de retomar trabalho.

**Árvore e WIP**

!`git rev-parse --show-toplevel; git rev-parse --abbrev-ref HEAD; git log -1 --format='%h %ad %s' --date=short; (git status --short | Measure-Object -Line).Lines`

**Versão de referência**

!`$env:PYTHONIOENCODING='utf-8'; python scripts/check_version.py --strict 2>&1 | Select-Object -Last 3`

**Agents / skills / commands**

!`$env:PYTHONIOENCODING='utf-8'; python scripts/validate_skills.py 2>&1 | Select-Object -Last 8`

**Gate: declarado vs comprovado**

!`$env:PYTHONIOENCODING='utf-8'; python scripts/gate.py --inventory 2>&1 | Select-String -Pattern 'estado comprovado','GATE 7','GATE 0' | Select-Object -First 32`

**Build registrado e HALT**

!`$env:PYTHONIOENCODING='utf-8'; python -c "import json;d=json.load(open('docs/testing/gates/build.json'));print(d['timestamp'],'exit_code=',d['exit_code'],'dir=',d['build_dir'])" 2>&1; $env:PYTHONIOENCODING='utf-8'; python scripts/gate.py --halt 2>&1 | Select-Object -First 3`

Responda em no máximo 12 linhas: árvore/branch/HEAD, WIP, versão, erros de harness, features com
`declarado != comprovado`, exit do último build. Não abra arquivos nem rode outros comandos.
