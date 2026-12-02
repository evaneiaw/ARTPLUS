---
name: Pipeline Monitor
description: Mostra o estado do pipeline ArtPlus (features, build, testes, bloqueios) usando os scripts determinísticos do projeto, sem reexplorar o repositório. Use quando pedirem status, dashboard, "como está o projeto", /progress ou /doctor.
---

# Pipeline Monitor — status determinístico

Use os scripts do projeto em vez de explorar arquivos. Cada saída é a fonte de verdade;
não invente números.

## Estado comprovado por gate (features F-###)

```powershell
python scripts/gate.py --inventory                                    # declarado vs comprovado
python scripts/gate.py --all                                          # diagnóstico (exit 2 = HALT escopado)
python scripts/gate.py --feature F-### --stage <evidence|spec|adr|code|test|audit>
```

`0` = etapa provada, `1` = não provada, `2` = bloqueada por HALT escopado, `3` = erro.
Nunca eleve estado no INVENTORY acima do que o gate prova.

## Painel de extração estática

```powershell
python scripts/status.py --text    # painel no terminal
python scripts/status.py --json    # mesma informação em JSON
python scripts/status.py --html    # regenera docs/status/dashboard.html
```

O painel cobre dossiês, funções extraídas e lacunas — **não** é laudo de auditoria.

## Pré-voo do harness

```powershell
python scripts/preflight.py            # árvore canônica, branch, HEAD, WIP
python scripts/check_version.py --strict
python scripts/validate_skills.py      # frente: agents/skills/commands
```

## Regras

- Cole a saída do comando; se falhar, reporte comando + exit code.
- `docs/status/*.html` e `status.py` são leitura; não elevam estado.
- Para abrir o painel visual, use `/dash`.
