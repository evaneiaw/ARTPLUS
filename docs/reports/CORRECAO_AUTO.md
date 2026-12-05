# Correção do comando /auto — relatório final

**Data:** 2026-12-05  
**Referência:** ArtPro+ v24.03.10017 (`docs/agents/REFERENCE_VERSION.md`)  
**Escopo:** `scripts/opencode_adapter.py`, `scripts/pipeline_engine.py`,
`scripts/auto_pipeline.py`, `.opencode/commands/auto.md`, `tests/regression/`.  
**Fora de escopo (não alterado):** `src/`, `src/ui/`, features F-###, F-021, BLO-001.

---

## 1. Defeitos reais corrigidos

### 1.1 Adapter OpenCode (`scripts/opencode_adapter.py`)

| Defeito | Correção |
|---|---|
| `finish=None` podia ser interpretado como sucesso (`finish not in (None,"stop")`) | Passou a exigir `finish == "stop"` (`has_error = finish != "stop" ...`) |
| Resposta vazia podia ser sucesso | `detect_failure` exige evidência de execução (evento ou texto não vazio); `run_agent_api` marca `has_error` quando o texto final é vazio |
| `classify_error` podia devolver `None` mesmo com `has_error=True` | Agora classifica `has_error`, `finish != "stop"` e resposta vazia como `mcp_error`; `session_lost` continua para ausência de sessão real |
| Exit 0 sem conclusão real | Continua barrado por `session_lost` (sem `session_id`) e pela checagem de evidência |
| IDs internos como `--session` | Mantido o contrato já existente: só `resume_real_session_id` (`ses_...` real) vira `--session`; id interno nunca é enviado |

### 1.2 Motor do pipeline (`scripts/pipeline_engine.py`)

| Defeito | Correção |
|---|---|
| `cmd_block` sobrescrevia a causa real com `gate_failed` | Passou a preservar `error_class` anterior (ou receber `error_class` explícito); adiciona `block_id`/`block_reason` ao estado |
| Dispatch podia ocorrer sobre estado `needs_reconciliation`/`stale` | Guarda de dispatch ampliada para esses estados |
| Sem validação explícita da ordem dos 10 estágios | Adicionados `stage_index`, `next_stage_name` e `is_valid_stage_transition`; `auto_pipeline` valida a transição antes de avançar |
| Resultado do agente não era persistido | Estado ganhou `last_result`, preenchido em sucesso e falha |

### 1.3 Orquestração (`scripts/auto_pipeline.py`)

| Defeito | Correção |
|---|---|
| Falha de dispatch encerrava como `failed` sem retry/bloqueio | Agora passa por `_retry_or_block` (2 tentativas → bloqueio) |
| Bloqueio mascarava `timeout`/`session_lost`/`mcp_error` | `_retry_or_block` envia `error_class` real ao `cmd_block` |
| `--resume` recusava `failed` (retomada impossível) | `--resume` agora retoma `failed`/`needs_reconciliation`/`stale`/`dispatched`/`acknowledged`/`running`; recusa apenas `blocked` e `completed` |
| Etapa interrompida podia reiniciar do zero | `run(..., resume=True)` reabre a **etapa registrada**, preservando `attempt` e histórico |
| Avanço de etapa sem checar estado autoritativo | Antes do `complete`, confere que a etapa persistida é a corrente e que a transição é válida |
| `--next` processava só uma feature | Modo `--next` percorre features elegíveis, pula bloqueadas e segue para a próxima (limite `AUTO_MAX_FEATURES`, padrão 10) |
| `select_next_feature(exclude=...)` aceitava só um id | Aceita string ou conjunto de ids já tentados |

### 1.4 Comando (`/.opencode/commands/auto.md`)

- Documenta `failed` como retomável, `blocked` como não retomável automaticamente e o comportamento de continuar para a próxima feature elegível em `--next`.

---

## 2. Testes de regressão

### 2.1 Novos/atualizados

`tests/regression/test_auto_pipeline_comprehensive.py` — 17 testes cobrindo os 12 cenários obrigatórios (mais a seleção de próxima feature):

1. sessão real criada + agente iniciado;
2. sessão inexistente;
3. `finish=None` (com e sem sessão);
4. resposta vazia (sem e com sessão);
5. exit 0 sem conclusão;
6. timeout;
7. falha de especialista;
8. retomada de etapa interrompida (`failed` → resume);
9. bloqueio global, específico e `resume` não desbloqueando;
10. concorrência/lock (inclusive lock stale);
11. transições dos 10 estágios (sequência de dispatch == `STAGES`);
12. recuperação após reinício (estado `running` no disco → novo processo retoma);
13. seleção de próxima feature elegível (pula bloqueada e já tentadas, sem repetir).

O duble **delega `detect_failure`/`classify_error` para o `OpenCodeAdapter` real**, para não testar uma reimplementação da regra.

