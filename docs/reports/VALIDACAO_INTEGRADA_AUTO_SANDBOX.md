# VALIDACAO INTEGRADA DO /AUTO EM SANDBOX

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27 (`opencode-ai@1.2.27`)
Repositorio de producao: `H:/Desktop/ArtPlus` (branch `master`, HEAD `60f8b77`)
Sandbox: `H:/Desktop/ArtPlus-AutoSandbox-01` (novo, isolado, git proprio)

## 1. Ambiente e isolamento

- Sandbox criado do zero em `H:/Desktop/ArtPlus-AutoSandbox-01`, fora da raiz de producao.
- Copias reais de `scripts/{auto_pipeline,opencode_adapter,pipeline_engine,pipeline_status,gate,preflight,check_version}.py`,
  dos 9 agentes em `.opencode/agents/`, do comando `.opencode/commands/auto.md` e de `opencode.jsonc`.
- Fixtures sinteticas no sandbox:
  - `F-999`: feature de infraestrutura sintetica com todos os gates verdes (spec, ADR, evidencia, build, teste, auditoria).
  - `F-998`: feature sintetica sem artefatos (forca falha de gate).
  - `F-777`: feature sintetica usada apenas para HALT de escopo reduzido.
- Estado/logs isolados: `logs/auto/pipeline-engine-state.json` dentro do sandbox.
- `FEATURE_MATRIX.csv` do sandbox: `F-999`, `F-998`, `F-777` (IDs ficticios).
- Commit inicial feito **somente no repositorio descartavel do sandbox** (necessario para `preflight.py`: arvore git + branch `master`). Nenhum commit/push no repositorio de producao.
- Nenhuma feature real, nenhum `--next` de producao, nenhuma UI alterada.

## 2. Arquivos e componentes inspecionados

- `.opencode/commands/auto.md`
- `.opencode/agents/orquestrador.md`
- `scripts/auto_pipeline.py`
- `scripts/opencode_adapter.py`
- `scripts/pipeline_engine.py`
- `scripts/preflight.py`
- `scripts/gate.py`
- `scripts/check_version.py`
- `.opencode/agents/*.md` (9 agentes)

## 3. Testes diretos de preflight/gate no sandbox

Preflight:

```text
python scripts/preflight.py --root H:/Desktop/ArtPlus-AutoSandbox-01
PASS raiz / PASS branch master / PASS versao
RESULTADO: PASS (3/3)
```

Gate (`ARTPLUS_GATE_REPO=H:/Desktop/ArtPlus-AutoSandbox-01`):

| Feature/stage | rc | Resultado |
|---|---:|---|
| F-999 evidence | 0 | ok |
| F-999 spec | 0 | ok |
| F-999 adr | 0 | ok |
| F-999 code | 0 | ok |
| F-999 test | 0 | ok |
| F-999 audit | 0 | ok |
| F-998 evidence | 1 | reprovado (sem artefatos) |

`python scripts/gate.py --selftest` no sandbox: **19/19 PASS**.

## 4. Orquestrador como agente real (`primary`)

`opencode agent list` no sandbox confirma:

```text
orquestrador (primary)
arquitetura/auditor/comportamento/documentacao/ghidra/implementacao/rea/testes (subagent)
```

Execucao direta via o mesmo mecanismo do adapter (`opencode run --format json --dir <sandbox> --agent orquestrador`):

| Item | Valor |
|---|---|
| start_ok | true |
| real_session_id | `ses_dbe2a2b48ffeMlgGFkGzIQ7zH7` |
| wait_status | completed |
| exit_code | 0 |
| has_error | false |
| detected_failure | false |
| classified_error | null |
| resposta | `ORQUESTRADOR_OK` |

Modelo global: `C:/Users/Evanei/.config/opencode/opencode.json` define `model: 9router/Evanei_Combo2`.
Os 9 agentes do sandbox nao declaram `model:`/`provider:` (herdam o global).

