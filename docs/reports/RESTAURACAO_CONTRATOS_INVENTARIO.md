# RESTAURACAO DOS CONTRATOS E DO INVENTARIO

Data: 2026-12-04
Repositorio: `H:/Desktop/ArtPlus`
Branch: `master`
HEAD: `2ff736d` (`docs(auto): registra validacoes, correcoes e modelo global`)
Sem commit/push nesta missao.

## 1. Protecao inicial

Estado registrado antes da restauracao:

```text
 M .opencode/commands/auto.md
 M scripts/auto_pipeline.py
 M scripts/opencode_adapter.py
 M scripts/pipeline_engine.py
 M tests/regression/test_pipeline_stage_contract.py
?? docs/reports/CORRECAO_DESPACHO_SUBAGENTES_AUTO.md
?? docs/reports/CORRECAO_TIMEOUT_IMPLEMENTACAO.md
?? docs/reports/VALIDACAO_FINAL_10_ESTAGIOS_AUTO.md
```

Nenhum `git reset`, `clean`, `checkout` global ou `stash` foi executado. Somente
`AGENTS.md` e `docs/reverse-engineering/INVENTORY.md` foram escritos.

## 2. Diagnostico da corrupcao

O commit `b8e6f4d` ("F-026: Especificação, ADR, auditoria e relatório de estabilização")
truncou dois documentos de contrato:

| Documento | Versao intencional | Estado no HEAD antes da restauracao |
|---|---|---|
| `AGENTS.md` | 327 linhas / 20.639 bytes | 1 linha / 231 bytes |
| `docs/reverse-engineering/INVENTORY.md` | tabela completa (21 features) | 3 linhas (F-022, F-025, F-026) |

Evidencia: `git show --stat b8e6f4d` mostra `AGENTS.md | 328 +--------------------`.
O `CHECKPOINT.md` declara 21 features/18 auditadas; `FEATURE_MATRIX.csv` tem 26 linhas;
o INVENTORY do HEAD tinha apenas 3.

## 3. Restauracao do AGENTS.md

Fonte: `457585a:AGENTS.md`.

- 327 linhas, 20.639 bytes.
- Hash do arquivo restaurado: `78ba74559fbd80edd5f6f19ceb92c8b165edb1b3`.
- Hash do blob historico `457585a:AGENTS.md`: `78ba74559fbd80edd5f6f19ceb92c8b165edb1b3`.
- **Match exato.**
- A secao `## LEI MÁXIMA DO PROPRIETÁRIO — INTERFACE IMUTÁVEL` esta presente (linha 6) e
  todas as regras originais foram preservadas sem resumo ou invencao.
- O conteudo historico contem 3 linhas com espacos finais (linhas 43-45). Foram mantidas
  exatamente como no historico para preservar o hash/contrato; o `git diff --check`
  reporta esse whitespace historico.

## 4. Restauracao do INVENTORY.md

### 4.1 Divergencia da fonte solicitada

A fonte pedida, `702b72a:docs/reverse-engineering/INVENTORY.md`, **nao contem a tabela
completa**: o blob tem 682 bytes e apenas a linha da F-020, sem cabecalho nem as demais
features. Portanto, a tabela completa foi recuperada de `457585a` (12.423 bytes, 96 linhas,
21 features: F-001..F-020 + F-023), que e a ultima versao integral disponivel no historico.
A linha F-020 foi substituida pela versao mais recente de `702b72a` (laudo r7).

### 4.2 Reconciliacao aplicada

- 21 linhas historicas preservadas.
- F-020: linha de `702b72a` (laudo r7), com estado comprovado `auditado`.
- F-002: rebaixada de `auditado` para `implementado` — o gate atual reprova test/audit
  (laudo F-002 stale, como a propria nota historica ja indicava).
- F-004: mantida `fora-do-escopo-v24` (CAP-20261121-02 negativo); o gate aceita esse
  terminal especial.
- F-007 e F-017: mantidas `bloqueado` (BLO-008/BLO-012), sem remover bloqueios.
- Novas linhas adicionadas (estado comprovado por `gate.run_feature/derived_state`):
  - F-021 Warp: `spec` (evidence/spec ok; ADR/code/test/audit faltam).
  - F-022 Ink Eater: `analisado` (evidence ok; spec/codigo/teste/auditoria faltam).
  - F-024: `triado` (sem spec/evidencia/registro formal; FEATURE_MATRIX declara Bloqueado).
  - F-025 Marks Engine: `triado` (laudo F-025-audit-20261203-r1.md ausente; evidence/spec/
    code/test/audit reprovados).
  - F-026 LayoutEngine: `triado` (spec/ADR existem; manifest de evidencia ausente; BLO-012
    aceito; auditoria F-026 REPROVADO).
- Total: **26 linhas** (21 historicas + F-021/F-022/F-024/F-025/F-026).
- Cabecalho atualizado para "revalidado em 2026-12-04 (restauracao; ver Historico)".
- Entrada de historico 2026-12-04 adicionada ao final.

### 4.3 Coerencia

`gate.parse_inventory()` encontrou 26 declaracoes; `gate.inventory_verdict()` retornou
`ok=True` para todas as 26. Destaques:

```text
F-002: claimed=implementado derived=implementado ok=True
F-004: claimed=fora-do-escopo-v24 derived=arquitetado ok=True
F-007: claimed=bloqueado derived=bloqueado ok=True
F-017: claimed=bloqueado derived=bloqueado ok=True
F-021: claimed=spec derived=spec ok=True
F-022: claimed=analisado derived=analisado ok=True
F-024: claimed=triado derived=triado ok=True
F-025: claimed=triado derived=triado ok=True
F-026: claimed=triado derived=triado ok=True
```

## 5. Divergencias encontradas (documentadas, nao corrigidas fora do INVENTORY)

| Fonte | Divergencia |
|---|---|
| CHECKPOINT x INVENTORY | CHECKPOINT fala em 21 features/18 auditadas; o INVENTORY restaurado tem 26 linhas (21 historicas + 5 posteriores). |
| FEATURE_MATRIX x gate | F-013 e F-023 estao `Spec` na matriz, mas o gate prova `auditado`. |
| FEATURE_MATRIX x gate | F-002 esta `Auditado` na matriz/ROADMAP, mas o gate prova `implementado` (test/audit reprovados; laudo stale). |
| FEATURE_MATRIX x gate | F-025 esta `Auditado` na matriz/INVENTORY anterior, mas o laudo `F-025-audit-20261203-r1.md` nao existe e o gate prova `triado`. |
| FEATURE_MATRIX x gate | F-026 esta `Spec` na matriz, mas o gate prova `triado` (manifest ausente, auditoria REPROVADO). |
| FEATURE_MATRIX | F-024 esta `Bloqueado`, mas nao ha registro em `BLOQUEIOS.md`/`HALT.md`, spec, evidencia ou auditoria; o gate prova `triado`. |
| ROADMAP/CHECKPOINT x gate | ROADMAP lista F-002 como auditado; o gate atual nao sustenta (implementado). |
| INVENTORY anterior | F-022 citava `src/prepress/ink_eater.*` e 6 testes; esses arquivos nao existem no tree atual. A linha restaurada registra apenas a evidencia existente. |

Nenhum bloqueio foi removido. F-007 (BLO-008) e F-017 (BLO-012) continuam bloqueados.

## 6. Comandos e resultados

### 6.1 Preflight

```powershell
python scripts/preflight.py
```

```text
PASS  raiz: H:/Desktop/ArtPlus
PASS  branch: master
PASS  versao: exit 0 - RESULTADO: APROVADO
RESULTADO: PASS (3/3 itens obrigatorios)
```

Exit code: **0**.

### 6.2 Gate de inventario

```powershell
python scripts/gate.py --inventory
```

- Exit code: **0**.
- Todas as 26 linhas do INVENTORY foram coerentes com o estado comprovado.
- O comando ainda lista as etapas reprovadas das features incompletas (F-021..F-026),
  o que e esperado e esta refletido no proprio INVENTORY; nao houve incoerencia de estado.
- A mensagem final `HALT ATIVO: inspecao de inventario permitida; avanco bloqueado.` e o
  comportamento normal do `gate.py` quando `HALT.md` existe; nao afeta o rc=0 do inventario.

## 7. Diff dos documentos

```text
AGENTS.md                             | 328 +++++++++++++++++++++++++++++++++-
docs/reverse-engineering/INVENTORY.md | 106 +++++++++++-
2 files changed, 430 insertions(+), 4 deletions(-)
```

Numstat: `AGENTS.md` +327/-1; `INVENTORY.md` +103/-3.

## 8. Estado final do Git

```text
## master...origin/master
 M .opencode/commands/auto.md
 M AGENTS.md
 M docs/reverse-engineering/INVENTORY.md
 M scripts/auto_pipeline.py
 M scripts/opencode_adapter.py
 M scripts/pipeline_engine.py
 M tests/regression/test_pipeline_stage_contract.py
?? docs/reports/CORRECAO_DESPACHO_SUBAGENTES_AUTO.md
?? docs/reports/CORRECAO_TIMEOUT_IMPLEMENTACAO.md
?? docs/reports/VALIDACAO_FINAL_10_ESTAGIOS_AUTO.md
```

- O WIP do pipeline (`scripts/*`, `.opencode/commands/auto.md`, teste) permanece exatamente
  como estava; nenhum desses arquivos foi tocado.
- Nenhum `/auto` ou feature foi executado.
- Nenhum commit/push.
- HEAD permanece `2ff736d`.

## 9. Veredito

**RESTAURACAO APROVADA COM RESSALVAS.**

- `AGENTS.md` restaurado byte a byte do historico (`457585a`), com a Lei Maxima da Interface
  e as 327 linhas originais.
- `INVENTORY.md` reconstruido com a tabela completa de `457585a`, a linha F-020 de
  `702b72a` e os estados comprovados de F-021..F-026; 26 declaracoes coerentes.
- `preflight.py` exit 0 e `gate.py --inventory` exit 0.
- As divergencias entre INVENTORY, CHECKPOINT, ROADMAP e FEATURE_MATRIX estao documentadas
  acima; as mais relevantes (F-002, F-025, F-026, F-024) exigem reevidencia/reauditoria e
  decisao do proprietario antes de elevar estados.
- A fonte `702b72a` pedida nao continha a tabela completa; a recuperacao usou `457585a` e
  isso esta registrado. Nenhum estado/auditoria foi inventado.
