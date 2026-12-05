---
id: DECISAO-IMPLEMENTACAO-F021-R1-CONICO
feature: F-021
status: aprovado
data: 2026-12-05
versao_ref: 24.03.10017
adr: ADR-021-warp.md
decisao_escopo: DECISAO-ESCOPO-F-021-WARP.md
relatorio_re: docs/reports/RE_F021_R1_CREATE_WARP_GRID.md
---

# Decisão técnica — fronteira de implementação do R1 cônico simples

## Decisão

Fica **autorizada, para implementação futura**, apenas a parte de R1 correspondente ao
**caminho cônico simples** do `Create Warp Grid` (abas `Conical Up` / `Conical Down`,
`DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters const&)` e a criação do
`GridObject` tipo 3), com as evidências listadas abaixo.

Esta decisão **não declara R1 completo**, **não reduz R1–R8** e **não altera** a spec
`docs/features/F-021.md`. A variante complexa e os comportamentos sem evidência
continuam **fora da autorização**.

## Contexto

- `DECISAO-ESCOPO-F-021-WARP.md` mantém R1–R8 integralmente e exige evidência antes de
  implementar.
- `ADR-021-warp.md` define o contrato do módulo e a superfície medida.
- `RE_F021_R1_CREATE_WARP_GRID.md` (RE-01/RE-02) produziu a evidência do caminho
  cônico simples, incluindo a conversão dos três modos no `ArtPro+.exe` e execução
  controlada do backend (`CAP-20261205-01`).

O estado operacional permanece `F-021 / auditor / blocked / attempt=1 / BLO-001`.

## Fronteira autorizada

### Pode ser implementado depois (somente o caminho cônico simples)

| Item | Evidência | Estado |
|---|---|---|
| Conversão `Total Width` → ângulo: `2·asin(W/(2R))`, clamp `π` se `W > 2R` | `GHIDRA-ArtProExe-0x140962170` | comprovada |
| Conversão `Angle`: contrato interno em radianos, `min(valor, 2π)` | `GHIDRA-ArtProExe-0x140962170` | comprovada |
| Conversão `Outer Arc Length`: `L/R`, clamp `2π` se `L ≥ 2πR` | `GHIDRA-ArtProExe-0x140962170` | comprovada |
| `innerRadius = largeRadius − height`; baseline fracionário | `GHIDRA-ArtProExe-0x140962E40`; `GHIDRA-DocumentWarp-0x180028AE0` | comprovada |
| Validação de raios/baseline e normalização de ângulo | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` | comprovada |
| `rows`/`columns` e `arcBaseline` | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` | comprovada |
| Grade de origem plana | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` | comprovada |
| Grade de destino polar (setor anular) | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` | comprovada |
| Controles Bézier: `d = (4/3)·tan(Δ/4)·r` na tangente | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` | comprovada (regra efetiva) |
| Espelhamento Up/Down: `flag=1` nega `y` de nós/controles | `GHIDRA-ArtProExe-0x140962E40`; `CAP-20261205-01` | comprovada |
| `GridObject` tipo 3 via `CreateGridObjectFromWarpGrid` | `GHIDRA-DocumentWarp-0x180029B70`; `GHIDRA-NDLModelLocal-0x18048F1E0` | comprovada |

### Não autorizado por esta decisão

| Item | Motivo |
|---|---|
| Variante complexa `From Conical Label Outline` (`ComplexConicalLabelParameters`, `0x1800219A0`) | seções, compostos e propriedades ainda parcialmente investigados |
| Persistência dos defaults do diálogo | valores medidos, mas não se provou se são constantes ou estado persistido |
| `Calculate from Selection` | lógica e condição de habilitação não investigadas |
| Associação exata aba ↔ flag (`Conical Up/Down` → 0/1) | ordem das abas provada, mas a transferência ao campo `+0x28` não foi observada |
| Conversão graus → radianos na UI para o modo `Angle` | o contrato interno é em radianos; o ponto exato da conversão de interface não foi isolado |
| Qualquer alteração visual em `src/ui/` | Lei Máxima da Interface; somente conexão de controles existentes seria permitida em etapa própria |
| R2–R8 | fora do escopo desta decisão; continuam exigidos pela spec |

## Requisitos ainda pendentes

1. **Variante complexa** — mapear seções (`ComplexConicalLabelParameters +0x20`) às linhas
   verticais, compostos de origem/destino e `ComplexConicalWarpGridProperties`.
2. **Persistência** — provar se os defaults/modo vêm de código, documento ou preferência;
   o `ArtPro+.exe` não referencia `Warp.cfg`.
3. **`Calculate from Selection`** — condição de habilitação e algoritmo.
4. **Aba ↔ flag** — observar diretamente qual aba produz `tipo=0/1`.
5. **Contrato UI de `Angle`** — localizar a conversão graus→radianos antes da struct.
6. **Nomes do enum `CreateGridErrorType`** — não recuperados; só os valores 0, 2–5 e
   condições são conhecidos.

## Regras para a implementação autorizada (quando liberada)

1. Implementar somente o contrato comprovado; não extrapolar a variante complexa.
2. Usar as unidades do contrato: mm no backend, ângulo em radianos, baseline em fração.
3. Não alterar a UI; qualquer conexão deve ser adaptador mínimo sobre controles existentes.
4. Testes devem citar `F-021`, cobrir os três modos, limites, flag 0/1, erros e
   `GridObject` tipo 3; sem teste que apenas valide `NotMeasured`.
5. A implementação não aprova R1: os gates de código/teste/auditoria continuam
   obrigatórios, e a variante complexa permanece pendente.
6. Não desbloquear `BLO-001` nem mudar `auditor / blocked / attempt=1` por causa desta
   decisão.

## Preservação

- R1–R8 continuam exigidos por `docs/features/F-021.md`.
- A decisão `DECISAO-ESCOPO-F-021-WARP.md` permanece válida e não é reduzida.
- Todos os identificadores de evidência do manifest são preservados; os novos
  (`GHIDRA-ArtProExe-*`, `CAP-20261205-01`) são acrescentados, não substituem os antigos.
- O laudo `F-021-audit-20261204.md` permanece REPROVADO e não foi alterado.

## Rastreabilidade

| Fonte | Referência |
|---|---|
| Spec | `docs/features/F-021.md` R1 (itens 1–5) |
| Escopo | `docs/decisions/DECISAO-ESCOPO-F-021-WARP.md` |
| ADR | `docs/decisions/ADR-021-warp.md` |
| Relatório RE | `docs/reports/RE_F021_R1_CREATE_WARP_GRID.md` |
| Evidência estática | `rag/evidence/F-021/manifest.json` (25 IDs, incl. `GHIDRA-ArtProExe-0x140962170`, `-0x140962E40`, `-0x140B930F0`) |
| Evidência comportamental | `CAP-20261201-09`, `CAP-20261205-01`, `RESOURCE-20261205-01` |
| Estado operacional | `F-021 / auditor / blocked / attempt=1 / BLO-001` (inalterado) |
