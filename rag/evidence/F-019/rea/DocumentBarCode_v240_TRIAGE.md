# Triagem estática — DocumentBarCode.dll + ArtProBarcodes.dll (v24.03.10017)

- **Feature:** F-019 (Barcode — `Prepress > Add Barcode` / `Convert to Barcode`)
- **Versão de referência:** Esko ArtPro+ **24.03.10017**
- **Diretório:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\`
- **Data da medição:** 2026-12-01
- **Agente:** `rea` (triagem; pseudocódigo é do `ghidra`)
- **Escopo:** identidade, superfície (exports/imports/RTTI/strings), dependências, alvos para o Ghidra.
  Nada aqui prova comportamento de UI ou valores default.

## 0. Identidade medida

| | DocumentBarCode.dll | ArtProBarcodes.dll |
|---|---|---|
| bytes | **783 280** | **666 544** |
| SHA-256 | `8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E` | `5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3` |
| formato | PE32+ (x86_64), DLL | PE32+ (x86_64), DLL |
| compilador | Microsoft Visual C/C++ 19.38.33134 [C++] | idem |
| linker | Microsoft Linker 14.38.33134 | idem |
| toolset | Visual Studio 2022 (17.8) | idem |
| assinatura | Windows Authenticode (PKCS #7), presente no DIE | idem |
| outros | Debug data: POGO | Debug data: POGO |
| exports | **308** (ordinal base 1, export dir RVA 0x8D4A0 / 31 248 B) | **1457** |
| funções (Ghidra) | 2 746 | 1 878 |
| strings definidas (Ghidra) | 2 078 | 2 741 |

**Fato.** Os dois binários são nativos MSVC 19.38 (não gerenciados, não Qt, não embalados/packed), assinados
com Authenticode. `diec -j` (instrumento) reporta compiler/linker/toolset/sign tool/POGO idênticos nos dois.

Comandos executados (exit 0 nos quatro):

```
diec -j  <...>\DocumentBarCode.dll  > rag/sources/DocumentBarCode_v240.diec.json     # exit=0
diec -j  <...>\ArtProBarcodes.dll   > rag/sources/ArtProBarcodes_v240.diec.json      # exit=0
strings64 -n 8 <...>\DocumentBarCode.dll > rag/sources/DocumentBarCode_v240.strings.raw.txt   # exit=0
strings64 -n 8 <...>\ArtProBarcodes.dll  > rag/sources/ArtProBarcodes_v240.strings.raw.txt    # exit=0
```

### 0.1 Seções (REA `binary_overview`)

`DocumentBarCode.dll` — image base `0x180000000`:

| seção | range | tamanho |
|---|---|---|
| .text | `0x180001000`–`0x18006D000` | 442 368 |
| .rdata | `0x18006D000`–`0x1800A5000` | 229 376 |
| .data | `0x1800A5000`–`0x1800B9000` | 81 920 |
| .pdata | `0x1800B9000`–`0x1800BE000` | 20 480 |
| .rsrc | `0x1800BE000`–`0x1800BF000` | 4 096 |
| .reloc | `0x1800BF000`–`0x1800C1000` | 8 192 |

`ArtProBarcodes.dll` — image base `0x180000000`:

| seção | range | tamanho |
|---|---|---|
| .text | `0x180001000`–`0x180063000` | 401 408 |
| .rdata | `0x180063000`–`0x18009A000` | 225 280 |
| .data | `0x18009A000`–`0x18009F000` | 20 480 |
| .pdata | `0x18009F000`–`0x1800A3000` | 16 384 |
| .rsrc | `0x1800A3000`–`0x1800A4000` | 4 096 |
| .reloc | `0x1800A4000`–`0x1800A6000` | 8 192 |

> **Fato (armadilha de ferramenta).** `python scripts/inspect_pe.py <dll>` **ignora `argv`**: o script tem
> caminho fixo para `ArtPro+.exe` (`scripts/inspect_pe.py:5`). A saída que ele imprime (9 seções, `.text`
> VSize `0x12D238B`) é do **executável principal**, não destes DLLs. Para cabeçalhos de PE desta triagem
> foi usado `rea.inspect_pe_imports` / `binary_overview`. O script não foi alterado (fora do escopo do `rea`).

## 1. Divergência de hash com as triagens de 2026-11-19 — NÃO REUTILIZAR

`docs/reverse-engineering/DocumentBarCode_AUTO_TRIAGE.md` e `ArtProBarcodes_AUTO_TRIAGE.md` (gravados em
2026-11-21, medidos em 2026-11-19) descrevem **outro build**:

| arquivo | triagem 2026-11-19 | medido agora (v240 em disco) |
|---|---|---|
| DocumentBarCode.dll | 834 600 B, `6cfae2168d2fb643242f81f118dc387ba0c6f2f354ac18f40239c831f321d8ae` | 783 280 B, `8dfa89ce…94cb8e` |
| ArtProBarcodes.dll | 667 176 B, `21527646c7e0c19e5fb323727dd02282e3c6c42506d2f4682c4652dedf7eb134` | 666 544 B, `5fea6960…f089f3` |

Contagens, exports e strings das triagens antigas **não valem** para este par de binários. O `manifest.json`
de F-019 usa exclusivamente o hash medido agora de `DocumentBarCode.dll`.

## 2. Superfície — DocumentBarCode.dll (camada de documento ArtDoc)

Imports por DLL (176 funções de `BarCodeWrapper.dll` = modelo de parâmetros; 355 de `Document.dll`; 6 de
`DocumentEdit.dll`; 46 de `PDFAccessLayer.dll`; 31 de `YAGL.dll`; 21 de `ArtSys.dll`; 13 de
`VariableEngine.dll`; 5 de `Localization.dll`; 4 de `PDFObjectLayer.dll`; 3 de `FontLayer.dll`; 11 de
`BasicFrameworkCoreLayer.dll`; 2 de `WS2_32.dll`; 23 de `KERNEL32.dll`; CRT MSVCP140/VCRUNTIME140/api-ms-*).

Classes RTTI presentes (amostra; `.?AV` conta 460 linhas no dump, `??_7` 19 linhas):

- `BarCode@DocumentBarCode`, `ConvertedBarCode@DocumentBarCode`, `ConvertedBarCodeInfo@DocumentBarCode`
- `BarCodeModule@DocumentBarCode`, `AddBarCodeAction`, `ClearCodeAction`, `CodeAction`, `ParametersAction`
- `BarCodeError`, `BarCodeVersionError`, `Margins`, `BearerBars`
- visitors: `Visitor`/`ConstVisitor`/`SimpleVisitor` especializados em `BarCode` e `ConvertedBarCode`
- tipos do wrapper de parâmetros visíveis por RTTI: `NarrowBarRatio@BarCodeWrapper`, `NarrowBarWidth@BarCodeWrapper`,
  `BearerBars@BarCodeWrapper`, e `?$Value@W4Type@BarCodeWrapper@@` / `?$Storage@W4Type@BarCodeWrapper@@` (enum `Type`)

### 2.1 Exports prioritários (endereço VA, nomes exatos do export table)

| endereço | export | papel declarado pelo nome |
|---|---|---|
| `0x18000DC30` | `??0BarCode@DocumentBarCode@@QEAA@AEBVParameters@BarCodeWrapper@@@Z` | ctor `BarCode` a partir de `BarCodeWrapper::Parameters` |
| `0x18000DCC0` | `??0BarCode@DocumentBarCode@@QEAA@W4Type@BarCodeWrapper@@AEBV…string…@Z` | ctor `BarCode` com tipo + código |
| `0x18000DA80` | `??0BarCode@DocumentBarCode@@IEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z` | ctor de clone |
| `0x18000E340` | `??1BarCode@DocumentBarCode@@UEAA@XZ` | dtor |
| `0x1800265C0` | `??0ConvertedBarCode@DocumentBarCode@@QEAA@XZ` | ctor `ConvertedBarCode` |
| `0x18001F060` | `?Create@BarCodeModule@DocumentBarCode@@SA…unique_ptr@VModule@ArtDoc…XZ` | fábrica do módulo (registro) |
| `0x18001F120` | `?IsBarCodeTypeSupported@BarCodeModule@DocumentBarCode@@QEBA_NW4Type@BarCodeWrapper@@@Z` | suporte a tipo |
| `0x180028B40` | `?ConvertToBarCode@DocumentBarCode@@YAPEAVConvertedBarCode@1@…` | conversão (`Convert to Barcode`) |
| `0x180006460` | `??0AddBarCodeAction@DocumentBarCode@@QEAA@…` | ação de inserção |
| `0x180007720` | `?DoActionSelf@AddBarCodeAction@DocumentBarCode@@MEAAXXZ` | execução da ação |
| `0x1800089B0` | `?GetBarCode@AddBarCodeAction@DocumentBarCode@@QEBAAEAVBarCode@2@XZ` | resultado da ação |
| `0x180030700` | `?GetNarrowBarRatio@DocumentBarCode@@YA?AV?$optional@N@std@@AEBVBarCode@1@@Z` | getter narrow bar ratio |
| `0x180030940` | `?SetNarrowBarRatio@DocumentBarCode@@YAXAEAVBarCode@1@AEBV?$optional@N@std@@@Z` | setter narrow bar ratio |
| `0x180030F70` | `?SetNarrowBarWidth@DocumentBarCode@@YAX…optional@N…` | setter narrow bar width |
| `0x1800311F0` | `?SetNarrowBarWidthAndRatio@DocumentBarCode@@YAX…optional@N…@5…` | width **e** ratio juntos |
| `0x18000FD40` | `?GetMulticolorSeparations@BarCode@DocumentBarCode@@QEBAAEBV?$optional@…ColorList…` | separações multicolor |
| `0x18000FE40` | `?SetMulticolorSeparations@BarCode@DocumentBarCode@@QEAAX…optional@…ColorList…` | idem (método) |
| `0x1800304A0` | `?SetMulticolorSeparations@DocumentBarCode@@YAX…` | idem (função livre) |
| `0x18002C5C0` | `?SetHeight@DocumentBarCode@@YAXAEAVBarCode@1@N@Z` | altura |
| `0x180045CA0` | `?SetOutputResolution@DocumentBarCode@@YAX…optional@N…` | resolução de saída |
| `0x18002E910` | `?SetMagnification@DocumentBarCode@@YAXAEAVBarCode@1@N@Z` | magnificação |
| `0x180022610` | `?SetBarWidthReduction@DocumentBarCode@@YAXAEAVBarCode@1@N@Z` | bar width reduction |
| `0x1800228A0` | `?SetBarWidthReductionAndDeviceCompensation@…` | BWR + compensação |
| `0x18002B520` | `?SetDeviceCompensation@DocumentBarCode@@YAXAEAVBarCode@1@N@Z` | compensação de dispositivo |
| `0x1800608B0` | `?SetHumanReadable@DocumentBarCode@@YAXAEAVBarCode@1@_N@Z` | texto legível |
| `0x18002EFA0` | `?SetMargins@DocumentBarCode@@YAX…optional@UMargins@DocumentBarCode…` | margens |
| `0x180022FB0` | `?SetBearerBars@DocumentBarCode@@YAX…optional@UBearerBars…` | bearer bars |
| `0x1800639A0` | `?SetType@DocumentBarCode@@YAXAEAVBarCode@1@W4Type@BarCodeWrapper@@@Z` | tipo/simbolologia |
| `0x180023C80` | `??0ClearCodeAction@DocumentBarCode@@QEAA@AEAVContent@ArtDoc@@…` | limpar código |
| `0x18005C920` | `?AddCheckDigit@DocumentBarCode@@YAXAEAVContent@ArtDoc@@…_N@Z` | dígito verificador |
| `0x18005CA80` | `?AddCheckDigits@DocumentBarCode@@YAX…W4CheckDigits@MSIParameters@BarCodeWrapper@@@Z` | dígitos MSI |
| `0x18002DD90` | `?GetOrCreateConvertedBarCodeLayer@DocumentBarCode@@YA…` | camada do barcode convertido |
| `0x18002E370` / `0x18002E4B0` | `?FlattenLayers@DocumentBarCode@@YAX…` | achatamento de camadas |

Nenhuma dessas funções foi decompilada nesta etapa.

### 2.2 Strings — DocumentBarCode.dll

Arquivo: `rag/sources/DocumentBarCode_v240.strings.raw.txt` (dump) e
`rag/sources/DocumentBarCode_v240.strings.txt` (amostra filtrada, 781 linhas).

**Fato (existe a string; nada sobre comportamento):**

- Propriedades/parâmetros (ASCII, `strings64`): `Bar Width Reduction`, `Device Compensation`, `CheckDigit`,
  `BearerBars`, `Magnification`, `NarrowBarWidth`, `AddonTextOnTop`, `Alignment`, `AllowNumericCompact`,
  `AllowTextCompact`, `AztecCellSize`, `AztecErrorCorrection`, `Codewords`,
  `CouponInterimGap`, `ErrorCorrection`, `ErrorCorrectionLevel`, `FontFamily`, `FontSize`,
  `FontStyle`, `GenerateText`, `InitialEncodingScheme`, `CompositeComponent`, `CompositeValue`,
  `AllSides`, `Compensation`, `Colorants`, `Encoding`, `EncodingDetails`, `EncodingScheme`, `CharPerUnit`,
  `DecimalInput`, `DefaultFont`, `Best Fit`.
- Propriedades de documento: `BarcodeAngleProperty`, `BarcodeHasInternalParameters`,
  `DataMatrixBarCodeUsesOptimalSize`.
- Mensagens: `"Bar code message "`, `"Barcode version error for barcode "`, `"Converted Barcode"`,
  `"Bar Codes"`, `"Dynamic Barcodes "`, `"First bar code"`, `"BARCODESH"`, `"Barcode module"`.
- `DATAMATRIX` (maiúsculas) e `Helvetica` (string presente; não se afirma que seja o default).

> **Fato.** O dump destes DLLs **não contém** rótulos de diálogo em UTF-16 (`strings64 -u -n 6` em
> `BarCodeWrapper.dll` não retorna nada para `narrow|quiet|check digit|magnification|separation`), e
> `DocumentBarCode.dll` não importa Qt. Logo a UI de barcode não está aqui.
> **Desconhecido:** em qual módulo vivem os rótulos do painel/diálogo. Candidato medido: `NDLModelLocal.dll`
> referencia `DocumentBarCode` 289 vezes (ver §4). Quem responde: `ghidra`/`comportamento` (captura da GUI).

## 3. Superfície — ArtProBarcodes.dll (motor de codificação legado ArtPro)

Imports por DLL: `ArtProKernel_ProcessorLib.dll` 46, `ArtDB.dll` 65, `ArtProCore.dll` 35, `ArtSys.dll` 19,
`ArtGenLib.dll` 18, `ArtXml.dll` 16, `ArtSysOld.dll` 15, `EGXMPlib.dll` 2, `KERNEL32.dll` 21,
CRT MSVCP140 47 / VCRUNTIME140 17 / VCRUNTIME140_1 1 / api-ms-* 23.

**Fato.** `ArtProBarcodes.dll` depende do núcleo legado ArtPro (`ArtDB::Object`, `jobstr`, `ArtProCore`),
**não** de `BarCodeWrapper.dll` nem de `DocumentBarCode.dll`: é um motor paralelo, do lado do documento ArtPro.

### 3.1 RTTI de simbolologia (152 linhas `.?AV`, 73 `??_7` no dump)

Classes de dados (`barXXXTyp`, 1:1 com a codificação) e criadores (`crebarXXX`):

- lineares: `barean13Typ` / `crebarean13`, `barean8Typ`, `barupcaTyp` / `crebarupca`, `barupceTyp`,
  `barcodabarTyp` / `crebarcodabar`, `baritfTyp`, `baritf14Typ` / `crebaritf14`, `baritf16Typ`,
  `barmsiTyp`, `barnewmsiTyp`, `barGS1_128Typ` / `crebarGS1_128`
- GS1 DataBar: `barGS1DataBarExpandedType`, `barGS1DataBarExpandedStackedType` e
  `crebarGS1DataBar<...>` (template), mais `?$crebarGS1DataBar@...@@`
- matriz: `BarECC200@DataMatrix`, `GS1DataMatrixCode@DataMatrix`, `?$DataMatrixCreator@VBarECC200@…`,
  `?$DataMatrixCreator@VGS1DataMatrixCode@…`, `BarQR`, `QRBarData`
- cupom/EAN128: `barcoupTyp`, `EAN128Parser`

### 3.2 Exports prioritários

| endereço | export |
|---|---|
| `0x180003050` | `??0barCode@@QEAA@XZ` / `??0barCode@@QEAA@AEBV0@@Z` (ctor) |
| `0x180005950` | `??1barCode@@UEAA@XZ` (dtor) |
| `0x180077148` | `??_7BarCodesController@@6B@` (vtable do controlador) |
| `0x18005E3A0` | `?Instance@BarCodesController@@SAAEAV1@XZ` (singleton) |
| `0x18005E650` | `?SelectBarCode@BarCodesController@@QEAAPEAVObject@ArtDB@@PEAUjobstr@@AEBVBarCode@@@Z` |
| `0x18005DFA0` / `0x18005E130` | `GetBegin` / `GetEnd` (iteração) |
| `0x18005DFB0` / `0x18005E2C0` | `BarCode::GetCode` / `BarCode::GetType` (retornam `uni16char_traits` = UTF-16) |
| `0x18005DEF0` / `0x18005E200` | `BarCode::GetBarWidthReduction` / `GetMagnification` (`Metric@ArtSys`) |
| `0x18002DD90` | `?GetBarCodeName@@YA?AV…string…W4BarID@@@Z` (nome por `BarID`) |
| `0x180025150` | `?GenerateBarcodeObjects@@YAPEAVObject@ArtDB@@PEAUjobstr@@W4BarID@@PEBVbarCode@@HHNNNNGHHNNHHHHHHHHHH@Z` |
| `0x180010470` | `?GenerateBarcodePaths@BarECC200@DataMatrix@@QEBAHPEAUjobstr@@PEAVList@ArtDB@@HHH@Z` |
| `0x18001C4C0` | `?GenerateBarcodePaths@BarQR@@QEAAHPEAUjobstr@@PEAVList@ArtDB@@HHH@Z` |
| `0x18002EE00` | `?InitializeBarcodes@@YAXXZ` (registro/init das simbolologias) |
| `0x18002DDF0` | `?GetBarcodeFromJob@@YAPEBVbarCreator@@AEBUjobstr@@PEAPEAVObject@ArtDB@@@Z` |
| `0x1800282C0` | `?GetBarcodeWidthReduction@@YAHAEBVbarCreator@@@Z` |
| `0x180026220` / `0x180026300` | `GetBarcodeClearAreaHeight` / `GetBarcodeCode` |
| `0x180023B30` | `?BarcodeCreatorToObject@@YAPEAVObject@ArtDB@@AEBVbarCreator@@GHHAEBVCreatorMatrix@2@@Z` |
| `0x18000C330`…`0x180010130` | família `BarECC200::Encode*` (Base256/EDIFACT/C40/X12/ASCII/Bitstream) |

> **Hipótese:** `ArtProBarcodes.dll` é o motor de encoding; `DocumentBarCode.dll` é a camada de objeto de
> documento (`ArtDoc::Content`) e usa `BarCodeWrapper.dll`/`BarCodeLib.dll` como motor novo. Confirmar com
> o grafo de chamadas de `Create@BarCodeModule` (0x18001F060) e de `ConvertToBarCode` (0x180028B40).

### 3.3 Strings — ArtProBarcodes.dll

Arquivo: `rag/sources/ArtProBarcodes_v240.strings.raw.txt` (dump) e
`rag/sources/ArtProBarcodes_v240.strings.txt` (amostra filtrada, 1170 linhas).

**Fato (strings existentes):**

- Nomes de simbolologia: `CODE 128`, `Code 128H`, `Data Matrix ECC 200`, `DATAMATRIX`, `GS1 DataBar-14`,
  `GS1 DataBar Expanded`, `GS1 DataBar Expanded Stacked`, `GS1 DATABAR LIMITED`, `GS1 DATAMATRIX`,
  `GS1-DataBar-Expanded`, `GS1-DataBar-Expanded-Stacked`, `GS1-DataBar-Limited`, `GS1-DataMatrix`.
- Mensagens de validação (prefixo `BAR/`): `BAR/INVALID BAR CODE DETECTED IN FILE`, `BAR/EAN MAGNIFICATION RANGE`,
  `BAR/ENTER MAGNIFICATION BETWEEN %d AND %d`, `BAR/INVALID CHARACTER IN NUMBER`, `BAR/SPACE NOT ALLOWED`,
  `BAR/THE MAXIMUM NUMBER OF BARS ALLOWED IS 15.`, `BAR/CODE 32 MUST HAVE EXACT 8 DIGITS + 1 CHECK DIGIT`,
  `BAR/LAETUS NUMBER MUST BE LESS THAN 131070`, `BAR/LAETUS NUMBER MUST BE LESS THAN 64570080`,
  `BAR/INPUT ENDS ON WHITESPACE`, `BAR/EXPECTED LEFT BRACKET`, `BAR/EXPECTED RIGHT BRACKET`,
  `BAR/FIRST DIGIT SHOULD BE ZERO`, `BAR/CODE CANNOT BE REPRESENTED AS …` (CIP 39, MSI MOD 11 + MOD 10, UPC-E).
- Mensagens com contagem: `EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED %d`,
  `UPC-E REQUIRES 8 OR 12 DIGITS, YOU ENTERED %d`, `CODE APB REQUIRES 7 DIGITS. YOU ENTERED %d`,
  `CODE GS1 DATABAR-14 REQUIRES 14 DIGITS. YOU ENTERED %d`, `CODE %s REQUIRES %d DIGITS, YOU ENTERED %d`,
  `CODE MUST HAVE AT LEAST %d Digit(s)`, `BARCODE/`, `BARCODES/CONFLICTING CODES`,
  `BARCODES/INVALID BARCODE`, `BARCODES/REPORTER`, `THIS OPERATION WILL CREATE AN INVALID BARCODE`,
  `Unknown barcode`, `BARCODE/NORMAL`, `BARCODE/BIG`, `BARCODE/SMALL`.
- Chaves de integração ArtPro: `ARTLINK/BARCODE`, `ARTLINK/BARCODE TYPE`, `ARTLINK/BARCODE CODE`,
  `ARTLINK/BARCODE MAGNIFICATION`, `ARTLINK/BARCODE CLEAR AREA HEIGHT`, `ARTLINK/BARCODE WIDTH REDUCTION`.

**Fato:** `BAR/EAN MAGNIFICATION RANGE` e `BAR/ENTER MAGNIFICATION BETWEEN %d AND %d` existem no binário.
**Desconhecido:** os limites numéricos usados. Só leitura da função (Ghidra) ou captura da mensagem na GUI.

## 4. Dependências medidas

Verificação por tabela de imports (REA) e por varredura do literal ASCII do nome do módulo em todos os
`*.dll`/`*.exe` do diretório `Contents\Windows` (Python, leitura binária):

| relação | evidência | contagem |
|---|---|---|
| `DocumentBarCode.dll` → `BarCodeWrapper.dll` | import table | 176 funções |
| `BarCodeWrapper.dll` → `BarCodeLib.dll` | import table | 83 funções |
| `BarCodeWrapper.dll` → `ArtProBarcodes.dll` | **nenhuma** | — |
| `DocumentBarCode.dll` → `ArtProBarcodes.dll` | **nenhuma** | — |
| `DocumentMarks.dll` → `DocumentBarCode.dll` | literal no binário | 71 ocorrências |
| `DocumentVariableData.dll` → `DocumentBarCode.dll` | literal | 33 |
| `NDLModelLocal.dll` → `DocumentBarCode.dll` | literal | 289 |
| `DocumentBarCodeTestSupport.dll`, `NDLModelLocalTestSupport.dll` | literal | 6 / 4 |
| `ArtProPDF.dll` → `ArtProBarcodes.dll` | literal | 1 |
| `DocumentArtPro.dll` → `ArtProBarcodes.dll` | literal | 1 |
| `Document.dll` → `BarCodeWrapper.dll` | literal | presente |

Cadeia observada:

```
DocumentBarCode.dll ──► BarCodeWrapper.dll ──► BarCodeLib.dll        (caminho ArtDoc, módulo novo)
                                 ▲
