# F-019 (Barcode) — Índice Ghidra

Referência: **v24.03.10017**. Projetos Ghidra 12.2/JDK 25: `DocumentBarCode_v240`, `ArtProBarcodes_v240`.

| Binário | SHA-256 | image base | funções analisadas |
|---|---|---|---|
| DocumentBarCode.dll (783.280 B) | `8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E` | `0x180000000` | 1950 (2746 após pós-scripts) |
| ArtProBarcodes.dll (666.544 B) | `5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3` | `0x180000000` | 1562 (1878) |

## Funções

| Função | Endereço | ID | Arquivo | Confiança |
|---|---|---|---|---|
| `DocumentBarCode::BarCode::BarCode(BarCode const&, ArtDoc::CloneStrategy&)` | `0x18000da80` | `GHIDRA-DocumentBarCode-0x18000da80` | `DocumentBarCode__0x18000da80.md` | alta |
| `DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Parameters const&)` | `0x18000dc30` | `GHIDRA-DocumentBarCode-0x18000dc30` | `DocumentBarCode__0x18000dc30.md` | alta |
| `DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Type, std::string const&)` | `0x18000dcc0` | `GHIDRA-DocumentBarCode-0x18000dcc0` | `DocumentBarCode__0x18000dcc0.md` | alta |
| `DocumentBarCode::BarCode::~BarCode` | `0x18000e340` | `GHIDRA-DocumentBarCode-0x18000e340` | `DocumentBarCode__0x18000e340.md` | alta |
| `DocumentBarCode::BarCode::GetMulticolorSeparations` | `0x18000fd40` | `GHIDRA-DocumentBarCode-0x18000fd40` | `DocumentBarCode__0x18000fd40.md` | alta |
| `DocumentBarCode::BarCode::SetMulticolorSeparations` | `0x18000fe40` | `GHIDRA-DocumentBarCode-0x18000fe40` | `DocumentBarCode__0x18000fe40.md` | alta |
| `DocumentBarCode::BarCodeModule::BarCodeModule` | `0x18001eac0` | `GHIDRA-DocumentBarCode-0x18001eac0` | `DocumentBarCode__0x18001eac0.md` | alta |
| `DocumentBarCode::BarCodeModule::Create` | `0x18001f060` | `GHIDRA-DocumentBarCode-0x18001f060` | `DocumentBarCode__0x18001f060.md` | alta |
| `DocumentBarCode::BarCodeModule::IsBarCodeTypeSupported` | `0x18001f120` | `GHIDRA-DocumentBarCode-0x18001f120` | `DocumentBarCode__0x18001f120.md` | alta |
| `DocumentBarCode::AddBarCodeAction::AddBarCodeAction(Content&, Layer*, Transformation, Type, string, optional<string>, optional<Margins>)` | `0x180006460` | `GHIDRA-DocumentBarCode-0x180006460` | `DocumentBarCode__0x180006460.md` | alta |
| `DocumentBarCode::AddBarCodeAction::GetBarCode` | `0x1800089b0` | `GHIDRA-DocumentBarCode-0x1800089b0` | `DocumentBarCode__0x1800089b0.md` | alta |
| `DocumentBarCode::ConvertToBarCode` | `0x180028b40` | `GHIDRA-DocumentBarCode-0x180028b40` | `DocumentBarCode__0x180028b40.md` | media |
| `DocumentBarCode::GetQRErrorCorrection` | `0x18002b7f0` | `GHIDRA-DocumentBarCode-0x18002b7f0` | `DocumentBarCode__0x18002b7f0.md` | alta |
| `DocumentBarCode::SetMulticolorAll(Content&, function<bool(BarCode const&)>, bool)` | `0x180030280` | `GHIDRA-DocumentBarCode-0x180030280` | `DocumentBarCode__0x180030280.md` | alta |
| `DocumentBarCode::SetMulticolorOverprint(Content&, function<bool(BarCode const&)>, bool)` | `0x180030390` | `GHIDRA-DocumentBarCode-0x180030390` | `DocumentBarCode__0x180030390.md` | alta |
| `DocumentBarCode::SetMulticolorSeparations(BarCode&, optional<ColorList>)` | `0x1800304a0` | `GHIDRA-DocumentBarCode-0x1800304a0` | `DocumentBarCode__0x1800304a0.md` | alta |
| `DocumentBarCode::GetNarrowBarRatio` | `0x180030700` | `GHIDRA-DocumentBarCode-0x180030700` | `DocumentBarCode__0x180030700.md` | alta |
| `DocumentBarCode::GetNarrowBarWidth` | `0x180030790` | `GHIDRA-DocumentBarCode-0x180030790` | `DocumentBarCode__0x180030790.md` | alta |
| `DocumentBarCode::SetNarrowBarRatio(BarCode&, optional<double> const&)` | `0x180030940` | `GHIDRA-DocumentBarCode-0x180030940` | `DocumentBarCode__0x180030940.md` | alta |
| `DocumentBarCode::SetNarrowBarWidthAndRatio(BarCode&, optional<optional<double>> const&, optional<optional<double>> const&)` | `0x1800311f0` | `GHIDRA-DocumentBarCode-0x1800311f0` | `DocumentBarCode__0x1800311f0.md` | alta |
| `DocumentBarCode::ParametersAction::AddBarcode` | `0x180046e20` | `GHIDRA-DocumentBarCode-0x180046e20` | `DocumentBarCode__0x180046e20.md` | alta |
| `DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf` | `0x180047340` | `GHIDRA-DocumentBarCode-0x180047340` | `DocumentBarCode__0x180047340.md` | alta |
| `DocumentBarCode::Regenerate(BarCode&)` | `0x18005b7f0` | `GHIDRA-DocumentBarCode-0x18005b7f0` | `DocumentBarCode__0x18005b7f0.md` | alta |
| `DocumentBarCode::AddCheckDigit(Content&, function<bool(BarCode const&)>, bool)` | `0x18005c920` | `GHIDRA-DocumentBarCode-0x18005c920` | `DocumentBarCode__0x18005c920.md` | alta |
| `DocumentBarCode::GetDataMatrixSymbolSize` | `0x18005db90` | `GHIDRA-DocumentBarCode-0x18005db90` | `DocumentBarCode__0x18005db90.md` | alta |
| `InitializeBarcodes` | `0x18002ee00` | `GHIDRA-ArtProBarcodes-0x18002ee00` | `ArtProBarcodes__0x18002ee00.md` | alta |
| `GetBarCodeName(BarID)` | `0x18002dd90` | `GHIDRA-ArtProBarcodes-0x18002dd90` | `ArtProBarcodes__0x18002dd90.md` | alta |
| `GenerateBarcodeObjects` | `0x180025150` | `GHIDRA-ArtProBarcodes-0x180025150` | `ArtProBarcodes__0x180025150.md` | alta |
| `BarcodeCreatorToObject` | `0x180023b30` | `GHIDRA-ArtProBarcodes-0x180023b30` | `ArtProBarcodes__0x180023b30.md` | alta |
| `DataMatrix::BarECC200::GenerateBarcodePaths` | `0x180010470` | `GHIDRA-ArtProBarcodes-0x180010470` | `ArtProBarcodes__0x180010470.md` | alta |
| `BarQR::GenerateBarcodePaths` | `0x18001c4c0` | `GHIDRA-ArtProBarcodes-0x18001c4c0` | `ArtProBarcodes__0x18001c4c0.md` | alta |
| `DataMatrix::BarECC200::EncodeASCII` | `0x18000f470` | `GHIDRA-ArtProBarcodes-0x18000f470` | `ArtProBarcodes__0x18000f470.md` | alta |
| `DataMatrix::BarECC200::EncodeBitstream` | `0x18000f6f0` | `GHIDRA-ArtProBarcodes-0x18000f6f0` | `ArtProBarcodes__0x18000f6f0.md` | alta |
| `DataMatrix::BarECC200::Encode3To2` | `0x18000c330` | `GHIDRA-ArtProBarcodes-0x18000c330` | `ArtProBarcodes__0x18000c330.md` | alta |
| `barcoupTyp::checkBarcode` | `0x180050670` | `GHIDRA-ArtProBarcodes-0x180050670` | `ArtProBarcodes__0x180050670.md` | alta |
| `barcoupTyp::fromEan128` | `0x180050950` | `GHIDRA-ArtProBarcodes-0x180050950` | `ArtProBarcodes__0x180050950.md` | alta |
| `barcoupTyp::getEan13` | `0x180050ff0` | `GHIDRA-ArtProBarcodes-0x180050ff0` | `ArtProBarcodes__0x180050ff0.md` | alta |
| `QRBarData::GetBarCode` | `0x180014d60` | `GHIDRA-ArtProBarcodes-0x180014d60` | `ArtProBarcodes__0x180014d60.md` | alta |
| `QRBarData::SetBarCode` | `0x180014d80` | `GHIDRA-ArtProBarcodes-0x180014d80` | `ArtProBarcodes__0x180014d80.md` | alta |
| `crebarean13::crebarean13(crebarean13 const&)` | `0x180004c80` | `GHIDRA-ArtProBarcodes-0x180004c80` | `ArtProBarcodes__0x180004c80.md` | alta |
| `crebarcodabar::crebarcodabar(crebarcodabar const&)` | `0x1800049d0` | `GHIDRA-ArtProBarcodes-0x1800049d0` | `ArtProBarcodes__0x1800049d0.md` | alta |
| `BarCode::BarCode(UsedBarcodesListItem&)` | `0x18005d0f0` | `GHIDRA-ArtProBarcodes-0x18005d0f0` | `ArtProBarcodes__0x18005d0f0.md` | alta |
| `BarCodesController::BarCodesController` | `0x18005d130` | `GHIDRA-ArtProBarcodes-0x18005d130` | `ArtProBarcodes__0x18005d130.md` | alta |
| `BarCodesController::SelectBarCode` | `0x18005e650` | `GHIDRA-ArtProBarcodes-0x18005e650` | `ArtProBarcodes__0x18005e650.md` | alta |
| `barCode::barCode / barCode (classe base)` | `0x180003050` | `GHIDRA-ArtProBarcodes-0x180003050` | `ArtProBarcodes__0x180003050.md` | media |

