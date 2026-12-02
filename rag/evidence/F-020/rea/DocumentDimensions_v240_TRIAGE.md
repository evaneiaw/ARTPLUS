# DocumentDimensions.dll — triagem estática (v24.03.10017) — F-020

- **Feature:** F-020 — `Prepress > Add Dimensions` (Ctrl+Shift+L) / categoria `Dimensions` no painel de marcas.
- **Versão de referência:** Esko ArtPro+ **24.03.10017** (`C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows`).
- **Binário medido:** `DocumentDimensions.dll`
  - tamanho: **194 992 B**
  - SHA-256: **`C3B59A54DB18513934619ACC4EA732694A6A6504C1238A104CBB370B11F01DFB`**
  - `LastWriteTime`: 2024-12-03 18:41:16
- **Artefatos brutos:** `rag/sources/DocumentDimensions_v240.diec.json`, `.strings.raw.txt` (744 linhas), `.strings.txt` (amostra filtrada).
- **Escopo desta passada:** nível PE/símbolos/strings. Nenhum `GHIDRA-*` foi produzido aqui (é do agente `ghidra`);
  `estatico: []` no manifest por contrato.

---

## 1. Identidade (FATO)

| item | valor | como foi medido |
|---|---|---|
| formato | PE32+ (`MZ`, `e_lfanew=0x108`, `PE\0\0`, `magic=0x020B`) | leitura direta do header |
| arquitetura | x64 (`machine=0x8664`) | header COFF |
| image base | `0x180000000` | optional header |
| compilador | MSVC **19.38.33134** (Visual Studio 2022 17.8) `[C++]` | `diec -j` |
| linker | Microsoft Linker **14.38.33134** | `diec -j` |
| runtime | Microsoft C/C++ Runtime **dinâmico** (`MSVCP140`, `VCRUNTIME140`, `VCRUNTIME140_1`, `api-ms-win-crt-*`) | `diec -j` + import table |
| packer/proteção | **nenhum** (entropia normal, sem seção anômala, 6 seções padrão) | `diec -j` + headers |
| assinatura | **Authenticode válido** — `CN=Esko Software, O=Esko Software, S=Oost-Vlaanderen, C=BE`; emissor `CN=Sectigo Public Code Signing CA R36`; `NotAfter=2024-10-11T20:59:59Z`; thumbprint `A064D75D02AA3E1CC7BE3049DB95C6402FDAFA65` | `Get-AuthenticodeSignature` → `Status=Valid` |
| debug | `Records [POGO]` | `diec -j` |
| recurso de versão | **ausente** — `.rsrc` tem 480 B (só manifest `asInvoker`) | seção + `VersionInfo` vazio |
| .NET / CLR | **ausente** (`IMAGE_DIRECTORY_ENTRY_COM_DESCRIPTOR` = 0) | data directories |
| Qt | **ausente** (nenhum import `Qt6*`) | import table |
| funções (`.pdata`) | **394** records `RUNTIME_FUNCTION` | `SizeOfExceptionDirectory=0x1278 / 12` |

### Seções (FATO — leitura própria do header)

> O `scripts/inspect_pe.py` **não serve para este arquivo**: ele ignora `argv` e abre
> `ArtPro+.exe` fixo (linha 6 do script). A saída obtida por ele (9 seções, `.text` de 19 MB)
> descreve o `.exe`, não esta DLL — mesma falha já registrada em `F-019_TRIAGE.md`.

| seção | VA | VSize | RawPtr | RawSize | flags |
|---|---:|---:|---:|---:|---|
| `.text` | `0x1000` | `0x1A0C7` | `0x400` | `0x1A200` | `0x60000020` |
| `.rdata` | `0x1C000` | `0xF572` | `0x1A600` | `0xF600` | `0x40000040` |
| `.data` | `0x2C000` | `0x1D40` | `0x29C00` | `0x1600` | `0xC0000040` |
| `.pdata` | `0x2E000` | `0x1278` | `0x2B200` | `0x1400` | `0x40000040` |
| `.rsrc` | `0x30000` | `0x1E0` | `0x2C600` | `0x200` | `0x40000040` |
| `.reloc` | `0x31000` | `0x5D8` | `0x2C800` | `0x600` | `0x42000040` |

Data directories relevantes: export `RVA 0x23FF0 / 0x1B1C`, import `RVA 0x25B0C / 0x1CC`,
security (assinatura) `RVA 0x2CE00 / 0x2BB0`, reloc `0x31000 / 0x5D8`.

---

## 2. Superfície de símbolos (FATO)

### 2.1 Exports — **70 exportados por nome** (todos C++ mangled)

Contagem medida na export directory: `NumberOfFunctions = 70`, `NumberOfNames = 70`;
`VA = 0x180000000 + RVA`. Lista integral:

