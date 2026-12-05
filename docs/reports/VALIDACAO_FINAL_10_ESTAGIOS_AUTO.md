# VALIDACAO FINAL DOS 10 ESTAGIOS DO /AUTO (SANDBOX)

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27
Producao: `H:/Desktop/ArtPlus` (branch `master`, HEAD `2ff736d`, sem commit/push nesta missao)
Sandbox: `H:/Desktop/ArtPlus-10Stages` (isolado, git proprio, descartavel)
Feature sintetica: `F-999` (nao existe na `FEATURE_MATRIX.csv` real)

## 1. Confirmacao das correcoes e testes existentes

Lido `docs/reports/CORRECAO_CONTRATO_SESSAO_AUTO.md`.

Antes da execucao:

```text
62 testes de regressao: OK
gate.py --selftest: 19/19 PASS
```

No sandbox, antes da execucao:

| Verificacao | Resultado |
|---|---|
| preflight (`--root` sandbox) | PASS (3/3) |
| gate F-999 evidence | rc=0 |
| gate F-999 spec | rc=0 |
| gate F-999 adr | rc=0 |
| gate F-999 code | rc=0 |
| gate F-999 test | rc=0 |
| gate F-999 audit | rc=0 |
| gate F-777 evidence (bloqueada) | rc=2 |
| gate --halt | rc=2 (escopo reduzido declarado) |
| gate --inventory | rc=0 |

Sandbox com HALT de escopo reduzido bloqueando apenas `F-777`; `F-999` livre.

## 2. Execucao real

Invocacao real (mesmo mecanismo do `/auto`):

```text
opencode run --format json --dir H:\Desktop\ArtPlus-10Stages
  --agent orquestrador --command auto F-999
```

| Item | Valor |
|---|---|
| Sessao externa do orquestrador | `ses_dbdd30387ffeo6S7shB7ZP0LK7` |
| Inicio da sessao externa | 14:49:34 |
| Fim da sessao externa | 15:21:25 |
| Duracao total observada | 1936.49 s (~32 min 16 s) |
| Timeout do bash do `/auto` | 1.800.000 ms (30 min) |
| Resultado | **execucao interrompida no 9o estagio** |

O orquestrador executou `python scripts/auto_pipeline.py --feature F-999` com
`timeout: 1800000`. O executor avancou automaticamente pelos estagios ate `auditor`.
A ferramenta bash foi terminada pelo OpenCode ao exceder 30 min:

```text
bash tool terminated command after exceeding timeout 1800000 ms
```

Estado final em disco:

```json
{
  "feature": "F-999",
  "stage": "auditor",
  "status": "acknowledged",
  "agent": "auditor",
  "session_id": "ses_F-999_auditor_0",
  "real_session_id": "ses_dbdb92dc6ffeAh8tkf11fdSOGn",
  "attempt": 1,
  "error_class": null,
  "completed_at": null
}
```

Nao houve falso sucesso: o pipeline nao marcou `completed` sem resultado/gate.

## 3. Estagios percorridos e sessoes reais

As sessoes reais foram recuperadas do banco do OpenCode (`opencode.db`, somente leitura),
cruzando `session.directory = H:\Desktop\ArtPlus-10Stages` e o historico do motor.

