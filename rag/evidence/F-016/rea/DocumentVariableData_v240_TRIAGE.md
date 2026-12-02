# DocumentVariableData.dll — triagem estática v24.03.10017 (REA)

- **Feature**: F-016 (bootstrap — Variable Data / reassociação)
- **Módulo**: `DocumentVariableData.dll`
- **Versão de referência**: `24.03.10017`
- **Caminho medido**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentVariableData.dll`
- **Tamanho**: 1.376.688 bytes (medido com `Get-Item`)
- **SHA-256**: `C168206B41FBA0DC36B05510ADA8B3DA027255624BF31B7AC5B25E39C1C684CC` (medido com `Get-FileHash -Algorithm SHA256`)
- **Data da medição**: 2026-12-01
- **Arquivo de strings medido**: `rag/sources/DocumentVariableData_v240.strings.txt` (3.428 linhas, 521.866 bytes)

Todas as afirmações abaixo são **FATO** medido, salvo onde marcado como **Hipótese** ou **Desconhecido**.

## 1. Comandos executados nesta sessão

| Comando | Exit | Resultado |
|---|---|---|
| `Get-FileHash <binário> -Algorithm SHA256` | 0 | `C168206B…C684CC`, 1.376.688 bytes |
| `diec -j <binário>` | 0 | PE64, Microsoft Linker 14.38.33134, MSVC 19.38.33134 [C++], VS2022 17.8, Authenticode PKCS#7, debug POGO |
| `strings64 -n 8 <binário>` | 0 | `rag/sources/DocumentVariableData_v240.strings.txt` (3.428 linhas) |
| `python scripts\inspect_pe.py <binário>` | 0 | **saída inválida para este alvo** — ver §2.1 |
| `python` + `pefile 2024.8.26` (script inline) | 0 | cabeçalhos, seções, imports, exports, recursos, assinatura |

### 2.1 Defeito da ferramenta `scripts/inspect_pe.py`

`scripts/inspect_pe.py` lê `exe_path` **fixo** em `C:\Esko\…\ArtPro+.exe` (linha 5) e **ignora `sys.argv`**.
A execução contra `DocumentVariableData.dll` imprimiu, portanto, as seções do `ArtPro+.exe`
(`.text VSize=0x12D238B`, 9 seções) — dado **não** pertence a este módulo e foi descartado.
Todos os dados de cabeçalho deste relatório vêm do `pefile`, medido no caminho correto.
**Pendência de ferramenta** (não desta feature): o script precisa aceitar argumento posicional.

## 2. Identidade (fato)

| Campo | Valor |
|---|---|
| Formato | PE32+ (`OptMagic 0x20b`), DLL, `Machine 0x8664` (x64) |
| Compilador | MSVC 19.38.33134 (VS 2022 17.8), C++ |
| Linker | Microsoft Linker 14.38.33134 |
| `TimeDateStamp` | `0x65f0851b` → 2024-03-12T16:38:51Z |
| `ImageBase` | `0x180000000` |
| `SizeOfImage` | `0x153000` |
| `DllCharacteristics` | `0x160` (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT) |
| `Characteristics` | `0x2022` (DLL, EXECUTABLE_IMAGE, LARGE_ADDRESS_AWARE) |
| Debug | diretório tipo 13 (`IMAGE_DEBUG_TYPE_ILTCG`/POGO), `AddressOfRawData 0xee35c`, 868 bytes |
| Assinatura | presente: `IMAGE_DIRECTORY_ENTRY_SECURITY` VA `0x14d600`, 11.184 bytes; cadeia "Sectigo Public Code Signing CA R36"/"Root R46" nas strings |
| Recursos | **apenas** `RT_MANIFEST` (tipo 24, id 2, lang 1033, 381 bytes) — sem `VS_VERSIONINFO`, sem diálogos, sem string table |

### 2.1 Seções (pefile, entropia por `Section.get_entropy()`)

| Seção | VA | VSize | RawPtr | RawSize | Entropia |
|---|---|---|---|---|---|
| `.text` | `0x1000` | `0xc96bf` | `0x400` | `0xc9800` | 6.268 |
| `.rdata` | `0xcb000` | `0x54974` | `0xc9c00` | `0x54a00` | 5.523 |
| `.data` | `0x120000` | `0x23db0` | `0x11e600` | `0x21e00` | 5.056 |
| `.pdata` | `0x144000` | `0x996c` | `0x140400` | `0x9a00` | 6.001 |
| `.rsrc` | `0x14e000` | `0x1e0` | `0x149e00` | `0x200` | 4.725 |
| `.reloc` | `0x14f000` | `0x345c` | `0x14a000` | `0x3600` | 5.419 |

Entropia máxima 6.27 → **sem packer/cifra**. `.text` de ~824 KB é compatível com C++ templatizado
(boost::icl, `std::variant`, visitors), não com payload comprimido.

> Hipótese: o diretório de debug tipo 13 é POGO/ILTCG de build otimizado; confirmar com `dumpbin /headers`
> se for necessário caracterizar LTCG. Não afeta a triagem de superfície.

## 3. Imports (fato)

**33 DLLs / 866 funções importadas**; nenhum delay-import.

| DLL | Funções | Papel |
|---|---|---|
| `Document.dll` | 410 | núcleo do documento (`ArtDoc`: `Content`, `ContentObject`, `Document`, `Error`, visitors) |
| `MSVCP140.dll` | 81 | runtime C++ |
| `DocumentMarks.dll` | 58 | `DynamicObject`, `MarkPosition`, fórmula PDF+/GS1, `DynamicMarksController` |
| `PDFAccessLayer.dll` | 51 | `GADoc`/`GADict`/`GAArray`/`GAPersistentObject` (PDF Plus) |
| `KERNEL32.dll` | 33 | base |
| `DocumentTypesetting.dll` | 29 | `TextGroup`, spans, `InsertTextAtCaret`, `SetExternalProperties` |
| `VariableEngine.dll` | 24 | `CCategoryPool`, `CDataCategory`, `SplitVariable`, `EvaluateString` |
| `DocumentBarCode.dll` | 18 | `BarCode`, `SetCode`, `SetSymbolSize`, `Regenerate` |
| `VCRUNTIME140.dll` | 17 | runtime C |
| `BarCodeWrapper.dll` | 16 | parâmetros de simbologia (`QRParameters`, `AztecParameters`) |
| `CMS.dll` | 14 | `TIDB_*`/`TInk_*` — nomes de tinta e separações |
| `ArtSys.dll` | 13 | `Error@Core`, `ErrorReporter`, `Severity` |
| `BasicFrameworkCoreLayer.dll` | 13 | scaffolding do framework Esko |
| `DocumentEdit.dll` | 11 | edição de conteúdo |
| `Localization.dll` | 8 | `Quantity`, `Unit`, `Evaluate`, `GetFormulaVariables` |
| `ExtraBoostFilesystem.dll` | 6 | `boost::filesystem` |
| `UTF8FS.dll` | 5 | paths UTF-8 |
| `boost_filesystem.dll` | 3 | filesystem |
| `YAGL.dll` | 2 | `Compound`, `TransformationBase` |
| `WS2_32.dll` | 2 | rede (URI de banco remoto) |
| `DocumentEditSeparations.dll` | 1 | `RemoveSeparations` |
| `UniversalText.dll` | 1 | texto universal |
| `BGLocale.dll` | 1 | locale |
| `boost_nowide.dll` | 1 | path wide↔UTF-8 |
| `USER32.dll` | 1 | API de janela |
| `VCRUNTIME140_1.dll` | 1 | unwinding |
| `api-ms-win-crt-{runtime,stdio,string,heap,convert,math,filesystem}` | 14+16+7+3+2+2+2 = 46 | UCRT |

Pontos de acoplamento relevantes: **`VariableEngine.dll`** (motor de categorias/variáveis),
**`DocumentMarks.dll`** (`DynamicMarksController` — os objetos variáveis são *marks* dinâmicos) e
**`DocumentBarCode.dll`/`BarCodeWrapper.dll`** (barcode como objeto variável).

## 4. Exports (fato)

**404 exports, todos nomeados (0 ordinal-only).** Distribuição por categoria:

| Categoria | Qtd |
|---|---|
| Construtores (`??0`) | 57 |
| Destrutores (`??1`) | 26 |
| Vtables / RTTI (`??_7`, `??_8`) | 31 |
| Vbase dtor (`??_D`) | 1 |
| Funções e dados | 289 |

**DLL name exportado**: `DocumentVariableData.dll`.

Entradas de bootstrap do módulo (as mais relevantes para F-016):

| RVA | Símbolo |
|---|---|
| `0x4b1d0` | `?Create@VariableDataModule@DocumentVariableData@@SA?AV?$unique_ptr@VModule@ArtDoc@@…` |
| `0x4a940` | `??0VariableDataModule@DocumentVariableData@@QEAA@XZ` |
| `0x4aed0` | `??1VariableDataModule@DocumentVariableData@@UEAA@XZ` |
| `0x4b240` | `?GetName@VariableDataModule@DocumentVariableData@@UEBA…` |
| `0xd67d8` | `?kModuleID@VariableDataModule@DocumentVariableData@@2HB` (dado) |
| `0xd6818` / `0xd6828` | vtable/`vbtable` de `VariableDataModule` |

API de dados/template (ponto de entrada do fluxo de Variable Data):

| RVA | Símbolo |
|---|---|
| `0x7db20` | `?SetTemplateAsAction@DocumentVariableData@@YAXAEAVDocument@ArtDoc@@VTemplate@1@@Z` |
| `0x7c580` | `?SetTemplate@DocumentVariableData@@YAXAEAVDocument@ArtDoc@@VTemplate@1@@Z` |
| `0x7c180` / `0x7c270` | `?GetTemplate@…` (const / mutável) |
| `0x7c320` | `?RemoveTemplate@…` |
| `0x7b690` | `??0Template@…` (ctor: `uri` + `optional<CSVSeparator>` + `bool`) |
| `0x33cc0` | `??0Database@…` (ctor: `boost::filesystem::path` + `optional<CSVSeparator>` + `bool`) |
| `0x36ed0` | `?SetCurrentRecordIndexAsAction@…` |
| `0x36f90` | `?SetDatabaseChecks@…` |
| `0x37050` | `?SetDatabaseFieldChecks@…` |

Expansão / saída:

| RVA | Símbolo |
|---|---|
| `0x3e2e0` | `?ExpandDocument@…` (`ProcessingStatus`, `Document&`, `RecordIndexProvider&`, `ExportInterface&`, `ProgressReporter<bool>&`, `double`) |
| `0x3e530` | `?SupportsOptimizedExport@…` |
| `0x79a40` | `?PreflightDocument@…` (→ `ProcessingStatus`) |
| `0x731f0` | `??0PDFVTExport@…` (`string`, `boost::filesystem::path`) |
| `0x73670` | `?AddRecord@PDFVTExport@…` (`Page&`, `uint64_t`) |
| `0x74970` | `?Finalize@PDFVTExport@…` |

Acesso a objetos variáveis (base de reassociação):

| RVA | Símbolo |
|---|---|
| `0x29730` | `?GetChangeTracker@DocumentVariableData@@YAAEAUChangeTracker@1@AEAVDocument@ArtDoc@@@Z` |
| `0x52b40` | `?GetObjectsInContent@…` (→ `vector<Object*>`) |
| `0x52cf0` | `?GetSourceContentOwner@…` |
| `0x52c40` | `?GetSeparationInfo@…` (→ `vector<ArtDoc::Separation::Entry>`) |
| `0x52140` | `?CreateVariableDynamicObjectName@…` |

Cada um dos 4 tipos de objeto exporta `?getMarkType@…` (string_view), `?getFormulas@…`,
`?getRefBoxes@…`, `?getRefObjects@…` e `?regenerateMarkImp@…`:
`AreaText` (`0x12160`/`0x11e60`/`0x12510`), `Barcode` (`0x1e480`/`0x1e3a0`/`0x1e490`),
`ExternalFile` (`0x44d60`/`0x44ce0`/`0x44f10`), `PlacedArt` (`0x768c0`/`0x767f0`/`0x768d0`).

## 5. RTTI e classes (fato)

- 531 strings RTTI únicas (`^.?AV`), **257** contendo `DocumentVariableData`.
- Classes de topo do namespace `DocumentVariableData` (de `.?AV<Classe>@DocumentVariableData@@`):

| Classe | Papel inferido pelo nome (não é requisito) |
|---|---|
| `Object` | base abstrata dos objetos variáveis (herda `ListItem<ContentObject>` e `Visitable`) |
| `AreaText` | texto variável; usa `TextGroup` |
| `Barcode` | barcode variável; usa `BarCode` de `DocumentBarCode` |
| `ExternalFile` | arquivo externo variável (imagem/arte) |
| `PlacedArt` | arte posicionada variável |
| `ChangeTracker` | rastreio de mudança para recálculo |
| `Database` | base de dados CSV/remota; `GetAllFields`, `GetRecordFieldNames`, `ExecuteChecks` |
| `Template` | template VDP: `uri` + `Database` + checks |
| `RecordIndexProvider` / `RecordRanges` | iteração de registros (`boost::icl::interval_set`) |
| `ExportInterface` / `PDFVTExport` / `ExportWarning` | saída PDF/VT e avisos |
| `ObjectError` / `RecordError` / `DatabaseError` / `DatabaseActionError` | erros por objeto/registro/banco |
| `AreaTextErrorReporter` | reporter de erro de texto |
| `VariableDataModule` | módulo registrado no `ArtDoc` |

- Structs/enums usados nos exports (fato, porque aparecem nos símbolos):
  `VariableSeparationName`, `VariableColorPolicy`, `CSVSeparator`, `ScaledProperties`, `Mode`,
  `ScalingType`, `ProcessingStatus`, checks `ObjectOutsideTrimBoxCheck`, `ObjectEmptyValueCheck`,
  `ObjectEmptyTextLineCheck`, `TextOversetCheck`, `BarcodeCheckDigitMissingCheck`,
  `FileNotFoundCheck`, `FileNotLoadedCheck`, `DatabaseChecks`, `DatabaseFieldChecks`.
- Visitors instanciados para os 5 tipos: `Visitor`/`ConstVisitor`/`SimpleVisitor` ×
  `Object`, `AreaText`, `Barcode`, `ExternalFile`, `PlacedArt`.
- Lambdas RTTI revelam nomes de função **não exportadas** (úteis para o Ghidra):
  `InitializeVDCategory`, `ConnectToDynamicMarksControllerSignals`, `InstallPDFPlusObjectIO`,
  `ReadVariableDataTemplate`, `InitializeExportWarningChecker`, `PostProcessContent`,
  `ApplyColorFromSourceText`, `PostProcessExternalFile`.
  > Hipótese: `InitializeVDCategory` registra a categoria VDP no `VariableEngine` e
  > `InstallPDFPlusObjectIO` registra os readers/writers PDF+ dos 4 tipos. Confirmar no Ghidra por
  > xref ao `CCategoryPool::RegisterCategory` (import de `VariableEngine.dll`) e a
  > `RegisterEskoTextSpanReader` (import de `DocumentTypesetting.dll`).

## 6. Strings de interesse (fato — medidas em `rag/sources/DocumentVariableData_v240.strings.txt`)

### 6.1 Tipos de mark (`getMarkType`)

```
VariableData_AreaText
VariableData_Barcode
VariableData_ExternalFile
VariableData_PlacedArt
```

### 6.2 Chaves de serialização / propriedades

```
DocumentVariableData.Variable
DocumentVariableData.VariableFillColor
DocumentVariableData.VariableStrokeColor
DocumentVariableData.VariableColorSeparationInfo
DocumentVariableData.VariableColor
DocumentVariableData.VariableSpans
DocumentVariableData.ChangeTracker
DocumentVariableData.Template
DocumentVariableData.Index
DocumentVariableData.Errors
DocumentVariableData.Warnings
DocumentVariableData.ObjectReferenceID
VariableName
VariableRules
Variable
Variables
GlobalRules
```

### 6.3 Estruturas de dados VDP

```
Variable Data Database
Variable Data module
Esko_VariableDataObject
Esko_VariableDataTemplate
Esko_VariableDataColor
Esko_VariableDataForm_
VariableColorant
VariableComponents
VariableCompositeValue
VariableDecimalValue
VariableSupplementalValue
VariableValue
Counters / CounterVariable / CounterVarValue / simpleCounter / databaseCounter
DatabaseH / DatabaseType / NumberOfRecords / vdp_db_size / vdp_index / vdp_index_1k
Field Name / FieldChecks / RecordChecks / RecordError / Separator
SkipEmptyLines / EmptyLines / ReplaceEmptyWith / ReplaceBy / Replacement / NotEmpty
```

### 6.4 Mensagens de erro (amostra literal)

```
CSV: cannot read record from file
CSV: Database file not open
CSV: delimiter autodetection failed
CSV: empty column name
CSV: header file not found
CSV: invalid column name
CSV: invalid delimiter
CSV: invalid encoding
CSV: invalid line ending
CSV: invalid record number
CSV: invalid UTF-8 string
CSV: multiple columns have the same name
CSV: no more records
CSV: reading was stopped
CSV: selected encoding not available on system
CSV: Wrong number of columns
Undefined VDP database
Unknown database type
Could not check database
Variable with active rules is not in database.
Counter "%s" is based on non-existing variable "%s"
Counter "%s" is based on variable "%s" with invalid value "%s"
The same value is on record number %d
FieldNotfound
RuleNoVariable
RuleNotNumber
Invalid source content for barcode mark
Empty value was found
Empty value was replaced by %s
```

### 6.5 Outros marcadores

```
<meta name="generator" content="Dynamic VDP">
VDPRuleEmptyValue@vdp@@
Esko_TextSpan
```

> Hipótese: `<meta name="generator" content="Dynamic VDP">` é escrito no HTML/metadado de saída
> do export VDP; confirmar por xref no Ghidra, não por string isolada.

## 7. Dependências dentro do pacote (fato)

- **Quem `DocumentVariableData.dll` importa**: §3 (33 DLLs).
- **Quem importa `DocumentVariableData.dll`** — varredura de tabela de import de todas as 291 DLLs do
  diretório `…\Windows` (pefile, 12,5 s):
  - `NDLModelLocal.dll` — **214** funções importadas de `DocumentVariableData.dll`.
  - Nenhuma outra DLL do diretório importa estaticamente.
- `ArtPro+.exe` **não** importa `DocumentVariableData.dll` na tabela estática (34 DLLs de import).
  > Desconhecido: como o módulo é carregado na prática (registro de módulos, config ou `LoadLibrary`
  > por nome). Pergunta objetiva para o `ghidra`: procurar string `"DocumentVariableData"` no
  > `ArtPro+.exe`/loader e xrefs a `LoadLibrary`. Não medido nesta passada.

## 8. Divergência de hash — artefatos existentes NÃO são desta build

| Fonte | Tamanho | SHA-256 |
|---|---|---|
| **Medido agora (v240)** | **1.376.688 bytes** | `C168206B41FBA0DC36B05510ADA8B3DA027255624BF31B7AC5B25E39C1C684CC` |
| `docs/reverse-engineering/DocumentVariableData_AUTO_TRIAGE.md:5-6` | 1.435.176 bytes | `b57423340b301fd9c160048b9ea6b9325b612e9c9a0a04728f66d00031042522` |
| `dossiers/DocumentVariableData/DOSSIER.md:11-12` | 1.435.176 bytes | `B57423340B301FD9C160048B9EA6B9325B612E9C9A0A04728F66D00031042522` |

Diferença de 58.488 bytes: **build distinto** do mesmo módulo. Nenhum dado desses dois documentos
foi usado como evidência desta triagem. Eles permanecem no repositório como registro histórico e
**não** servem de base para a spec de F-016.

Divergência adicional removida nesta sessão: o `manifest.json` anterior de F-016 apontava
`VariablesViewLayer.dll` (SHA-256 `39EA6C7F…`, 652.720 bytes) com 3 IDs
`GHIDRA-VariablesViewLayer-0x…` de conteúdo genérico — módulo de F-018, não de F-016; apagado
junto com `diec.json`, `diec.json.tmp`, `strings.txt` e `test.json` obsoletos.

## 9. Alvos prioritários para o Ghidra (com RVA medido)

| Prioridade | Alvo | RVA | Por quê |
|---|---|---|---|
| 1 | `VariableDataModule::Create` | `0x4b1d0` | entrada de registro do módulo; define ciclo de vida e assinatura de `GetName`/`kModuleID` (`0xd67d8`) |
| 2 | `GetChangeTracker` | `0x29730` | estado por documento que sustenta o recálculo |
| 3 | `ExpandDocument` | `0x3e2e0` | laço de expansão por registro (VDP → PDF/VT) |
| 4 | `PDFVTExport::AddRecord` / `Finalize` | `0x73670` / `0x74970` | contrato de saída PDF/VT |
| 5 | `Template` ctor + `SetTemplate(AsAction)` | `0x7b690`, `0x7c580`, `0x7db20` | associação documento↔template↔database (reassociação) |
| 6 | `Object::GetSourceContentOwner` / `GetObjectsInContent` | `0x52cf0` / `0x52b40` | reassociação objeto↔origem |
| 7 | `Database` ctor + `ExecuteChecks` | `0x33cc0`, `0x34e80` | semântica CSV/DB e validação |
| 8 | `InitializeVDCategory`, `InstallPDFPlusObjectIO`, `ReadVariableDataTemplate` | sem endereço exportado | só via RTTI/xref (ver §5) |

> Hipótese sobre F-016: "bootstrap/reassociação" corresponde a `VariableDataModule::Create` +
> `GetChangeTracker` + `GetSourceContentOwner` + `InstallPDFPlusObjectIO`. O teste que confirma é o
> pseudocódigo dessas 4 funções e o xref de `RegisterCategory`/`RegisterEskoTextSpanReader`.

## 10. Lacunas (desconhecidos objetivos)

1. Não há `VS_VERSIONINFO` no `.rsrc`: a versão do módulo só pode ser provada por hash (feito).
2. Nenhuma string de UI (menus, tooltips, labels) foi medida — coerente com `.rsrc` mínimo; a
   interface de Variable Data vive em outro módulo (`VariablesViewLayer.dll`/UI). Confirmar com
   `comportamento`.
3. Sem endereço para as funções internas (`InitializeVDCategory` etc.) — dependem de análise Ghidra.
4. Formato do template (`Esko_VariableDataTemplate`) e dos campos PDF+ (`DocumentVariableData.*`)
   não foi decodificado: é leitura de estrutura, não de string.
5. Comportamento de UI, defaults e mensagens apresentadas ao usuário **não** são deriváveis deste
   binário; são pendência de `comportamento`.

## 11. Confiança

- Identidade, hash, seções, imports, exports, RTTI e strings: **alta** (medição direta, reprodutível).
- Papel funcional de cada classe/função: **média** (nome + assinatura + módulo importador; sem
  pseudocódigo).
- Fluxo de bootstrap/reassociação: **baixa até o Ghidra** — nenhum endereço interno foi decompilado
  nesta passada.