| ord | export (MSVC mangled) | RVA | VA (Ghidra) |
|---:|---|---:|---:|
| 0 | `??0?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@QEAA@AEBV01@@Z` | `0xA270` | `0x18000A270` |
| 1 | `??0?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@QEAA@XZ` | `0xA270` | `0x18000A270` |
| 2 | `??0?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@QEAA@AEBV01@@Z` | `0xA280` | `0x18000A280` |
| 3 | `??0?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@QEAA@XZ` | `0xA280` | `0x18000A280` |
| 4 | `??0Box@DocumentDimensions@@IEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z` | `0xA290` | `0x18000A290` |
| 5 | `??0Box@DocumentDimensions@@QEAA@VPrivateKey@01@AEBUBoxProperties@1@@Z` | `0xA390` | `0x18000A390` |
| 6 | `??0DimensionsModule@DocumentDimensions@@QEAA@XZ` | `0xD930` | `0x18000D930` |
| 7 | `??0Factory@Box@DocumentDimensions@@QEAA@$$QEAV012@@Z` | `0xA3F0` | `0x18000A3F0` |
| 8 | `??0Factory@Box@DocumentDimensions@@QEAA@AEBVDocument@ArtDoc@@AEBUBoxProperties@2@@Z` | `0xA6D0` | `0x18000A6D0` |
| 9 | `??0RowsAndColumnsCorrectedError@DocumentDimensions@@QEAA@AEBV01@@Z` | `0xA720` | `0x18000A720` |
| 10 | `??0RowsAndColumnsCorrectedError@DocumentDimensions@@QEAA@XZ` | `0x18000` | `0x180018000` |
| 11 | `??1?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@MEAA@XZ` | `0xA750` | `0x18000A750` |
| 12 | `??1?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@MEAA@XZ` | `0xA760` | `0x18000A760` |
| 13 | `??1Box@DocumentDimensions@@UEAA@XZ` | `0xA820` | `0x18000A820` |
| 14 | `??1DimensionsModule@DocumentDimensions@@UEAA@XZ` | `0xDA30` | `0x18000DA30` |
| 15 | `??1Factory@Box@DocumentDimensions@@QEAA@XZ` | `0xAA80` | `0x18000AA80` |
| 16 | `??1RowsAndColumnsCorrectedError@DocumentDimensions@@UEAA@XZ` | `0x18030` | `0x180018030` |
| 17 | `??4?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@QEAAAEAV01@AEBV01@@Z` | `0xAB10` | `0x18000AB10` |
| 18 | `??4?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@QEAAAEAV01@AEBV01@@Z` | `0xAB10` | `0x18000AB10` |
| 19 | `??4RowsAndColumnsCorrectedError@DocumentDimensions@@QEAAAEAV01@AEBV01@@Z` | `0xAB20` | `0x18000AB20` |
| 20 | `??_7?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@6B@` | `0x1E4D0` | `0x18001E4D0` |
| 21 | `??_7?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@6B@` | `0x1E4B0` | `0x18001E4B0` |
| 22 | `??_7Box@DocumentDimensions@@6B?$ListItem@VContentObject@ArtDoc@@@Detail@ArtDoc@@@` | `0x1E418` | `0x18001E418` |
| 23 | `??_7Box@DocumentDimensions@@6BVisitable@ArtDoc@@@` | `0x1E480` | `0x18001E480` |
| 24 | `??_7DimensionsModule@DocumentDimensions@@6B@` | `0x1E560` | `0x18001E560` |
| 25 | `??_7RowsAndColumnsCorrectedError@DocumentDimensions@@6B@` | `0x1E4F0` | `0x18001E4F0` |
| 26 | `??_8DimensionsModule@DocumentDimensions@@7B@` | `0x1E570` | `0x18001E570` |
| 27 | `??_DDimensionsModule@DocumentDimensions@@QEAAXXZ` | `0xDA60` | `0x18000DA60` |
| 28 | `?Accept@Box@DocumentDimensions@@UEAAXAEAVVisitorBase@ArtDoc@@@Z` | `0xADB0` | `0x18000ADB0` |
| 29 | `?Accept@Box@DocumentDimensions@@UEBAXAEAVConstVisitorBase@ArtDoc@@@Z` | `0xAE60` | `0x18000AE60` |
| 30 | `?AddDimensionArrow@Factory@Box@DocumentDimensions@@AEBAX…std@@@Z` (privado) | `0xAF10` | `0x18000AF10` |
| 31 | `?AddGridLine@Factory@Box@DocumentDimensions@@AEBAX…YAGL@@0@Z` (privado) | `0xB0D0` | `0x18000B0D0` |
| 32 | `?Clone@Box@DocumentDimensions@@UEBAPEAV12@AEAVCloneStrategy@ArtDoc@@@Z` | `0xB360` | `0x18000B360` |
| 33 | `?Clone@RowsAndColumnsCorrectedError@DocumentDimensions@@UEBAPEAV12@XZ` | `0x18050` | `0x180018050` |
| 34 | `?Create@DimensionsModule@DocumentDimensions@@SA?AV?$unique_ptr@VModule@ArtDoc@@…@std@@XZ` | `0xDB60` | `0x18000DB60` |
| 35 | `?EndVisit@?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@UEAAXAEBVBox@DocumentDimensions@@@Z` | `0x51A0` | `0x1800051A0` |
| 36 | `?EndVisit@?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@UEAAXAEAVBox@DocumentDimensions@@@Z` | `0x51A0` | `0x1800051A0` |
| 37 | `?GetBoxProperties@Box@DocumentDimensions@@QEBAAEBUBoxProperties@2@XZ` | `0xB3B0` | `0x18000B3B0` |
| 38 | `?GetDistanceString@Factory@Box@DocumentDimensions@@AEBA?AV?$basic_string…@@_N@Z` (privado) | `0xB3C0` | `0x18000B3C0` |
| 39 | `?GetName@DimensionsModule@DocumentDimensions@@UEBA?AV?$basic_string@DU…@XZ` | `0xDBD0` | `0x18000DBD0` |
| 40 | `?GetResult@Factory@Box@DocumentDimensions@@QEAA?AV?$unique_ptr@VBox@DocumentDimensions@@…@std@@XZ` | `0xB630` | `0x18000B630` |
| 41 | `?SetArrowHead@Factory@Box@DocumentDimensions@@QEAAAEAV123@W4ArrowHead@3@@Z` | `0xD340` | `0x18000D340` |
| 42 | `?SetBottomClearDistance@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBV?$CoordinateBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z` | `0xD350` | `0x18000D350` |
| 43 | `?SetBottomMargin@…` (mesma assinatura de 42) | `0xD360` | `0x18000D360` |
| 44 | `?SetBoxOrigin@Factory@Box@DocumentDimensions@@QEAAAEAV123@W4BoxOrigin@3@@Z` | `0xD370` | `0x18000D370` |
| 45 | `?SetColumnWidths@…vector<CoordinateBase<MilliPointCoordinateSystem>>…` | `0xD390` | `0x18000D390` |
| 46 | `?SetDimension@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBV?$DimensionBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z` | `0xD3D0` | `0x18000D3D0` |
| 47 | `?SetDoMarkBottomSide@Factory@Box@DocumentDimensions@@QEAAAEAV123@_N@Z` | `0xD3F0` | `0x18000D3F0` |
| 48 | `?SetDoMarkLeftSide@…@_N@Z` | `0xD400` | `0x18000D400` |
| 49 | `?SetDoMarkRightSide@…@_N@Z` | `0xD410` | `0x18000D410` |
| 50 | `?SetDoMarkTopSide@…@_N@Z` | `0xD420` | `0x18000D420` |
| 51 | `?SetFont@Factory@Box@DocumentDimensions@@QEAAAEAV123@V?$shared_ptr@$$CBVFont@ArtFont@@@std@@@Z` | `0xD430` | `0x18000D430` |
| 52 | `?SetFontSize@Factory@Box@DocumentDimensions@@QEAAAEAV123@N@Z` | `0xD4F0` | `0x18000D4F0` |
| 53 | `?SetLeftClearDistance@…CoordinateBase<MilliPoint>…` | `0xD500` | `0x18000D500` |
| 54 | `?SetLeftMargin@…` | `0xD510` | `0x18000D510` |
| 55 | `?SetLineStyle@Factory@Box@DocumentDimensions@@QEAAAEAV123@W4LineStyle@3@@Z` | `0xD520` | `0x18000D520` |
| 56 | `?SetLineWidth@…CoordinateBase<MilliPoint>…` | `0xD530` | `0x18000D530` |
| 57 | `?SetPrecision@Factory@Box@DocumentDimensions@@QEAAAEAV123@_K@Z` | `0xD540` | `0x18000D540` |
| 58 | `?SetRemoveZeros@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEB_N@Z` | `0xD550` | `0x18000D550` |
| 59 | `?SetRepresentationRectangle@…RectangleBase<MilliPoint>…` | `0xD560` | `0x18000D560` |
| 60 | `?SetRightClearDistance@…` | `0xD590` | `0x18000D590` |
| 61 | `?SetRightMargin@…` | `0xD5A0` | `0x18000D5A0` |
| 62 | `?SetRowHeights@…vector<CoordinateBase<MilliPoint>>…` | `0xD5B0` | `0x18000D5B0` |
| 63 | `?SetSeparationName@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBV?$basic_string…@Z` | `0xD5F0` | `0x18000D5F0` |
| 64 | `?SetTopClearDistance@…` | `0xD620` | `0x18000D620` |
| 65 | `?SetTopMargin@…` | `0xD630` | `0x18000D630` |
| 66 | `?SetUnit@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBVUnit@Localization@@@Z` | `0xD640` | `0x18000D640` |
| 67 | `?Visit@?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@UEAA_NAEBVBox@DocumentDimensions@@@Z` | `0xD660` | `0x18000D660` |
| 68 | `?Visit@?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@UEAA_NAEAVBox@DocumentDimensions@@@Z` | `0xD660` | `0x18000D660` |
| 69 | `?kModuleID@DimensionsModule@DocumentDimensions@@2HB` | `0x1E550` | `0x18001E550` |

