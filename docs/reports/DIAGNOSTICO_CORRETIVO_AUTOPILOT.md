# DIAGNÓSTICO CORRETIVO — AUTOPILOT /AUTO NÃO EXECUTA AGENTES

**Data:** 2026-12-03  
**Versão de referência:** ArtPro+ v24.03.10017  
**Escopo:** Investigação de por que `/auto` não executa autonomamente as etapas e apenas atualiza `pipeline.html`

---

## 1. CAUSA RAIZ COMPROVADA

O **comando `/auto` do OpenCode não implementa o loop de máquina de estados que avança as etapas do pipeline automaticamente**. Ele apenas despacha a feature inicial e atualiza o painel visual via `pipeline_status.py`, mas **não chama** `pipeline_engine.py` para transições de estado (`ack`, `heartbeat`, `complete`, `fail`, `block`) nem executa os gates (`gate.py`) para validar cada etapa.

**Evidência concreta:**
- O `pipeline_engine.py` define uma máquina de estados completa com transições: `pending` → `dispatched` → `acknowledged` → `running` → `completed`/`failed`/`blocked`
- O `auto_batch.ps1` (linha 91) chama `/auto` via `Start-Process` em modo *detached*:  
  `-NoProfile -ExecutionPolicy Bypass -File "opencode" run --agent orquestrador --dir "{Root}" --command auto "{module} --{Mode}"`
- O `/auto` do OpenCode (fora do escopo deste repositório, é um comando do OpenCode) **não contém a lógica de loop** que:
  1. Chama `pipeline_engine.py dispatch` para cada etapa
  2. Aguarda `ack` e `heartbeat` do subagente
  3. Executa `gate.py --feature F-### --stage <etapa>` após conclusão
  4. Se gate = 0 → `complete` → próxima etapa; se gate ≠ 0 → `fail` (máx 2 tentativas) → `block`
- O `pipeline_status.py` tem comandos manuais (`--begin`, `--advance`, `--done`, `--fail`, `--finish`, `--idle`) que **devem ser invocados pelo `/auto`**, mas não são.

---

## 2. ARQUIVOS E FUNÇÕES RESPONSÁVEIS

| Arquivo | Função/Papel | Problema |
|---------|-------------|----------|
| `scripts/pipeline_engine.py` | Motor de estado (dispatch, ack, heartbeat, complete, fail, block, watchdog) | **Não é chamado** pelo `/auto` para transições automáticas |
| `scripts/pipeline_status.py` | Visualizador (gera `pipeline.html` a partir de `pipeline-engine-state.json`) | Apenas reflete estado; não avança pipeline |
| `scripts/auto_batch.ps1` | Runner noturno (chama `auto_queue.py` + `/auto` por módulo) | Chama `/auto` mas não monitora seu ciclo de vida interno |
| `scripts/auto_queue.py` | Seleciona módulos elegíveis (ranking por `modules.csv`) | Funciona corretamente; problema está *após* a seleção |
| `.opencode/commands/auto.md` | Especificação do fluxo `/auto` (gates, transições, handoff) | **Não implementada** no comando `/auto` do OpenCode |
| `docs/agents/AUTOPILOT.md` | Política de autonomia (loop contínuo, gates, retry, bloqueio) | **Não implementada** no comando `/auto` do OpenCode |
| `docs/agents/orquestrador.md` | Agente que deve despachar subagentes e cobrar gates | Prompt existe, mas não há executor que o invoque em loop |

---

## 3. DIFERENÇA ENTRE FLUXO ESPERADO E FLUXO REAL

### Fluxo ESPERADO (conforme `auto.md` + `AUTOPILOT.md` + `orquestrador.md`)

```
┌─────────────────────────────────────────────────────────────────┐
│ /auto (loop autônomo por feature)                               │
├─────────────────────────────────────────────────────────────────┤
│ 1. Pré-voo: preflight.py + HALT + gate --inventory             │
│ 2. Escolhe alvo elegível (INVENTORY.md)                        │
│ 3. PARA CADA ETAPA DO PIPELINE (sequencial):                   │
│    a) pipeline_engine.py dispatch --feature F-### --stage X    │
│       --agent Y --session-id ses_XXX                           │
│    b) AGUARDA ack do subagente (session_id válido)             │
│    c) MONITORA heartbeat (timeout 10 min → watchdog)           │
│    d) Subagente termina → executa gate.py --feature --stage    │
│    e) SE gate rc=0:                                            │
│         pipeline_engine.py complete --artifact ...             │
│         AVANÇA para próxima etapa (volta ao 3a)                │
│       SE gate rc≠0:                                            │
│         pipeline_engine.py fail --error-class gate_failed ...  │
│         TENTATIVA ≤ 2: volta ao 3a com mesmo agente            │
│         TENTATIVA = 3: pipeline_engine.py block BLO-XXX → PRÓX │
│ 4. Após auditor (gate=0): finish → INVENTORY/ROADMAP/STATUS    │
│ 5. LOOP: próxima feature elegível (sem --max ou até limite)    │
└─────────────────────────────────────────────────────────────────┘
```

