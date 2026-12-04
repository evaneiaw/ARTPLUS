# CORRECAO DO CONTRATO DE SESSAO — PIPELINE x ADAPTER x HALT

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27
Producao: `H:/Desktop/ArtPlus` (branch `master`, HEAD `60f8b77`, sem commit/push)
Sandbox: `H:/Desktop/ArtPlus-AutoSandbox-01` (isolado, git proprio)

Referencia: `docs/reports/VALIDACAO_INTEGRADA_AUTO_SANDBOX.md`.

## 1. Causa raiz

O `auto_pipeline.py` gerava um `session_id` **interno** de rastreamento
(`ses_F-998_gate_zero_0`) e o repassava ao `OpenCodeAdapter.start_agent(..., session_id=...)`.
O adapter tratava esse valor como sessao OpenCode existente e adicionava `--session <id>` ao CLI:

```text
NotFoundError: Session not found: ses_F-998_gate_zero_0
[opencode_adapter] erro: processo terminou antes de emitir sessionID (exit=0)
```

O CLI encerrava com **exit 0 sem eventos JSON**, o que antes nao era classificado como falha
(`classify_error` retornava `None`, `detect_failure` retornava `False`). Resultado: o agente nunca
iniciava, o ACK podia ocorrer sem sessao real e o pipeline ficava bloqueado/incorreto.

Durante a revalidacao integrada apareceram mais dois bloqueios reais:

1. A ferramenta bash do OpenCode tem timeout padrao de **120s**; o executor real leva mais que isso
   e era morto no meio (estado ficava `acknowledged`). O comando `/auto` agora instrui
   `timeout: 1800000` (30 min).
2. O `task_prompt` era aberto ("realize todos os passos", "rode pipeline_engine complete"),
   fazendo o agente nao-interativo entrar em loop de ferramentas e estourar `AGENT_TIMEOUT`.
   Foi tornado explicito e limitado (sem perguntas, sem reexecutar autopiloto/gate, encerrar com
   `STAGE_OK`). O executor central continua sendo quem executa o gate e registra o estado.

## 2. Arquivos alterados

| Arquivo | Mudanca |
|---|---|
| `scripts/opencode_adapter.py` | separacao `session_id` interno x `resume_real_session_id`; rejeicao de retomada com ID interno/formato invalido; `session_lost` para exit 0 sem sessionID; `detect_failure` exige sessionID real; encerramento da arvore de processos e limpeza em falha de inicio. |
| `scripts/auto_pipeline.py` | ACK somente com sessao real confirmada; falha `session_lost` sem ACK/espera/gate; `check_halt` usa semantica compartilhada; `task_prompt` nao-interativo; rotulo "ID interno do pipeline". |
| `scripts/halt_scope.py` (novo) | interpretacao unica de HALT: `none` / `global` / `reduced`; parser de features bloqueadas (HALT + BLOQUEIOS), aceitando os formatos de producao e sandbox. |
| `scripts/gate.py` | usa `halt_scope`; `check_halt` preserva rc=2 para `--halt`/`--all`; `--feature --stage` retorna 2 para HALT global ou feature bloqueada, e avalia normalmente features fora do escopo. |
| `.opencode/commands/auto.md` | instrui timeout estendido do executor (30 min) e proibe reexecucao quando o estado estiver ativo. |
| `tests/regression/test_adapter_pipeline_session_contract.py` | reescrito: sem `expectedFailure`; cobre ID interno, retomada real, rejeicao de ID interno e formato invalido. |
| `tests/regression/test_opencode_adapter_classification.py` | casos `session_lost` (exit 0 sem eventos/sem sessionID) e sucesso com sessao real. |
| `tests/regression/test_halt_semantics.py` (novo) | testes de `halt_mode`, `blocked_features`, `check_halt` e comportamento real do `gate.py` (sem HALT, global, reduzido, feature bloqueada, inventario). |

Nao houve alteracao de UI, modelo global, agentes, nem commit/push.

## 3. Contrato anterior x corrigido

### 3.1 Sessao

| Antes | Depois |
|---|---|
| `session_id` interno virava `--session` no CLI | `session_id` e apenas rastreabilidade interna; nunca vira `--session` |
| Sem forma explicita de retomar sessao real | `resume_real_session_id` explicito; validado como `ses_...` e diferente do ID interno |
| Retomada com ID interno era aceita e falhava no CLI | Rejeitada antes de iniciar o CLI |
| `exit 0` sem eventos/sem sessionID nao era falha | `session_lost` e `detect_failure=True` |
| ACK podia ocorrer sem sessao real | ACK somente apos `sessionID` real confirmado |
| Processo sem sessionID ficava vivo (orfao) | Arvore de processos encerrada (`taskkill /T /F` no Windows) e retry limpo |