> As linhas 30/31/34/38/40 estão abreviadas só na coluna de texto (`…`) para caber na tabela;
> a string mangled completa de cada uma está no dump (`rag/sources/DocumentDimensions_v240.strings.txt`)
> e o VA é o medido na export directory.

Assinaturas reconstruídas das mangled names (FATO de assinatura, **não** de comportamento):

```
Create  @0x18000DB60  static std::unique_ptr<ArtDoc::Module> DimensionsModule::Create()
ctor Box@0x18000A390   Box(DocumentDimensions::PrivateKey, const BoxProperties&)
ctor Factory@0x18000A6D0  Factory(const ArtDoc::Document&, const BoxProperties&)
SetDimension(const YAGL::DimensionBase<YAGL::MilliPointCoordinateSystem>&)
SetRepresentationRectangle(const YAGL::RectangleBase<YAGL::MilliPointCoordinateSystem>&)
SetTopMargin / SetBottomMargin / SetLeftMargin / SetRightMargin   (const CoordinateBase<MilliPoint>&)
SetTopClearDistance / SetBottomClearDistance / SetLeftClearDistance / SetRightClearDistance  (idem)
SetRowHeights / SetColumnWidths  (const std::vector<CoordinateBase<MilliPoint>>&)
SetFont(std::shared_ptr<const ArtFont::Font>)      SetFontSize(double)
SetLineStyle(DocumentDimensions::Box::LineStyle)  SetLineWidth(const CoordinateBase<MilliPoint>&)
SetArrowHead(DocumentDimensions::Box::ArrowHead)  SetBoxOrigin(DocumentDimensions::Box::BoxOrigin)
SetUnit(const Localization::Unit&)   SetPrecision(size_t)   SetRemoveZeros(const bool&)
SetSeparationName(const std::string&)
GetResult() -> std::unique_ptr<DocumentDimensions::Box>
GetBoxProperties() -> const BoxProperties&
```

