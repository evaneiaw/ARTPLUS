# F-020 — Dimensions: índice da triagem estática

- **Feature:** F-020 — `Prepress > Add Dimensions` (Ctrl+Shift+L) / categoria `Dimensions` no painel de marcas.
  Controles hoje **desabilitados** no clone: `src/ui/main_window.cpp:1464`,
  `src/ui/document_marks_panel.cpp:76`, `src/ui/ArtProPanels.cpp:489`.
- **Versão de referência:** Esko ArtPro+ **24.03.10017**.
- **Estado:** bootstrap estático (REA). Sem `GHIDRA-*` e sem `CAP-*` — `manifest.json` com
  `estatico: []` e `comportamental: []` por contrato.

## Binário

| papel | arquivo | bytes | SHA-256 |
|---|---|---|---|
| primário (hash do gate) | `DocumentDimensions.dll` | 194 992 | `C3B59A54DB18513934619ACC4EA732694A6A6504C1238A104CBB370B11F01DFB` |

Diretório: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\`.
Não existe triagem anterior deste DLL (`docs/reverse-engineering/` não menciona `DocumentDimensions`).

## Artefatos desta triagem

| artefato | caminho |
|---|---|
| Manifesto | `rag/evidence/F-020/manifest.json` |
| Triagem completa (fatos/hipóteses/desconhecidos) | `rag/evidence/F-020/rea/DocumentDimensions_v240_TRIAGE.md` |
| DIE JSON (bruto) | `rag/sources/DocumentDimensions_v240.diec.json` |
| Strings (dump integral, 744 linhas) | `rag/sources/DocumentDimensions_v240.strings.raw.txt` |
| Strings (amostra filtrada, 122 linhas) | `rag/sources/DocumentDimensions_v240.strings.txt` |

## Resumo em uma tela

- **Identidade:** PE32+ x64, MSVC **19.38.33134** (VS2022 17.8), linker 14.38, POGO, Authenticode
  **válido** `CN=Esko Software` (Sectigo R36), sem packer, **sem Qt**, **sem CLR/.NET**, sem recurso de versão.
  6 seções, image base `0x180000000`, **394** funções em `.pdata`.
- **Camada:** objeto de documento (`ArtDoc::ContentObject`), não UI. **70 exports** nomeados, **9 RTTI** próprios,
  **328 imports** em **22 DLLs**.
- **Tipos reais (não invente `Dimension`):** `DocumentDimensions::Box` (herda
  `ArtDoc::Detail::ListItem<ArtDoc::ContentObject>` + `ArtDoc::Visitable`), `Box::Factory`,
  `struct BoxProperties`, enums `Box::{ArrowHead, BoxOrigin, LineStyle}`, `Arrow`, `DimensionsModule`
  (herda `ArtDoc::Module`; `kModuleID = 0x44696D73` = `Dims`), `RowsAndColumnsCorrectedError`,
  `PDFPlusDimensionsBoxWriter`, `PDFPlusDimensionsReader` (namespace anônimo).
- **API de criação (fluente):** `Factory<Box>(const Document&, const BoxProperties&)` →
  `SetDimension(DimensionBase<MilliPoint>)`, `Set{Top,Bottom,Left,Right}{Margin,ClearDistance}`,
  `SetRowHeights`/`SetColumnWidths`, `SetDoMark{Top,Bottom,Left,Right}Side(bool)`,
  `SetFont`/`SetFontSize`, `SetLineStyle`/`SetLineWidth`, `SetArrowHead`, `SetBoxOrigin`,
  `SetUnit(Localization::Unit)`, `SetPrecision(size_t)`, `SetRemoveZeros(bool)`, `SetSeparationName`
  → `GetResult() : unique_ptr<Box>`.
- **Texto:** formatado por `Localization.dll` (17 imports: `Unit`, `Quantity`, `Millimeter/Centimeter/Inch/PointUnit`,
  `GetString(Quantity, Unit, size_t, bool, string, string, string)`), com template próprio no `.rdata`
  (`<span variable="…">`, `id:dimension.bounds;`, `[width] [unit]`, `[height] [unit]`,
  `unit:`, `decimals:`, `mindecimals:0;`, `Default.Dimensions and text`).
- **Serialização PDF+:** chave `Esko_DimensionObject` + atributos `format`, `dimension.bounds`, `LastModified`;
  escrita/leitura em `PDFPlusDimensionsBoxWriter` / `PDFPlusDimensionsReader` via `PDFAccessLayer` (42 imports).
- **Cadeia de módulos:** `NDLModelLocal.dll` (importa 18 símbolos; contém
  `DimensionsImpl::{AddDimensions, SetDimensionsOptions, GetDimensionsProperties}` e
  `DynamicMarkImpl::AddDimensionsMark`) → `DocumentDimensions.dll` → consumido por `DocumentMarks.dll`
  (5 símbolos; classe `PDFPlusDimensionsMark::GetBox()` e string `DynamicObject_PDFPlusDimensions`).
  `ArtPro+.exe` **não** importa a DLL diretamente.
- **Lacuna maior:** rótulos de UI/atalho/categoria **não** estão neste binário (nenhuma string UTF-16 de UI,
  nenhum import Qt) — pendência de `comportamento` (CAP na GUI v24.03.10017).
- **Bloqueio de ferramenta:** `scripts/inspect_pe.py` ignora `argv` e abre `ArtPro+.exe` fixo
  (linha 6) — a triagem PE foi feita com parsing próprio; a saída do script para esta DLL está errada.

## Próximo passo

Despachar `ghidra` para os alvos da §5 da triagem de evidência, começando por
`DimensionsModule::Create` (`0x18000DB60`), `Factory<Box>::Factory(Document, BoxProperties)`
(`0x18000A6D0`), `Factory::GetResult` (`0x18000B630`) e `Factory::GetDistanceString` (`0x18000B3C0`),
com xrefs nas strings `dimension.bounds` (`0x1EB88`) e `Esko_DimensionObject` (`0x1E588`).

## Gate nesta data

```powershell
python scripts\gate.py --feature F-020 --stage evidence   # exit 1
```

```
[GATE 0 versão] ok
=== F-020 ===   estado comprovado: triado
  [GATE 3 evidência] REPROVADO - nenhuma evidência estática válida / nenhuma comportamental válida
  [GATE 2 spec] REPROVADO - spec ausente
  [GATE 4 código] REPROVADO - spec ausente
  [GATE 5 testes] REPROVADO - nenhum teste cita F-020
  [GATE 6 auditoria] REPROVADO - laudo ausente
HALT ATIVO: verificação registrada; avanço de funcionalidade bloqueado.
```

O REPROVADO de evidência é o **esperado neste estágio**: `manifest.json` tem `estatico: []` e
`comportamental: []` por contrato (IDs `GHIDRA-*` são do agente `ghidra`; `CAP-*` do `comportamento`).
Não foi inventado nenhum ID para "passar" no gate.