### 3.2 HALT

| Antes | Depois |
|---|---|
| `auto_pipeline` assumia escopo reduzido por padrao e so tratava global com marcador explicito | `halt_scope`: sem HALT=`none`; marcador global=`global`; marcador de escopo reduzido=`reduced`; HALT sem marcador=`global` (conservador) |
| `gate.py` tratava qualquer HALT.md como ativo em `--all` e nao retornava 2 por etapa para feature bloqueada | `--halt`/`--all` mantem rc=2 (contrato documentado); `--feature --stage` retorna 2 para HALT global ou feature bloqueada e avalia normalmente fora do escopo |
| Parsers diferentes entre pipeline e gate | Parser unico em `halt_scope.blocked_features` (HALT + BLOQUEIOS), aceitando `## Bloqueado` e tabelas com ID `BLO-*` |

## 4. Evidencias reais (sandbox)

Todas as sessoes abaixo foram capturadas de eventos JSON reais do OpenCode; nenhum ID foi inventado.

### 4.1 Ciclo feliz via orquestrador (sem HALT)

Invocacao: `opencode run --format json --dir <sandbox> --agent orquestrador --command auto F-999`.

| Item | Valor |
|---|---|
| Sessao do orquestrador (externa) | `ses_dbdea540affecJqEjBtioG0KX4` |
| Sessao real do agente despachado | `ses_dbde9a0e9ffex7ehVaUX0IfrhW` |
| ID interno da tentativa | `ses_F-999_conclusao_0` (nao enviado como `--session`) |
| Dispatch | 14:24:49 |
| ACK (apos sessao real) | 14:25:33 |
| Heartbeat + gate + complete | 14:27:01 |
| Gate | `F-999@conclusao rc=0` |
| Estado final | `completed`, `stage=null`, `attempt=1`, `error_class=null` |

Saida real do executor capturada pelo orquestrador:

```text
sessao real OpenCode confirmada no start: ses_dbde9a0e9ffex7ehVaUX0IfrhW
[engine] acknowledged F-999@conclusao
gate F-999@conclusao rc=0
[engine] completed F-999@conclusao
feature F-999 CONCLUIDA com sucesso.
```

### 4.2 Ciclo feliz com HALT de escopo reduzido (F-777 bloqueada)

| Item | Valor |
|---|---|
| Sessao do orquestrador (externa) | `ses_dbddd69eeffez3RdahmBolUDPq` |
| Sessao real do agente despachado | `ses_dbddcb141ffeslrH7cYyiqM44k` |
| Dispatch / ACK / complete | 14:38:57 / 14:39:36 / 14:40:07 |
| Estado final | `completed` |
| Evidencia HALT | `[auto_pipeline] HALT com escopo reduzido ativo; F-999 nao esta no escopo bloqueado. Prosseguindo.` |

### 4.3 Falha controlada -> retry -> block (F-998, gates reprovados)

| Item | Valor |
|---|---|
| Sessao do orquestrador (externa) | `ses_dbde6b19effeXEOpnJ6zywahkq` |
| Tentativa 1: sessao real | `ses_dbde602b9ffeNphoi4OCHpreDJ` |
| Tentativa 2: sessao real | `ses_dbde3ed27fferoYuXAgq6J6AXn` |
| Gate | `F-998@gate_zero rc=1` nas duas tentativas |
| Historico | dispatch -> acknowledge -> heartbeat -> fail(gate_failed) -> dispatch -> acknowledge -> heartbeat -> fail -> block |
| Estado final | `blocked`, `attempt=2`, `error_class=gate_failed`, `real_session_id` da ultima tentativa |

### 4.4 HALT escopado bloqueia feature listada

```text
python scripts/auto_pipeline.py --feature F-777
[auto_pipeline] HALT/bloqueio ativo para F-777; cancelando ciclo desta feature.
[auto_pipeline] HALT ativo; abortando.
rc=2, nenhum estado criado (abortou antes do dispatch)
```

### 4.5 Retomada real e rejeicao de ID interno

| Caso | Resultado |
|---|---|
| `resume_real_session_id = ses_dbddcb141ffeslrH7cYyiqM44k` (sessao real confirmada) | `start_ok=true`, mesma sessao retomada, resposta `RESUME_OK`, exit 0, sem erro |
| `resume_real_session_id = ses_F-999_conclusao_0` (ID interno) | rejeitado antes do CLI: `id interno do pipeline nao pode ser usado como sessao real` |
| `resume_real_session_id = not-a-session-id` | rejeitado por formato invalido |

