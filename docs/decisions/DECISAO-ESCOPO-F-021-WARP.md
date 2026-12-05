---
id: DECISAO-ESCOPO-F-021-WARP
feature: F-021
status: aprovado
data: 2026-12-05
versao_ref: 24.03.10017
adr: ADR-021-warp.md
---

# Decis?o formal de escopo ? F-021 Warp

## Decis?o

Manter **integralmente R1?R8** da `docs/features/F-021.md`, tendo como refer?ncia
exclusiva o Esko ArtPro+ **v24.03.10017**. Esta decis?o **n?o reduz** o escopo, n?o
converte requisitos em ?ressalvas? e n?o autoriza aprova??o artificial.

Todo requisito sem evid?ncia suficiente deve passar por **engenharia reversa e/ou
captura comportamental** antes de qualquer implementa??o. O estado atual da F-021
(`auditor / blocked / attempt=1 / BLO-001`) permanece.

## Contexto

O laudo `docs/audit/F-021-audit-20261204.md` reprovou a F-021 porque o n?cleo funcional
(R1/R2/R5/R6/R7) est? ausente: as opera??es retornam `WarpError::NotMeasured` e n?o h?
integra??o de documento/undo/serializa??o. A ADR-021 limita a implementa??o ? superf?cie
medida; a spec continua exigindo R1?R8. Esta decis?o elimina a ambiguidade: **a ADR n?o
substitui nem reduz a spec**.

## Requisitos e necessidade de evid?ncia

| Requisito | Evid?ncia existente | Lacuna para implementa??o | Classifica??o |
|---|---|---|---|
| **R1 ? Create Warp Grid** | `GHIDRA-DocumentWarp-0x180029A40`, `-0x180029A20`, `-0x1800219A0`; labels de amostragem/fit/compostos; CAP-20261201-09 (di?logo/defaults) | Matem?tica de amostragem/fit/composto, f?rmula do arco, valores, 3 presets e modos `Angle`/`Outer Arc Length` (D1/D3/D4) | **Exige nova RE/behavior antes de implementar** |
| **R2 ? Warp** | `GHIDRA-DocumentWarp-0x18006D960` (WarpObjects), `-0x18006F1E0` (WarpedArt), `-0x18006B1F0` (options); CAP-20261201-09 (efeito visual/undo) | Matem?tica de `FUN_18006ab40`/`FUN_180056a70`, destino do conte?do warpado, sem?ntica de `ExecuteInMultipleThreads`/inteiro 2, ru?do/clip (D1/D6/D7/D8) | **Exige nova RE/behavior antes de implementar** |
| **R3 ? Warp Options** | Defaults/chaves medidos (`1e-3`, `300 dpi`, `2,0%`, `0,00 mm`); R3 na spec | Sem?ntica de `NoiseForShadings`, `ClipOnBoundary` e `WarpObjects` (D7/D8) | **Exige nova RE/behavior para as chaves n?o medidas** |
| **R4 ? Camada de warp** | `GetOrCreateWarpLayer` `-0x180054AA0`, `IsWarpLayer` `-0x180054DB0`, `DocumentWarp.WarpLayer`; CAP (camada `Warp Grid`, tinta `Bleed #5`) | Implementa??o/undo/teste com o modelo de documento | **Corrig?vel com evid?ncia existente** (implementa??o/testes) |
| **R5 ? Unwarp/undo** | `ReleaseWarpedArt` `-0x18006C780`, grupos 0x1FE/0x1FF, undo ?nico medido em pseudoc?digo; CAP (bot?o apareceu, n?o acionado) | Comportamento de `Unwarp`/`Ctrl+Z` pela UI, ?rvore/camada/undo (D5); m?dulo de UI desconhecido | **Backend corrig?vel com evid?ncia existente; UI/undo completo exige nova captura** |
| **R6 ? Serializa??o** | Writers `Esko_WarpGrid` `-0x18005F620`/`Esko_WarpedArt` `-0x180064A90`; `GridInfoResources` `-0x180062450`; `WarpModule` `-0x18007A3A0`; ctor `WarpedArt` | Conte?do exato do dicion?rio PDF+ (`SourceNodes`/`DestinationNodes`/`Dimension`/`LastModified`), writers internos (D15) | **Tags/estrutura corrig?veis com evid?ncia existente; conte?do PDF+ exige nova RE/inspe??o** |
| **R7 ? Place/Collada/Last Settings** | `PlaceGrid` `-0x18005EAD0`, `CreateGridFromFile` `-0x180028960`; literal `Artpro Warp File V1.0`; CAP (habilitado) | Collada `.dae`/`.zae`, di?logo/filtro, formato nativo, `Warp Using Last Settings` (D2) | **Exige nova RE/behavior; n?o implement?vel com as evid?ncias atuais** |
| **R8 ? Grid/GridNode** | `Grid` `-0x180038C50`, `GridNode` `-0x18000B1E0`; layout 0xC0, 1+4 pontos, stride, flags, contornos | Implementa??o/testes de comportamento de documento (modelo j? medido) | **Corrig?vel com evid?ncia existente** |