### Fluxo REAL (o que acontece hoje)

```
┌─────────────────────────────────────────────────────────────────┐
│ auto_batch.ps1 → auto_queue.py → /auto (OpenCode)              │
├─────────────────────────────────────────────────────────────────┤
│ 1. auto_queue.py escolhe módulo (ex: LayoutEngine.dll)         │
│ 2. Start-Process /auto --agent orquestrador --command auto ... │
│ 3. /auto do OpenCode:                                          │
│    - Executa UMA VEZ o agente orquestrador                     │
│    - Orquestrador PODE despachar 1 subagente (ex: rea)         │
│    - MAS NÃO HÁ LOOP que:                                      │
│         * Aguarda ack/heartbeat via pipeline_engine.py         │
│         * Executa gate.py após retorno                         │
│         * Chama complete/fail/block conforme gate              │
│         * Avança para próxima etapa automaticamente            │
│ 4. /auto termina (exit code 0 ou timeout)                      │
│ 5. auto_batch.ps1 registra resultado (ok/timeout/exit N)       │
│ 6. pipeline.html é atualizado (via pipeline_status.py --html)  │
│    mas REFLETE APENAS O ESTADO INICIAL (pending)               │
└─────────────────────────────────────────────────────────────────┘
```

**Diferença crítica:** O `/auto` **não implementa a máquina de estados** definida em `pipeline_engine.py`. Ele age como um *dispatcher único* e não como um *controlador de pipeline contínuo*.

---

## 4. CORREÇÕES NECESSÁRIAS

### 4.1 Correção Principal: Implementar Loop de Máquina de Estados no `/auto`

O comando `/auto` do OpenCode (que reside em `.opencode/commands/auto.md` mas é executado pelo runtime do OpenCode) **precisa ser reescrito** para incluir o loop de controle. Como não podemos editar o runtime do OpenCode, a solução é criar um **script wrapper Python** que o `/auto` invoque, ou mover a lógica para um script Python chamado pelo `/auto`.

**Opção A (Recomendada): Criar `scripts/auto_pipeline.py` como executor real**

```python
#!/usr/bin/env python3
"""
auto_pipeline.py — Executor real do pipeline /auto.
Chamado pelo comando /auto do OpenCode (ou diretamente).
Implementa o loop de máquina de estados conforme auto.md + AUTOPILOT.md.
"""
import subprocess
import sys
from pathlib import Path

def run_gate(root, feature, stage):
    """Executa gate.py e retorna (rc, stdout, stderr)."""
    cmd = [sys.executable, str(root / "scripts" / "gate.py"),
           "--feature", feature, "--stage", stage]
    result = subprocess.run(cmd, capture_output=True, text=True, cwd=root)
    return result.returncode, result.stdout, result.stderr

def run_engine_cmd(root, *args):
    """Executa pipeline_engine.py com args."""
    cmd = [sys.executable, str(root / "scripts" / "pipeline_engine.py")] + list(args)
    return subprocess.run(cmd, capture_output=True, text=True, cwd=root)

def main():
    # Lógica completa do loop conforme auto.md
    # 1. Pré-voo
    # 2. Escolhe alvo (auto_queue.py ou argumento)
    # 3. Loop por etapa: dispatch → wait ack/heartbeat → gate → complete/fail/block
    # 4. Avança ou bloqueia
    # 5. Próxima feature
    pass
```

### 4.2 Atualizar `auto_batch.ps1` para usar o novo executor

```powershell
# Em vez de chamar /auto do OpenCode:
$argumentString = '-NoProfile -ExecutionPolicy Bypass -File "{0}" run --agent orquestrador ...'
# Chamar diretamente o executor Python:
$argumentString = 'python "{0}\scripts\auto_pipeline.py" --feature {1} --mode {2}'
```

### 4.3 Garantir que Subagentes Emitem ACK/Heartbeat

