# VALIDACAO FINAL - Orquestrador (/auto) - ArtPlus

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27 (`opencode-ai@1.2.27`)
Sandbox: `H:\Desktop\ArtPlus-Sandbox` (isolado; sem features reais; sem alteracao de UI)

## 1. Diagnostico do 401

- Agente: `orquestrador` (`.opencode/agents/orquestrador.md`, `mode: primary`, dono do `/auto`)
- Modelo configurado: `openrouter/moonshotai/kimi-k3.1-pro` (corrigido de `opencode-go/kimi-k3.1-pro`, provider inexistente na CLI; ID do modelo mantido)
- Erro real (JSON evento da CLI OpenCode): `APIError` / `statusCode 401` / mensagem `User not found.` (OpenRouter `https://openrouter.ai/api/v1/chat/completions`)
- Causa: **falha de autenticacao/acesso no provider OpenRouter para este modelo especifico** (credencial/conta/rota). Nao e defeito do adapter/pipeline.
- Evidencia comparativa: 8 outros agentes no mesmo provider OpenRouter (modelos diferentes) executaram com sucesso (sessionID real + resposta real + exit 0).
- Nenhuma chave/token/credencial foi exposta neste relatorio.

## 2. Correcao da classificacao de erros (codigo)

### `scripts/opencode_adapter.py`
- Adicionado `classify_error(result)` (estatico) que classifica por evidencia real dos eventos JSON:
  - HTTP 401 / `User not found` / unauthorized -> `auth_error`
  - `ProviderModelNotFoundError` / `Model not found` / provider+model not found -> `model_unavailable`
  - `timed_out` -> `timeout`
  - demais -> `mcp_error`
- `detect_failure(result)` permanece verdadeiro para: resultado ausente, `timed_out`, `has_error` (evento error), ou `exit_code != 0`.
- **Exit code 0 SOZINHO nao e sucesso quando `has_error=True`** (detect_failure retorna True).
- `start_agent()` continua exigindo `sessionID` real no evento JSON antes de confirmar inicio; sem sessionID real nao ha inicio confirmado/ACK.

### `scripts/auto_pipeline.py`
- Ao falhar inicio/execucao, usa `classify_error()` (quando disponivel) para registrar classe correta (`auth_error`, `model_unavailable`, `timeout`, `mcp_error`).
- Normaliza `exit_code=0` para falha quando ha erro real classificado (nao reporta sucesso falso).
- ACK mantido **somente apos** confirmacao de sessao real pelo adapter (`start_agent` retorna `real_session_id` confirmado por evento JSON).
- Gate so executa apos resultado real do agente (falha do agente => retry/block, sem gate).

### Testes adicionados
- `tests/regression/test_opencode_adapter_classification.py` (8 testes): 401->auth_error, model not found->model_unavailable, ProviderModelNotFoundError, exit 0 + has_error = falha, sucesso exit 0 sem erro, timeout, exit!=0 sem evento, resultado ausente.

## 3. Validacao real do orquestrador (sandbox, isolado)

Comando (via adapter/CLI real):
```text
opencode run --format json --dir H:\Desktop\ArtPlus-Sandbox --agent orquestrador "Responda apenas com: ORQUESTRADOR_OK..." (via adapter)
```

Resultado observado:
- Modelo efetivamente configurado: `openrouter/moonshotai/kimi-k3.1-pro`
- `start_ok` (sessao real iniciada): `True`
- `real_session_id` (start): `ses_dbee026edffebJA6J7tnUR6nMT`
- `real_session_id` (resultado): `ses_dbee026edffebJA6J7tnUR6nMT`
- `wait_status`: `completed`
- `exit_code` (processo): `0`
- `has_error` (evento JSON): `True`
- `detected_failure` (adapter): `True`
- `classified_error`: `{"class": "auth_error", "message": "User not found."}`
- Resposta de texto: `[]`
- event_types: `['error']`

Evento de erro real (resumo; sem credenciais):
```json
{
  "name": "APIError",
  "message": "User not found.",
  "statusCode": 401,
  "isRetryable": false,
  "responseBody": "{\"error\":{\"message\":\"User not found.\",\"code\":401}}"
}
```

Interpretacao do adaptador (estado final): **falha de autenticacao (`auth_error`)**. Nao e sucesso; nao e conclusao.

## 4. Alternativas (nao aplicadas automaticamente)

O modelo configurado nao foi substituido automaticamente (regra da missao). Alternativas **a avaliar por decisao explicita** (evidencia de existencia no catalogo `opencode models`; NAO testadas quanto a credencial/acesso neste ambiente):
- `openrouter/moonshotai/kimi-k2.5` (openrouter/moonshotai) - presente no catalogo local `opencode models`
- `openrouter/moonshotai/kimi-k3` (openrouter/moonshotai) - presente no catalogo local `opencode models`
- `9router/Evanei_Combo2` (provider 9router) - presente no catalogo local `opencode models` (modelo da sessao atual; nao equivalente declarado)

Qualquer troca exige decisao explicita do usuario e novo teste real do orquestrador retornando `ORQUESTRADOR_OK` sem erro.

## 5. Regressao

Comando:
```powershell
python -m unittest tests.regression.test_auto_pipeline_integration tests.regression.test_pipeline_stage_contract tests.regression.test_pipeline_stabilization tests.regression.test_opencode_adapter_classification
```
Resultado: **Ran 38 tests in 1.321s / OK** (exit 0).

## 6. Restricoes respeitadas

- Nenhum F-027/F-021/F-023/`--next` executado. Nenhum `/auto` com feature real.
- UI nao alterada. Nenhum outro orquestrador criado. `/auto` permanece exclusivo do orquestrador.
- Nenhuma sessao/resultado fabricado. Nenhum commit/push. Nenhum processo existente interrompido.
- Alteracoes locais existentes preservadas.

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
?? tests/regression/test_opencode_adapter_classification.py
?? tests/regression/test_pipeline_stage_contract.py
```

## 8. Veredito

- **Criterio de aprovacao NAO atingido**: o orquestrador nao retornou `ORQUESTRADOR_OK` sem erro (bloqueio externo de autenticacao OpenRouter para `openrouter/moonshotai/kimi-k3.1-pro`, 401 `User not found`).
- O que esta comprovado: sessao real iniciada + `sessionID` real capturado (`ses_dbee026edffebJA6J7tnUR6nMT`) + erro real classificado corretamente como `auth_error` + exit_code 0 nao tratado como sucesso.
- **`/auto` permanece BLOQUEADO para features reais** ate resolucao de credencial/modelo do orquestrador e nova validacao real com `ORQUESTRADOR_OK`.