## Identidade dos binarios (v24.03.10017)

| Item | DocumentBarCode.dll | ArtProBarcodes.dll |
|---|---|---|
| Tamanho | 783.280 B | 666.544 B |
| Machine | x86-64 (0x8664) | x86-64 (0x8664) |
| image base | 0x180000000 | 0x180000000 |
| Secoes | Headers/.text(442368)/.rdata(229376)/.data(81920)/.pdata/.rsrc/.reloc + tdb(TLS) | Headers/.text(401408)/.rdata(225280)/.data(20480)/.pdata/.rsrc/.reloc + tdb(TLS) |
| Nomes exportados | 308 | 1457 |
| DLLs importadas | 21 | 18 |
| Simbolos externos (Ghidra) | 804 | 328 |
| Funcoes (Ghidra) | 2746 | 1878 |
| Strings definidas | 1595 | 2581 |
| RTTI | presente (RTTI Found=true) | presente |

Decomposicao e RTTI estao registrados em `ghidra/_raw/<Modulo>/` (info.txt, sections.csv,
functions.csv, externals.csv, rtti.csv, strings.csv, string_xrefs.csv, decomp_*.c, decomp_index.txt).

## Mapa de classes -> vtable (ArtProBarcodes, engine legado)

Cada symbology tem um criador `crebar*` e um tipo `bar*Typ`, ambos derivados de `barData`:

- `barCode` 0x180063D08, `barData` 0x180063D40, `barCreator` 0x180063C38
- `barean13Typ` 0x180064328 / `crebarean13` 0x180064360
- `barean8Typ`, `barupcaTyp` 0x180064248 / `crebarupca` 0x180064280
- `barupceTyp` 0x180064168 / `crebarupce` 0x1800641A0
- `barcod39Typ` 0x180063FA8 / `crebarcod39` 0x180063FE0
- `barcip39Typ` 0x180064088 / `crebarcip39` 0x1800640C0
- `baritf14Typ` 0x180063EC8 / `crebaritf14` 0x180063F00
- `baritf16Typ` 0x180063DE8 / `crebaritf16` 0x180063E20

Familias de criadores encontradas (31): crebar128, crebarGS1_128, crebarapb, crebarart,
crebarcip39, crebarcle, crebarcod128, crebarcod32, crebarcod39, crebarcodabar, crebarcoup,
crebarean13, crebarean8, crebarebe, crebaritf14, crebaritf16, crebaritf, crebarlae, crebarmsi,
crebarnewapb, crebarnewmsi, crebarnewple, crebarple, crebarpzn8, crebarpzn, crebarrss14,
crebarrssltd, crebarsic, crebarupca, crebarupce, crebarGS1DataBar<*>.

## Notas de leitura

- `Encode3To2` (0x18000C330) e `QRBarData::GetBarCode` (0x180014D60) sao alvos de ICF: varios
  nomes demangled apontam para o mesmo endereco. Nao tratar como funcoes distintas.
- O conjunto de symbologies e fechado: `GetBarCodeName` indexa `baridtab` com limite 0x88 (136 IDs).
- Multicolor so e aceito para um subconjunto de tipos: mascara `0x2a040000` sobre `Parameters::GetType()`.
