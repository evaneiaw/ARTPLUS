# CORRECAO - Frontmatter YAML dos Agentes OpenCode

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27

## 1. Causa identificada (comprovada)

A remocao da linha `model:` (missao anterior) foi feita por um script que reconstruiu o arquivo como:
`t[:3] + new_fm + t[end+3:]` (onde `end` apontava para o `---` de fechamento).
Isso preservou o conteudo do frontmatter, mas **descartou o delimitador de fechamento `---`** de todos os 9 agentes.

Consequencia:
- O YAML do frontmatter nao tinha fechamento (`---` ... sem `---` final).
- O OpenCode nao conseguiu parsear o frontmatter corretamente e caiu em defaults.
- `opencode agent list` mostrava todos como `(all)` (modo default) em vez de `primary`/`subagent`.
- As permissoes customizadas nao eram aplicadas (modo/permissoes caem no default quando o frontmatter nao e valido).
- O agente ainda era descoberto pelo nome do arquivo (por isso aparecia na lista), mas com config quebrada.

Evidencia (antes da correcao): `opencode agent list` mostrava `orquestrador (all)`, `implementacao (all)`, etc. (todos os 9 como `all`).
Evidencia (HEAD tinha o fechamento): `git show HEAD:.opencode/agents/orquestrador.md` mostrava `---` de fechamento na linha 119; arquivo de trabalho nao tinha.

## 2. Arquivos corrigidos (9/9)

Correcao aplicada: inserir o delimitador de fechamento `---` antes do primeiro heading `#` do corpo, em cada agente que nao o possuia antes do heading.
Nenhum outro campo foi alterado. Nenhum `model:`/`provider:` foi adicionado.

| Arquivo | Modo (preservado) | Permissoes (contagem) | model/provider | Corrigido |
|---|---|---:|---:|---|
| arquitetura.md | subagent | 8 | NAO | fechamento `---` inserido |
| auditor.md | subagent | 21 | NAO | fechamento `---` inserido |
| comportamento.md | subagent | 9 | NAO | fechamento `---` inserido |
| documentacao.md | subagent | 10 | NAO | fechamento `---` inserido |
| ghidra.md | subagent | 10 | NAO | fechamento `---` inserido |
| implementacao.md | subagent | 10 | NAO | fechamento `---` inserido |
| orquestrador.md | primary | 37 | NAO | fechamento `---` inserido |
| rea.md | subagent | 18 | NAO | fechamento `---` inserido |
| testes.md | subagent | 36 | NAO | fechamento `---` inserido |

## 3. Antes / Depois (estrutura YAML)

### Antes (quebrado) - exemplo `orquestrador.md`
```yaml
---
description: "..."
mode: primary
...
    effect: deny

# Orquestrador — supervisor executivo do ArtPlus   <- corpo comecava sem fechar frontmatter
```

### Depois (correto) - exemplo `orquestrador.md`
```yaml
---
description: "..."
mode: primary
...
    effect: deny
---

# Orquestrador — supervisor executivo do ArtPlus
```

Mesma correcao estrutural aplicada aos outros 8 agentes (fechamento `---` inserido antes do heading do corpo).

## 4. Resultado do parser YAML (9/9 OK)

Validacao: extracao do bloco entre o primeiro `---` e o fechamento `---` + `yaml.safe_load()`.

- `arquitetura.md`: OK | mode=subagent | perms=8 | desc_len=120 | model=False provider=False
- `auditor.md`: OK | mode=subagent | perms=21 | desc_len=120 | model=False provider=False
- `comportamento.md`: OK | mode=subagent | perms=9 | desc_len=120 | model=False provider=False
- `documentacao.md`: OK | mode=subagent | perms=10 | desc_len=120 | model=False provider=False
- `ghidra.md`: OK | mode=subagent | perms=10 | desc_len=120 | model=False provider=False
- `implementacao.md`: OK | mode=subagent | perms=10 | desc_len=120 | model=False provider=False
- `orquestrador.md`: OK | mode=primary | perms=37 | desc_len=120 | model=False provider=False
- `rea.md`: OK | mode=subagent | perms=18 | desc_len=120 | model=False provider=False
- `testes.md`: OK | mode=subagent | perms=36 | desc_len=120 | model=False provider=False

## 5. Resultado de `opencode agent list` (apos correcao)

```text
build (primary)
compaction (primary)
explore (subagent)
general (subagent)
plan (primary)
summary (primary)
title (primary)
arquitetura (subagent)
auditor (subagent)
comportamento (subagent)
documentacao (subagent)
explorer (subagent)
ghidra (subagent)
implementacao (subagent)
orquestrador (primary)
rea (subagent)
testes (subagent)
```