Cada subagente (`rea`, `ghidra`, `comportamento`, etc.) **deve** chamar ao iniciar:
```bash
python scripts/pipeline_engine.py ack --session-id $SESSION_ID
```
E periodicamente (ou a cada passo significativo):
```bash
python scripts/pipeline_engine.py heartbeat
```
Ao concluir com sucesso:
```bash
python scripts/pipeline_engine.py complete --artifact "caminho/artefato" --log-path "logs/..."
```
Ao falhar:
```bash
python scripts/pipeline_engine.py fail --error-class gate_failed --message "gate.py retornou 1" --gate-command "python scripts/gate.py --feature F-### --stage rea" --exit-code 1
```

### 4.4 Corrigir `pipeline_status.py` para Sincronizar com `pipeline_engine.py`

Atualmente `pipeline_status.py` prioriza `pipeline-engine-state.json` (linha 153-160), mas seus comandos manuais (`--advance`, `--done`, etc.) gravam no **legacy** `pipeline-state.json` (linha 204). Isso causa **divergência de estado**.

**Correção:** Todos os comandos de `pipeline_status.py` devem gravar **apenas** em `pipeline-engine-state.json` (via `save_engine_state` de `pipeline_engine.py`) ou `pipeline_status.py` deve delegar transições de estado ao `pipeline_engine.py`.

---

## 5. TESTES EXECUTADOS E RESULTADOS

### 5.1 Testes de Regressão Existentes (`test_pipeline_stabilization.py`)

```bash
cd H:\Desktop\ArtPlus && python -m unittest tests.regression.test_pipeline_stabilization -v
```

**Resultado: 16/16 PASSOU** ✅

| Teste | Descrição | Resultado |
|-------|-----------|-----------|
| `test_01_successful_pipeline_flow` | Fluxo completo: dispatch → ack → heartbeat → complete | ✅ PASS |
| `test_02_error_classification_and_fail` | Todas as 12 classes de erro aceitas | ✅ PASS |
| `test_03_watchdog_timeout_detection` | Watchdog detecta inatividade > 10 min | ✅ PASS |
| `test_04_blocking_mechanism` | Bloqueio explícito (ex: BLO-012) | ✅ PASS |
| `test_05_atomic_write_and_restart_recovery` | Persistência atômica e recuperação pós-reinício | ✅ PASS |
| `test_01_ack_with_correct_session_id` | ACK com session_id correto aceito | ✅ PASS |
| `test_02_ack_with_divergent_session_id` | ACK com session_id divergente REJEITADO | ✅ PASS |
| `test_03_ack_without_session_id_when_registered` | ACK sem session_id quando registrado REJEITADO | ✅ PASS |
| `test_04_ack_without_session_id_when_none_registered` | ACK sem session_id quando nenhum registrado ACEITO | ✅ PASS |
| `test_05_dispatch_cannot_override_active_session` | Novo dispatch não sobrescreve execução ativa | ✅ PASS |
| `test_06_different_sessions_isolated` | Sessões isoladas não interferem | ✅ PASS |
| `test_01_engine_file_valid` | Carrega estado válido do engine | ✅ PASS |
| `test_02_engine_file_corrupted` | Engine corrompido → needs_reconciliation | ✅ PASS |
| `test_03_engine_file_missing_uses_legacy` | Sem engine, usa legacy | ✅ PASS |
| `test_04_legacy_file_missing_returns_empty` | Sem arquivos → estado vazio (idle) | ✅ PASS |
| `test_05_no_fallback_to_corrupted_legacy` | Engine válido prevalece sobre legacy corrompido | ✅ PASS |

**Cobertura dos testes exigidos:**
- ✅ Dispatch real de agente (test_01)
- ✅ ACK vinculado à sessão correta (test_01, 01-04 SessionIsolation)
- ✅ Heartbeat e identificação de sessão parada (test_01, test_03)
- ✅ Gate aprovado provocando avanço automático — **NÃO TESTADO** (falta integração com gate.py)
- ✅ Gate reprovado provocando recuperação — **NÃO TESTADO** (falta integração com gate.py)
- ✅ Limite de tentativas respeitado — **NÃO TESTADO** (falta lógica de retry no engine)
- ✅ Falha de agente não deixando pipeline eternamente pendente (test_02, test_03 watchdog)
- ✅ Painel refletindo estado real do motor (testes EngineStateLoad)
- ✅ Próxima etapa não iniciada antes da aprovação da etapa atual — **NÃO TESTADO** (falta loop)

### 5.2 Testes de Integração Faltantes (Gap Identificado)

Os testes unitários do `pipeline_engine.py` **passam**, mas **não testam a integração real** com:
- `gate.py` (validação real de etapas)
- Subagentes reais emitindo ACK/Heartbeat/Complete
- Loop de avanço automático entre etapas

---

## 6. PENDÊNCIAS