| # | Estagio | Agente pretendido | Agente efetivo | ID interno | Sessao real | Dispatch | ACK | Resultado/gate/complete |
|---|---|---|---|---|---|---|---|---|
| 1 | gate_zero | orquestrador | orquestrador | `ses_F-999_gate_zero_0` | `ses_dbdd23084ffeHS1yduy0DfC5Gz` | 14:50:26 | 14:51:07 | complete 14:52:35 (gate rc=0) |
| 2 | rea | rea | orquestrador | `ses_F-999_rea_0` | `ses_dbdd03811ffepggEluSwPDVDQ1` | 14:52:35 | 14:53:14 | complete 14:53:43 (gate rc=0) |
| 3 | ghidra | ghidra | orquestrador | `ses_F-999_ghidra_0` | `ses_dbdcf2c0bffepSj2M70nORdG86` | 14:53:43 | 14:54:22 | complete 14:54:50 (gate rc=0) |
| 4a | comportamento | comportamento | orquestrador | `ses_F-999_comportamento_0` | `ses_dbdce2880ffeBCjB2hjOq2guyl` | 14:54:50 | 14:55:30 | **timeout** 15:00:31 (sem complete) |
| 4b | comportamento (retry) | comportamento | orquestrador | `ses_F-999_comportamento_1` | `ses_dbdc8f4b4ffegvLtILKZQuFrIE` | 15:00:31 | 15:01:11 | complete 15:01:40 (gate rc=0) |
| 5 | documentacao | documentacao | orquestrador | `ses_F-999_documentacao_0` | `ses_dbdc7e78effeqJyl5ydXLaH6uk` | 15:01:40 | 15:02:21 | complete 15:04:55 (gate rc=0) |
| 6 | arquitetura | arquitetura | orquestrador | `ses_F-999_arquitetura_0` | `ses_dbdc4eafcffe6GUQ5jGJAa123k` | 15:04:55 | 15:05:34 | complete 15:09:14 (gate rc=0) |
| 7 | implementacao | implementacao | orquestrador | `ses_F-999_implementacao_0` | `ses_dbdc0f6faffeYQw09APka57DM3` | 15:09:14 | 15:09:55 | complete 15:14:54 (gate rc=0) |
| 8 | testes | testes | orquestrador | `ses_F-999_testes_0` | `ses_dbdbbc6ccffe3XKeEnO6AIKbon` | 15:14:54 | 15:15:40 | complete 15:17:45 (gate rc=0) |
| 9 | auditor | auditor | orquestrador | `ses_F-999_auditor_0` | `ses_dbdb92dc6ffeAh8tkf11fdSOGn` | 15:17:45 | 15:18:31 | **sem resultado** (killed 15:20:26) |
| 10 | conclusao | orquestrador | — | — | — | — | — | **nao iniciado** |

### 3.1 Achado critico: subagentes nao foram realmente iniciados

O banco do OpenCode registra, para **todas as 9 sessoes abertas**, `agent=orquestrador` e
`mode=orquestrador` (modelo `9router/Evanei_Combo2`). O CLI nao inicia agentes `mode: subagent`
via `opencode run --agent <nome>`; ele faz fallback para o agente primario/default:

```text
agent "<subagente>" is a subagent, not a primary agent. Falling back to default agent
```

Consequencia: `rea`, `ghidra`, `comportamento`, `documentacao`, `arquitetura`, `implementacao`,
`testes` e `auditor` **nao executaram como seus agentes especializados** nesta validacao.
O `STAGE_TO_AGENT` do pipeline monta o nome correto, mas o CLI entrega a sessao ao orquestrador.
Isso nao e defeito do contrato de sessao; e uma limitacao real da forma de invocacao dos subagentes.

## 4. Timeout, retry e encerramento

- **Timeout de agente (300s)**: `comportamento` tentativa 1 excedeu 300s e foi encerrada;
  o motor classificou `timeout`, fez retry (tentativa 2) e a tentativa 2 concluiu em ~66s.
- **Encerramento externo**: o bash do `/auto` matou o executor aos 30 min, durante o `auditor`.
  O estado permaneceu `acknowledged` (nao terminal, nao `completed`), como esperado para interrupcao.
- **Recuperacao de falha externa**: NAO VALIDADA. Conforme a restricao da missao, apos a falha
  a execucao foi interrompida; nao foi iniciada sequencia de correcoes nem `--resume`.
- **Gate prematuro**: o `auditor` nao teve gate executado porque nao houve resultado; o motor nao
  avancou para `conclusao`. Isso confirma que o gate nao roda antes do resultado.
- **Gate apos resultado**: nos estagios 1-8 o `complete` ocorreu somente apos o heartbeat e o
  gate rc=0 (em `auto_pipeline.py`, `cmd_complete` esta no unico ramo `if rc_gate == 0`).

