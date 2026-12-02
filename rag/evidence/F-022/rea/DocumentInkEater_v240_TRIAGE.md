# DocumentInkEater.dll — triagem estática (v24.03.10017)

Feature: **F-022 (bootstrap — Ink Eater Areas)**
Data: 2026-12-01
Ferramentas: `diec -j`, `strings64 -n 8`, parser PE próprio (Python), leitura direta de import/export tables.
Versão de referência: **24.03.10017** (`docs/agents/REFERENCE_VERSION.md`).

## 1. Identidade

| Campo | Valor |
|---|---|
| Caminho | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentInkEater.dll` |
| Tamanho | 103 856 bytes |
| SHA-256 | `F6CD6B7D14AB26195E8B2627E76AD091EEC54752B5373755BFFCDCB42F2E162F` |
| Formato | PE32+ (x64), machine `0x8664`, magic `0x20B` |
| ImageBase / EntryPoint | `0x180000000` / `0x18000D488` |
| SizeOfImage | `0x1B000` |
| Compilador | Microsoft Visual C/C++ 19.38.33134 (C++) |
| Linker | Microsoft Linker 14.38.33134 |
| CRT | Microsoft C/C++ Runtime dinâmico (`MSVCP140`, `VCRUNTIME140`, `VCRUNTIME140_1`, api-ms-win-crt-*) |
| Debug data | POGO (type 13), 0x2E0 bytes |
| Assinatura | Authenticode presente (security dir RVA `0x16A00`, 0x2BB0 B); cadeia Sectigo Public Code Signing CA R36 → `Esko Software`; carimbo de tempo DigiCert `240312174118Z` |
| PE TimeDateStamp | `0x65F08F17` (2024-03-12) |
| Recursos | somente `RT_MANIFEST` (tipo 24); **sem** `VS_VERSION_INFO` |

Seções reais (parse independente):

| Seção | VA | VSize | RawPtr | RawSize |
|---|---|---|---|---|
| `.text` | `0x1000` | `0xD5FA` | `0x400` | `0xD600` |
| `.rdata` | `0xF000` | `0x753E` | `0xDA00` | `0x7600` |
| `.data` | `0x17000` | `0xE30` | `0x15000` | `0x800` |
| `.pdata` | `0x18000` | `0xBAC` | `0x15800` | `0xC00` |
| `.rsrc` | `0x19000` | `0x1E0` | `0x16400` | `0x200` |
| `.reloc` | `0x1A000` | `0x240` | `0x16600` | `0x400` |

- **Fato:** `.pdata` = 0xBAC / 12 = **249** `RUNTIME_FUNCTION` (limite superior de funções nativas com unwind).
- **Fato (limitação de ferramenta):** `scripts/inspect_pe.py` reporta 9 seções e `.text` com VSize `0x12D238B` para este binário — leitura incorreta do offset da tabela de seções. O parse independente acima (Python, `e_lfanew=0x100`, 6 seções) é o que foi usado nesta triagem.
- **Fato:** dentre 17 DLLs importadas não há Qt, OpenCV, ICU, Xerces nem OpenImageIO — é código próprio Esko/C++ sobre o modelo `ArtDoc`/`ArtPaint`/`YAGL`.
- **Fato:** apenas dependências de runtime (`boost::asio` aparece só por `RTTI` das categorias de erro).

## 2. Superfície exportada

Export directory RVA `0x12AB0`; **2 exports nomeados**, base ordinal 1, sem reexports.

| Ord | RVA | VA | Símbolo (assinatura decodificada) |
|---|---|---|---|
| 1 | `0x3530` | `0x180003530` | `shared_ptr<const YAGL::Compound> DocumentInkEater::GetInkEaterArea(const ArtDoc::PageContent&, const YAGL::Compound&, const DocumentInkEater::AreaOptions&)` |
| 2 | `0xBCA0` | `0x18000BCA0` | `shared_ptr<const ArtPaint::AxialShadingPaint> DocumentInkEater::GetInkEaterPaint(const ArtDoc::Content&, const std::function<bool(const shared_ptr<ArtDoc::LayerProperties>&)>&, bool, const std::function<bool(const ArtDoc::ContentObject&)>&, const std::vector<ArtDoc::Path*>&, const DocumentInkEater::PaintOptions&)` |

- **Fato:** `AreaOptions` e `PaintOptions` são structs do namespace `DocumentInkEater` (mangling `AEBUAreaOptions@1@`, `AEBUPaintOptions@1@`).
- **Fato:** o retorno de `GetInkEaterPaint` é `AxialShadingPaint` — pintura de gradiente axial, não máscara binária.
- **Fato:** `GetInkEaterArea` recebe `PageContent` + um `Compound` adicional (entrada de recorte/área) e devolve `Compound` — operação puramente geométrica na assinatura.
- **Fato:** `GetInkEaterPaint` recebe dois predicados (`LayerProperties`, `ContentObject`), um `bool` sem nome no mangling, um `vector<Path*>` e `PaintOptions`.

## 3. Classes / RTTI

**Fato:** 20 descritores de tipo RTTI no binário; **nenhum** se chama `InkEater`, `InkEaterManager`, `Choke` ou `Spread`. Não existe classe RTTI própria "InkEater" exportada ou interna neste DLL.

Descritores com origem neste módulo (namespace anônimo `?A0x9e634229`):

- `.?AVStationCompoundGetter@?A0x9e634229@@` — classe anônima que coleta compostos.
- `.?AV<lambda_1>@?1??CollectGridStationCompounds@StationCompoundGetter@?A0x9e634229@@AEAAXAEBVGroup@ArtDoc@@...` — lambda de visita a `Group`.
- `.?AV?$ConstVisitor@VStation@DocumentLayout@@@ArtDoc@@`, `…@VGrid@DocumentLayout@@`, `…@VStaticGrid@DocumentLayout@@`, `…@VStation@DocumentStructuralDesign@@`, `…@VDynamicMark@DocumentMarks@@`.
- `.?AV?$SimpleVisitor@$$CBVStation@DocumentLayout@@@ArtDoc@@`, `.?AV?$SimpleVisitorBase@$$CBVStation@DocumentLayout@@$0A@$00@ArtDoc@@`.
- Herdados da base ArtDoc: `.?AVConstVisitorBase@ArtDoc@@`, `.?AVtype_info@@`, `bad_alloc`/`bad_array_new_length`/`bad_variant_access`, categorias `boost::asio`/`boost::system`.

- **Fato:** existe o método `StationCompoundGetter::CollectGridStationCompounds(ArtDoc::Group const&, shared_ptr<const YAGL::Compound> const&)` (visível no mangling do RTTI).
- **Hipótese:** `StationCompoundGetter` é o "visitor" que monta a área-alvo (máscara de estação/grade/marca dinâmica) a partir de `PageContent`; confirmar com xrefs no Ghidra e com o uso de `AreaOptions::StationArea`.
- **Hipótese:** `GetInkEaterPaint` é o preenchimento (gradiente direcional por densidade), coerente com o nome do action `Fill Ink Eater Areas` do NDLModelActionListTypes; confirmar no Ghidra e na GUI.

## 4. Strings

**Fato:** o binário **não contém** literais de UI. Busca por `Ink Eater`, `ink eater`, `choke`, `spread`, `amount`, `threshold`, `area`, `thin` não retorna nada além do próprio nome do módulo e dos símbolos mangled (`0x114F4` contém `DocumentInkEater.dll` seguido dos dois exports). `strings64` produziu 428 linhas: 134 símbolos mangled (incl. 20 RTTI) + CRT/certificado/manifest.

Não existe string `"Ink Eater Areas"`, `"Amount"` nem `"Threshold"` dentro de `DocumentInkEater.dll` — os rótulos vivem em outros módulos (ver §5).

Arquivos: `rag/sources/DocumentInkEater_v240.strings.raw.txt`, `.strings.txt`, `.diec.json`.

## 5. Dependências

### 5.1 Saída (import table medida): 17 DLLs, 189 símbolos

| DLL | Símbolos | Papel medido pelos nomes importados |
|---|---|---|
| `Document.dll` | 76 | modelo (`Content`, `PageContent`, `ContentObject`, `Separations`, `LayerProperties`, `ConstVisitorBase`), fábricas de pintura (`AxialShadingPaint`, `ExponentialFunction`, `StitchingFunction`, `FlatPaint`), ICC |
| `YAGL.dll` | 18 | geometria: `Compound`, `CompoundFactory`, `Spread`, `Unite`, `Intersect`, `FrontMinusBack`, `RotatedRectangle`, `GetRectangleCompound` |
| `DocumentLayout.dll` | 14 | `Station`, `Grid`, `StaticGrid`, `ConstVisitor<…>`, `GridProperties` |
| `DocumentScanConverter.dll` | 10 | `ArtSc::Environment`, `Options`, `ObjectCollection`, `CollectObjects`, `ScanConverter::GetLineAsPlaneInterleaved` |
| `DocumentStructuralDesign.dll` | 6 | `Station`, `GetPrintSide`, `GetStationMask`, `GetFormInstance` |
| `DocumentMarks.dll` | 3 | `ConstVisitor<DynamicMark>` |
| `DocumentEdit.dll` | 3 | `GetPageBox`, `ApplyPaintToRotatedBoundingBox`, `IsReferencePage` |
| `KERNEL32.dll` | 19 | runtime |
| `VCRUNTIME140(.1)` / `MSVCP140` | 15 | runtime C++ |
| `WS2_32.dll` | 2 | winsock (por `boost::asio`) |
| `api-ms-win-crt-*` | 23 | CRT |

- **Fato:** a presença simultânea de `YAGL::Spread`/`FrontMinusBack` e de `DocumentScanConverter`/`GetLineAsPlaneInterleaved` mostra que o módulo combina geometria vetorial e rasterização.
- **Hipótese:** `GetInkEaterArea` usa a parte vetorial (`Spread`, `FrontMinusBack`, `Intersect`) para a área de estação; o raster (`ScanConverter`) é usado pelo cálculo de densidade de tinta de `GetInkEaterPaint`. Confirmar por xrefs no Ghidra (quais imports são referenciados em cada export).
- **Hipótese:** `IsReferencePage`/`GetPageBox` indicam que a página de referência e a caixa de página entram no cálculo; confirmar com xrefs e GUI.

### 5.2 Entrada (quem importa este DLL)

Varredura de import tables de todos os `.dll`/`.exe` do diretório `Windows`:
**somente `NDLModelLocal.dll` importa `DocumentInkEater.dll`**, com os 2 exports.

Cadeia medida (fatos de strings/imports de outros módulos, arquivos citados):

| Arquivo | Offset | Evidência |
|---|---|---|
| `NDLModelLocal.dll` | `0x5E20DF` | `'anonymous-namespace'::InkEaterImpl::CreateInkEaterArea` |
| `NDLModelLocal.dll` | `0x6F273A` | import de `DocumentInkEater.dll` + os 2 exports (ao lado de `DocumentPlacedArt.dll`) |
| `NDLModelLocal.dll` | `0x6FF10A` | `SetInkEaterInterface` / `ResetInkEaterInterface` (bridge NDLModel) |
| `NDLModelLocal.dll` | `0x7FD2D2` | RTTI `CreateInkEaterAreaAction`, `ApplyInkEaterPaintAction`, `InkEaterImpl`, `InkEaterInterface` (namespace anônimo `?A0xf4a9581e`) |
| `NDLModelLocal.dll` | `0x785575` | RTTI lambda de `ApplyInkEaterPaintAction::VisitContent` |
| `NDLModel.dll` | `0x932E8` | `NDLModel::InkEaterInterface` (ctor/copy/dtor virtual), `Set/ResetInkEaterInterface` |
| `NDLModelActionList.dll` | `0x1C6ECE` | nomes de action `CreateInkEaterAreas` (na mesma tabela de `AddBarcode`, `AddBleed`) |
| `NDLModelActionListTypes.dll` | `0x97F9F` | `Create Ink Eater Areas Item { StationArea: …, KeepAwayDistance: …, ExcludeMarks: …` |
| `NDLModelActionListTypes.dll` | `0x98260` | `Fill Ink Eater Areas , Minimum Ink Density: …, FallOff: …, Density: …, Gradient Stops: …, Direction: …, Scan Area: …, Maximum Total Area Coverage:` |
| `ArtPro+.exe` | `0x141D2F8` | bloco de preferências `InkEaterPreferences`: `PageBoxToScan`, `Direction`/`Horizontal`, `GradientStops`, `Strategy` (`Economic`/`Intermediate`/`Performance`), `Range` (`Small`/`Large`), `MinimumInkDensity`, `MaximumTAC`, `Die`, `StationArea`, `KeepAwayDistance`, `RemoveHolesInDie`, `ExcludeMarks`; enum de caixa `MediaBox`/`CropBox`/`BleedBox`/`ArtBox` |

- **Fato:** o fluxo de dados do produto é `NDLModelLocal` → `DocumentInkEater` (2 funções), não direto da UI.
- **Fato:** existem **duas** operações: criar áreas (`CreateInkEaterAreas`) e preencher (`FillInkEaterAreas`) — casando em ordem com `GetInkEaterArea` e `GetInkEaterPaint`.
- **Fato:** o item de action declara `StationArea`, `KeepAwayDistance`, `ExcludeMarks`; o fill declara `Minimum Ink Density`, `FallOff` (Steep/Medium/Gradual), `Density`, `Gradient Stops`, `Direction`, `Scan Area`, `Maximum Total Area Coverage`.
- **Hipótese:** `AreaOptions` ≈ { StationArea, KeepAwayDistance, ExcludeMarks, PageBoxToScan, Strategy/Range, RemoveHolesInDie } e `PaintOptions` ≈ { MinimumInkDensity, MaximumTAC, FallOff/graduação, GradientStops, Direction, ScanArea }. A igualdade de nomes é forte, mas layout/ordem/tipos só o Ghidra confirma.

### 5.3 Mapa de dependências do projeto

Entrada acrescentada em `docs/reverse-engineering/DEPENDENCY_MAP.md`.

## 6. Alvos nominais para o Ghidra (sem inventar)

| Prioridade | Alvo | Como localizar |
|---|---|---|
| 1 | `DocumentInkEater::GetInkEaterArea` | export 1, `0x180003530`; reconstruir `AreaOptions` a partir dos acessos a `[arg3+disp]` |
| 2 | `DocumentInkEater::GetInkEaterPaint` | export 2, `0x18000BCA0`; reconstruir `PaintOptions` e o significado do `bool` |
| 3 | imports usados por cada export | xrefs a `YAGL::Spread`, `FrontMinusBack`, `Intersect`, `Unite` vs. `ArtSc::CollectObjects`, `ScanConverter::GetLineAsPlaneInterleaved` |
| 4 | `StationCompoundGetter::CollectGridStationCompounds` | xref ao type descriptor RTTI em `.data`/`0x?`; classe anônima `?A0x9e634229` |
| 5 | `ApplyInkEaterPaintAction::VisitContent` (NDLModelLocal) | xref ao RTTI `.?AVApplyInkEaterPaintAction@?A0xf4a9581e@@`; mostra como `PaintOptions` é montado a partir de `InkEaterInterface` |
| 6 | `InkEaterImpl::CreateInkEaterArea` (NDLModelLocal) | xref à string `0x5E20DF`/RTTI `CreateInkEaterAreaAction` |
| 7 | `NDLModel::SetInkEaterInterface` | xref a `?SetInkEaterInterface@NDLModel@@YAXAEAUInkEaterInterface@1@@Z` |

Endereços de imagem absoluta desta DLL: `0x180003530`, `0x18000BCA0`. Para NDLModelLocal, os endereços ainda não foram medidos nesta passada (apenas offsets de string) — o Ghidra resolve por xref.

## 7. Lacunas (desconhecidos)

1. **Layout/tipos/defaults de `AreaOptions` e `PaintOptions`** — não há RTTI nem strings de campo nesta DLL. Pergunta: ordem, tipo (double/int/bool/enum) e valor default de cada campo. Responsável: `ghidra` (export 1/2) + `comportamento` (defaults exibidos na GUI).
2. **Semântica do `bool` de `GetInkEaterPaint`** (4º parâmetro) — desconhecida; verificar uso no corpo.
3. **Unidade** de `KeepAwayDistance`, `MinimumInkDensity`, `MaximumTAC`, `Density`, `GradientStops` — desconhecida; não inferir de nome.
4. **Onde está o rótulo de UI "Ink Eater Areas"** — não localizado neste módulo nem no `ArtPro+.exe` (que só tem a chave `InkEaterPreferences`); pode estar em `.qm`/tradução ou recurso Qt. Responsável: `comportamento` (CAP).
5. **Estado habilitado/desabilitado do menu no original** — não medido; só captura de GUI responde.
6. **Relação `Strategy`/`Range` (Economic/Intermediate/Performance, Small/Large) com parâmetros do algoritmo** — desconhecida; pode ser só preset de qualidade do scan.
7. **`RemoveHolesInDie`/`Die`** — chaves de preferência; não se sabe se entram em `AreaOptions` ou no pipeline de layout.

## 8. Confiança

- Identidade, seções, exports, imports, RTTI e assinatura: **alta** (parse direto do PE + DIE).
- Cadeia de chamada `NDLModelLocal → DocumentInkEater` e nomes de actions/campos: **alta** como fato de string/import; **média** como arquitetura (ligação semântica do nome ao parâmetro).
- Papel de cada import dentro de cada export: **hipótese** até xrefs no Ghidra.
- Qualquer comportamento observável: **não coberto** por esta triagem.