## 5. Teste do comando `/auto` atraves do orquestrador

Invocacao: `opencode run --format json --dir <sandbox> --agent orquestrador --command auto F-998`.

Sequencia observada (4 tentativas, cada uma em sessao real):

1. **F-998 fora da matriz (formato de label)**: orquestrador normalizou, verificou a matriz, recusou executar e nao inventou spec/evidencia. Sessao `ses_dbe28fbb8ffesly6Zyji3PRijv`.
2. **F-998 com label nao exato**: mesma recusa. Sessao `ses_dbe25d125ffeAAKSoOWdIckXWH`.
3. **F-998 com ID exato na matriz, HALT.md presente**: orquestrador executou ferramentas mas **nao gerou estado do executor** (`logs/auto` sem state) e nao emitiu texto final. Sessao `ses_dbe20165cffe2Bf4GAnWzWiv5Z`, 7 tool calls, 0 textos.
4. **F-998 com ID exato, HALT.md ausente**: orquestrador **executou o executor real** (`python scripts/auto_pipeline.py --feature F-998`, workdir do sandbox). Sessao `ses_dbe1d40f2ffeHhj0S1XqiQOBy3`, 29 eventos, exit 0, sem erro no agente orquestrador.

### 5.1 O que a execucao integrada provou

- O orquestrador **coordenou** o fluxo e chamou o executor central real (nao simulacao).
- O executor executou preflight, HALT, dispatch, retry e block.
- O estado final foi registrado em `logs/auto/pipeline-engine-state.json`:

```json
{
  "feature": "F-998",
  "stage": "gate_zero",
  "status": "blocked",
  "attempt": 2,
  "real_session_id": null,
  "acknowledged_at": null,
  "gate_command": null,
  "error_class": "gate_failed",
  "error_message": "Bloqueio BLO-001: Etapa gate_zero bloqueada apos 2 tentativas: Nao foi possivel iniciar o agente orquestrador para F-998@gate_zero..."
}
```

- Histórico: `dispatch` (attempt 1) -> `fail` -> `dispatch` (attempt 2) -> `fail` -> `block`.
- ACK **nao** ocorreu (correto: nao houve sessao real confirmada).
- Gate **nao** foi executado prematuramente (correto: agente nao iniciou).
- Falha classificada como `mcp_error` e bloqueio apos 2 tentativas (politica de retry).

### 5.2 Defeito bloqueador encontrado no caminho integrado

O executor nunca consegue iniciar o agente real, pois `auto_pipeline.py` repassa ao adapter um
`session_id` **interno do pipeline** (`ses_F-998_gate_zero_0`), e o adapter o injeta como
`--session` no CLI do OpenCode. O CLI responde `Session not found`, encerra com **exit 0 e sem eventos JSON**:

```text
[opencode_adapter] erro: processo terminou antes de emitir sessionID (exit=0)
NotFoundError: Session not found: ses_fake_does_not_exist_0001
```

Reproducao controlada com o adapter real:

| Item | Valor |
|---|---|
| start_agent(..., session_id="ses_pipeline_synthetic_0001") | start_ok = false |
| real_session_id | null |
| exit_code | 0 |
| eventos JSON | 0 |
| classify_error | null (auto_pipeline cai no fallback `mcp_error`) |

Sem `session_id` (sessao nova), o mesmo agente inicia normalmente e retorna `ORQUESTRADOR_OK`.

**Conclusao:** o ciclo integrado chega a `blocked` corretamente, mas **nao executa nenhum agente**
dentro do executor. Logo, o caminho feliz do `/auto` (agente -> ACK -> gate -> completed) nao pode
ser validado end-to-end neste estado.

## 6. Validacao do motor de estados (componente real, isolada)

Executado no sandbox, sem agente, exercitando `pipeline_engine.py` e `gate.py` reais:

