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

2. Rode o executor central (raiz canônica do repo) e mostre a saída real:
   - A execução real pode passar de 2 minutos. Use a ferramenta bash com
     `timeout: 1800000` (30 min); o timeout padrão de 120s mata o executor no meio.
   - `python scripts/auto_pipeline.py <args-normalizados>`
   - Se o estado estiver `dispatched`/`acknowledged`/`running`, não reexecute:
     apenas acompanhe com `python scripts/auto_pipeline.py --status`.

3. Ao terminar, reporte apenas o estado verdadeiro:
   - feature/etapa/status/attempt do `python scripts/auto_pipeline.py --status`
   - último gate/rc e motivo de bloqueio (se houver)
   - próximo passo objetivo

Regras: sem simulação; sem editar src/tests/specs/evidence/UI; respeitar HALT/BLOQUEIOS; F-027 só se cadastrada/liberada.