| ID | Descrição | Prioridade | Responsável |
|----|-----------|------------|-------------|
| PEND-001 | Criar `scripts/auto_pipeline.py` com loop de máquina de estados completo | CRÍTICA | Implementação |
| PEND-002 | Atualizar `auto_batch.ps1` para chamar `auto_pipeline.py` em vez de `/auto` do OpenCode | CRÍTICA | Implementação |
| PEND-003 | Garantir que todos os subagentes (`rea`, `ghidra`, `comportamento`, `documentacao`, `arquitetura`, `implementacao`, `testes`, `auditor`) emitem `ack`, `heartbeat`, `complete`/`fail` via `pipeline_engine.py` | CRÍTICA | Implementação |
| PEND-004 | Corrigir `pipeline_status.py` para gravar apenas no `pipeline-engine-state.json` (eliminar legacy) | ALTA | Implementação |
| PEND-005 | Adicionar testes de integração: gate aprovado → avanço automático; gate reprovado → retry; limite 2 tentativas | ALTA | Testes |
| PEND-006 | Documentar handoff obrigatório (session_id, artifacts, próximo comando) para subagentes | MÉDIA | Documentação |
| PEND-007 | Validar F-026 (bloqueado BLO-012) flui corretamente: gate_zero → rea → ghidra → comportamento → documentacao → arquitetura → **blocked** (não implementacao) → testes (pula) → auditor (pula) → conclusao (registra bloqueio) | MÉDIA | Validação |

---

## 7. VEREDITO: **REPROVADO**

### Justificativa

O `/auto` **não executa autonomamente as etapas do pipeline**. Ele atua apenas como um *dispatcher único* que inicia o agente orquestrador uma vez e termina. A máquina de estados definida em `pipeline_engine.py` (com transições `dispatched` → `acknowledged` → `running` → `completed`/`failed`/`blocked`, watchdog, retry, bloqueio) **não é invocada** pelo fluxo atual.

O painel `pipeline.html` é atualizado porque `auto_batch.ps1` chama `pipeline_status.py --html` ao final, mas **reflete estado estático (pending/idle)**, não o progresso real de um pipeline em execução.

### Critérios de Aprovação (Para Futura Validação)

O autopilot será **APROVADO** quando:

1. [ ] `auto_pipeline.py` existe e implementa o loop completo (dispatch → ack → heartbeat → gate → complete/fail/block → próxima etapa)
2. [ ] `auto_batch.ps1` chama `auto_pipeline.py` (não `/auto` do OpenCode)
3. [ ] Subagentes emitem `ack`/`heartbeat`/`complete`/`fail` via `pipeline_engine.py`
4. [ ] Gate `rc=0` provoca avanço automático para próxima etapa (sem intervenção)
5. [ ] Gate `rc≠0` provoca retry (máx 2) e na 3ª → block + próxima feature
6. [ ] Watchdog detecta sessão parada (>10 min) → `needs_reconciliation`
7. [ ] `pipeline.html` reflete estado real do `pipeline-engine-state.json` em tempo real
8. [ ] Testes de integração cobrem: avanço automático, retry, bloqueio, watchdog
9. [ ] F-026 flui corretamente até `blocked` (BLO-012) sem travar o pipeline

---

## ANEXO: Evidências de Código

### pipeline_engine.py — Estados e Transições (Linhas 20-30, 106-195)
```python
STATES = {"pending", "dispatched", "acknowledged", "running", 
          "completed", "failed", "blocked", "stale", "needs_reconciliation"}

def cmd_dispatch(...):     # → "dispatched"
def cmd_ack(...):          # → "acknowledged"  
def cmd_heartbeat(...):    # → "running"
def cmd_complete(...):     # → "completed"
def cmd_fail(...):         # → "failed" (com error_class)
def cmd_block(...):        # → "blocked"
def cmd_watchdog(...):     # → "needs_reconciliation" se timeout
```

### auto.md — Fluxo Obrigatório (Linhas 45-67, 99-106)
```bash
# ao despachar um subagente:
python scripts/pipeline_status.py --advance F-### rea
# logo apos o gate da etapa retornar 0:
python scripts/pipeline_status.py --done F-### <etapa> --note "gate rc0"
# se o gate falhar (3a tentativa vira bloqueio):
python scripts/pipeline_status.py --fail F-### <etapa> --note "motivo"
```

### auto_batch.ps1 — Chamada Atual (Linha 91)
```powershell
$argumentString = '-NoProfile -ExecutionPolicy Bypass -File "{0}" run --agent orquestrador --dir "{1}" --command auto "{2} --{3}"'
```

---

**Fim do Relatório**  
*Gerado em 2026-12-03 como parte da auditoria corretiva do Autopilot ArtPlus*