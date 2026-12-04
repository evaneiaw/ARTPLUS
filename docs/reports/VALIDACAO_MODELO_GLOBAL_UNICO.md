# VALIDACAO - Modelo Global Unico para Agentes OpenCode

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27 (`opencode-ai@1.2.27`)
Sandbox: `H:\Desktop\ArtPlus-Sandbox` (isolado; sem features reais; sem alteracao de UI)

## 1. Modelo global identificado (nao alterado)

- Configuracao global efetivamente usada pelo OpenCode: `C:\Users\Evanei\.config\opencode\opencode.json`
- Chave `model` (global): `9router/Evanei_Combo2`
- Config do projeto (`H:\Desktop\ArtPlus\opencode.jsonc`): define apenas `default_agent: "orquestrador"` (sem model/provider).
- Nenhuma configuracao global foi alterada nesta missao.

## 2. Auditoria dos agentes (`.opencode/agents/`)

Foram inspecionados os 9 agentes obrigatorios. Removidas todas as declaracoes individuais de `model:` do frontmatter. Nenhum agente declara `provider:`.

| Agente | model/provider individual antes | apos correcao | Herdando modelo global |
|---|---|---|---|
| orquestrador | `model: openrouter/moonshotai/kimi-k3.1-pro` | removido (sem model/provider) | SIM |
| rea | `model: openrouter/deepseek/deepseek-v4.1-flash` | removido (sem model/provider) | SIM |
| ghidra | `model: openrouter/deepseek/deepseek-v4-pro` | removido (sem model/provider) | SIM |
| comportamento | `model: openrouter/z-ai/glm-5.3` | removido (sem model/provider) | SIM |
| documentacao | `model: openrouter/qwen/qwen3.8-flash` | removido (sem model/provider) | SIM |
| arquitetura | `model: openrouter/qwen/qwen4-max` | removido (sem model/provider) | SIM |
| implementacao | `model: openrouter/minimax/minimax-m3` | removido (sem model/provider) | SIM |
| testes | `model: openrouter/z-ai/glm-5.3-flash` | removido (sem model/provider) | SIM |
| auditor | `model: openrouter/stepfun/step-5` | removido (sem model/provider) | SIM |

Confirmacao automatica: `tests/regression/test_no_per_agent_model.py` verifica que nenhum `.opencode/agents/*.md` contem `model:`/`provider:` no frontmatter e que os 9 agentes existem.

## 3. Auditoria do adaptador / execucao CLI

- `scripts/opencode_adapter.py`: nao passa `--model`, nao passa provider, nao forca modelo. Comando montado: `opencode run --format json --dir <root> --agent <name> <prompt>` (herda config global).
- `scripts/auto_pipeline.py`: sem `--model`/provider forcing (apenas classificacao de erro contem texto 'model' em comentarios).
- A CLI `opencode run --agent <name>` herda a configuracao global quando o agente nao declara modelo (comprovado pela execucao real abaixo).

## 4. Evidencias de execucao real (9/9 agentes, sandbox)

Prompt inofensivo por agente: `"Responda apenas com: <NOME>_OK. Nao execute comandos, nao leia arquivos, nao modifique arquivos, nao use ferramentas."`
Todos executados via `OpenCodeAdapter` (CLI real `opencode run --format json`, sem sessao interativa previa).

| Agente | start_ok | real_session_id | wait_status | exit_code | has_error | Resposta real |
|---|---:|---|---|---:|---:|---|
| orquestrador | True | `ses_dbea45abaffefKEvbddw3swJNP` | completed | 0 | False | `ORQUESTRADOR_OK` |
| rea | True | `ses_dbea3c63bffeaNTMIXdtiyfhQb` | completed | 0 | False | `REA_OK` |
| ghidra | True | `ses_dbea374bcffeK4RX9Zl68Lrdy2` | completed | 0 | False | `GHIDRA_OK` |
| comportamento | True | `ses_dbea31e99ffeokQ6oKQE4xsVqj` | completed | 0 | False | `COMPORTAMENTO_OK` |
| documentacao | True | `ses_dbea2cf8bffei91wjldhW5ImGZ` | completed | 0 | False | `DOCUMENTACAO_OK` |
| arquitetura | True | `ses_dbea27ae8ffe4duBj3hy376T2J` | completed | 0 | False | `ARQUITETURA_OK` |
| implementacao | True | `ses_dbea223daffedluikwj3lgTRYl` | completed | 0 | False | `IMPLEMENTACAO_OK` |
| testes | True | `ses_dbea1cf38ffeVj6Z9A5QpWndiE` | completed | 0 | False | `TESTES_OK` |
| auditor | True | `ses_dbea1784bffeIK8kE3INsz1Jzq` | completed | 0 | False | `AUDITOR_OK` |

**Resultado: 9/9 agentes iniciaram sessao real, retornaram sessionID real, exit_code 0, has_error false, e resposta `<NOME>_OK`.**

Observacao sobre 'modelo efetivamente utilizado': a CLI OpenCode nao expoe o nome do modelo nos eventos JSON `--format json` (eventos observados: `step_start`, `text`, `step_finish`). A conformidade e comprovada por: (a) nenhum agente declara model/provider, (b) config global unica define `model: 9router/Evanei_Combo2`, (c) adapter nao passa `--model`, (d) execucao real bem-sucedida herdando o global.

## 5. Testes

Comando:
```powershell
python -m unittest tests.regression.test_auto_pipeline_integration tests.regression.test_pipeline_stage_contract tests.regression.test_pipeline_stabilization tests.regression.test_opencode_adapter_classification tests.regression.test_no_per_agent_model
```
Resultado: **Ran 40 tests in 1.379s / OK** (exit 0).

Inclui:
- 30 testes de regressao existentes (pipeline/integracao/contrato)
- 8 testes de classificacao de erro (auth_error, model_unavailable, timeout, exit 0 + has_error, etc.)
- 2 testes de guarda (nenhum model/provider em frontmatter de agentes; 9 agentes presentes)

## 6. Restricoes respeitadas

- Nenhuma feature real executada. Nenhum `/auto` em producao. UI nao alterada.
- Modelo global NAO foi trocado. Config global NAO foi alterada. OpenRouter nao configurado individualmente.
- Nenhum outro orquestrador criado. `/auto` permanece exclusivo do orquestrador.
- Nenhum commit/push. Alteracoes locais preexistentes preservadas.

## 7. Estado do Git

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
?? tests/regression/test_no_per_agent_model.py
?? tests/regression/test_opencode_adapter_classification.py
?? tests/regression/test_pipeline_stage_contract.py
```

## 8. Pendencias

- Nenhuma pendencia tecnica para a padronizacao de modelo global. Todos os 9 agentes herdam `9router/Evanei_Combo2` (global) e executaram tarefa real com sucesso.
- O modelo global deve permanecer autenticado/disponivel no ambiente; se falhar no futuro, registrar falha (nao substituir por modelo individual).

