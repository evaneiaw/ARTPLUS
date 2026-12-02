# DEPENDENCY_MAP.md

## Mapeamento de Dependências (DLLs Carregadas pelo ArtPro+)

O executável `ArtPro+.exe` depende de um conjunto robusto de DLLs locais (componentes Esko) e bibliotecas de sistema / terceiros identificadas através da análise estática e varredura de imports:

### 1. Componentes Esko e Pré-Impressão

## DocumentMarks.dll

**Função:** Gerenciamento de marcações de produção (cut marks, barcodes, bearer bars, text marks)

**Exports:** ~2.268 funções nomeadas

**Imports principais:**
- `Document.dll` - modelo de documento
- `ArtDoc.dll` - núcleo do documento (Page, Content, Group)
- `YAGL.dll` - geometria vetorial
- `CMS.dll` - gerenciamento de cores
- `Localization.dll` - unidades e fórmulas
- `VariableEngine.dll` - expansão de variáveis
- `ArtSys.dll` - sistema de erros

**Classes principais:**
- `DocumentMarks::PDFPlusCutMark` (formato PDF+)
- `DocumentMarks::CutMark` (legacy, AI Dynamic Marks)
- `TaskMarkSets` (aplicação de mark sets)

**Dependências internas:**
- Document.dll ← DocumentMarks.dll
- ArtDoc.dll ← DocumentMarks.dll

- `PDFConversionRules.dll`
- `LayoutEngine.dll`
- `Cornering.dll`, `CurveApprox.dll`, `GeoMapper.dll`, `Snapping.dll`
- `StudioDesignerCoreController.dll`, `StudioDesignerCoreRenderEngine.dll`, `StudioCommon.dll`, `Pack3D.dll`, `Lib3D.dll`
- `PredistortEngine.dll`, `StructuralDesignImportProfile.dll`
- `JEFModel.dll`, `JEFView.dll`, `JEFQtGlue.dll`, `JEFUtils.dll`
- `NDLModel.dll`, `NDLModelActionList.dll`, `NDLModelLocal.dll`, `NDLTypes.dll`
- `GMGOpenColorModel.dll`, `HELLJobTicket.dll`, `Localization.dll`, `Logging.dll`, `Preferences.dll`

### 2. Framework Qt 6
- `Qt6Core.dll`, `Qt6Gui.dll`, `Qt6Widgets.dll`, `Qt6Network.dll`, `Qt6PrintSupport.dll`
- `Qt6WebEngineCore.dll`, `Qt6WebEngineWidgets.dll`, `Qt6WebChannel.dll`
- `ExtraQt.dll`, `JEFQtGlue.dll`, `AlephClient_Qt.dll`

### 3. Bibliotecas de Terceiros e Sistema
- `boost_filesystem.dll`, `boost_iostreams.dll`, `boost_nowide.dll`, `boost_thread.dll`, `ExtraBoostFilesystem.dll`
- `libxml.dll`, `zlib1.dll`, `lcms.dll` (Color Management)
- `aws-sdk-cpp-core.dll`
- `d3d9.dll`, `opengl32.dll`, `yagl.dll`, `dali.dll`
- `ADVAPI32.dll`, `KERNEL32.dll`, `USER32.dll`, `SHELL32.dll`, `OLE32.dll`, `OLEAUT32.dll`, `WS2_32.dll`
- **Licenciamento**: `.exe_libFNP.dll`, `SSO.dll`, `Secur32.dll` (Excluídos do escopo de implementação do ArtPlus por restrição de licença e propriedade intelectual).

## DocumentDimensions.dll (F-020 - triagem 2026-12-01)

**Funcao:** objeto de documento "Dimensions" (cotas) - geometria das setas/linhas + texto com unidade.

**Medido:** 194 992 B, SHA-256 `C3B59A54DB18513934619ACC4EA732694A6A6504C1238A104CBB370B11F01DFB`,
PE32+ x64, MSVC 19.38.33134, 70 exports, 9 RTTI proprios, 328 imports em 22 DLLs, 394 funcoes.

**Imports principais:**
- `Document.dll` (101) - modelo de documento / `ContentObject`
- `PDFAccessLayer.dll` (42) + `PDFObjectLayer.dll` (4) + `libxml`/`libxmlGlue` (7) - serializacao PDF+
- `StructuralDesignImportProfile.dll` (21) - grupo 'Dimensions' do import profile
- `Localization.dll` (17) - `Unit`/`Quantity`/`GetString` (unidade e casas decimais)
- `YAGL.dll` (12) - `DimensionBase`/`RectangleBase`/`PointBase` em `MilliPointCoordinateSystem`
- `ArtSys.dll` (10), `BasicFrameworkCoreLayer.dll` (11), `ADT.dll` (3)

