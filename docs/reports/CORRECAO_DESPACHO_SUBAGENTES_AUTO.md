# CORRECAO DO DESPACHO DE SUBAGENTES E CICLO DE VIDA DO /AUTO

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27
Producao: `H:/Desktop/ArtPlus` (branch `master`, HEAD `2ff736d`, sem commit/push nesta missao)
Sandbox: `H:/Desktop/ArtPlus-10Stages` (isolado, descartavel)
Feature sintetica: `F-999` (nao existe na `FEATURE_MATRIX.csv` real)

## 1. Causa raiz

### 1.1 Fallback de subagentes no CLI

`opencode run --agent <subagente>` NAO executa um agente `mode: subagent`.
O CLI faz fallback para o agente primario/default e registra a sessao como `orquestrador`:

```text
agent "<subagente>" is a subagent, not a primary agent. Falling back to default agent
```

Reproducao: as 9 sessoes da validacao anterior (gate_zero..auditor) tinham
`agent=orquestrador` no banco do OpenCode, embora o pipeline tivesse pedido `rea`,
`ghidra`, `comportamento`, etc.

### 1.2 Mecanismos oficiais testados

1. **Tool `task`** (delegacao oficial a partir de um agente primario):
   - Chamada: `task { subagent_type, prompt, description }`.
   - Resultado real: `task_id: ses_... <task_result>REA_OK</task_result>`.
   - Banco confirma sessao filha com `agent=rea`, `mode=rea`, `parent_id` do orquestrador.
   - Limitacao: depende do LLM despachante. Em uma tentativa o orquestrador recusou a
     instrucao mecanica; quando aceitou, o processo pai ficou pendurado apos o resultado
     da task (timeout de 240s no CLI), exigindo encerramento externo.

2. **API HTTP do servidor OpenCode** (escolhida por ser deterministica):
   - `opencode serve --port <porta> --hostname 127.0.0.1`.
   - `POST /session` com `parentID` cria a sessao filha.
   - `POST /session/{id}/message` com `agent: "<subagente>"` executa o agente solicitado.
   - Evidencia real: resposta `info.agent="rea"`, `info.mode="rea"`, texto `REA_API_OK`;
     banco confirma `agent=rea` na sessao filha. Sem fallback.

## 2. Implementacao

| Arquivo | Mudanca |
|---|---|
| `scripts/opencode_adapter.py` | Servidor HTTP local (`ensure_api_server`), `create_dispatcher_session`, `run_agent_api` (cria sessao filha via `parentID` e envia `agent`), validacao de `agent_mismatch`, abort em timeout, parada do servidor no `close()`. |
| `scripts/auto_pipeline.py` | Executa cada etapa via API (subagente real); cria sessao dispatcher; ACK com `real_session_id`/`agent`; lock `logs/auto/executor.lock` contra executores duplicados; `--detach` para rodar em background. |
| `scripts/pipeline_engine.py` | `cmd_ack` aceita `--real-session-id` e `--agent` e registra ambos no historico. |
| `.opencode/commands/auto.md` | `/auto` inicia o executor com `--detach` e acompanha por polling curto; timeout de estagio (`AGENT_TIMEOUT`) separado do limite global de acompanhamento (2h). |

Nao foi criado agente/orquestrador duplicado; subagentes permanecem `mode: subagent`;
modelo global `9router/Evanei_Combo2` preservado; nenhuma UI alterada.

## 3. Evidencia: os 8 especialistas via API

Sandbox, chamadas reais com `parentID` e `agent`. Todos retornaram `ok=true`, texto
`<AGENTE>_OK`, e o banco do OpenCode confirma o agente especializado (sem fallback).

| Agente | Sessao real (filha) | actual/mode | db_agent | Tempo |
|---|---|---|---|---|
| rea | `ses_dbd9d37ffffeyGe5E4h2CRv4eH` | rea | rea | 43.8s |
| ghidra | `ses_dbd9c8d2bffeX4CmjWuWgOD1k8` | ghidra | ghidra | 25.2s |
| comportamento | `ses_dbd9c2a89ffeFrEJMFw64d9xF7` | comportamento | comportamento | 25.0s |
| documentacao | `ses_dbd9bc8ffffeeoTzcmCTl47rHp` | documentacao | documentacao | 27.6s |
| arquitetura | `ses_dbd9b5d41ffevnbwt4ZD0Y3yLY` | arquitetura | arquitetura | 28.0s |
| implementacao | `ses_dbd9aefbdffevrCM1gVT2mY2Jk` | implementacao | implementacao | 25.4s |
| testes | `ses_dbd9a8cb9ffe1GuSzCUmNqVYT6` | testes | testes | 26.9s |
| auditor | `ses_dbd9a23cfffeL0ORfbyx6Q2nwa` | auditor | auditor | 23.9s |

