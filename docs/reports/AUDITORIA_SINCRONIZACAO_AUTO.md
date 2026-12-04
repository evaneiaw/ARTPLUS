# Relatório de Auditoria e Sincronização — /auto

**Data:** 2026-12-04 01:01:22 -03:00  
**Branch local:** master  
**HEAD local:** 60f8b7706b959669597b1476434e13ffcfce449a  
**origin/master:** 60f8b7706b959669597b1476434e13ffcfce449a (sincronizado após `git fetch`)  
**Árvore de trabalho:** limpa antes das correções; modificações locais pendentes após correções (sem commit/push, conforme restrição).

## 1. Escopo auditado

Arquivos verificados:
- `scripts/preflight.py`
- `scripts/pipeline_engine.py`
- `scripts/auto_pipeline.py`
- `scripts/pipeline_status.py`
- `tests/regression/test_auto_pipeline_integration.py`
- `docs/reports/VALIDACAO_END_TO_END_AUTO.md`

Comparação local vs GitHub: `git fetch origin master` + comparação de `HEAD`/`origin/master` e `git diff`/`git show --name-only HEAD -- <arquivos>`.

## 2. Estado local vs GitHub (antes das correções)

| Arquivo | HEAD local == origin/master | Contém correção esperada? | Observação |
|---|---:|---:|---|
| `scripts/preflight.py` | Sim | Não | Não aceitava `--root`; usava `CANON_ROOT` hardcoded e `cwd=os.getcwd()` no git. |
| `scripts/pipeline_engine.py` | Sim | Não | Não tinha `PIPELINE_STAGE_TO_GATE_STAGE`, `gate_stage_for_pipeline_stage`, `validate_stage_contract`. |
| `scripts/auto_pipeline.py` | Sim | Parcial | Tinha motor/retry/block, mas `validate_preflight` não passava `--root`; `run_gate` não recebia root nem mapeava stage. |
| `scripts/pipeline_status.py` | Sim | N/A | Sem divergência funcional relacionada à missão. |
| `tests/regression/test_auto_pipeline_integration.py` | Sim | Parcial | Cobria orquestração com stub; não cobria contrato de mapeamento `--root`/stage real. |
| `docs/reports/VALIDACAO_END_TO_END_AUTO.md` | Sim (arquivo no HEAD) | N/A | Relatório anterior existente; não prova correção de contrato stage/root. |

**Conclusão da auditoria de divergência:** não havia divergência de publicação entre local e GitHub (ambos em `60f8b77`). A divergência era entre **implementação relatada** em mensagens anteriores e **código efetivamente versionado/publicado**.

## 3. Verificação funcional (evidência)

### 3.1 `preflight.py` implementa `--root`
- **Antes:** `argparse` ausente; raiz fixa `H:/Desktop/ArtPlus`.
- **Depois:** aceita `--root` (default `H:/Desktop/ArtPlus`), executa git no `cwd` do root informado e procura `scripts/check_version.py` dentro do root informado.
- **Evidência:** `python scripts/preflight.py --root H:\Desktop\ArtPlus-Sandbox` => `FAIL (1/3 itens obrigatórios)` por falta de git no sandbox, mas a raiz/branch foram avaliadas contra o sandbox; `versão: PASS` (exit 0). Isso confirma que o `--root` é respeitado sem remover as verificações Git.

### 3.2 `pipeline_engine.py` contém mapeamento dos 10 stages
- **Confirmado:** `PIPELINE_STAGE_TO_GATE_STAGE` com 10 entradas; `GATE_STAGES` com 6 valores; `gate_stage_for_pipeline_stage()`; `validate_stage_contract()`.
- **Evidência:**
  - `validate_stage_contract()` => `(True, [])`
  - Mapeamento: `gate_zero/rea/ghidra/comportamento -> evidence`, `documentacao -> spec`, `arquitetura -> adr`, `implementacao -> code`, `testes -> test`, `auditor/conclusao -> audit`.

### 3.3 `auto_pipeline.py` transmite raiz configurada ao pré-voo
- **Confirmado:** `validate_preflight(root)` chama `[sys.executable, script, "--root", str(root)]` com `cwd=str(root)`.

### 3.4 Gate executado na mesma raiz do pipeline
- **Confirmado:** `run_gate(feature, stage, root=None)` resolve `root = root or Path(__file__).parents[1]`, usa `gate = root / "scripts" / "gate.py"` e `cwd=str(root)`. `run()` chama `run_gate(..., root=root)`.

### 3.5 Stage interno convertido corretamente antes da chamada ao gate
- **Confirmado:** `run_gate` traduz via `pipeline_engine.gate_stage_for_pipeline_stage` antes de montar o comando. `gate.py` também normaliza stages de pipeline após `parse_args` (defesa em profundidade).