**Exporta (tipos):** `DocumentDimensions::Box` (+`Box::Factory`, `BoxProperties`, enums
`Box::{ArrowHead, BoxOrigin, LineStyle}`), `Arrow`, `DimensionsModule` (`kModuleID=0x44696D73`),
`RowsAndColumnsCorrectedError`. Nao exporta `PDFPlusDimensionsBoxWriter`/`PDFPlusDimensionsReader`
(existem por RTTI).

**Dependencias internas (medidas por import table):**
- `NDLModelLocal.dll` -> `DocumentDimensions.dll` (18 simbolos: `DimensionsModule::Create`,
  `Factory<Box>` setters, `GetResult`) - lado criacao/edicao
- `DocumentMarks.dll` -> `DocumentDimensions.dll` (5 simbolos: `Factory<Box>` ctor/`GetResult`,
  `GetBoxProperties`) - lado marca `PDFPlusDimensionsMark::GetBox()`
- `ArtPro+.exe` -> nao importa diretamente

**Chaves de serializacao:** `Esko_DimensionObject`, `dimension.bounds`, `format`, `unit`, `decimals`,
`mindecimals`, `LastModified`.

## DocumentInkEater.dll (F-022 - triagem 2026-12-01)

**Funcao:** calculo de areas de "ink eater" (choke de tinta) e preenchimento por gradiente de densidade.

**Medido:** 103 856 B, SHA-256 `F6CD6B7D14AB26195E8B2627E76AD091EEC54752B5373755BFFCDCB42F2E162F`,
PE32+ x64, MSVC 19.38.33134, 2 exports, 20 RTTI (nenhum `InkEater`), 189 imports em 17 DLLs,
249 funcoes (`RUNTIME_FUNCTION`).

**Exports:** `DocumentInkEater::GetInkEaterArea` (`0x180003530`) e
`DocumentInkEater::GetInkEaterPaint` (`0x18000BCA0`). Structs de opcoes do namespace:
`DocumentInkEater::AreaOptions`, `DocumentInkEater::PaintOptions`.

**Imports principais:**
- `Document.dll` (76) - `PageContent`/`Content`/`ContentObject`, `Separations`, `LayerProperties`,
  fabricas `AxialShadingPaint`/`ExponentialFunction`/`StitchingFunction`/`FlatPaint`
- `YAGL.dll` (18) - `Spread`, `Unite`, `Intersect`, `FrontMinusBack`, `CompoundFactory`
- `DocumentLayout.dll` (14) - `Station`, `Grid`, `StaticGrid`, `visitors`
- `DocumentScanConverter.dll` (10) - `ArtSc::CollectObjects`, `ScanConverter` (rasterizacao)
- `DocumentStructuralDesign.dll` (6) - `Station::GetPrintSide`, `GetStationMask`
- `DocumentMarks.dll` (3) - `ConstVisitor<DynamicMark>`
- `DocumentEdit.dll` (3) - `GetPageBox`, `ApplyPaintToRotatedBoundingBox`, `IsReferencePage`

**Dependencias internas (medidas por import table):**
- `NDLModelLocal.dll` -> `DocumentInkEater.dll` (2 simbolos) - unico importador do pacote;
  actions `CreateInkEaterAreaAction` / `ApplyInkEaterPaintAction` (namespace anonimo `?A0xf4a9581e`),
  `InkEaterImpl::CreateInkEaterArea`; bridge `NDLModel::Set/ResetInkEaterInterface`
- `NDLModelActionList(.Types).dll` - actions `CreateInkEaterAreas` (StationArea, KeepAwayDistance,
  ExcludeMarks) e `Fill Ink Eater Areas` (Minimum Ink Density, FallOff, Density, Gradient Stops,
  Direction, Scan Area, Maximum Total Area Coverage)
- `ArtPro+.exe` - nao importa diretamente; contem o bloco de preferencias `InkEaterPreferences`
  (`PageBoxToScan`, `Direction`, `GradientStops`, `Strategy`, `Range`, `MinimumInkDensity`,
  `MaximumTAC`, `Die`, `StationArea`, `KeepAwayDistance`, `RemoveHolesInDie`, `ExcludeMarks`)

**Nao contem string de UI** - rotulos e estado do menu sao de outra camada (pendente de captura).

## DocumentPlacedArt.dll (F-023 - triagem 2026-12-01)

**Funcao:** objeto de documento "arte colocada" (Placed Art) - referencia um `FormPaint` (documento
colocado), recorta por page box, serializa em PDF+ e se regenera quando o conteudo referenciado muda.

**Medido:** 192 432 B, SHA-256 `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`,
PE32+ x64, MSVC 19.38.33134, 6 secoes, 492 `RUNTIME_FUNCTION`, 53 exports (todos C++ mangled),
305 imports em 21 DLLs, 113 RTTI type descriptors (29 ligados ao modulo), Authenticode valido (Esko, 2024-03-12).

