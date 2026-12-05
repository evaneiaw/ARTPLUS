---
description: Executa o autopiloto real de uma feature (executor central)
agent: orquestrador
---

Argumentos recebidos: $ARGUMENTS

Execute o autopiloto REAL via executor central. Não reproduza este documento; não simule.

1. Normalize os argumentos:
   - vazio / `--next` => `--next`
   - `--status` => `--status`
   - `--resume` => `--resume`
   - `F-XXX` (ou `f-xxx`) => `--feature F-XXX` (normalizar para maiúsculo)
   - se vier `F-XXX` inexistente no FEATURE_MATRIX.csv: informe claramente que a feature não está cadastrada e pare (não invente spec/evidência/implementação).

2. Inicie o executor central em background (não bloqueie o bash por 30 min):
   - `python scripts/auto_pipeline.py <args-normalizados> --detach`
   - O comando imprime o PID e os caminhos de log. Não inicie um segundo executor;
     o lock em `logs/auto/executor.lock` recusa execução duplicada.

3. Acompanhe por polling com chamadas curtas (não rode o executor de novo):
   - `python scripts/auto_pipeline.py --status`
   - Repita a cada ~30s até o status terminal:
     `completed` | `blocked` | `needs_reconciliation`.
   - `failed` é retomável: se o processo morreu em `failed`, use `--resume`.
   - `blocked` NÃO é retomado automaticamente (exige decisão do orquestrador/
     proprietário). Se uma feature bloquear no modo `--next`, o executor segue
     para a próxima feature elegível e registra o bloqueio.
   - Limite global de acompanhamento: 2 horas (240 ciclos). O timeout de cada
     estágio (`AGENT_TIMEOUT`) é responsabilidade do executor, não do polling.
   - Se o PID do `logs/auto/executor.pid` não estiver mais vivo e o status for
     `pending`/`dispatched`/`acknowledged`/`running`/`failed`/`needs_reconciliation`,
     rode uma única vez `python scripts/auto_pipeline.py --resume --detach`
     e volte ao polling. Não inicie outro executor sem esse `--resume`.

4. Ao terminar, reporte apenas o estado verdadeiro:
   - feature/etapa/status/attempt do `python scripts/auto_pipeline.py --status`
   - último gate/rc e motivo de bloqueio (se houver)
   - próximo passo objetivo

Regras: sem simulação; sem editar src/tests/specs/evidence/UI; respeitar HALT/BLOQUEIOS; F-027 só se cadastrada/liberada.