Confirmacao:
- `orquestrador (primary)` ✅
- 8 agentes especializados como `(subagent)` ✅ (arquitetura, auditor, comportamento, documentacao, ghidra, implementacao, rea, testes)
- `explorer (subagent)` e built-ins permanecem como antes.

## 6. Execucao real do orquestrador (sandbox, tarefa inofensiva)

Comando (via adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent orquestrador "Responda apenas com: ORQUESTRADOR_OK..."`

- start_ok: `True`
- real_session_id: `ses_dbe33328fffe32KG3lF4ZNoEn2`
- wait_status: `completed`
- exit_code: `0`
- has_error: `False`
- detected_failure: `False`
- classified_error: `None`
- event_types: `['step_start', 'text', 'step_finish']`
- resposta: `ORQUESTRADOR_OK`

**Resultado: ORQUESTRADOR_OK recebido, sessao real, exit 0, sem erro.**

## 7. Permissoes

- Os campos `permissions:` foram preservados intactos no frontmatter de todos os 9 agentes (contagens confirmadas pelo parser: orquestrador=37, testes=36, auditor=21, rea=18, etc.).
- O modo (primary/subagent) e agora reconhecido pelo OpenCode, o que confirma que o frontmatter e parseado.
- O formato `permissions` (lista de {action, resource, effect}) segue o schema documentado do OpenCode (docs/agents).
- Observacao: `opencode agent list` nao exibe as regras custom por agente de forma diferenciada no output textual; a evidencia de preservacao e o YAML parseado + contagem de regras + reconhecimento do modo no mesmo frontmatter.

## 8. Testes de regressao

Comando:
```powershell
python -m unittest tests.regression.test_auto_pipeline_integration tests.regression.test_pipeline_stage_contract tests.regression.test_pipeline_stabilization tests.regression.test_opencode_adapter_classification tests.regression.test_no_per_agent_model
```
Resultado: **Ran 40 tests in 1.293s / OK** (exit 0).

## 9. Restricoes respeitadas

- Nenhum `/auto` executado. Nenhuma feature real. UI nao alterada. Pipeline nao modificado.
- Config global nao alterada. Modelo global `9router/Evanei_Combo2` preservado.
- Nenhum `model:`/`provider:` individual adicionado.
- Nenhum commit/push. Alteracoes locais preexistentes preservadas.

## 10. Estado do Git

- Branch: `master`
- HEAD: `60f8b77 chore: add autopilot checkpoint, real adapter and end-to-end validation reports`

```text
M .opencode/agents/arquitetura.md
 M .opencode/agents/auditor.md
 M .opencode/agents/comportamento.md
 M .opencode/agents/documentacao.md
 M .opencode/agents/ghidra.md
 M .opencode/agents/implementacao.md
 M .opencode/agents/orquestrador.md
 M .opencode/agents/rea.md
 M .opencode/agents/testes.md
 M .opencode/commands/auto.md
 M docs/reports/VALIDACAO_END_TO_END_AUTO.md
 M docs/status/pipeline.html
 M scripts/auto_pipeline.py
 M scripts/gate.py
 M scripts/opencode_adapter.py
 M scripts/pipeline_engine.py
 M scripts/preflight.py
?? docs/reports/AUDITORIA_COMPATIBILIDADE_AGENTES.md
?? docs/reports/AUDITORIA_SINCRONIZACAO_AUTO.md
?? docs/reports/SUMARIO_FINAL.md
?? docs/reports/VALIDACAO_EXECUCAO_REAL_OPENCODE.md
?? docs/reports/VALIDACAO_FINAL_ORQUESTRADOR.md
?? docs/reports/VALIDACAO_MODELO_GLOBAL_UNICO.md
?? tests/regression/test_no_per_agent_model.py
?? tests/regression/test_opencode_adapter_classification.py
?? tests/regression/test_pipeline_stage_contract.py
```

## 11. Veredito

- **Causa raiz:** fechamento `---` do frontmatter removido acidentalmente pelo script de remocao de `model:` (9/9 agentes).
- **Correcao:** fechamento `---` restaurado nos 9 agentes; YAML valido; `mode: primary` (orquestrador) e `mode: subagent` (8 especializados) reconhecidos pelo OpenCode.
- **Comprovacao:** `opencode agent list` mostra modos corretos; orquestrador executou tarefa real com `ORQUESTRADOR_OK`, sessionID real, exit 0, sem erro; 40/40 testes OK.
- **Permissoes:** preservadas no frontmatter (parseadas). Reconhecimento de modo confirma parsing do frontmatter.