### 3.6 `real_session_id` capturado de evento real do OpenCode
- **Código:** `auto_pipeline.py` lê `result.get("session_id")` do retorno do adapter e grava `real_session_id` no estado.
- **Teste real do adapter:** `python -m unittest tests.integration.test_opencode_real_adapter` => `Ran 1 test in 15.646s OK`. Observação: neste ambiente/execução, o adaptador reportou `Real session_id: None`, `Total de eventos capturados: 0`, `exit_code=0`. Isso prova que o adaptador executa e termina limpo, mas **não prova captura de `real_session_id` de um evento real** nesta execução específica.

### 3.7 Retry e bloqueio registrados corretamente
- **Confirmado por testes:** `test_pipeline_stabilization` + `test_auto_pipeline_integration` cobrem retry, block, watchdog, isolamento de sessão e transições. Todos passaram (24/24).

## 4. Correções aplicadas (local, não commitadas)

1. `scripts/preflight.py`
   - Adicionado `--root` (default canônico preservado).
   - Git executado com `cwd=root_dir`.
   - `check_version.py` resolvido dentro do root informado.

2. `scripts/pipeline_engine.py`
   - Adicionado `PIPELINE_STAGE_TO_GATE_STAGE` (10 estágios).
   - Adicionado `GATE_STAGES`, `gate_stage_for_pipeline_stage`, `validate_stage_contract`.

3. `scripts/auto_pipeline.py`
   - `validate_preflight` passa `--root`.
   - `run_gate` aceita `root`, mapeia stage pipeline->gate, executa gate no root.
   - Chamada de `run_gate` em `run()` passa `root=root`.
   - Compatibilidade com dublês antigos de teste (`TypeError` fallback para assinatura antiga).

4. `scripts/gate.py`
   - Adicionado `_PIPELINE_TO_GATE` e `GATE_STAGE_CHOICES`.
   - `--stage` aceita estágios do pipeline e normaliza para estágio do gate.

## 5. Testes executados

| Comando | Resultado | Observação |
|---|---:|---|
| `python -m py_compile scripts/gate.py scripts/pipeline_engine.py scripts/preflight.py scripts/auto_pipeline.py` | PASS | Compilação sintática. |
| `python -m unittest tests.regression.test_auto_pipeline_integration` | PASS | 8 testes, OK. |
| `python -m unittest tests.regression.test_pipeline_stabilization tests.regression.test_auto_pipeline_integration` | PASS | 24 testes, OK (1.108s). |
| `python -m unittest tests.integration.test_opencode_real_adapter` | PASS | 1 teste, OK (15.646s); sem `real_session_id` capturado nesta execução. |
| `python scripts/preflight.py --root H:\Desktop\ArtPlus-Sandbox` | FAIL (esperado) | Sandbox sem `.git`; confirma que `--root` é respeitado e verificações Git não foram removidas. |
| `python -c "from scripts.pipeline_engine import validate_stage_contract, gate_stage_for_pipeline_stage; print(validate_stage_contract()); print(gate_stage_for_pipeline_stage('gate_zero'))"` | PASS | `(True, [])`, `evidence`. |

## 6. Validação de raiz do gate

- **Mecanismo:** `auto_pipeline.run_gate` calcula `gate = root / "scripts" / "gate.py"` e executa com `cwd=str(root)`. `gate.py` resolve `REPO` a partir do próprio arquivo (`os.path.dirname(os.path.dirname(os.path.abspath(__file__)))`), portanto, ao executar a cópia do gate dentro do sandbox, a raiz efetiva é o sandbox.
- **Status:** validado por inspeção de código + execução de regressões. **Não foi executado** um ciclo end-to-end `/auto` em sandbox com gate real aprovando/reprovando por falta de sandbox git+fixtures completas dentro das restrições desta auditoria.

## 7. Pendências reais

1. **`real_session_id` não observado em execução real do adaptador nesta auditoria** (evento não capturado / 0 eventos). O mecanismo de captura existe no código, mas falta evidência positiva de captura em um run real com evento de sessão.
2. **Sem execução real do slash-command `/auto` end-to-end** nesta missão. Portanto, **não declarar `/auto` end-to-end aprovado**.
3. **Alterações locais não commitadas** (correções aplicadas no working tree). Não fiz commit/push por restrição explícita.
4. **Sandbox de validação end-to-end** requer git inicializado e fixtures/evidências compatíveis com gate real; não montado/executado aqui para não violar restrições.

## 8. Veredito

- **Auditoria de sincronização:** APROVADA (local e GitHub estavam sincronizados no mesmo HEAD; divergência era de implementação, não de publicação).
- **Correções de contrato (--root, mapeamento de stages, root do gate, normalização):** APLICADAS LOCALMENTE, com regressões 24/24 PASS.
- **End-to-end `/auto` real:** **NÃO APROVADO / NÃO EXECUTADO** nesta auditoria.