DocumentMarks / DocumentVariableData / NDLModelLocal ──► DocumentBarCode.dll

DocumentArtPro.dll / ArtProPDF.dll ──► ArtProBarcodes.dll ──► ArtProCore/ArtDB/ArtProKernel_ProcessorLib
                                                                          (caminho ArtPro legado)
```

`docs/reverse-engineering/DEPENDENCY_MAP.md` **não foi alterado** nesta passada (as linhas acima são a
proposta; o dono do arquivo é o orquestrador/`ghidra`).

## 5. Alvos para o Ghidra (ordem sugerida)

1. `0x18000DC30` `BarCode::BarCode(BarCodeWrapper::Parameters const&)` — que campos o objeto guarda.
2. `0x18000DCC0` `BarCode::BarCode(Type, std::string const&)` e `0x18000E340` dtor — layout/ownership.
3. `0x18001F060` `BarCodeModule::Create` + `0x18001F120` `IsBarCodeTypeSupported` — registro de módulo e
   quais `Type` são aceitos (lista real de simbolologias do caminho novo).
4. `0x180028B40` `ConvertToBarCode` — entrada (paths/texts/images/masks + `Margins`) e saída `ConvertedBarCode*`.
5. `0x180030700` / `0x180030940` `Get/SetNarrowBarRatio`; `0x1800311F0` `SetNarrowBarWidthAndRatio` — regra
   width↔ratio e defaults (`std::optional<double>` = "não definido").
6. `0x18000FD40` / `0x18000FE40` `Get/SetMulticolorSeparations` — o que é a `ColorList` e como vira separação.
7. `0x18002C5C0` `SetHeight`, `0x180045CA0` `SetOutputResolution`, `0x18002E910` `SetMagnification`,
   `0x180022610` `SetBarWidthReduction`, `0x18002B520` `SetDeviceCompensation` — unidades e faixas.
8. `0x1800608B0` `SetHumanReadable`, `0x18002EFA0` `SetMargins`, `0x180022FB0` `SetBearerBars`.
9. `0x1800639A0` `SetType(Type)` — mapeamento `BarCodeWrapper::Type` → propriedades por simbolologia.
10. `0x18005C920` `AddCheckDigit`, `0x18005CA80` `AddCheckDigits` — validação/dígito.
11. `0x18002DD90` `GetOrCreateConvertedBarCodeLayer`, `0x18002E4B0` `FlattenLayers` — criação de camada.
12. Em `ArtProBarcodes.dll`: `0x18002EE00` `InitializeBarcodes`, `0x180025150` `GenerateBarcodeObjects`,
    `0x18002DD90` `GetBarCodeName`, `0x18001C4C0` `BarQR::GenerateBarcodePaths`,
    `0x180010470` `BarECC200::GenerateBarcodePaths`, `0x18005E650` `SelectBarCode`.
13. `BarCodeLib.dll` (533 424 B, `305F6A4E535FDA521C4E9E97F5F348EC2E11812680516C2D00367980A11A3B33`) —
    ainda **não triado**; é o motor por trás de `BarCodeWrapper` (176+83 imports). Provável dono do
    encode/render propriamente dito.

## 6. Lacunas e pendências

| # | Tipo | Pergunta | Quem responde |
|---|---|---|---|
| L1 | Desconhecido | Lista completa e nomes exibidos das simbolologias do caminho novo (`BarCodeWrapper::Type` → nome de UI). Medido: nomes de exibição presentes em `BarCodeWrapper.dll` incluem `Code 128`, `Data Matrix`, `Micro QR`, `GS1 DataMatrix`, `GS1 DataBar Expanded/Expanded Stacked/Limited/Omnidirectional/Stacked/Stacked Omnidirectional/Truncated`, `EAN-13 Coupon`, `EAN-13 Swissmedic`, `UPC/A Coupon`, `GS1 U.S. Coupon Interim`, `MSI-Mod10/-Mod10-Mod10/-Mod11`, `Plessey-CRC`. A enumeração completa não foi extraída. | `ghidra` (enum `Type`) |
| L2 | Desconhecido | Valores default de `NarrowBarRatio`, `NarrowBarWidth`, `Height`, `OutputResolution`, `Magnification` e unidades. | `comportamento` (GUI) + `ghidra` |
| L3 | Desconhecido | Rótulos, campos e layout do diálogo/painel Barcode (não estão nestes DLLs; não há Qt nem UTF-16 de UI). | `comportamento` (CAP) |
| L4 | Desconhecido | Comportamento de `Convert to Barcode` sobre seleção mista (paths+texts+images+masks) e o que faz com `Margins`. | `ghidra` + `comportamento` |
| L5 | Desconhecido | Papel exato de `ArtProBarcodes.dll` na v24 (referenciado por `DocumentArtPro.dll`/`ArtProPDF.dll`) e se participa de `Add Barcode`. | `ghidra` |
| L6 | Bloqueio técnico | `scripts/inspect_pe.py` não aceita argumento (lê `ArtPro+.exe` fixo). Toda triagem PE precisou de REA. | `testes`/`implementacao` (dono de `scripts/`) |
| L7 | Desconhecido | Assinatura: DIE reporta Authenticode presente; subject/validade não verificados (nenhuma proteção detectada, nada a contornar). | opcional |

## 7. Confiança

- **Alta** para identidade (hash/tamanho/compilador/seções), contagem de exports, tabelas de imports e
  existência das strings citadas (medidas por `diec`/REA/`strings64`, arquivos em `rag/sources/`).
- **Média** para o papel das funções, que vem **só do nome mangled** dos exports — é hipótese, não comportamento.
- **Nenhuma** confiança sobre defaults, unidades, textos de UI e fluxo de usuário: não foram medidos.
