# /auto — Executor autônomo real do pipeline ArtPlus

## Escopo

O comando `/auto` inicia o executor central do pipeline (`scripts/auto_pipeline.py`), que executa o loop completo de máquina de estados: despacho, acompanhamento de sessão, gates automáticos, retry, bloqueio e avanço para a próxima etapa/feature. **Não é um dispatcher único** que apenas inicia o agente orquestrador uma vez.

## Sintaxe

```
/auto F-XXX              # executar a feature F-XXX
/auto --next             # selecionar e executar a próxima feature elegível
/auto --status           # consultar o estado real do motor /auto
/auto --resume           # recuperar execução comprovadamente recuperável
```

## Funcionamento

1. **Pré-voo**: executa `scripts/preflight.py` e verifica `HALT` via `gate.py --halt`.
2. **Seleção da feature**: se --feature for informado, usa-se; se --next, seleciona a próxima feature elegível (dependências OK, não bloqueada, estado comprovado). Se nenhum alvo ativo, inicia do estágio inicial.
3. **Loop de stages** (sequencial):
   - **Dispatch**: `pipeline_engine.py dispatch --feature F-XXX --stage ETAPA --agent ORQUESTRADOR --session-id SES_ID`.
   - **Iniciar agente**: o OpenCode agente (orquestrador) executa a stage designada via `opencode run --format json --dir ... --agent <agente> --command "<tarefa>"`. O adaptador captura eventos JSON e session ID.
   - **ACK e heartbeat**: confirmação real de sessão (`scripts/pipeline_engine.py ack --session-id ...` e `heartbeat`).
   - **Gate automático**: execução de `gate.py --feature F-XXX --stage ETAPA`. Saídas esperadas:
     - `rc=0`: gate aprovado → etapa completada.
     - `rc=1`: gate reprovado → tentativas (máx. 2) e, na 3ª → bloqueio da etapa.
     - `rc=2`: bloqueio imediato (sem retry) — indica HALT ou dependência não resolvida.
   - **Retry e bloqueio**: se a tentativa exceder o máximo (2 falhas), a etapa é registrada como `blocked` (BLO-xxx) e o ciclo prossegue para a próxima feature independente.
   - **Avanço**: após gate rc=0, avança para a próxima stage automaticamente. Quando todas as stages são concluídas, a feature é marcada como `completed`.
4. **Seleção da próxima feature**: ao término terminal (completed ou blocked), o loop seleciona a próxima feature elegível independentemente; features bloqueadas (BLO-XXX) são puladas.
5. **Atualização do painel**: ao final, `scripts/pipeline_status.py --html` gera o painel HTML com o estado verdadeiro derivado de `logs/auto/pipeline-engine-state.json` (a única fonte autoritativa).
6. **Checkpoint e relatórios**: ao encerrar, grava automaticamente no `docs/agents/CHECKPOINT.md` e `docs/phases/STATUS.md` o estado da execução.

## Regras inegociáveis (integrantes da missão)

1. Conclusão **exige** resultado válido **E** gate aprovado (rc=0).
2. Não avança automaticamente sem gate rc=0.
3. Máximo de **duas tentativas** por etapa; terceira falha → bloqueio.
4. Watchdog detecta sessão sem heartbeat (>10 min) → `needs_reconciliation`.
5. Estado corrompido resulta em `needs_reconciliation`; nunca fallback silencioso para o legado.
6. **Não usar** HTTP 200/204 como conclusão de agente.
7. **Não marcar** etapas como concluídas sem execução real e gate aprovado.
8. O painel HTML (`pipeline.html`) é **somente visualização**; não simula transições do motor.
9. `/auto` **não depende** de comandos manuais `--advance`, `--done` ou `--finish`; todas as transições são automáticas.
10. Cada subagente (`rea`, `ghidra`, `comportamento`, `documentacao`, `arquitetura`, `implementacao`, `testes`, `auditor`) **deve** registrar ACK vinculado à sessão real via `pipeline_engine.py ack`, heartbeat e complete/fail/block conforme fase da execução.

## Exemplos de uso

```bash
# Executar feature F-026 (layout engine) do início ao fim:
/auto F-026

# Selecionar e executar a próxima feature elegível (ignorando bloqueios):
/auto --next

# Consultar estado atual do motor:
/auto --status

# Retomar execução de feature que terminou em tentativa recuperável (estado block mas reabilitável):
/auto --resume
```

## Integração com auto_batch.ps1

O runner noturno foi atualizado para chamar o executor central em vez de apenas despachar `/auto` do OpenCode. Quando chamado com `-Feature F-XXX`, o script invoca `python scripts/auto_pipeline.py --feature F-XXX` e aguarda o estado terminal antes de registrar o resultado no relatório noturno.

## Implantação

Para ativar o novo comportamento, o executor `scripts/auto_pipeline.py` deve ser chamado (diretamente ou via `/auto`). O adaptador `scripts/opencode_adapter.py` ponteia ao OpenCode CLI real e garante que session IDs, ACKs e heartbeats sejam registrados corretamente. O painel `pipeline_status.py` reflete o estado real derivado do motor, eliminando a divergência entre `pipeline-engine-state.json` e o legado `pipeline-state.json`.