| Etapa | Comando | Resultado |
|---|---|---|
| Dispatch | `pipeline_engine.py dispatch --feature F-999 --stage conclusao ...` | rc 0, status `dispatched` |
| ACK com sessao divergente | `ack --session-id ses_WRONG` | rc 1, rejeitado, status segue `dispatched` |
| ACK correto | `ack --session-id ses_sbx_ack_1` | rc 0, status `acknowledged` |
| Heartbeat | `heartbeat` | rc 0, status `running` |
| Gate real (audit) | `gate.py --feature F-999 --stage audit` | rc 0, todos os gates ok |
| Conclusao | `complete` | rc 0, status `completed` |
| Guarda terminal | `auto_pipeline.py --feature F-999` | `ja terminal: completed`; nenhum dispatch novo |
| Watchdog | state `running` + heartbeat antigo | rc 1, status `needs_reconciliation`, `error_class=timeout` |
| Transicao de feature | state `blocked` F-998 -> `--feature F-999` | `novo estado inicializado para F-999` (nao ficou preso) |

Classificacao de erros (isolada, sem provedor):

| Cenario | Classe |
|---|---|
| HTTP 401 `User not found` | `auth_error` |
| `Model not found` | `model_unavailable` |
| timeout | `timeout` |
| exit != 0 sem evento | `mcp_error` |
| sucesso sem erro | `null` |

## 7. HALT de escopo reduzido

`docs/agents/HALT.md` do sandbox bloqueia apenas `F-777` (escopo reduzido, nao global).

| Verificacao | Resultado |
|---|---|
| `check_halt(root, "F-777")` | `False` (bloqueado) |
| `check_halt(root, "F-998")` | `True` (prossegue) |
| `check_halt(root, "F-999")` | `True` (prossegue) |
| `auto_pipeline.py --feature F-777` | rc 2, aborta antes de dispatch, nenhum estado criado |
| `select_next_feature(root)` | `F-998` (pula F-999 auditada e F-777 bloqueada) |

Nota de divergencia: `gate.py` trata **qualquer** `HALT.md` existente como HALT ativo
(`check_halt = os.path.exists`), enquanto `auto_pipeline.check_halt` trata escopo reduzido.
Isso explica a diferenca de comportamento observada na tentativa 3 do `/auto` (HALT presente) e
deve ser alinhado antes do uso em producao.

## 8. Falhas e retries testados

| Cenario | Resultado observado |
|---|---|
| Agente com falha de execucao (inicio sem sessao) | `mcp_error`, retry 1x, depois `blocked` |
| Erro de autenticacao 401 (isolado) | `auth_error` |
| Modelo indisponivel (isolado) | `model_unavailable` |
| Timeout (watchdog) | `needs_reconciliation` + `timeout` |
| ACK sem sessao real | nao executado; `acknowledged_at=null` na execucao integrada |
| ACK com sessao divergente | rc 1, rejeitado |
| Gate reprovado | F-998 evidence rc 1 |
| Retry permitido | 2 tentativas totais, 3a vira bloqueio |
| Estado terminal anterior | F-999 `completed` nao re-despacha |
| HALT de escopo reduzido | F-777 bloqueada; F-998/F-999 prosseguem |

## 9. Testes automatizados

Producao (`H:/Desktop/ArtPlus`):

```text
python -m unittest tests.regression.test_auto_pipeline_integration \
  tests.regression.test_pipeline_stage_contract \
  tests.regression.test_pipeline_stabilization \
  tests.regression.test_opencode_adapter_classification \
  tests.regression.test_no_per_agent_model \
  tests.regression.test_adapter_pipeline_session_contract
Ran 42 tests in 1.327s
OK (expected failures=1)
```

- 40 testes preexistentes passando.
- 2 testes novos em `tests/regression/test_adapter_pipeline_session_contract.py`:
  - `test_build_args_never_adds_session` — passa.
  - `test_internal_pipeline_session_is_not_resumed_as_opencode_session` — **expected failure** que documenta o defeito bloqueador do item 5.2. Quando o adapter for corrigido, o decorador `@expectedFailure` deve ser removido.

