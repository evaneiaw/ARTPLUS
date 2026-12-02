# Funções dependentes de licença/ambiente — registro documental

**Versão de referência única:** `24.03.10017` (`docs/agents/REFERENCE_VERSION.md`).

Este arquivo é um **registro documental do orquestrador**. Ele não altera estado de gate,
não é evidência comportamental e não autoriza implementação. O estado de cada `F-###`
continua sendo derivado exclusivamente por `python scripts/gate.py`.

Regras de uso:

1. Classificar funções, nunca reclassificar features. `auditado` é estado de `F-###`
   comprovado por gate; nenhuma função individual recebe esse rótulo aqui.
2. `REQUER LICENÇA/AMBIENTE` significa: a função está mapeada estaticamente, mas o
   caminho de UI que a invoca não foi medido na versão de referência nesta máquina.
3. `MAPEADA / AGUARDA COMPORTAMENTAL` significa: há evidência Ghidra/REA rastreável,
   sem medição de diálogo/campos correspondente.
4. Não escrever spec, ADR ou código a partir desta tabela. Continua valendo
   EXISTENCE-FIRST (`AGENTS.md` §6.12) e a exigência de CAP válido (`§10.3.4`).
5. Somente o orquestrador edita este arquivo.

## F-007 — Step & Repeat (`LayoutEngine.dll`)

Fonte: `docs/reverse-engineering/LayoutEngine_GHIDRA.md` (tabela sumária, 10 funções)
e `rag/evidence/F-007/ghidra/LayoutEngine__<endereco>.md`.

| Função | Endereço | Evidência estática | Classificação | Motivo |
|---|---|---|---|---|
| `MakeGridLayout` | `0x18000c1f0` | `GHIDRA-LayoutEngine-0x18000c1f0` · `rag/evidence/F-007/ghidra/LayoutEngine__18000c1f0.md` | **REQUER LICENÇA/AMBIENTE** | Orquestra o grid (simple + stagger + bleed + head turn + partial-label). O comando de UI `Prepress > Step & Repeat > Make Grid` (`Ctrl+Alt+G`) não despacha de forma observável nesta máquina — 5 acionamentos em 2 sessões, nenhum diálogo com campos medido (`CAP-BLOCKED-20261126-01.md`). A existência do menu/atalho está provada (`CAP-20261124-01`), os campos não. |
| `ApplyBleedOnGridLayout` | `0x180009fc0` | `GHIDRA-LayoutEngine-0x180009fc0` · `rag/evidence/F-007/ghidra/LayoutEngine__180009fc0.md` | **REQUER LICENÇA/AMBIENTE** | Xref de entrada: `MakeGridLayout` (`0x18000c1f0`). Mesma condição do chamador; lê `GetBleed` de `LayoutParameters.dll`. |
| `GenerateLayout` | `0x180013d00` | `rag/evidence/F-007/ghidra/LayoutEngine__180013d00.md` | MAPEADA / AGUARDA COMPORTAMENTAL | `GlobalEngine`; corpo é thunk virtual (`FUN_180013d20`); comportamento real em alvo apontado pela vtable. |
| `Nest` | `0x18002d570` | `rag/evidence/F-007/ghidra/LayoutEngine__18002d570.md` | MAPEADA / AGUARDA COMPORTAMENTAL | `NestingSheetGenerator`; configura flags de rotação/preenchimento e chama `FUN_180040240`. |
| `GenerateClassicSolution` (Guillotine) | `0x18001d5a0` | `rag/evidence/F-007/ghidra/LayoutEngine__18001d5a0.md` | MAPEADA / AGUARDA COMPORTAMENTAL | Override thin de guilhotina (zera vetor de retorno na v24); solução real em `0x180028490`. |
| `GenerateClassicSolution` (Nesting) | `0x180028490` | `rag/evidence/F-007/ghidra/LayoutEngine__180028490.md` | MAPEADA / AGUARDA COMPORTAMENTAL | Solução clássica de nesting; itera `ClassicFillSheet` / `ClassicMinimalLayouts`. |
| `GenerateBleedLayout` | `0x180022600` | `rag/evidence/F-007/ghidra/LayoutEngine__180022600.md` | MAPEADA / AGUARDA COMPORTAMENTAL | `ManualLayoutEngine`; gera layout de sangria de `PlacedPath`. |
| `ClassicFillSheet` | `0x180025820` | `rag/evidence/F-007/ghidra/LayoutEngine__180025820.md` | MAPEADA / AGUARDA COMPORTAMENTAL | Preenche folha intermediária com estações. |
| `ClassicMinimalLayouts` | `0x1800261f0` | `rag/evidence/F-007/ghidra/LayoutEngine__1800261f0.md` | MAPEADA / AGUARDA COMPORTAMENTAL | Layouts mínimos clássicos; chama `SetUpNest`. |
| `SetUpNest` | `0x18002d610` | `rag/evidence/F-007/ghidra/LayoutEngine__18002d610.md` | MAPEADA / AGUARDA COMPORTAMENTAL | Constrói objeto `Nesting` com dimensões da folha. |

### Condição de reativação (F-007)

1. Ambiente com licença/módulo ativo — confirmar a coluna **Status** de
   `ArtPro+ Layout 24` e `ArtPro+ Plate Cut` no diálogo `ArtPro+ License Info`.
   A hipótese de licença é do proprietário; **a coluna Status nunca foi transcrita**
   nas capturas existentes (`docs/behavior/F-004-selection-mark.md` lista as edições,
   mas só registra `network` / `Unlimited` para Essentials/Layout/Digital).
2. CAP válido do diálogo `Make Grid` (título transcrito + ≥1 campo legível com
   rótulo/valor/unidade), preferencialmente com `rea.observe_native_ui` no HWND exato
   — técnica ainda não tentada. `CAP-BLOCKED-*` não conta (`AGENTS.md` §10.3.4).
3. Só então: `gate --stage evidence` rc0 → `documentacao` → `arquitetura` →
   `implementacao` → `testes` → `auditor`, com gate em cada etapa.

## Outras features — varredura realizada

| Alvo | Achado | Classificação |
|---|---|---|
| F-008 (Color Management) | `BLO-009`: lcms2 dev headers/libs e Pantone SDK não provisionados. Feature permanece **auditada** com stubs honestos. | Dependência de build, **não** licença de runtime. Não reclassificar. |
| `PlateCut.dll` / `DocumentFlexoTools::PlateCutting*` | Presente em strings de `rag/sources/DocumentFlexoTools.strings.txt` (`Esko_PlateCutting`, `PlateCutLayer`, `AddAutomaticPlateCuttingPath`). Nenhuma `F-###` do inventário depende hoje dessas funções. | MAPEADA / SEM FEATURE ASSOCIADA. Não criar spec nem código. |
| `ArtPro+ Plate Cut` (licença adicional) | Listada em capturas do diálogo `ArtPro+ License Info` (`docs/behavior/F-004-selection-mark.md`, `F-005-open-document.md`, `V24_RUNNABILITY_20261121.md`), sem status transcrito. | HIPÓTESE NÃO MEDIDA. Não usar como prova de ausência nem de presença. |

Features já auditadas (F-001, F-002, F-003, F-005, F-006, F-008, F-009, F-010, F-011)
**não são alteradas por este registro**. F-004 permanece `fora-do-escopo-v24` e F-007
permanece `bloqueado` (BLO-008) no `INVENTORY.md`.