## 5. Avaliacao do `task_prompt`

O prompt atual e nao-interativo e limitado:

```text
Execute a etapa '<stage>' da feature F-999 ...
- Nao faca perguntas, nao peca confirmacao e nao aguarde entrada do usuario.
- Nao reexecute o autopiloto e nao rode gate.py.
- Execute o trabalho da etapa conforme a spec/ADR aplicavel e encerre.
Ao terminar, responda apenas: STAGE_OK
```

Observacoes:

- Nao houve loop infinito nem espera por entrada do usuario.
- Estagios 1-8 concluiram com o prompt minimo; o `comportamento` teve um timeout na tentativa 1
  e passou na tentativa 2.
- Como todas as sessoes rodaram como `orquestrador` (fallback), o trabalho executado foi o do
  agente coordenador, nao o do especialista. O prompt permite trabalho real, mas nao compensa
  o fallback de agente nem o custo de tempo resultante.
- O tempo total (~32 min) excedeu o limite operacional de 30 min do bash do `/auto`.

## 6. Gates e testes apos a execucao

- Gate sandbox F-999 (todas as etapas): rc=0 (validado antes da execucao).
- Gate sandbox F-777: rc=2 (HALT escopado).
- `gate.py --selftest`: 19/19 PASS.
- Regressao: 62 testes OK.
- `gate.py` do sandbox executado nos estagios 1-8 pelo motor; `auditor` sem gate por ausencia de
  resultado; `conclusao` nao executado.

## 7. Arquivos alterados

- Apenas este relatorio: `docs/reports/VALIDACAO_FINAL_10_ESTAGIOS_AUTO.md`.
- Nenhum arquivo de codigo do produto, UI, agentes, modelo ou configuracao global foi alterado.
- Sandbox `H:/Desktop/ArtPlus-10Stages` permanece fora da producao.
- Nenhum commit/push nesta missao.

## 8. Integridade da producao

- HEAD de producao: `2ff736d` (inalterado).
- `git status` de producao limpo antes da criacao deste relatorio.
- `logs/auto/pipeline-engine-state.json` de producao com mtime `04/12/2026 08:11:27` (nao tocado).
- Nenhuma feature real executada; nenhuma configuracao global alterada.

## 9. Veredito

**NAO APROVADO / NAO VALIDADO INTEGRALMENTE.**

- 8 de 10 estagios concluidos (gate_zero, rea, ghidra, comportamento com retry,
  documentacao, arquitetura, implementacao, testes).
- 9o estagio (`auditor`) iniciado, com ACK e sessao real, mas **sem resultado/gate**.
- 10o estagio (`conclusao`) **nao iniciado**.
- Causa imediata: o bash do `/auto` encerrou o executor ao atingir 30 min; o executor foi morto
  durante o `auditor`.
- Causa contribuinte: todas as sessoes rodaram como `orquestrador` (fallback de subagente),
  tornando os estagios mais lentos e nao exercitando os agentes especializados.
- Nao foi iniciada correcao automatica apos a falha, conforme a restricao da missao.

### Pendencias para uma proxima validacao (nao implementadas)

1. Executar o executor de forma destacada/background e acompanhar por polling, ou elevar o
   timeout do bash do `/auto` para alem do pior caso observado (>32 min).
2. Resolver a invocacao dos subagentes (`mode: subagent`) para que `rea`, `ghidra`,
   `comportamento`, `documentacao`, `arquitetura`, `implementacao`, `testes` e `auditor`
   realmente executem como especialistas, em vez de fallback para o orquestrador.
3. Investigar o timeout de 300s na primeira tentativa de `comportamento` (a segunda passou).
4. Registrar `real_session_id` por etapa no historico do motor (hoje o historico guarda apenas o
   ID interno; a associacao por etapa foi recuperada do banco do OpenCode).
5. Limpar `gate_command` residual de uma tentativa que falhou por timeout apos o retry concluir
   (hoje o campo permanece apontando para `gate.py --stage comportamento`).