### 2.2 Tipos (RTTI) — **59 descritores distintos**, **9 pertencem ao módulo**

RTTI próprios (`TypeDescriptor` `.?AV…@DocumentDimensions@@`, arquivo `rag/sources/DocumentDimensions_v240.strings.raw.txt`):

```
.?AV?$ConstVisitor@VArrow@DocumentDimensions@@@ArtDoc@@
.?AV?$ConstVisitor@VBox@DocumentDimensions@@@ArtDoc@@
.?AV?$Visitor@VArrow@DocumentDimensions@@@ArtDoc@@
.?AV?$Visitor@VBox@DocumentDimensions@@@ArtDoc@@
.?AVArrow@DocumentDimensions@@
.?AVBox@DocumentDimensions@@
.?AVDimensionsModule@DocumentDimensions@@
.?AVPDFPlusDimensionsBoxWriter@DocumentDimensions@@
.?AVRowsAndColumnsCorrectedError@DocumentDimensions@@
.?AVPDFPlusDimensionsReader@?A0x655479c5@@     (namespace anônimo do próprio módulo)
```

Hierarquia (dos vtables exportados + RTTI de base): `Box` herda de
`ArtDoc::Detail::ListItem<ArtDoc::ContentObject>` **e** `ArtDoc::Visitable` (2 vtables,
`??_7Box@…6B?$ListItem…` e `??_7Box@…6BVisitable…`); `DimensionsModule` herda de `ArtDoc::Module`
(vtable `??_7DimensionsModule…` + `??_8DimensionsModule…` para o ajuste de base);
`RowsAndColumnsCorrectedError` herda de `std::runtime_error` (por RTTI `.?AVruntime_error@std@@`
e vtable própria).

> **Não existe** classe exportada `Dimension` nem `Dimensions` nesta DLL. O tipo de objeto é
> **`DocumentDimensions::Box`**; `Dimensions` só aparece como string (nome de módulo/grupo).

### 2.3 Imports — **328 símbolos** em **22 DLLs**

| # | DLL | símbolos |
|---:|---|---:|
| 101 | `Document.dll` | 101 |
| 42 | `PDFAccessLayer.dll` | 42 |
| 40 | `MSVCP140.dll` | 40 |
| 23 | `KERNEL32.dll` | 23 |
| 21 | `StructuralDesignImportProfile.dll` | 21 |
| 17 | `Localization.dll` | 17 |
| 16 | `VCRUNTIME140.dll` | 16 |
| 12 | `api-ms-win-crt-runtime-l1-1-0.dll` | 12 |
| 12 | `YAGL.dll` | 12 |
| 11 | `BasicFrameworkCoreLayer.dll` | 11 |
| 10 | `ArtSys.dll` | 10 |
| 4 | `libxmlGlue.dll` | 4 |
| 4 | `PDFObjectLayer.dll` | 4 |
| 3 | `libxml.dll` | 3 |
| 3 | `api-ms-win-crt-heap-l1-1-0.dll` | 3 |
| 3 | `ADT.dll` | 3 |
| 2 | `api-ms-win-crt-math-l1-1-0.dll` | 2 |
| 1 | `api-ms-win-crt-{string,stdio,convert}-l1-1-0.dll` | 1 cada |
| 1 | `VCRUNTIME140_1.dll` | 1 |
| 0 | `WS2_32.dll` | 0 *(importada por causa de `boost::asio`, cujo RTTI está no binário — `asio.misc`)* |