`gate.py --selftest` no sandbox: **19/19 PASS**.

## 10. Alteracoes realizadas

- `tests/regression/test_adapter_pipeline_session_contract.py` (novo teste de regressao do defeito).
- `docs/reports/VALIDACAO_INTEGRADA_AUTO_SANDBOX.md` (este relatorio).
- Nenhuma alteracao em codigo de produto (`scripts/`, `src/`, `.opencode/` de producao).
- Sandbox descartavel `H:/Desktop/ArtPlus-AutoSandbox-01` (fora da producao).

## 11. Integridade da producao

- `git status` de producao permanece com o mesmo conjunto de alteracoes locais preexistentes; o unico
  item novo e o teste de regressao acima e este relatorio.
- `logs/auto/pipeline-engine-state.json` de producao com mtime `04/12/2026 08:11:27` (anterior a esta missao), nao tocado.
- Nenhum commit/push no repositorio de producao.
- Nenhuma feature real executada; nenhuma UI alterada; nenhum modelo global alterado.

## 12. Pendencias e bloqueios

1. **[BLOQUEADOR] Session ID interno tratado como sessao OpenCode.** O adapter adiciona `--session`
   para o id interno do pipeline; o CLI falha com `Session not found` (exit 0, sem eventos) e o
   agente nunca inicia. Correcao necessaria (fora do escopo desta missao): nao passar `--session`
   para ids internos (ou criar flag explicita de retomada e so usa-la com sessao real).
2. **Classificacao do inicio sem sessao.** O caso `exit=0` sem eventos cai em `mcp_error` generico;
   `session_lost`/`real_session_missing` seria mais preciso.
3. **Divergencia de HALT** entre `gate.py` (qualquer HALT.md = ativo) e `auto_pipeline.check_halt`
   (escopo reduzido). Alinhar para o `/auto` nao ser barrado por HALT de escopo reduzido.
4. **`/auto` com HALT presente nao chegou ao executor** na tentativa 3; com HALT ausente chegou.
   Apos corrigir o item 3, revalidar o caminho com HALT de escopo reduzido.

## 13. Veredito final

| Criterio | Estado |
|---|---|
| Orquestrador executa como `primary` | VALIDADO |
| Sessoes reais confirmadas | VALIDADO (agente direto) |
| Ciclo completo coordenado pelo orquestrador | PARCIAL — o orquestrador executou o executor, mas o agente nunca inicia |
| ACK apos sessao real | VALIDADO no motor; nao ocorre sem sessao real (correto) |
| Heartbeat | VALIDADO no motor |
| Gate aplicavel | VALIDADO isoladamente (F-999 todas as stages rc 0; selftest 19/19) |
| Retries e bloqueio | VALIDADO (2 tentativas -> blocked) |
| Classificacao de falhas | VALIDADO (auth/model/timeout/mcp_error) |
| Isolamento de estado | VALIDADO (sandbox proprio; producao intocada) |
| Nenhuma feature real | VALIDADO |
| Testes automatizados | 42 OK (1 expected failure documentando o defeito) |

**VEREDITO: NAO APROVADO para retornar ao desenvolvimento real do ArtPlus.**

O motor de estados, o isolamento, o HALT escopado, o retry/block e a classificacao estao
comprovados. Porem, o caminho feliz do `/auto` esta bloqueado por um defeito real de integracao:
o `session_id` interno do pipeline e passado ao CLI OpenCode como `--session`, que responde
`Session not found` e impede o inicio de qualquer agente dentro do executor. Ate esse defeito ser
corrigido e o ciclo completo (agente -> ACK -> gate -> completed) ser revalidado em sandbox, o
`/auto` nao deve ser considerado pronto para producao.