## Regras de execu??o

1. **N?o implementar** R1/R2/R5/R6/R7 por aproxima??o, nome de s?mbolo ou infer?ncia.
2. **N?o reduzir** R1?R8 na spec; qualquer redu??o exigir? decis?o formal posterior,
   registrada e justificada por evid?ncia (n?o por dificuldade de aprova??o).
3. **N?o aprovar com ressalvas** requisito cujo gate falhou; ressalva s? para lacuna
   declarada e n?o bloqueante, com evid?ncia do que est? comprovado.
4. **N?o desbloquear** BLO-001 nem alterar `auditor / blocked / attempt=1` sem
   implementa??o/evid?ncia e nova auditoria aprovada.
5. Preservar as evid?ncias e refer?ncias existentes (20 IDs Ghidra, CAP-20261201-09,
   manifest, spec, ADR, relat?rios).

## Sequ?ncia m?nima e segura

1. **RE/behavior adicional** para R1 (matem?tica/presets/modos), R2 (deforma??o/resultado/
   op??es), R6 (PDF+) e R7 (Collada/formato/last settings); R5 UI/undo e R3 ru?do/clip.
2. **Atualizar a ADR-021** com as novas evid?ncias/contratos, sem reduzir R1?R8.
3. **Implementar** a integra??o de documento/undo/camada/serializa??o com a evid?ncia
   existente e a nova, em incrementos compil?veis e test?veis.
4. **Testes de comportamento** com `Document` (n?o apenas estruturas), incluindo undo,
   camadas, serializa??o, casos inv?lidos e limites; regenerar `F-021.test.json`.
5. **Nova auditoria independente**; s? ent?o a etapa poder? ser aprovada/desbloqueada.

## Evid?ncias preservadas

- `docs/features/F-021.md` (R1?R8; n?o alterada por esta decis?o).
- `docs/decisions/ADR-021-warp.md` (atualizada com esta decis?o de escopo).
- `docs/audit/F-021-audit-20261204.md` (laudo REPROVADO; diagn?stico F1?F5).
- `rag/evidence/F-021/manifest.json` (20 IDs est?ticos + CAP-20261201-09).
- `rag/evidence/F-021/ghidra/DocumentWarp__0x*.md` e `behavior/CAP-20261201-09.md`.
- `docs/reports/IMPLEMENTACAO_F021_WARP.md`, `docs/reports/TESTES_F021_WARP.md`.

## Rastreabilidade

| Fonte | Refer?ncia |
|---|---|
| Spec | `docs/features/F-021.md` R1?R8 |
| ADR | `docs/decisions/ADR-021-warp.md` |
| Laudo reprovado | `docs/audit/F-021-audit-20261204.md` (F1?F5) |
| Evid?ncia | `rag/evidence/F-021/manifest.json`, 20 GHIDRA IDs, CAP-20261201-09 |
| Estado operacional | `F-021 / auditor / blocked / attempt=1 / BLO-001` (inalterado) |