Imports de `Localization.dll` (17) — é a fonte do texto/unidade das cotas:

```
Unit::Unit(), Unit::Unit(const Unit&), Unit::Unit(Unit&&), operator=(…)
Localization::MillimeterUnit(), ::CentimeterUnit(), ::InchUnit(), ::PointUnit()
Localization::GetString(double, size_t, const std::string&)                     // valor cru
Localization::GetString(const Quantity&, const Unit&, size_t, bool,
                        const std::string&, const std::string&, const std::string&) // formatado
Quantity::Quantity(double, const Unit&),  Quantity::GetValueForUnit(const Unit&)
operator==(const Unit&, const Unit&),  operator!=(const Unit&, const Unit&)
```

Ou seja: **a conversão numérica→texto com unidade e casas decimais é delegada a `Localization.dll`**;
este módulo decide *quais* parâmetros passar.

---

## 3. Strings de superfície (FATO — offsets de arquivo no blob medido)

| string | offset no arquivo | RVA (para xref) | observação |
|---|---:|---:|---|
| `Unsupported length of Rectangle array` | `0x1D140` | `0x1EB40` | erro |
| `Unsupported Unit` | `0x1D168` | `0x1EB68` | erro |
| `id` | `0x1D17C` | `0x1EB7C` | chave de atributo |
| `format` | `0x1D180` | `0x1EB80` | chave de atributo |
| `dimension.bounds` | `0x1D188` | `0x1EB88` | chave de atributo |
| `[width] [unit]` | `0x1D1A0` | `0x1EBA0` | fragmento de formato de texto |
| `[height] [unit]` | `0x1D1B0` | `0x1EBB0` | fragmento de formato de texto |
| `unit` | `0x1D1C0` | `0x1EBC0` | nome de atributo/variável |
| `decimals` | `0x1D1C8` | `0x1EBC8` | nome de atributo/variável |
| `mindecimals` | `0x1D1D8` | `0x1EBD8` | nome de atributo/variável |
| `Unsupported Font` | `0x1D208` | `0x1EC08` | erro |
| `Unsupported Arrowhead Size` | `0x1D220` | `0x1EC20` | erro |
| `Unsupported Arrowhead Style` | `0x1D240` | `0x1EC40` | erro |
| `Dimensions` | `0x1D278` | `0x1EC78` | nome de grupo/classe serializado |
| `Import Profile without line attributes for 'Dimensions' group` | `0x1D288` | `0x1EC88` | aviso de import profile |
| `Non-matching type` | `0x1D2C8` | `0x1ECC8` | erro de leitura |
| `Non-matching group` | `0x1D2E0` | `0x1ECE0` | erro de leitura |
| `LastModified` | `0x1D790` | `0x1F190` | atributo de metadado |
| `,.0123456789cminpt` | `0x1D7B9` | `0x1F1B9` | charset + sufixos de unidade `cm`/`in`/`pt` |
| `mindecimals:0;` | `0x1D7D0` | `0x1F1D0` | template CSS/estilo |
| `decimals:` (`unit:` logo após) | `0x1D7D3` | `0x1F1D3` | template CSS/estilo |
| `; ` | `0x1D7E0` | `0x1F1E0` | separador do template |
| `] [unit] ` | `0x1D800` | `0x1F200` | template |
| `width` | `0x1D80C` | `0x1F20C` | variável do template |
| `h` | `0x1D810` | `0x1F210` | variável curta do template |
| `height` | `0x1D814` | `0x1F214` | variável do template |
| `id:dimension.bounds; ` | `0x1D820` | `0x1F220` | template |
| `</span>.">` | `0x1D838` | `0x1F238` | fecho do envelope XML/rich-text |
| `<span variable="` | `0x1D848` | `0x1F248` | abertura do envelope XML/rich-text |
| `Default` | `0x1D860` | `0x1F260` | prefixo do nome de estilo |
| `Dimensions and text` | `0x1D868` | `0x1F268` | nome de estilo padrão (`Default.Dimensions and text`) |
| `Esko_DimensionObject` | `0x1CB88` | `0x1E588` | chave PDF+ (writer/reader) |
| `Dimensions module` | `0x1CBA0` | `0x1E5A0` | nome de módulo (`GetName`) |
| `Arrowhead` | `0x1D040` | `0x1EA40` | nome de atributo/enum |
| `E:\Develop\1_sources\ArtProPlus_24.03\CMake_Output_Release\boost\install\include\boost/token_functions.hpp` | — | — | caminho de build (boost `tokenizer`) |