Sessao dispatcher: `ses_dbd9d381fffeuZ87m6hDwv8vXK`.
Nenhuma sessao registrou `agent=orquestrador` neste teste.

## 4. Execucao dos 10 estagios pelo `/auto` (sandbox)

Invocacao real do orquestrador:
`opencode run --format json --dir <sandbox> --agent orquestrador --command auto F-999`.
O orquestrador executou `python scripts/auto_pipeline.py --feature F-999 --detach`
(pid 3260) e passou a consultar `--status`.

| # | Estagio | Agente real | Sessao real | ACK | Gate | Resultado |
|---|---|---|---|---|---|---|
| 1 | gate_zero | orquestrador | `ses_dbd95702cffexIloQi9J75A4B5` | 15:59:01 | rc=0 | completo |
| 2a | rea (tent. 1) | rea | `ses_dbd936bb4ffewwMk77bkfQZkG1` | — | — | **timeout 300s** (16:04:31) |
| 2b | rea (retry) | rea | `ses_dbd8e623bffeHbnz02P0KwL9r6` | 16:05:31 | rc=0 | completo |
| 3 | ghidra | ghidra | `ses_dbd8d7812ffeaA5x77NBTWte1c` | 16:07:36 | rc=0 | completo |
| 4 | comportamento | comportamento | `ses_dbd8b8eadffeZzI2sTqDgSZITk` | 16:09:55 | rc=0 | completo |
| 5 | documentacao | documentacao | `ses_dbd897195ffe6V2uAYfOkdx9KP` | 16:10:23 | rc=0 | completo |
| 6 | arquitetura | arquitetura | `ses_dbd890480ffeBKkofX3zgN2e1q` | 16:12:19 | rc=0 | completo |
| 7a | implementacao (tent. 1) | implementacao | `ses_dbd873cd7ffe1qxdqOoVkrSvDp` | — | — | **timeout 300s** (16:17:50) |
| 7b | implementacao (tent. 2) | implementacao | `ses_dbd8233b7ffeudnDOxbnnt0kJI` | — | — | **timeout 300s** (16:23:20) |
| 8 | testes | — | — | — | — | **nao iniciado** |
| 9 | auditor | — | — | — | — | **nao iniciado** |
| 10 | conclusao | — | — | — | — | **nao iniciado** |

Sessao dispatcher: `ses_dbd957044ffe5fpgL2fEXI3kxD`.

Log real do executor (`logs/auto/executor-20261204-155646.out`):

```text
dispatches F-999@gate_zero ... agente confirmado: orquestrador ses_dbd95702... gate rc=0 completed
dispatches F-999@rea ... agente falhou (class=timeout...); retry ... agente confirmado: rea ses_dbd8e623... gate rc=0 completed
dispatches F-999@ghidra ... agente confirmado: ghidra ... gate rc=0 completed
dispatches F-999@comportamento ... agente confirmado: comportamento ... gate rc=0 completed
dispatches F-999@documentacao ... agente confirmado: documentacao ... gate rc=0 completed
dispatches F-999@arquitetura ... agente confirmado: arquitetura ... gate rc=0 completed
dispatches F-999@implementacao ... timeout ... retry ... timeout ... blocked BLO-001
```

## 5. Timeouts, encerramento e recuperacao

### 5.1 Timeout de estagio

- `AGENT_TIMEOUT=300s` + 30s de margem no HTTP.
- `rea` tentativa 1: timeout em 300s; retry criou nova sessao real e concluiu (gate rc=0).
- `implementacao` tentativas 1 e 2: timeout em 300s; apos 2 falhas, `blocked` (BLO-001).

### 5.2 Causa do timeout em implementacao

O agente `implementacao` executou trabalho real de build no fixture sintetico:
`cmake -B build -S . -G "MinGW Makefiles" ...` e criou `build/`; a sessao ainda estava
em `tool-calls` quando o timeout de 300s expirou. Nao e fallback nem erro de despacho:
o banco confirma `agent=implementacao` nas duas sessoes. E um limite de tempo de estagio
para uma etapa que faz build real.

### 5.3 Ciclo de vida / orquestrador externo

O orquestrador externo (sessao `ses_dbd9839adffeJkLyi3fSKJe1jk`) iniciou o executor
destacado e fez polling, mas encerrou com erro de provedor:

```text
APIError 410: model 'meta/llama-3.3-70b-instruct' has reached its end of life
```