Testes adicionados aos arquivos existentes:
- `test_opencode_adapter_classification.py`: `finish=None`, resposta vazia, `finish != stop`.
- `test_pipeline_stabilization.py`: bloqueio preserva `error_class`, `error_class` explícito, contrato dos 10 estágios.

### 2.2 Resultados reproduzíveis

```powershell
cd H:\Desktop\ArtPlus
python tests/regression/test_auto_pipeline_comprehensive.py
# Ran 17 tests ... OK   EXIT=0

python tests/regression/test_opencode_adapter_classification.py
# Ran 16 tests ... OK   EXIT=0

python tests/regression/test_pipeline_stabilization.py
# Ran 19 tests ... OK   EXIT=0
```

Suíte de regressão completa:

```powershell
Get-ChildItem tests/regression -Filter *.py | ForEach-Object {
  python $_.FullName *> $null
  "$($_.Name) -> EXIT=$LASTEXITCODE"
}
```

Saída observada (todos `EXIT=0`):

```
test_adapter_pipeline_session_contract.py -> EXIT=0
test_auto_pipeline_comprehensive.py -> EXIT=0
test_auto_pipeline_integration.py -> EXIT=0
test_halt_semantics.py -> EXIT=0
test_no_per_agent_model.py -> EXIT=0
test_opencode_adapter_classification.py -> EXIT=0
test_pipeline_stabilization.py -> EXIT=0
test_pipeline_stage_contract.py -> EXIT=0
```

Compilação dos arquivos alterados:

```powershell
python -m py_compile scripts/opencode_adapter.py scripts/pipeline_engine.py scripts/auto_pipeline.py
# COMPILE_EXIT=0
```

---

## 3. Validação integrada dos 10 estágios (sandbox)

O teste `test_11_transicoes_dos_dez_estagios` executa o pipeline completo em diretório temporário e verifica que a sequência de dispatches é exatamente:

```
gate_zero → rea → ghidra → comportamento → documentacao
→ arquitetura → implementacao → testes → auditor → conclusao
```

Critérios comprovados no teste:

- despacho e ACK com sessão real simulada (`ses_real_opencode_123`);
- agente por estágio correto (`STAGE_TO_AGENT`);
- gate rc=0 exigido para avançar; rc=1 → retry → bloqueio; rc=2 → bloqueio imediato;
- resultado e sessão real persistidos no estado;
- conclusão somente após o último gate aprovado (`stage=None`, `status=completed`);
- retomada após `failed` e após reinício em `running` sem repetir etapas já aprovadas.

Nenhuma feature real foi executada; tudo ocorreu em `tempfile.TemporaryDirectory()`.

---

## 4. Limites do que foi validado (transparência)

| Item | Situação |
|---|---|
| Disparo real ao CLI/subagentes OpenCode | **Não executado** nesta validação (sandbox com duble), conforme §4 da missão. Smoke real depende de provider/rede e não foi feito. |
| Preflight/HALT no caminho `main()` | Validação unitária de HALT existe (`test_halt_semantics.py`); o `main()` completo não foi disparado para não tocar no estado real. |
| `--next` multi-feature ao vivo | Lógica implementada e seleção testável; não percorreu features reais (proibido pela missão). |
| Timeout real de provider/API | Exercitado por simulação (`timed_out=True`); não houve espera real de 30 min. |
| `git` | Nenhum commit/push/reset/clean executado. |

---

## 5. Nota de estado do repositório

Este agente **não executou** `git commit`, `push`, `reset` ou `clean`. Durante a
sessão apareceu no repositório o commit `a6960b5` ("chore: publish complete ArtPlus
project"), que já contém as alterações de `scripts/` e `tests/`; ele foi preservado
(nenhum histórico foi reescrito). Também foi observado um arquivo staged por outra
sessão (`docs/reports/RELATORIO_MISSAO_016_INTEGRACAO_OPENBOT_OPENCODE.md`), que
**não** foi criado nem alterado por este trabalho. Ambos foram preservados.

## 6. Arquivos alterados

```
scripts/opencode_adapter.py
scripts/pipeline_engine.py
scripts/auto_pipeline.py
.opencode/commands/auto.md
tests/regression/test_auto_pipeline_comprehensive.py
tests/regression/test_opencode_adapter_classification.py
tests/regression/test_pipeline_stabilization.py
docs/reports/CORRECAO_AUTO.md
```

## 7. Conclusão

Os 12 cenários exigidos passam com a lógica de produção (não com regras duplicadas no teste).
O pipeline integrado de 10 estágios foi exercitado em sandbox, incluindo retomada após falha
injetada e recuperação após reinício. O que ainda falta é apenas o **smoke real contra o
OpenCode/CLI e uma feature real**, que a própria missão proíbe executar nesta validação.