Leitura do bloco `0x1D7A0–0x1D980` (bytes não imprimíveis trocados por `.`):

```
… ,.0123456789cminpt … mindecimals:0; . ;  … decimals: … unit: … ] [unit] … width … height
… id:dimension.bounds; … </span>."> … <span variable=" … Default . Dimensions and text …
```

**Fato:** existe no `.rdata` um conjunto coerente de fragmentos de um elemento `<span variable="…">`
com `id:dimension.bounds;` e diretivas `width`, `height`, `unit:`, `decimals:`, `mindecimals:0;`,
mais o par `[width] [unit]` / `[height] [unit]`.
> **Hipótese:** é o template com que este módulo compõe o texto das cotas (largura/altura numéricas +
> unidade + casas decimais) e esse template é serializado como atributo de estilo/variável.
> **Teste:** no Ghidra, achar xrefs ao RVA `0x1EB88` e ao bloco `0x1F1D0`; verificar quais funções
> montam a `std::string` final e com que ordem de `Localization::GetString`.

**Fato:** `Esko_DimensionObject` é a única chave PDF+ com prefixo `Esko_` no binário, e
`PDFPlusDimensionsBoxWriter` / `PDFPlusDimensionsReader` existem como classes (RTTI), embora
**não sejam exportadas**.
> **Hipótese:** o objeto é gravado no PDF+ sob `Esko_DimensionObject` (`PieceInfo`), com os
> atributos `dimension.bounds`, `format`, `unit`, `decimals`, `mindecimals`, `LastModified`.
> **Teste:** abrir no Ghidra os vtables em `.rdata` (`0x1E5xx`) e seguir as xrefs da string `0x1E588`;
> confirmar `PDFObjectLayer`/`PDFAccessLayer` calls.

### 3.1 Ausência relevante (FATO)

- **Nenhuma string UTF-16 de UI** (menu, tooltip, diálogo) — o dump não traz rótulos como
  “Add Dimensions”, “Distance”, “Extension”, “Offset”, “Precision” como texto de interface; só os
  identificadores técnicos acima (`unit`, `decimals`, `width`, `height`, `Arrowhead`).
- **Nenhum import de Qt** — consistente com módulo de modelo/documento, não de UI.

> Consequência: rótulos de menu/diálogo **não são evidência deste binário**. A pendência de UI é do
> agente `comportamento` (CAP na GUI v24.03.10017), não desta triagem.

---

## 4. Dependências e cadeia de módulos (FATO)

### 4.1 Quem importa `DocumentDimensions.dll`

Varredura `findstr /M /L /C:"DocumentDimensions" *.dll *.exe` no diretório `Contents\Windows`
(299 arquivos): **3 ocorrências** — `DocumentDimensions.dll` (ela mesma), `DocumentMarks.dll`,
`NDLModelLocal.dll`. `ArtPro+.exe` **não** importa diretamente.

**`NDLModelLocal.dll`** — 18 símbolos importados (lado *criação/edição* da cota):

```
DimensionsModule::Create
Factory<Box>(const ArtDoc::Document&, const BoxProperties&)
SetBoxOrigin, SetSeparationName, SetUnit, SetRowHeights, SetColumnWidths, SetFont
GetResult, GetBoxProperties, Box::~Box, Factory::~Factory
Visitor<Box>/ConstVisitor<Box> ctor + EndVisit
```
e strings próprias do mesmo assunto:
`'anonymous-namespace'::DimensionsImpl::AddDimensions`, `DimensionsImpl::SetDimensionsOptions`,
`DimensionsImpl::GetDimensionsProperties`, `DynamicMarkImpl::AddDimensionsMark`,
`Dimensions Mark`, `Dimensions and text`, `Dimensions`.

**`DocumentMarks.dll`** — 5 símbolos (lado *leitura/consumo* como marca):

```
Box::~Box, Factory<Box>(Document, BoxProperties), Factory::GetResult, Factory::~Factory, GetBoxProperties
```
mais a classe `DocumentMarks::PDFPlusDimensionsMark` com
`?GetBox@PDFPlusDimensionsMark@DocumentMarks@@QEBAAEBVBox@DocumentDimensions@@XZ`
(e `PDFPlusDimensionsMark(shared_ptr<const ArtPaint::FormPaint>)`), e as strings
`DocumentMarks_DimensionsMark_ReferenceID`, `DocumentMarks_DimensionsMark_ReferenceBounds`,
`PDFPlusDimensionsMark_OriginalReferenceName`, `DynamicObject_PDFPlusDimensions`,
`Invalid source content for dimensions mark`,
`NDLTaskMessages.DocumentMarks.kDimensionsMarkDimensionalReferenceReset`.

### 4.2 Cadeia observada

