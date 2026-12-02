# DocumentWarp.dll — triagem REA (v24.03.10017)

- **Feature**: F-021 (bootstrap estático) — módulo `Warp` / `DocumentWarp.dll`
- **Versão de referência**: 24.03.10017
- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll`
- **Tamanho**: 950 192 bytes
- **SHA-256**: `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3`
- **Data**: 2026-12-01
- **Escopo**: triagem estática (PE/exports/imports/RTTI/strings). Pseudocódigo e xrefs são do agente `ghidra`.

Artefatos brutos desta triagem (em `rag/sources/`):

| Arquivo | Origem |
|---|---|
| `DocumentWarp_v240.diec.json` | `diec -j <binário>` |
| `DocumentWarp_v240.strings.raw.txt` | `strings64 -n 8 <binário>` (2 265 linhas) |
| `DocumentWarp_v240.strings.txt` | filtro determinístico do raw (1 700 linhas, ordem preservada) |
| `DocumentWarp_v240.exports.txt` | `pefile` — 176 exports com RVA |

---

## 0. Aviso de divergência de build (obrigatório)

Existe em `docs/reverse-engineering/DocumentWarp_AUTO_TRIAGE.md` uma triagem de **2026-11-19** que descreve **outro build** deste módulo:

| Campo | Triagem antiga (2026-11-19) | Binário medido hoje (2026-12-01) |
|---|---|---|
| Tamanho | 932 392 B | **950 192 B** |
| SHA-256 | `e6e84e011cb9b193b5557b85f744e16cbf21827befdf5a49a6d35ffe2b6eae61` | `8E52E6C0…72E657C5C3` |
| Toolchain (DIE) | MSVC 19.41.34435 / VS 2022 17.11 / linker 14.41.34435 | **MSVC 19.38.33134 / VS 2022 17.8 / linker 14.38.33134** |
| `.text` VSize | 600 503 | 614 299 |
| Strings capturadas | 2 229 | 2 265 |

**Fato**: os dois arquivos não são o mesmo build; o MSVC do arquivo antigo é *mais novo* que o do arquivo hoje instalado no diretório v240. Nenhum dado da triagem antiga é reutilizado neste documento — só a divergência é registrada. Qualquer achado anterior (contagens, strings, seções) está **invalidado** para este hash.

---

## 1. Identidade (Fato)

| Propriedade | Valor | Fonte |
|---|---|---|
| Formato | PE32+ (PE64), DLL | `DocumentWarp_v240.diec.json`; `pefile` |
| Machine | `0x8664` (x64) | `pefile` FILE_HEADER |
| Characteristics | `0x2022` (EXECUTABLE_IMAGE, LARGE_ADDRESS_AWARE, DLL) | idem |
| ImageBase | `0x180000000` | OPTIONAL_HEADER |
| Subsystem | 2 (Windows GUI) | idem |
| DllCharacteristics | `0x352` (HIGH_ENTROPY_VA, DYNAMIC_BASE, NX_COMPAT, GUARD_CF, TERMINAL_SERVER_AWARE) | idem |
| TimeDateStamp | 1710261486 → 2024-03-12T16:38:06Z | idem |
| Compilador | Microsoft Visual C/C++ 19.38.33134 [C++] | DIE (`diec -j`, exit 0) |
| Linker | Microsoft Linker 14.38.33134 | DIE |
| Debug data | Records [POGO] (diretório DEBUG em RVA `0xa4930`, 28 B) | DIE + pefile |
| Assinatura | WinAuthenticode PKCS#7, diretório SECURITY RVA `0xe5400`, **11 184 B por certificado**; signatário `Esko Software` (Sectigo Public Code Signing CA R36, timestamp `240312174131Z`) | DIE + strings L1900+ (`Esko Software`, `Sectigo Public Code Signing CA R36`) |
| TLS | diretório TLS presente em RVA `0xa4980`, 40 B | pefile |
| CLR | diretório CLR vazio (`0x0`) → código **não gerenciado** | pefile |
| Packer | nenhum indicado; entropia máxima 6.279 (`.text`) | DIE + cálculo de entropia |
| Caminho de build | `E:\Develop\1_sources\ArtProPlus_24.03\CMake_Output_Release\…` | strings L186, L241, L253, L258 |
| Assinatura dos símbolos | todos os 176 exports são nomes C++ decorados MSVC (RTTI/exceções habilitados) | `DocumentWarp_v240.exports.txt` |

> Hipótese: o binário é a build de release 24.03 do ArtPro+ (coerente com o caminho `ArtProPlus_24.03` embutido nas strings); confirmar por comparação de `LastWriteTime`/versão do produto com `ArtPro+.exe` do mesmo diretório — não medido nesta passada.

### 1.1 Seções e entropia (Fato, calculado do arquivo real)

| Seção | VA | VSize | RawSize | Entropia |
|---|---|---|---|---|
| `.text` | `0x1000` | 614 299 | 614 400 | 6.279 |
| `.rdata` | `0x97000` | 229 726 | 229 888 | 5.561 |
| `.data` | `0xd0000` | 65 376 | 57 344 | 4.994 |
| `.pdata` | `0xe0000` | 27 636 | 27 648 | 5.948 |
| `.rsrc` | `0xe7000` | 480 | 512 | 4.725 |
| `.reloc` | `0xe8000` | 7 880 | 8 192 | 5.399 |

`.rsrc` tem 480 B: só o manifesto (`asInvoker`, `uiAccess=false`) — **não há diálogos/ícones/strings de UI neste DLL**.

### 1.2 Nota de ferramenta

`python scripts/inspect_pe.py <dll>` **não** descreveu este arquivo: retornou uma tabela de 9 seções (`.textidx`, `.fnp_dir`, `.fnp_mar`, VSize `0x12D238B`, RawPtr até `0x1D7DC00`) incompatível com um arquivo de 950 192 B, e produziu a mesma saída quando invocado com `--help`. A tabela de seções acima foi obtida com `pefile` diretamente. **Fato**: a saída do `inspect_pe.py` para este alvo é inválida e não deve ser citada como evidência.

---

## 2. Superfície exportada (Fato)

`Export Directory` em RVA `0xbb710`, 15 944 B.

- **176 exports**, todos **por nome** (nenhum ordinal puro), **0 forwarders**, 0 exports de dados além de `?kModuleID@WarpModule@DocumentWarp@@2HB` (RVA `0xa3e40`).
- Os 176 nomes cobrem **21 classes concretas** do namespace `DocumentWarp` (+ tipos template instanciados `ConstVisitor<…>`, `Visitor<…>` de `ArtDoc`).
- **11 exports são vftables** (`??_7…`/`??_8…`): `ActionError`, `GridObject` (×2 tabelas: `ListItem<ContentObject>` e `Visitable`), `WarpModule` (×2: primária + `??_8`), `WarpedArt` (×2), `ConstVisitor<GridObject>`, `ConstVisitor<WarpedArt>`, `Visitor<GridObject>`, `Visitor<WarpedArt>`.
- **ICF/COMDAT folding**: vários símbolos distintos compartilham o mesmo RVA — ex. `0xb4f0` é o corpo comum de `EndVisit` dos 4 visitors, destrutores triviais de `Grid`, `GridFactory`, `GridInfoFactory`, `WarpGridFactory`; `0x1e2f0` é `operator=` trivial compartilhado (inclui `ConstVisitor` e dois getters). No Ghidra, **um endereço não implica uma função de domínio**.

### 2.1 Classes exportadas (por número de símbolos)

| Classe | Símbolos | Papel nominal |
|---|---|---|
| `GridObject` | 17 | objeto de documento que materializa um grid na árvore de conteúdo |
| `GridFactory` | 15 | construção/edição do grid de origem |
| `Grid` | 13 | malha de nós (row/column coordinates, boundary compound) |
| `WarpedArt` | 9 | objeto de conteúdo resultante do warp |
| `WarpGridFactory` | 9 | fábrica de `WarpGrid` (source/destination/sleeve) |
| `GridNode` | 8 | nó de grid (ponto + até 4 controles opcionais) |
| `WarpGrid` | 7 | par source/destination + modo sleeve |
| `GridInfo` | 4 | metadados (URI, `WarpGrid`) |
| `GridInfoFactory` | 7 | builder de `GridInfo` |
| `WarpModule` | 5 | módulo registrado em `ArtDoc` (`kModuleID`, `Create`, `GetName`) |
| `WarpOptions` | 3 | struct de opções da operação |
| `ActionError` | 6 | erro tipado (`Type`, `Clone`) |
| `ObjectConverter` | (RTTI) | conversão de objetos de conteúdo |
| `ConicalLabelParameters`, `ComplexConicalLabelParameters`, `ComplexConicalWarpGridProperties`, `ComplexConicalLabelDebugProperties` | 3/6/6/6 | parâmetros de geração de grid para rótulo cônico |

Funções livres exportadas (contrato público do módulo):

| RVA | VA | Símbolo |
|---|---|---|
| `0x28960` | `0x180028960` | `CreateGridFromFile(boost::filesystem::path const&)` → `shared_ptr<WarpGrid const>` |
| `0x29b70` | `0x180029b70` | `CreateGridObjectFromWarpGrid(Content&, shared_ptr<WarpGrid const> const&, string, optional<TransformationBase>)` → `ContentObject*` |
| `0x29a40` | `0x180029a40` | `GetWarpGridFromParameters(ConicalLabelParameters const&)` → `variant<shared_ptr<WarpGrid const>, CreateGridErrorType>` |
| `0x29a20` | `0x180029a20` | `GetWarpGridFromParameters(ComplexConicalLabelParameters const&, ComplexConicalLabelDebugProperties&)` → `variant<ComplexConicalWarpGridProperties, CreateGridErrorType>` |
| `0x5ead0` | `0x18005ead0` | `PlaceGrid(Content&, path const&, string, optional<Anchor>, TransformationBase const&)` → `ContentObject*` |
| `0x3a8f0` | `0x18003a8f0` | `SetWarpGrid(Content&, function<bool(GridObject&)> const&, shared_ptr<WarpGrid const> const&, shared_ptr<WarpGrid const> const&)` |
| `0x657d0` | `0x1800657d0` | `RegenerateGridObject(GridObject&)` |
| `0x6d960` | `0x18006d960` | `WarpObjects(Content&, function<bool(shared_ptr<LayerProperties>)>, bool, function<bool(ContentObject const&)>, GridObject const&, WarpOptions const&)` → `WarpActionResult` |
| `0x6c780` | `0x18006c780` | `ReleaseWarpedArt(Content&, function<bool(ContentObject const&)>)` → `vector<ContentObject*>` |
| `0x55600` | `0x180055600` | `FlattenLayers(Content&, function<bool(ContentObject const&)>, function<bool(shared_ptr<LayerProperties>)>)` |
| `0x54aa0` | `0x180054aa0` | `GetOrCreateWarpLayer(Document&, string const&)` → `shared_ptr<LayerProperties>` |
| `0x54db0` | `0x180054db0` | `IsWarpLayer(variant<shared_ptr<LayerProperties>, LogicalLayerExpression> const&)` |
| `0x54d70` | `0x180054d70` | `IsOriginalObjectsLayer(…)` |
| `0x532a0` | `0x1800532a0` | `GetDefaultImportProfile()` → `string const&` |
| `0x532b0` | `0x1800532b0` | `ValidateImportProfile(string const&)` → `string const&` |
| `0x38f00` | `0x180038f00` | `operator/(TransformationBase const&, GridNode const&)` (decorado `??DDocumentWarp@@`) |

---

## 3. RTTI e hierarquia (Fato)

- **294 descritores RTTI** (`.?A…`) distintos no `.rdata`; **71** referenciam `@DocumentWarp@@`.
- **5 classes concretas polimórficas** de `DocumentWarp`: `ActionError`, `GridObject`, `WarpedArt`, `WarpModule`, `ObjectConverter`.
- `Grid`, `GridInfo`, `WarpGrid` aparecem como `std::_Ref_count_obj2<…>` (alocadas via `make_shared`), não como tipos polimórficos próprios.
- Bases que `GridObject`/`WarpedArt` instanciam: `ArtDoc::Visitable`, `ArtDoc::Detail::ListItem<ContentObject>`, `ArtDoc::Strokable/Fillable/Blendable/Clippable/Transformable/ContentObject`.
- `GridObject` e `WarpedArt` têm `SimpleVisitor`/`SimpleVisitorBase`/`Visitor`/`ConstVisitor` instanciados (`ArtDoc::Visitor`), e `GridObject` tem `DocumentEdit::SimpleAction<GridObject, shared_ptr<GridInfo const>>` → **edição do grid passa pelo undo de `DocumentEdit`**.
- Tipos internos (namespace anônimo, visíveis só por RTTI, **sem export**): `WarpGridReader`, `WarpGridWriter`, `WarpedArtReader`, `WarpedArtWriter` (funções de leitura/escrita de documento), `ObjectsToWarpCollector`, `ObjectCollector`, `ConsecutiveTopLevelObjectsCollector`, `FillStrokeClipBoundingBoxGetter`, `LayersFlattener`, `GridInfoResource` (struct em `shared_ptr<vector<GridInfoResource>>`), `ObjectAttribute`.

> Hipótese: `WarpGridReader/Writer` e `WarpedArtReader/Writer` são os serializadores do artefato Esko (`Esko_WarpGrid`, `Esko_WarpedArt`) consumidos por `Document.dll`/`PDFAccessLayer.dll`; o teste é localizar no Ghidra quem registra esses readers no `ReadContext`/`WriteContext` (xrefs a `?SetWarpGrid@DocumentWarp@@`, `0x18003a8f0`).

---

## 4. Dependências (Fato)

`Import Directory` RVA `0xbf558`, 520 B → **25 DLLs, 853 funções importadas, 0 delay-load declarado além disso**.

| DLL | Imports | Natureza |
|---|---|---|
| `Document.dll` | 331 | Esko — modelo de documento (`ArtDoc`), 9 wizards (`CreateGridObject…`) |
| `MSVCP140.dll` | 139 | CRT C++ |
| `YAGL.dll` | 106 | Esko — geometria (`MilliPointCoordinateSystem`, `TransformationBase`, `Compound`) |
| `PDFAccessLayer.dll` | 49 | Esko — leitura/escrita PDF |
| `GeoMapper.dll` | 36 | Esko — mapeamento/atributos (`TElementAttribute`, `TSimpleElementAttribute`) |
| `KERNEL32.dll` | 27 | Win32 |
| `StructuralDesignImportProfile.dll` | 22 | Esko — perfis de importação de estrutura (`ImportProfile`, `LayerAttributes`, `SeparationAttributes`) |
| `BasicFrameworkCoreLayer.dll` | 19 | Esko — framework base |
| `VCRUNTIME140.dll` | 17 | CRT |
| `DocumentEdit.dll` | 17 | Esko — edição/undo (`Transform`, `Delete`, `InsertNewObjectOnTop`, `Rasterize`, `LayerVisitor`) |
| `api-ms-win-crt-runtime-l1-1-0.dll` | 14 | UCRT |
| `api-ms-win-crt-stdio-l1-1-0.dll` | 13 | UCRT |
| `api-ms-win-crt-math-l1-1-0.dll` | 11 | UCRT |
| `ROD.dll` | 9 | Esko — vetorização (`TGraph`, `TVectorContourEngine`) |
| `ArtSys.dll` | 8 | Esko — erro/base (`ArtSys::Core::Error`) |
| `ADT.dll` | 7 | Esko — contorno vetorial |
| `CurveApprox.dll` | 6 | Esko — aproximação de curva |
| `api-ms-win-crt-string-l1-1-0.dll` | 5 | UCRT |
| `api-ms-win-crt-heap-l1-1-0.dll` | 5 | UCRT |
| `ExtraBoostFilesystem.dll` | 3 | boost (variante Esko) |
| `boost_filesystem.dll` | 3 | boost |
| `WS2_32.dll` | 2 | Winsock (via boost::asio) |
| `api-ms-win-crt-filesystem-l1-1-0.dll` | 2 | UCRT |
| `VCRUNTIME140_1.dll` | 1 | CRT |
| `api-ms-win-crt-locale-l1-1-0.dll` | 1 | UCRT |

Observações de dependência:

1. **`Document.dll` com 331 imports** é dominado por instanciações de template (`Module`, `Content`, `Path`, `Text`, visitors) — não significa 331 funções de domínio distintas.
2. `DocumentWarp` **não** importa `Qt*`, `ArtPro*.exe` nem `DocumentUI*.dll`: **não há camada de UI neste módulo**. Os comandos `Warp` de toolbar/menu do clone dependem de outro binário (provavelmente o executável/`DocumentUI`).
3. `ROD.dll` + `CurveApprox.dll` + `ADT.dll` indicam vetorização/ajuste de contorno no caminho de warp (`CurveErrorWhenVectorizing`, L213).
4. `StructuralDesignImportProfile.dll` (22 imports) liga o módulo a **perfis de importação de desenho estrutural** — coerente com `GetDefaultImportProfile`/`ValidateImportProfile` (L532a0/0x532b0).
5. `WS2_32` vem de `boost::asio` (mensagens `asio.misc`, `Already open`, L172-177) — provavelmente herdado de `Parallel` (task pool), não de rede funcional.

> Hipótese: a cadeia `DocumentUI → DocumentWarp.WarpObjects` deve ser medida no executável (`ArtPro+.exe`) ou no DLL de UI; este DLL é só o motor. Confirmar com `scan_binary.py` procurando imports de `WarpObjects`/`GetOrCreateWarpLayer` em outros módulos — não feito nesta passada.

---

## 5. Strings de interesse (Fato — arquivo e linha)

Todas as linhas abaixo são de `rag/sources/DocumentWarp_v240.strings.txt` (arquivo filtrado desta triagem); a linha do `raw` está indicada quando útil.

### 5.1 Chaves Esko / estrutura de documento

| Linha | String |
|---|---|
| 222 (raw 743) | `Esko_WarpGrid` |
| 236 (raw 767) | `Esko_WarpedArt` |
| 235 | `WarpedArt` |
| 234 | `Esko_Metadata` |
| 233 (raw 759) | `DocumentWarp::GridInfoResources` |
| 223 | `LastModified` |
| 224 | `SourceNodes` |
| 225 | `DestinationNodes` |
| 226 | `Dimension` |
| 216 | `Structural` |
| 217 (raw 718) | `DocumentWarp.WarpLayer` |
| 195 | `Warp Layer` |
| 158 (raw 611) | `Artpro Warp File V1.0` |

### 5.2 Dicionário de shading/coordinate (contexto PDF)

| Linha | String |
|---|---|
| 227 | `ShadingType` |
| 228 | `ColorSpace` |
| 229 | `BitsPerCoordinate` |
| 230 | `BitsPerComponent` |
| 231 | `BitsPerFlag` |
| 232 | `DeviceGray` |

> Hipótese: são campos de dicionário de *shading* (`/ShadingType`, `/BitsPerCoordinate`…) gravados/lidos no objeto `Esko_WarpGrid`; confirmação = xref de cada string no Ghidra contra `WarpGridWriter`/`WarpGridReader`.

### 5.3 Opções da operação de warp (contexto `WarpObjects`)

`WarpObjects` (L242) seguido de um bloco de chaves (L243-251) — esta é a lista **completa** de campos serializados nas opções:

| Linha | Chave |
|---|---|
| 242 | `WarpObjects` |
| 243 (raw 784) | `WarpSampleDistance` |
| 244 (raw 785) | `WarpEpsilonDistance` |
| 245 | `ClipOnBoundary` |
| 246 | `RasterizeResolution` |
| 247 | `NoiseForShadings` |
| 248 | `MinimumImageResolution` |
| 249 | `SleeveMode` |
| 250 (raw 791) | `CreateCompoundFromWarpGrid` |
| 251 | `ExecuteInMultipleThreads` |

> Hipótese: o bloco 242-251 é a tabela chave→campo do perfil INI de `WarpOptions` (mesmo padrão do bloco `Warp.cfg` abaixo). Confirmar no Ghidra em `WarpOptions` (`??0WarpOptions@DocumentWarp@@QEAA@XZ`, `0x180069430`) e nos operadores de atribuição `0x1800695f0`/`0x180069610`.

### 5.4 `Warp.cfg` (configuração de criação de grid)

| Linha | String |
|---|---|
| 179 (raw 635) | `Warp.cfg` |
| 180 | `CreateCompoundsForCreateWarpGrid` |
| 181 | `DistanceBetweenSamplePoints` |
| 182 | `UseSmoothenedPaths` |
| 183 | `UseOvershootPaths` |
| 184 (raw 640) | `FitGridOnOriginalPaths` |
| 185 | `read_ini` |

Leitor: `boost::property_tree::ini_parser` (RTTI `boost::property_tree::ini_parser_error`; string de build L186).

> Hipótese: `Warp.cfg` é INI lido em runtime para calibrar `CreateGridFromFile`/`PlaceGrid` (amostragem, paths suavizados/overshoot, fitting e geração de compostos). Os **valores default não estão no binário medido** — ver §9.

### 5.5 Cônico / sleeve / DESTINATION (formato de interpolação)

| Linha | String |
|---|---|
| 198 | `DESTINATION` |
| 199-207 | `src_type`, `dst_type`, `src_hsym`, `dst_hsym`, `dst_vsym`, `src_hoffs`, `src_voffs`, `dst_hoffs`, `dst_voffs` |
| 213 (raw 699) | `CurveErrorWhenVectorizing` |
| 256 (raw 802) | `Warp module` |

> Hipótese: `DESTINATION` + `src_*`/`dst_*` (`hsym`/`vsym` = simetria horizontal/vertical, `hoffs`/`voffs` = offsets) descrevem o cabeçalho do arquivo `Artpro Warp File V1.0` consumido por `CreateGridFromFile` (`0x180028960`). Não medido: valores aceitos, unidades, defaults.

### 5.6 Erros e exceções

| Linha | String |
|---|---|
| 159 | `Unknown exception` |
| 160-165 | mensagens de `std::` (`bad array new length`, `vector too long`, …) |
| 167 | `Determinant of transformation matrix is zero, can not calculate inverse` |
| 170-171 | `Unknown error (%d)`, `No message text available for error %d` |
| 237-239 | `Boost.Geometry exception` / `Invalid-Input` / `Empty-Input` |
| 254-255 | `boost::bad_get…`, `boost::geometry::index::rtree node creation failed` |

---

## 6. Modelo observável por assinatura (Fato) e enums (parcial)

Assinaturas provam a **forma** dos tipos; **não** provam semântica numérica.

| Tipo | Evidência da forma |
|---|---|
| `GridNode` | `GridNode(MilliPointCoordinateSystem::PointBase const&)` e `GridNode(point, optional<point> ×4)` + `operator==` + `operator/` → nó com 1 ponto e até 4 controles opcionais (bordas/Coons) |
| `Grid` | `GetRowCount`/`GetColumnCount`/`GetRowCoordinates`/`GetColumnCoordinates`/`GetGridNodeAt`/`GetNodePointAt`/`GetBoundaryCompound`/`IsCoons`/`IsRectangular`→`pair<bool,bool>`/`GetControlPointAt(row,col,ControlPointLocation)` |
| `WarpGrid` | `GetSource`/`GetDestination` (ambos `shared_ptr<Grid const>`), `IsSleeveMode`, `GetRowCount`/`GetColumnCount` |
| `GridFactory` | `InsertRow(index, vector<GridNode>)`, `InsertColumn`, `Smooth()` + `Smooth(row,col,SmoothenOptions)`, `Transform(TransformationBase)`, `IsRectangular`, `Get` → `Grid` |
| `WarpGridFactory` | ctor de `shared_ptr<Grid const>` (cópia), ctor `(uint64, uint64, vector<GridNode>, …)`, `SetSource`/`SetDestination`/`SetSleeveMode(optional<bool>)`/`Transform`/`Get` |
| `GridInfo` | `GetUri()` → `boost::network::uri::uri`, `GetWarpGrid()`, `GridInfo(Key)` |
| `GridInfoFactory` | `SetUri`, `SetWarpGrid`, `Reset`, `Get` |
| `GridObject` | `GridObject(shared_ptr<GridInfo const>)`, `GetGridInfo`, `SetGridInfo`, `GetSourceGrid`, `GetDestinationGrid`, `GetRowCount`, `GetColumnCount`, `IsSleeveMode`, `SetSleeveMode(optional<bool>)`, `Clone(CloneStrategy&)`, `Accept(Visitor)`, `ContentChangedSelf`, `TransformationChangedSelf` |
| `WarpedArt` | ctor `(shared_ptr<GridInfo const>, TransformationBase const&, WarpInfo const&)`, `GetTransformation`, `GetWarpInfo`, `GetGridInfo`, `Clone` |
| `WarpOptions` | só ctor/`operator=` exportados → layout opaco; campos vêm das chaves L243-251 |
| `ActionError` | `ActionError(Type)`, `GetErrorType()` → `Type`, `Clone()` |
| `WarpModule` | `kModuleID` (int, RVA `0xa3e40`), `Create()` → `unique_ptr<ArtDoc::Module>`, `GetName()` → `string` |

Enums cujo **nome** aparece em assinaturas (valores **não** medidos):

| Enum | Onde aparece |
|---|---|
| `DocumentWarp::ActionError::Type` | `??0ActionError@DocumentWarp@@QEAA@W4Type@01@@Z` |
| `DocumentWarp::CreateGridErrorType` | `variant<shared_ptr<WarpGrid const>, CreateGridErrorType>` em `GetWarpGridFromParameters` |
| `DocumentWarp::Grid::ControlPointLocation` | `GetControlPointAt(…, ControlPointLocation)` |
| `DocumentWarp::SmoothenOptions` (struct) | `GridFactory::Smooth(row,col,SmoothenOptions const&)` |
| `YAGL::Anchor` | `PlaceGrid(…, optional<Anchor>, …)` |
| `ArtDoc::TransformationMode` | `DocumentEdit::Transform`, `TransformationChangedSelf` |
| `ArtSc::ResampleMode` | `DocumentEdit::Rasterize` (não de `DocumentWarp`) |

**Desconhecido**: os membros desses enums e qualquer constante numérica (tolerâncias, defaults, unidades de `WarpSampleDistance`/`WarpEpsilonDistance`/`RasterizeResolution`/`MinimumImageResolution`). O binário não contém os nomes dos enumeradores em forma de string; exige-se leitura de pseudocódigo (Ghidra) e/ou captura de comportamento.

---

## 7. Alvos nominais para o Ghidra

Endereços = RVA do export + `0x180000000` (ImageBase). Ordem de prioridade.

### P1 — ciclo mínimo "criar grid → warp → warped art"

| # | VA | Símbolo | Por quê |
|---|---|---|---|
| 1 | `0x18006d960` | `WarpObjects` | função central; recebe `WarpOptions`; devolve `WarpActionResult` |
| 2 | `0x18006f1e0` | `WarpedArt::WarpedArt(shared_ptr<GridInfo const>, TransformationBase const&, WarpInfo const&)` | constrói o objeto resultado; `WarpInfo` é struct opaca |
| 3 | `0x180029b70` | `CreateGridObjectFromWarpGrid` | liga `WarpGrid` → `GridObject` no `Content` |
| 4 | `0x180028960` | `CreateGridFromFile` | entrada de arquivo de grid (`Artpro Warp File V1.0`) |
| 5 | `0x18005ead0` | `PlaceGrid` | coloca grid no documento com `Anchor`/transformação |

### P2 — warp layer (nome visível na UI: `Warp Layer`)

| # | VA | Símbolo |
|---|---|---|
| 6 | `0x180054aa0` | `GetOrCreateWarpLayer(Document&, string const&)` |
| 7 | `0x180054db0` | `IsWarpLayer(variant<…> const&)` |
| 8 | `0x180054d70` | `IsOriginalObjectsLayer(variant<…> const&)` |
| 9 | `0x180055600` | `FlattenLayers(Content&, …)` |
| 10 | `0x18006c780` | `ReleaseWarpedArt(Content&, function<bool(ContentObject const&)>)` |

### P3 — construção/ajuste do grid (`GridFactory`, sample distance, fit)

| # | VA | Símbolo |
|---|---|---|
| 11 | `0x180038c50` | `Grid::Grid(Key)` |
| 12 | `0x18003bcd0` | `GridFactory::GridFactory(uint64 rows, uint64 cols, vector<GridNode>&&)` |
| 13 | `0x18003d380` / `0x18003d1f0` | `GridFactory::InsertRow` / `InsertColumn` |
| 14 | `0x18003e4b0` | `GridFactory::Smooth()` |
| 15 | `0x18003de60` | `GridFactory::Smooth(row, col, SmoothenOptions const&)` |
| 16 | `0x18003e680` | `GridFactory::Transform(TransformationBase const&)` |
| 17 | `0x18003d880` | `GridFactory::IsRectangular()` |
| 18 | `0x180039850` | `Grid::GetBoundaryCompound()` |
| 19 | `0x1800398c0` | `Grid::GetControlPointAt(row,col,ControlPointLocation)` |

Nota: `WarpSampleDistance`, `WarpEpsilonDistance` e `FitGridOnOriginalPaths` existem só como strings (L243/244/184); o consumidor deve ser procurado por **xref de string** nas funções acima e em `WarpOptions`, não por símbolo.

### P4 — `WarpGrid` / `GridInfo` (persistência)

| # | VA | Símbolo |
|---|---|---|
| 20 | `0x180038d80` | `WarpGrid::WarpGrid(Key)` |
| 21 | `0x18003bfa0` | `WarpGridFactory::WarpGridFactory(uint64, uint64, vector<GridNode>&&, …)` |
| 22 | `0x18003be20` | `WarpGridFactory::WarpGridFactory(shared_ptr<Grid const> const&, shared_ptr<Grid const> const&)` |
| 23 | `0x18003db30` / `0x18003dd70` / `0x18003dc90` | `SetDestination` / `SetSource` / `SetSleeveMode` |
| 24 | `0x18003ec10` | `GridInfo::GridInfo(Key)` |
| 25 | `0x18003f1e0` / `0x18003f0b0` / `0x18003f030` | `GridInfoFactory::SetWarpGrid` / `SetUri` / `Reset` |
| 26 | `0x18003a8f0` | `SetWarpGrid(Content&, function<bool(GridObject&)>, …)` |

> Hipótese a testar com xrefs de `Esko_WarpGrid` (L222) e `DocumentWarp::GridInfoResources` (L233): os writers/readers não exportados (`WarpGridWriter`/`WarpGridReader`, RTTI apenas) são registrados a partir de `SetWarpGrid`/`GridInfoFactory`.

### P5 — cônico, módulo, erros, perfis

| # | VA | Símbolo |
|---|---|---|
| 27 | `0x180029a40` | `GetWarpGridFromParameters(ConicalLabelParameters const&)` |
| 28 | `0x180029a20` | `GetWarpGridFromParameters(ComplexConicalLabelParameters const&, ComplexConicalLabelDebugProperties&)` |
| 29 | `0x18007a540` / `0x18007a600` / `0x1800a3e40` | `WarpModule::Create` / `GetName` / `kModuleID` (dado) |
| 30 | `0x180009270` / `0x180009410` | `ActionError::ActionError(Type)` / `GetErrorType` |
| 31 | `0x1800532a0` / `0x1800532b0` | `GetDefaultImportProfile` / `ValidateImportProfile` |
| 32 | `0x1800657d0` | `RegenerateGridObject(GridObject&)` |
| 33 | `0x180069430` | `WarpOptions::WarpOptions()` (layout dos campos) |

Alvos **sem** endereço exportado (só RTTI; exigem busca por vftable/xref): `WarpGridReader/Writer`, `WarpedArtReader/Writer`, `ObjectsToWarpCollector`, `ObjectCollector`, `ConsecutiveTopLevelObjectsCollector`, `FillStrokeClipBoundingBoxGetter`, `LayersFlattener`, `GridInfoResource`, `AddBleedToWarpGrid`, `AddBleedToSleeveWarpGrid`, `GetGridOutlines`, `SplitContent`, `UpdatePath`.

---

## 8. Correlação com o clone (fato do repositório, não do binário)

- UI do clone: toolbar `Warp` em `src/ui/.../main_window.cpp:1212` (desabilitada) e `Prepress > Warp` em `:1493-1494` (desabilitadas) — informado pelo despacho; **não verificado nesta passada** (fora do meu escopo de escrita).
- Nenhum símbolo de UI (Qt) neste DLL → o comando de UI do original não pode ser provado por `DocumentWarp.dll`; provável que a ação esteja em outro módulo. **Desconhecido** qual módulo (medir com `scan_binary.py` sobre o diretório v240 procurando imports de `WarpObjects`).

---

## 9. Lacunas e desconhecidos (explícitos)

1. **Valores default** de `WarpOptions` (`WarpSampleDistance`, `WarpEpsilonDistance`, `ClipOnBoundary`, `RasterizeResolution`, `NoiseForShadings`, `MinimumImageResolution`, `SleeveMode`, `CreateCompoundFromWarpGrid`, `ExecuteInMultipleThreads`) e unidades (mm? pt? px?) — não estão no binário como dado legível; exigem pseudocódigo ou captura.
2. **Conteúdo/defaults de `Warp.cfg`** (`CreateCompoundsForCreateWarpGrid`, `DistanceBetweenSamplePoints`, `UseSmoothenedPaths`, `UseOvershootPaths`, `FitGridOnOriginalPaths`) — o DLL lê INI; não há `.cfg` neste diretório medido (não verificado — verificar em `Contents\`).
3. **Membros dos enums** `ActionError::Type`, `CreateGridErrorType`, `ControlPointLocation` — nomes existem nas assinaturas; valores não medidos.
4. **Layout de `WarpInfo`, `WarpOptions`, `SmoothenOptions`, `GridInfoResource`** — structs; tamanho/campos só via Ghidra (`RegistrationDB`/decompilação).
5. **Semântica de `IsCoons`/`IsRectangular`/`IsSleeveMode`** — assinatura prova existência, não a regra.
6. **Matemática do warp** (interpolação, tolerância, amostragem, bleed para sleeve) — nada medido; nenhuma fórmula deve ser assumida a partir de nomes.
7. **Quem chama `WarpObjects`** fora do DLL — não medido (xrefs cross-module).
8. **TLS callbacks** (diretório TLS presente, 40 B) — não inspecionados.
9. `inspect_pe.py` inválido para este alvo (§1.2) — não usar como fonte.

---

## 10. Confiança

| Afirmação | Nível |
|---|---|
| Identidade, hash, tamanho, toolchain, assinatura, seções, entropia | **Alta** (medido 2×: DIE + pefile + Get-FileHash) |
| 176 exports nomeados, 0 forwarders, 853 imports em 25 DLLs, 294/71 descritores RTTI | **Alta** (parse direto) |
| Existência das strings e de seus blocos (L158-256) | **Alta** (arquivo citado) |
| Papel de cada string (chave de INI/PDF, campo de opções) | **Média** — hipótese com teste declarado |
| Modelo de `Grid`/`GridNode`/`WarpGrid` (forma) | **Alta** — provém de assinaturas completas |
| Comportamento do warp, defaults, unidades | **Nenhuma** — desconhecido |

---

## 11. Comandos executados (com exit)

```powershell
Get-Item '<binário>' | Select Length      # 950192
(Get-FileHash '<binário>' -Algorithm SHA256).Hash
# 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3  (exit 0)

diec -j '<binário>' > rag/sources/DocumentWarp_v240.diec.json    # exit 0
strings64 -n 8 '<binário>' > rag/sources/DocumentWarp_v240.strings.raw.txt   # exit 0
python scripts/inspect_pe.py '<binário>'   # saída INVÁLIDA para este alvo (ver §1.2)
python -c "pefile: exports/imports/RTTI/sections/entropy"         # exit 0
python -c "pefile: metrics (25 dlls, 853 funcs, 176 exports, 294/71 rtti)"
#   -> exit 1 apenas por DeprecationWarning de datetime.utcfromtimestamp no stderr;
#      todos os valores impressos antes do aviso. Timestamp reconferido: 2024-03-12T16:38:06Z.
```

---

## 12. Próximo passo (para `ghidra`)

Importar `DocumentWarp.dll` (hash acima) no projeto `ArtProPlus` e decompilar na ordem P1→P5 de §7, emitindo `GHIDRA-DocumentWarp-<VA>` por função. Prioridade absoluta: **`0x18006d960` (`WarpObjects`)** para extrair o layout de `WarpOptions`/`WarpActionResult` e o consumo das chaves de L243-251, e **`0x18006f1e0` (`WarpedArt` ctor)** para o layout de `WarpInfo`.
