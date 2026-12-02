# F-019 — Barcode: índice da triagem estática

- **Feature:** F-019 — `Prepress > Add Barcode` (Ctrl+Shift+B) / `Convert to Barcode` / botão `Barcode`
  (itens hoje **desabilitados** no clone: `src/ui/main_window.cpp:1457-1458` e `:1201`).
- **Versão de referência:** Esko ArtPro+ **24.03.10017**.
- **Estado:** bootstrap estático (REA). Sem `GHIDRA-*` e sem `CAP-*` ainda — `manifest.json` com
  `estatico: []` e `comportamental: []`, por contrato.

## Binários

| papel | arquivo | bytes | SHA-256 |
|---|---|---|---|
| primário (hash do gate) | `DocumentBarCode.dll` | 783 280 | `8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E` |
| secundário | `ArtProBarcodes.dll` | 666 544 | `5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3` |

Diretório: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\`.

> **Não reutilize** `DocumentBarCode_AUTO_TRIAGE.md` / `ArtProBarcodes_AUTO_TRIAGE.md` (2026-11-19):
> descrevem outro build — 834 600 B (`6cfae216…`) e 667 176 B (`21527646…`) contra 783 280 B
> (`8dfa89ce…`) e 666 544 B (`5fea6960…`) medidos agora.

## Artefatos desta triagem

| artefato | caminho |
|---|---|
| Manifesto | `rag/evidence/F-019/manifest.json` |
| Triagem completa (fatos/hipóteses/desconhecidos) | `rag/evidence/F-019/rea/DocumentBarCode_v240_TRIAGE.md` |
| DIE JSON (bruto) | `rag/sources/DocumentBarCode_v240.diec.json`, `rag/sources/ArtProBarcodes_v240.diec.json` |
| Strings (dump integral) | `rag/sources/DocumentBarCode_v240.strings.raw.txt`, `rag/sources/ArtProBarcodes_v240.strings.raw.txt` |
| Strings (amostra filtrada) | `rag/sources/DocumentBarCode_v240.strings.txt`, `rag/sources/ArtProBarcodes_v240.strings.txt` |

## Resumo em uma tela

- **Identidade:** PE32+ x64, MSVC 19.38.33134 (VS2022 17.8), linker 14.38, Authenticode, POGO. Nada de Qt,
  nada de .NET, nada de packer/proteção.
- **`DocumentBarCode.dll`** — camada de objeto de documento (`ArtDoc::Content`): 308 exports;
  176 imports de `BarCodeWrapper.dll` (modelo de parâmetros) → `BarCodeLib.dll` (83); classes `BarCode`,
  `ConvertedBarCode`, `ConvertedBarCodeInfo`, `BarCodeModule`, `AddBarCodeAction`, `ClearCodeAction`,
  `ParametersAction`, `BarCodeError`, `BarCodeVersionError`, `Margins`, `BearerBars`.
- **`ArtProBarcodes.dll`** — motor de codificação legado ArtPro: 1 457 exports, depende de `ArtDB`/
  `ArtProCore`/`ArtProKernel_ProcessorLib`; RTTI de simbolologia (`barean13Typ`, `barupcaTyp`,
  `barcodabarTyp`, `baritf14/16Typ`, `barmsiTyp`, `barnewmsiTyp`, `barGS1_128Typ`,
  `barGS1DataBarExpanded(Stacked)Type`, `BarECC200@DataMatrix`, `GS1DataMatrixCode@DataMatrix`, `BarQR`).
- **Relação entre os dois:** nenhuma importação cruzada. São caminhos paralelos (novo × legado).
  `DocumentMarks.dll` (71), `DocumentVariableData.dll` (33) e `NDLModelLocal.dll` (289) referenciam
  `DocumentBarCode.dll`; `DocumentArtPro.dll` e `ArtProPDF.dll` referenciam `ArtProBarcodes.dll`.
- **Superfície de parâmetros (nomes de export/string):** `NarrowBarRatio`, `NarrowBarWidth`
  (+`SetNarrowBarWidthAndRatio`), `Magnification`, `Height`, `OutputResolution`, `BarWidthReduction`,
  `DeviceCompensation`, `HumanReadable`, `Margins`, `BearerBars`, `MulticolorSeparations`, `CheckDigit`,
  `SetType(Type)`.
- **Lacuna maior:** UI (rótulos do painel/diálogo) **não está** nestes binários — nenhuma string UTF-16 de
  UI e nenhum import de Qt. Pendência de `comportamento` (captura da GUI) e de `ghidra` (enum `Type`,
  defaults, unidades).
- **Bloqueio de ferramenta:** `scripts/inspect_pe.py` ignora `argv` e lê `ArtPro+.exe` fixo — a triagem PE
  usou REA (`inspect_pe_imports`, `inspect_native_exports`, `binary_overview`).

## Próximo passo

Despachar `ghidra` para os alvos §5 da triagem de evidência, começando por `BarCode::BarCode(Parameters)`
(`0x18000DC30`), `BarCodeModule::Create` (`0x18001F060`), `ConvertToBarCode` (`0x180028B40`) e
`Get/SetNarrowBarRatio` (`0x180030700` / `0x180030940`).