```
NDLModel (UI/command layer)      : DimensionsImpl::AddDimensions / SetDimensionsOptions
        └─ NDLModelLocal.dll     : importa DimensionsModule::Create + Factory<Box> setters
              └─ DocumentDimensions.dll : Box + Arrow + Factory + PDFPlusDimensions{BoxWriter,Reader}
                    ├─ Document.dll (101)            modelo de documento / ContentObject
                    ├─ YAGL.dll (12)                 DimensionBase/RectangleBase/PointBase/MilliPoint
                    ├─ Localization.dll (17)         Unit/Quantity/GetString (unidade+decimais)
                    ├─ StructuralDesignImportProfile.dll (21)  grupo 'Dimensions' do import profile
                    ├─ PDFAccessLayer.dll (42) + PDFObjectLayer.dll (4) + libxml(-Glue)  serialização PDF+
                    └─ ArtSys (erros) / BasicFrameworkCoreLayer / ADT
        └─ DocumentMarks.dll     : PDFPlusDimensionsMark consome Box (GetBox) e vira marca
```

> **Hipótese:** `Prepress > Add Dimensions` cria um `Box` via `Factory` (geometria das setas/linhas +
> texto) e o `DocumentMarks` o embrulha como `PDFPlusDimensionsMark` (objeto "Dimensions" da categoria
> do painel de marcas). **Teste:** xrefs de `DimensionsImpl::AddDimensions` em `NDLModelLocal.dll`
> (não está no escopo desta passada) + captura GUI.

---

## 5. Alvos para o Ghidra (nominais; endereços medidos, comportamento NÃO medido)

| prioridade | símbolo | VA | por que |
|---:|---|---|---|
| 1 | `DimensionsModule::Create` (ord 34) | `0x18000DB60` | ponto de entrada usado por `NDLModelLocal`; registra o módulo (`kModuleID` `0x18001E550`, `GetName` `0x18000DBD0`) |
| 2 | `Factory<Box>::Factory(const Document&, const BoxProperties&)` (ord 8) | `0x18000A6D0` | construtor que traduz `BoxProperties` em geometria; revela defaults e unidades |
| 3 | `Factory<Box>::GetResult` (ord 40) | `0x18000B630` | monta o `Box` final (sequência de setas/linhas/texto) |
| 4 | `Factory<Box>::GetDistanceString` (privado, ord 38) | `0x18000B3C0` | formatação numérica→texto (precisão, `RemoveZeros`, unidade) |
| 5 | `Factory<Box>::AddDimensionArrow` (privado, ord 30) | `0x18000AF10` | geometria da cota (seta, linha de extensão, offset, rótulo) |
| 6 | `Factory<Box>::AddGridLine` (privado, ord 31) | `0x18000B0D0` | linhas de grade de linhas/colunas (`SetRowHeights`/`SetColumnWidths`) |
| 7 | `Box::Box(PrivateKey, const BoxProperties&)` (ord 5) | `0x18000A390` | inicialização do objeto; relação com `BoxProperties` |
| 8 | `Box::GetBoxProperties` (ord 37) | `0x18000B3B0` | layout de `BoxProperties` (struct) |
| 9 | `Box::Clone` (ord 32) | `0x18000B360` | semântica de cópia (o que é persistido) |
| 10 | `Box::Accept` visitor (ords 28/29) | `0x18000ADB0`, `0x18000AE60` | dispatch para `DocumentMarks`/`NDLModelLocal` |
| 11 | bloco de setters (ords 41–66) | `0x18000D340`–`0x18000D640` | maioria é store de 1 linha; ler em conjunto para o layout de `BoxProperties` |
| 12 | `RowsAndColumnsCorrectedError` (ord 10) | `0x180018000` | condição de erro “linhas/colunas corrigidas” (validação) |
| 13 | `PDFPlusDimensionsBoxWriter` / `PDFPlusDimensionsReader` | **desconhecido** (não exportados) | achar por xref da string `0x1E588` (`Esko_DimensionObject`) e pelos vtables em `.rdata` `0x1E5xx` |

Alvos de string para xref: `0x1EB88` (`dimension.bounds`), `0x1E588` (`Esko_DimensionObject`),
bloco de template `0x1F1B9`–`0x1F280`.

> Enums citados nas assinaturas — `DocumentDimensions::Box::{ArrowHead, BoxOrigin, LineStyle}` — têm
> **valores numéricos desconhecidos**; obter no Ghidra ou por comportamento.

---

## 6. Fatos, hipóteses e desconhecidos (resumo)