## 5. Testes e resultados

### 5.1 Regressao (producao)

```text
python -m unittest \
  tests.regression.test_auto_pipeline_integration \
  tests.regression.test_pipeline_stage_contract \
  tests.regression.test_pipeline_stabilization \
  tests.regression.test_opencode_adapter_classification \
  tests.regression.test_no_per_agent_model \
  tests.regression.test_adapter_pipeline_session_contract \
  tests.regression.test_halt_semantics

Ran 62 tests in 2.562s
OK
```

- 62 testes no total: os 40 da validacao anterior mais os novos/atualizados de contrato de sessao,
  classificacao (`session_lost`) e semantica de HALT.
- O `@expectedFailure` do contrato de sessao foi removido porque o defeito foi corrigido e o teste passa normalmente.

### 5.2 Gate

- `python scripts/gate.py --selftest`: **19/19 PASS**.
- Sandbox F-999: `evidence/spec/adr/code/test/audit` -> **rc=0** em todas.
- Sandbox F-998: `evidence` -> **rc=1**.
- Producao: `gate --feature F-007 --stage evidence` -> **rc=2** (bloqueio escopado); `gate --halt` -> **rc=2**; `gate --inventory` -> rc=1 por divergencias preexistentes de inventario (F-025/F-026), nao relacionadas a esta correcao.

## 6. Estado final do pipeline (sandbox, ciclo feliz)

```json
{
  "feature": "F-999",
  "stage": null,
  "status": "completed",
  "session_id": "ses_F-999_conclusao_0",
  "real_session_id": "ses_dbddcb141ffeslrH7cYyiqM44k",
  "attempt": 1,
  "acked": true,
  "gate_rc": 0,
  "error_class": null
}
```

O estado registra a associacao completa: feature, etapa, tentativa, ID interno (`session_id`),
sessao real (`real_session_id`) e historico `dispatch -> acknowledge -> heartbeat -> complete`.

## 7. Integridade da producao

- `git log -1`: `60f8b77` (HEAD inalterado; nenhum commit/push).
- `logs/auto/pipeline-engine-state.json` de producao com mtime `04/12/2026 08:11:27` (nao tocado).
- Nenhuma feature real executada; UI e modelo global inalterados; nenhum agente novo criado.
- Alteracoes locais preexistentes preservadas.

## 8. Pendencias e ressalvas

1. **Travessia multi-stage unica (10 estagios)**: NAO VALIDADA em uma unica execucao. A cadeia
   `ORQUESTRADOR -> DISPATCH -> SESSAO REAL -> ACK -> RESULTADO -> GATE -> COMPLETED` foi validada
   na etapa `conclusao` (ultima), e todas as etapas anteriores tiveram o gate validado
   individualmente no sandbox (F-999 rc=0). Nao foi executada a travessia completa de 10 agentes
   para nao acionar agentes especializados reais em massa.
2. **`task_prompt` minimo**: necessario para execucao nao-interativa; revisar se stages reais
   (rea/ghidra/implementacao) precisam de contexto adicional alem da spec/ADR.
3. **Comportamento do orquestrador (LLM)**: em uma tentativa ele assumiu a coluna `feature_id`
   na `FEATURE_MATRIX.csv`; o fixture foi ajustado para conter essa coluna. Nao e defeito do
   pipeline, mas e uma fragilidade de interpretacao a observar.
4. **Classificacao de falha de inicio**: agora `session_lost`; demais falhas seguem
   `auth_error`/`model_unavailable`/`timeout`/`mcp_error`.

## 9. Veredito

**VALIDADO (com ressalvas).**

O contrato de sessao foi corrigido: ID interno nunca vira `--session`, a retomada exige sessao real
explicita, exit 0 sem sessionID e `session_lost`, e o ACK so ocorre apos confirmacao real.
A semantica de HALT foi unificada entre pipeline e gate, com testes para HALT global, escopo
reduzido e feature bloqueada.

O `/auto` executou de forma real e coordenada pelo orquestrador, completando
`ORQUESTRADOR -> DISPATCH -> SESSAO REAL -> ACK -> RESULTADO -> GATE -> COMPLETED` no sandbox
(estado final `completed`, gate rc=0). Falha controlada, retry e bloqueio tambem foram validados
com sessoes reais. Ressalva: a travessia unica dos 10 estagios nao foi executada (marcada como
NAO VALIDADA); a cadeia de execucao e cada gate foram validados separadamente.