**Classes:** `DocumentPlacedArt::PlacedArt` (`ArtDoc::Detail::ListItem<ArtDoc::ContentObject>` +
`ArtDoc::Visitable`), `PlacedArtModule` (`ArtDoc::Module`; `kModuleID` em `0x180018B18` =
`0x50417274` = `"PArt"`), `PlacedArtActionError` (enum `Type` interno), visitors
`ArtDoc::{Visitor,ConstVisitor,SimpleVisitor,SimpleVisitorBase}<PlacedArt>`. Internos por RTTI (sem export):
`PlacedArtReader`/`PlacedArtWriter` (`?A0x2e5fbcba`), `PlacedArtActionErrorReporter`
(`?A0xdff7525a`), `RegenerationHUB`/`RegenerationNotifier` (`?A0x48c04a40`), `RefineLinksCategory`.

**API:** `PlaceDocument(Content&, Layer*, boost::filesystem::path, size_t, PlaceParameters&,
YAGL::Anchor, TransformationBase<MilliPoint>)` (`0x18000F390`); `SetClippingPageBox(Content&,
function<bool(const PlacedArt&)>, PageBox) -> vector<size_t>` (`0x18000E390`); `SetClippingCompound`
(`0x18000E280`); `PlacedArt::{GetClippingObject,GetClippingPageBox,SetClippingPageBox,GetFormInstance,
GetSeparationInfo,DumpInfo,Clone,Accept}`.

**Imports principais:**
- `Document.dll` (181) - nucleo ArtDoc: `ContentObject`, `Group`, `Path`, `FormPaint`,
  `VisitorBase`/`ConstVisitorBase`, `Module`, `ContentAction`, `ActionGroupCreator`,
  `ChangeCollector::AcceptOnChangedContent`, `Document::GetOnDocumentCreated` (boost::signals2),
  `GetLinksCategory`, `LinksCategory::{GetFieldIDs,AddCanChangeVariablesFunc}`, `Field`,
  `Category::AddListField`, `MarkReader`/`PieceInfoWriter` +
  `RegisterPieceInfoReader`/`RegisterPieceInfoWriter`, `Separations`
- `PDFAccessLayer.dll` (13) - `GADict`, `GAObject`, `GADoc`, `GAName`, `DelayedUpdateLastModified`
- `DocumentEdit.dll` (11) - `MakeReferencePage`, `GetLink`/`ReferencePageLink`, `GetPageBox`,
  `SetTransformedOutlines`, `SetSeparationInfo`, `InsertNewObjectOnTop`
- `ArtSys.dll` (9) - `Error` (severidade, titulo/descricao UTF-16)
- `DocumentLayout.dll` (8) / `DocumentStructuralDesign.dll` (4) - visitors de `Station`/`Grid`
- `boost_filesystem.dll` (6) / `ExtraBoostFilesystem.dll` (3) - `path`, `FromPercentEncoding`,
  `ToUTF8String`, `MountURI`
- `VariableEngine.dll` (3) - `ExpandVariables`, `RegisterCategory`, `CDataCategory::IsPDFPlusCompatible`
- `YAGL.dll` (2) - `GetRectangleCompound`, `TransformationBase operator*`
- `BasicFrameworkCoreLayer.dll` (3) - `GBuffer`, `GName`; `DocumentEditSeparations.dll` (1)

**Dependencias internas (medidas por import table):**
- `NDLModelLocal.dll` -> `DocumentPlacedArt.dll` (15 simbolos) - **unico importador** do pacote;
  consome `PlacedArtModule::Create`, `PlaceDocument`, `SetClippingPageBox`/`SetClippingCompound`,
  `GetFormInstance`/`GetClipping*`, visitors e `PlacedArtActionError::GetErrorType`
- `ArtPro+.exe` - nao importa diretamente; contem a string `PLACED ART INSPECTOR` (UI do painel)
- `NDLModelLocal.dll` / `NDLModelActionListTypes.dll` / `DocumentEdit.dll` / `ArtPro+.exe` -
  carregam as palavras `Relink` / `Replace Link` / `Update Link` (ausentes nesta DLL)

**Chaves de serializacao:** `Esko_PlacedArt` (`0x180018930`), `Private`, `LastModified`,
`Cropping`, `embedded`, nomes de page box (`MediaBox`/`CropBox`/`TrimBox`/`BleedBox`/`ArtBox`),
erro `Unrecognized page box`.

**Campos de link (categoria de variaveis):** `File path/name/extension of the first placed art`
(`0x1800194B8`/`0x1800194E8`/`0x180019518`), formatos `[name1][ext1]` e `[path1][name1][ext1]`;
registro por `DocumentPlacedArt::RefineLinksCategory` (sem export).