### Fatos
1. `DocumentDimensions.dll` = 194 992 B, SHA-256 `C3B59A54…F01DFB`, PE32+ x64, MSVC 19.38.33134, sem packer, sem Qt, sem CLR, Authenticode Esko válido.
2. 70 exports nomeados, 9 RTTI próprios, 328 imports em 22 DLLs, 394 funções em `.pdata`.
3. Tipos próprios: `Box` (+`Box::Factory`, `BoxProperties`, enums `ArrowHead`/`BoxOrigin`/`LineStyle`), `Arrow`, `DimensionsModule`, `RowsAndColumnsCorrectedError`, `PDFPlusDimensionsBoxWriter`, `PDFPlusDimensionsReader`.
4. API de criação é uma cadeia fluente de setters (`Set*` → `GetResult()`), com geometria em `YAGL::MilliPointCoordinateSystem` e texto via `Localization::Unit`/`Quantity`/`GetString`.
5. `NDLModelLocal.dll` importa 18 símbolos (criação) e `DocumentMarks.dll` importa 5 (consumo via `PDFPlusDimensionsMark::GetBox`).
6. Strings de chave/serialização: `Esko_DimensionObject`, `dimension.bounds`, `mindecimals:0;`, `decimals:`, `unit:`, `<span variable="`, `[width] [unit]`, `[height] [unit]`, `Default.Dimensions and text`.
7. Mensagens de erro presentes: `Unsupported Unit`, `Unsupported Font`, `Unsupported Arrowhead Size`, `Unsupported Arrowhead Style`, `Unsupported length of Rectangle array`, `Non-matching group`, `Non-matching type`, `Import Profile without line attributes for 'Dimensions' group`.
8. **`kModuleID` lido**: o `const int` exportado em RVA `0x1E550` vale **`0x44696D73`** (bytes no arquivo `73 6D 69 44` = `smiD`; lido MSB→LSB soletra `Dims`), um FourCC de módulo.

### Hipóteses
- **H1** — O texto da cota é montado a partir do template `<span variable=…>` + `Localization::GetString(Quantity, Unit, precision, removeZeros, decimals, mindecimals, unitSuffix)`. *Teste:* xrefs ao bloco `0x1F1B9`.
- **H2** — `Set*Side(bool)` (top/bottom/left/right) controla quais lados recebem cota; `Margin` = distância da caixa, `ClearDistance` = folga até o texto/linha. *Teste:* pseudocódigo de `AddDimensionArrow` + captura GUI alterando cada opção.
- **H3** — `SetRowHeights`/`SetColumnWidths` geram grade interna (`AddGridLine`) usada quando a cota é de tabela/grade, não de caixa simples. *Teste:* pseudocódigo de `AddGridLine` e `GetResult`.
- **H4** — A serialização PDF+ grava o objeto sob `Esko_DimensionObject` e é lida por `PDFPlusDimensionsReader` (namespace anônimo) para reconstruir o `Box`. *Teste:* Ghidra nos vtables + abrir um PDF+ com dimensões gerado pelo original.

### Desconhecidos (perguntas objetivas)
- **D1** — Valores default de `precision`, `removeZeros`, `fontSize`, `lineWidth`, margens e `clearDistance`: não estão em string; exigem pseudocódigo (`Factory` ctor) ou comportamento.
- **D2** — Valores numéricos de `ArrowHead`, `BoxOrigin` e `LineStyle` (o `kModuleID` já foi lido: `0x44696D73`).
- **D3** — Esquema completo do dicionário PDF+ (`Esko_DimensionObject`) e dos atributos `format`/`LastModified`.
- **D4** — Rótulos de UI, atalho Ctrl+Shift+L e categoria `Dimensions` no painel: **não medidos aqui** (nenhuma string UTF-16 de UI neste DLL) — pendência de `comportamento`.
- **D5** — Se `DocumentMarks.dll` cria a marca sozinho ou se depende de `NDLModelLocal` para instanciar o `Box` (os dois importam `Factory`).

---

## 7. Confiança

| afirmação | confiança | base |
|---|---|---|
| identidade/compilador/assinatura | **alta** | DIE + header + Authenticode |
| contagem de exports/RTTI/imports | **alta** | parsing direto das tabelas |
| nomes de tipos e assinaturas | **alta** | mangled names exportadas (fonte primária) |
| cadeia de dependência | **alta** | import tables de `NDLModelLocal`/`DocumentMarks` |
| papel do template XML/estilo | **média** | strings contíguas em `.rdata`; sem xref ainda |
| comportamento de cada setter e defaults | **baixa** | só nomes — exige Ghidra/comportamento |

---

## 8. Reprodução (comandos e exits)

```powershell
(Get-FileHash '<dir>\DocumentDimensions.dll' -Algorithm SHA256).Hash   # -> C3B59A54…F01DFB
diec -j '<dir>\DocumentDimensions.dll' > rag\sources\DocumentDimensions_v240.diec.json   # exit 0
strings64 -n 8 '<dir>\DocumentDimensions.dll' > rag\sources\DocumentDimensions_v240.strings.raw.txt  # exit 0 (744 linhas)
python scripts\inspect_pe.py '<dir>\DocumentDimensions.dll'    # exit 0, MAS lê ArtPro+.exe (bug de argv)
Get-AuthenticodeSignature '<dir>\DocumentDimensions.dll'       # Status=Valid, CN=Esko Software
findstr /M /L /C:"DocumentDimensions" *.dll *.exe              # exit 0 -> 3 arquivos
```

Parsing PE/exports/imports/RTTI feito com script próprio fora do repositório
(`%TEMP%\opencode\pe_dd.py`, `imp_dd.py`, `exp.py`) porque `scripts/inspect_pe.py` está fixo em
`ArtPro+.exe`.
