# AUDITORIA - Compatibilidade dos Agentes OpenCode

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27 (`opencode-ai@1.2.27`)
Sandbox de teste: `H:\Desktop\ArtPlus-Sandbox` (isolado; sem features reais; sem alteracao de UI)

## 1. Escopo e restricoes respeitadas

- `/auto` preservado exclusivamente no agente `orquestrador` (nenhum outro agente recebe /auto).
- Arquitetura do pipeline preservada; nenhuma reescrita de `auto_pipeline.py`/`opencode_adapter.py` por defeito novo (somente uso para teste real).
- Nenhuma feature real executada; nenhum `--next`; nenhuma UI alterada.
- Nenhum session ID fabricado; evidencias vem de eventos JSON reais da CLI.
- Sem commit/push.

## 2. Inventario dos agentes (`.opencode/agents/`)

| Agente | Modo | Model (antes) | Model (depois/corrigido) | Steps | Permissao de edicao (resumo) | Ferramentas/shell (resumo) | Responsabilidade |
|---|---:|---|---|---:|---|---|---|
| orquestrador | primary | `opencode-go/kimi-k3.1-pro` | `openrouter/moonshotai/kimi-k3.1-pro` | 240 | docs/agents, docs/phases, docs/reports, ROADMAP, FEATURE_MATRIX, AGENTS/opencode config, .opencode/* | git/python scripts (gate/preflight/status/validate_skills), subagentes permitidos (ghidra,rea,comportamento,documentacao,arquitetura,implementacao,testes,auditor) | Supervisor executivo / dono do /auto; coordena pipeline, despacha subagentes, gates, commit/push sob politica |
| rea | subagent | `opencode-go/deepseek-v4.1-flash` | `openrouter/deepseek/deepseek-v4.1-flash` | 48 | rag/evidence, rag/sources, docs/reverse-engineering | diec, strings64, python scripts inspect_pe/scan_binary/gate/check_version, git read-only | Triagem estatica PE/RTTI/imports/strings/deps; evidencia REA; sem decompilacao |
| ghidra | subagent | `opencode-go/deepseek-v4-pro` | `openrouter/deepseek/deepseek-v4-pro` | 64 | tools/ghidra_analysis, tools/ghidra_projects, docs/reverse-engineering, rag/evidence | Ghidra headless (H:/Desktop/ArtPlus/tools/ghidra_12.2_PUBLIC/*), sem web/subagent | Analise Ghidra headless (decompilacao/xrefs/vtables/estruturas); evidencia GHIDRA |
| comportamento | subagent | `opencode-go/glm-5.3` | `openrouter/z-ai/glm-5.3` | 60 | tools/reference_capture, docs/behavior, rag/evidence | shell permitido (pc-control/captura), acesso externo C:/Esko/* sob ask | Captura comportamento observavel no ArtPro+ real (GUI/pc-control); evidencia CAP |
| documentacao | subagent | `opencode-go/qwen3.8-flash` | `openrouter/qwen/qwen3.8-flash` | 60 | docs/features, docs/glossary, rag/index, rag/metadata | python scripts/gate.py, check_version.py; webfetch permitido; sem subagent | Converte evidencia em specs F-### rastreaveis; mantem RAG/glossario; sem implementar |
| arquitetura | subagent | `opencode-go/qwen4-max` | `openrouter/qwen/qwen4-max` | 48 | docs/architecture, docs/decisions | python scripts/gate.py, check_version.py; webfetch permitido; sem subagent | Traduz specs em arquitetura C++/Qt, contratos, ADRs; sem implementar |
| implementacao | subagent | `opencode-go/minimax-m3` | `openrouter/minimax/minimax-m3` | 120 | src/*, CMakeLists.txt, tools/pdf_inspector/* | shell permitido (build/compilacao), acesso C:/Qt,C:/Esko sob ask | Implementa src/** + CMake conforme arquitetura; compila; sem alterar testes/specs/evidence |
| testes | subagent | `opencode-go/glm-5.3-flash` | `openrouter/z-ai/glm-5.3-flash` | 140 | tests/*, docs/testing/*, CMakePresets.json, scripts selecionados, tools/visual_compare, dossiers, .gitignore | ctest/cmake/python scripts gate/check_version/preflight/status/validate_skills/dossier; shell restrito; acesso C:/Qt,C:/Esko sob ask | Build/ctest/testes/golden/visual; nao altera src/ |
| auditor | subagent | `opencode-go/step-5` | `openrouter/stepfun/step-5` | 90 | docs/audit/* | git read-only, python scripts gate/check_version/preflight, ctest/cmake, paths Qt/Adoptium/H:/Desktop/ArtPlus | Auditoria independente (evidencia/spec/codigo/build/teste); reprova sem prova; nao conserta |

## 3. Causa raiz de incompatibilidade (comprovada)

- `opencode models` (CLI 1.2.27) **n?o lista nenhum provider `opencode-go/*`**.
- Os 9 agentes estavam configurados com `model: opencode-go/...` -> falha de resolucao de modelo/provider na CLI.
- Evidencia (antes da correcao): `orquestrador` retornou erro JSON real com `sessionID` real e `ProviderModelNotFoundError` / `Model not found: opencode-go/kimi-k3.1-pro` (teste isolado em sandbox).
- Correcao minima aplicada: trocar **somente o prefixo de provider** para modelos **com ID exatamente correspondente** disponiveis em `openrouter/...` (confirmados por `opencode models`). Nenhuma instrucao/permissao/responsabilidade foi alterada.

## 4. Matriz de compatibilidade (execucao real individual em sandbox)

| Agente | Modelo efetivamente configurado (pos-correcao) | Sessao real (sessionID) | Inicio real | Execucao/resultado | Exit code | Erro | Veredito |
|---|---|---|:---:|---|---:|---|---|
| orquestrador | `openrouter/moonshotai/kimi-k3.1-pro` | `ses_dbef9ae6bffeERBL8WwPEB2zDT` | SIM | start real confirmado, mas agente retornou erro; eventos=['error'] | 0 | User not found. | BLOQUEADO (execucao falhou) |
| rea | `openrouter/deepseek/deepseek-v4.1-flash` | `ses_dbefd0309ffe94bZhMkgdQMKjB` | SIM | resposta real: `REA_OK` | 0 |  | APROVADO |
| ghidra | `openrouter/deepseek/deepseek-v4-pro` | `ses_dbefbd5ffffeQ08TwqA4YUFnrm` | SIM | resposta real: `GHI_OK` | 0 |  | APROVADO |
| comportamento | `openrouter/z-ai/glm-5.3` | `ses_dbefc375effeD3lbbcElLwJMTf` | SIM | resposta real: `BEH_OK` | 0 |  | APROVADO |
| documentacao | `openrouter/qwen/qwen3.8-flash` | `ses_dbefca0e8ffejiPtSFIpsgIkuC` | SIM | resposta real: `DOC_OK` | 0 |  | APROVADO |
| arquitetura | `openrouter/qwen/qwen4-max` | `ses_dbefb5eadffeeAJWOVzy940VAz` | SIM | resposta real: `ARQ_OK` | 0 |  | APROVADO |
| implementacao | `openrouter/minimax/minimax-m3` | `ses_dbefaeff2ffeXlF1ZVc4GkzlBg` | SIM | resposta real: `IMP_OK` | 0 |  | APROVADO |
| testes | `openrouter/z-ai/glm-5.3-flash` | `ses_dbefa806effe5eKP7iv0TdUi47` | SIM | resposta real: `TST_OK` | 0 |  | APROVADO |
| auditor | `openrouter/stepfun/step-5` | `ses_dbefa235fffeMNJQPRfl8WqZld` | SIM | resposta real: `AUD_OK.` | 0 |  | APROVADO |

## 5. Evidencias (comandos e resultados)

### 5.1 Prova de incompatibilidade original (orquestrador, antes da correcao)

Comando (sandbox):
```powershell
opencode run --format json --dir 'H:\Desktop\ArtPlus-Sandbox' --agent orquestrador 'Responda apenas OK'
```
Saida observada (resumo real):
- `ProviderModelNotFoundError` / `Model not found: opencode-go/kimi-k3.1-pro`
- evento JSON com `sessionID` real: `ses_dbf06c5b3ffeP8udd0j90xd0yD` (prova de sessao iniciada + captura de ID mesmo em erro)

### 5.2 Prova apos correcao de provider (teste por agente, via adapter + CLI real)

Harness (temp): `C:\Users\Evanei\AppData\Local\Temp\opencode\test_agent.py` (invoca `OpenCodeAdapter.start_agent()` + `wait_completion()`, sem fabricar IDs).
Prompt inofensivo usado: `"Responda apenas com: <NOME>_OK. Nao execute comandos, nao leia arquivos, nao modifique arquivos, nao use ferramentas."`

#### orquestrador

- Modelo configurado: `openrouter/moonshotai/kimi-k3.1-pro`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent orquestrador "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbef9ae6bffeERBL8WwPEB2zDT`
- `real_session_id` (resultado): `ses_dbef9ae6bffeERBL8WwPEB2zDT`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `True` | `event_count`: `1`
- `event_types`: `['error']`
- Erro real (JSON): `{"name": "APIError", "data": {"message": "User not found.", "statusCode": 401, "isRetryable": false, "responseHeaders": {"access-control-allow-origin": "*", "access-control-expose-headers": "WWW-Authenticate,PAYMENT-REQUIRED,Payment-Receipt,PAYMENT-RESPONSE,Location,X-Generation-Id,x-openrouter-error-origin,x-openrouter-error-tool,X-Provider-Name,request-id,x-openrouter-subscription-passthrough,anthropic-ratelimit-unified-status,Retry-After,cf-ray", "alt-svc": "h3=\":443\"; ma=86400", "cf-ray": "a64acee16c97f241-GRU", "connection": "keep-alive", "content-type": "application/json", "date": "Fri, 04 Dec 2026 12:27:57 GMT", "permissions-policy": "payment=(self \"https://checkout.stripe.com\" \"https://connect-js.stripe.com\" \"https://js.stripe.com\" \"https://*.js.stripe.com\" \"https://hook`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_orquestrador.json`

#### rea

- Modelo configurado: `openrouter/deepseek/deepseek-v4.1-flash`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent rea "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefd0309ffe94bZhMkgdQMKjB`
- `real_session_id` (resultado): `ses_dbefd0309ffe94bZhMkgdQMKjB`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `REA_OK`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_rea.json`

#### ghidra

- Modelo configurado: `openrouter/deepseek/deepseek-v4-pro`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent ghidra "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefbd5ffffeQ08TwqA4YUFnrm`
- `real_session_id` (resultado): `ses_dbefbd5ffffeQ08TwqA4YUFnrm`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `GHI_OK`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_ghidra.json`

#### comportamento

- Modelo configurado: `openrouter/z-ai/glm-5.3`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent comportamento "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefc375effeD3lbbcElLwJMTf`
- `real_session_id` (resultado): `ses_dbefc375effeD3lbbcElLwJMTf`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `BEH_OK`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_comportamento.json`

#### documentacao

- Modelo configurado: `openrouter/qwen/qwen3.8-flash`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent documentacao "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefca0e8ffejiPtSFIpsgIkuC`
- `real_session_id` (resultado): `ses_dbefca0e8ffejiPtSFIpsgIkuC`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `DOC_OK`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_documentacao.json`

#### arquitetura

- Modelo configurado: `openrouter/qwen/qwen4-max`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent arquitetura "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefb5eadffeeAJWOVzy940VAz`
- `real_session_id` (resultado): `ses_dbefb5eadffeeAJWOVzy940VAz`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `ARQ_OK`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_arquitetura.json`

#### implementacao

- Modelo configurado: `openrouter/minimax/minimax-m3`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent implementacao "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefaeff2ffeXlF1ZVc4GkzlBg`
- `real_session_id` (resultado): `ses_dbefaeff2ffeXlF1ZVc4GkzlBg`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `IMP_OK`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_implementacao.json`

#### testes

- Modelo configurado: `openrouter/z-ai/glm-5.3-flash`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent testes "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefa806effe5eKP7iv0TdUi47`
- `real_session_id` (resultado): `ses_dbefa806effe5eKP7iv0TdUi47`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `TST_OK`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_testes.json`

#### auditor

- Modelo configurado: `openrouter/stepfun/step-5`
- Comando (adapter/CLI real): `opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent auditor "<prompt inofensivo>"`
- `real_session_id` (start): `ses_dbefa235fffeMNJQPRfl8WqZld`
- `real_session_id` (resultado): `ses_dbefa235fffeMNJQPRfl8WqZld`
- `wait_status`: `completed` | `exit_code`: `0` | `has_error`: `False` | `event_count`: `3`
- `event_types`: `['step_start', 'text', 'step_finish']`
- Resposta real (texto): `AUD_OK.`
- Evidencia JSON salva: `C:\Users\Evanei\AppData\Local\Temp\opencode\agent_test_auditor.json`

## 6. Correcoes realizadas

- Arquivos alterados: `.opencode/agents/arquitetura.md`, `auditor.md`, `comportamento.md`, `documentacao.md`, `ghidra.md`, `implementacao.md`, `orquestrador.md`, `rea.md`, `testes.md`.
- Mudanca: somente `model:` no frontmatter (provider `opencode-go/*` inexistente -> `openrouter/*` com ID de modelo correspondente existente). 
- Nenhuma permissao, descricao, instrucao, steps, cor, modo ou responsabilidade alterada.
- Sandbox sincronizado com os mesmos arquivos de agente para teste real.

## 7. Testes de regressao

Comando:
```powershell
python -m unittest tests.regression.test_auto_pipeline_integration tests.regression.test_pipeline_stage_contract tests.regression.test_pipeline_stabilization
```
Resultado: **Ran 30 tests in 1.411s / OK** (exit 0).

## 8. Pendencias / bloqueios

- **`orquestrador` BLOQUEADO por acesso/credencial no provider OpenRouter para o modelo configurado** (`openrouter/moonshotai/kimi-k3.1-pro`): erro real `401 User not found` (OpenRouter). A sessao real foi iniciada e o `sessionID` foi capturado, mas a chamada do modelo falhou.
- Os outros 8 agentes especializados foram aprovados com execucao real (sessionID real + resposta real + exit 0).
- Acao necessaria (manual/configuracao externa): corrigir credencial/chave OpenRouter no ambiente OpenCode ou selecionar um modelo equivalente **disponivel e autenticado** para o orquestrador (decisao de configuracao; nao substituido arbitrariamente nesta auditoria).
- Nao executar `/auto` em features reais ate o orquestrador estar aprovado com execucao real no mesmo ambiente.

## 9. Estado do Git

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
?? docs/reports/AUDITORIA_SINCRONIZACAO_AUTO.md
?? docs/reports/SUMARIO_FINAL.md
?? docs/reports/VALIDACAO_EXECUCAO_REAL_OPENCODE.md
?? tests/regression/test_pipeline_stage_contract.py
```

## 10. Veredito final

- Aprovados com execucao real comprovada (8/9): rea, ghidra, comportamento, documentacao, arquitetura, implementacao, testes, auditor
- Bloqueados (1/9): orquestrador

**Nao declarar todos os agentes aprovados.** O autopiloto nao deve ser liberado para features reais enquanto o `orquestrador` permanecer bloqueado.