O executor destacado **continuou** apos a morte do orquestrador (15:56 -> 16:23),
graças ao `--detach`. O lock `logs/auto/executor.lock` impediu um segundo executor.
Ao final do bloqueio, o lock foi removido e o servidor API local foi encerrado
(`server4098=down`, sem processos restantes).

Teste de lock (real):

```text
first_acquire = True
second_acquire_same_pid = False  (executor ja ativo, pid=...)
stale_acquire = True             (lock de PID morto substituido)
final_lock_exists = False
```

Recuperacao via `--resume` apos o bloqueio: **NAO VALIDADA** (a missao manda interromper
na falha; nenhuma correcao/reinicio automatico foi executado).

### 5.4 Observacao sobre preflight

O orquestrador executou `python scripts/preflight.py` sem `--root`, validando
`H:/Desktop/ArtPlus` (producao) em vez do sandbox. O executor, internamente, usa
`validate_preflight(root)` com o root do sandbox, portanto o preflight do pipeline
estava correto. A chamada manual do orquestrador foi apenas informativa.

## 6. Testes

- Regressao: **62 testes OK** (`Ran 62 tests in 2.632s`).
- `gate.py --selftest`: **19/19 PASS**.
- Sandbox: gate F-999 `evidence/spec/adr/code/test/audit` rc=0; F-777 rc=2;
  `--halt` rc=2; `--inventory` rc=0.
- 8 especialistas via API: 8/8 com `actual_agent == db_agent == solicitado`.
- Timeout/retry: `rea` tentativa 1 timeout, tentativa 2 sucesso.
- Encerramento/continuacao: executor destacado sobreviveu ao erro do orquestrador;
  lock removido e servidor encerrado ao final.
- 10 estagios: 6 completos, `implementacao` bloqueado, `testes`/`auditor`/`conclusao`
  nao iniciados.

## 7. Arquivos alterados

- `scripts/opencode_adapter.py` (API local, `run_agent_api`, classificacao de erro HTTP).
- `scripts/auto_pipeline.py` (execucao via API, ACK com sessao/agente, lock, `--detach`).
- `scripts/pipeline_engine.py` (`ack --real-session-id --agent`).
- `.opencode/commands/auto.md` (`--detach` + polling, timeouts separados).
- `docs/reports/CORRECAO_DESPACHO_SUBAGENTES_AUTO.md` (este relatorio).

Nenhum commit/push. HEAD de producao permanece `2ff736d`; as alteracoes acima estao
na arvore de trabalho, nao publicadas.

## 8. Limitacoes restantes

1. **Timeout de implementacao**: a etapa executa build real (CMake/MinGW) e excede 300s
   no fixture sintetico. Nao foi alterado o timeout nem o contrato da etapa (a missao
   manda interromper na falha). Uma proxima validacao precisa de timeout de estagio
   maior para implementacao ou de um fixture/etapa de build mais leve.
2. **Erro de provedor no orquestrador externo**: `410` para
   `meta/llama-3.3-70b-instruct` (modelo EOL no 9router). O executor continuou destacado,
   mas nao houve um orquestrador vivo ate o estado terminal. Isso e externo ao codigo;
   nao foi alterado o modelo global.
3. **Recuperacao `--resume`**: nao validada nesta execucao (interrompida na falha).
4. **Rastreabilidade de tentativa falha**: o estado guarda `real_session_id` apenas no
   sucesso; as sessoes das tentativas que deram timeout foram recuperadas do banco do
   OpenCode/log. O historico de ACK agora registra `real_session_id`/`agent` no sucesso.
5. **`task` tool**: funciona, mas depende do LLM despachante e pode deixar o pai pendurado;
   por isso a implementacao usa a API deterministicamente.

## 9. Veredito

**NAO APROVADO para a validacao integral dos 10 estagios.**

- Parte 1 (despacho de subagentes) esta **corrigida e comprovada**: os 8 especialistas
  executaram como especialistas via API, sem fallback para o orquestrador.
- Parte 2 (ciclo de vida) esta **parcialmente comprovada**: `--detach`, lock, polling,
  continuacao apos morte do orquestrador e encerramento limpo funcionaram; `--resume`
  nao foi validado.
- A sequencia dos 10 estagios **nao completou**: 6 estagios concluidos, `implementacao`
  bloqueada por timeout duplo (300s cada), `testes`/`auditor`/`conclusao` nao iniciados.
- O criterio de aprovacao ("10 estagios em uma unica execucao real") nao foi atingido.
  Nao foi iniciada sequencia automatica de correcoes apos a falha.
