# DocumentPlacedArt.dll — triagem estática (F-023, Placed Art)

| Item | Valor |
|---|---|
| Módulo | `DocumentPlacedArt.dll` (camada de modelo do objeto "Placed Art") |
| Versão de referência | Esko ArtPro+ **24.03.10017** |
| Caminho | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll` |
| Tamanho | 192 432 bytes |
| SHA-256 | `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119` |
| Data do arquivo | 2024-03-12 18:41:24 |
| Agente / data | `rea`, 2026-12-01 |
| Evidência comportamental | nenhuma (`comportamental: []`) |
| Evidência Ghidra | nenhuma (`estatico: []`) — pseudocódigo é do agente `ghidra` |

Este documento separa **Fato** (medido no PE), **Hipótese** (inferência marcada, com teste que a confirma)
e **Desconhecido** (não medido, com a pergunta objetiva). Nenhum ID `GHIDRA-*`/`CAP-*` foi criado aqui.

---

## 1. Identidade — Fato

| Propriedade | Medido |
|---|---|
| Formato | PE32+ (`PE\0\0`, optional magic `0x20B`), x64 (`machine 0x8664`) |
| Image base | `0x180000000` |
| `SizeOfOptionalHeader` | 240 |
| `DllCharacteristics` | `0x2022` (valor bruto; não interpretado aqui) |
| Compilador | MSVC **19.38.33134** (VS2022 17.8), C++ |
| Linker | Microsoft Linker **14.38.33134** |
| CRT | Microsoft C/C++ Runtime **dinâmico** (`VCRUNTIME140`, `MSVCP140`, `api-ms-win-crt-*`) |
| Debug data | Records **POGO** (sem PDB embutido) |
| Assinatura | Authenticode **válida** — `CN=Esko Software, O=Esko Software, S=Oost-Vlaanderen, C=BE`, cadeia Sectigo (R36), carimbo `240312174123Z` |
| Packer / protetor | nenhum sinal (DIE não detecta packer; seções com nomes padrão) |
| CLR / .NET | ausente (sem data directory CLR) |
| Qt | **ausente** — nenhum import `Qt6*`; não é camada de UI |
| Recursos | `.rsrc` = 0x1E0 bytes, apenas manifesto `<assembly … asInvoker>`; **sem** `VS_VERSION_INFO` |
| Seções | 6: `.text` (VS 0x15B6A), `.rdata` (0xF9DC), `.data` (0x4EC0), `.pdata` (0x1710), `.rsrc` (0x1E0), `.reloc` (0x660) |
| Funções (`RUNTIME_FUNCTION`) | **492** (`.pdata` 0x1710 / 12) |
| Exports | **53** (todos C++ mangled, nenhum nome C) |
| Imports | **305** em **21 DLLs** |
| RTTI type descriptors distintos | **113** no total; **29** relacionados a este módulo; **6** com nome `PlacedArt` |

Comandos (exit 0): `diec -j`, `strings64 -n 8`, parsing próprio do diretório de export/import.
Ressalva de ferramenta: `scripts/inspect_pe.py` **abre `ArtPro+.exe` fixo (linha 6) e ignora o argv**
(defeito já registrado em `F-020_TRIAGE.md`); a saída dele para esta DLL é inválida — reportou 9 seções e
19 MB de `.text`. Todos os números acima vêm de parsing próprio direto no arquivo.

---

## 2. Superfície exportada — Fato (53 exports)

Tabela completa com VA em `rag/sources/DocumentPlacedArt_v240.exports.txt`. Tabela de ordinais contém
`0..52` com `OrdinalBase = 1` (índices não enviesados); o mapeamento nome→RVA foi validado contra essa
tabela, portanto os VAs abaixo são os endereços das funções exportadas.

### 2.1 Classe `DocumentPlacedArt::PlacedArt` (objeto de documento)

Herança provada pelos vtables exportados: `??_7PlacedArt@DocumentPlacedArt@@6B?$ListItem@VContentObject@ArtDoc@@…`
(`0x180018098`) e `??_7PlacedArt@…6BVisitable@ArtDoc@@` (`0x180018100`) — ou seja **`ArtDoc::Detail::ListItem<ArtDoc::ContentObject>` + `ArtDoc::Visitable`**.

| VA | Export |
|---|---|
| `0x180004DF0` | `PlacedArt::PlacedArt(const PlacedArt&, ArtDoc::CloneStrategy&)` (ctor de clone) |
| `0x180004E50` | `PlacedArt::PlacedArt(const shared_ptr<const ArtPaint::FormPaint>&, const ArtDoc::PageBox&)` |
| `0x180005020` | `PlacedArt::PlacedArt(const ArtDoc::PageBox&)` |
| `0x180006170` | `PlacedArt::~PlacedArt` |
| `0x180007CD0` | `PlacedArt::Clone(CloneStrategy&)` |
| `0x1800077E0` / `0x180007890` | `PlacedArt::Accept(VisitorBase&)` / `Accept(ConstVisitorBase&)` |
| `0x180008370` | `Visit` de `Visitor<PlacedArt>` **e** `ConstVisitor<PlacedArt>` (mesmo VA) |
| `0x180006340` | `EndVisit` de `Visitor<PlacedArt>` **e** `ConstVisitor<PlacedArt>` (mesmo VA) |
| `0x180007D70` | `PlacedArt::ContentChangedSelf(Content*, Content*)` |
| `0x180008090` | `PlacedArt::DumpInfo()` → `pair<string,string>` |
| `0x180008100` | `PlacedArt::GetClippingObject() → const ContentObject*` |
| `0x180008140` | `PlacedArt::GetClippingPageBox() → ArtDoc::PageBox` |
| `0x180008150` | `PlacedArt::GetFormInstance() → ArtDoc::Path*` (const e não-const no mesmo VA) |
| `0x1800081E0` | `PlacedArt::GetSeparationInfo() → const vector<Separation::Entry>*` |
| `0x180008360` | `PlacedArt::SetClippingPageBox(const ArtDoc::PageBox&)` |

### 2.2 Fábrica / módulo

| VA | Export |
|---|---|
| `0x18000D390` | `PlacedArtModule::Create() → unique_ptr<ArtDoc::Module>` |
| `0x18000D470` | `PlacedArtModule::GetName() → std::string` |
| `0x18000D1D0` / `0x18000D260` / `0x18000D290` | ctor / dtor / dtor de base virtual |
| `0x180018B28` / `0x180018B38` | vtables de `PlacedArtModule` |
| `0x180018B18` | `?kModuleID@PlacedArtModule@…@@2HB` |

Fato: os 4 bytes em `0x180018B18` são `0x50417274` = `'P','A','r','t'` (`"PArt"`).
> Hipótese: `kModuleID = 0x50417274` é o mnemônico de módulo, no mesmo padrão de `DocumentDimensions`
> (`"Dims"`); confirmar por xref/leitura em runtime.

### 2.3 Erro de ação

| VA | Export |
|---|---|
| `0x18000D590` | `PlacedArtActionError::PlacedArtActionError(Type)` (enum aninhado `Type`) |
| `0x18000D550` | ctors de cópia/move |
| `0x18000D630` | dtor |
| `0x18000D750` | `Clone()` |
| `0x18000D810` | `GetErrorType() → Type` |
| `0x180018B60` | vtable de `PlacedArtActionError` |
| `0x18000D820` | `DocumentPlacedArt::ReportPlacedArtActionError(const ContentObject&, const PlacedArtActionError&)` |
| `0x18000D8C0` | `DocumentPlacedArt::ReportPlacedArtActionError(const ContentObject&, PlacedArtActionError::Type)` |

### 2.4 Funções livres (API de manipulação)

| VA | Export |
|---|---|
| `0x18000F390` | `PlaceDocument(ArtDoc::Content&, ArtDoc::Layer*, const boost::filesystem::path&, size_t, const PlaceParameters&, YAGL::Anchor, const YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem>&) → const PlacedArt*` |
| `0x18000E390` | `SetClippingPageBox(ArtDoc::Content&, const function<bool(const PlacedArt&)>&, ArtDoc::PageBox) → vector<size_t>` |
| `0x18000E280` | `SetClippingCompound(PlacedArt&, const shared_ptr<const YAGL::Compound>&)` |

### 2.5 Visitors template instanciados

`ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>` e `ArtDoc::ConstVisitor<…>`: ctors `0x180003A90` / `0x180003A80`,
atribuição `0x180006350` (ambos), dtors `0x1800056A0` / `0x180005690`, vtables `0x180018130` / `0x180018150`.
RTTI também instancia `ArtDoc::SimpleVisitor<PlacedArt>`, `ArtDoc::SimpleVisitorBase<PlacedArt,0,0>` e
`DocumentEdit::SimpleAction<PlacedArt, ArtDoc::PageBox>`.

### 2.6 Classes internas (não exportadas, visíveis por RTTI — Fato)

| Símbolo | Namespace anônimo | Origem do vazamento |
|---|---|---|
| `PlacedArtReader` | `?A0x2e5fbcba` | RTTI `.?AVPlacedArtReader@?A0x2e5fbcba@@` |
| `PlacedArtWriter` | `?A0x2e5fbcba` | RTTI `.?AVPlacedArtWriter@?A0x2e5fbcba@@` |
| `PlacedArtActionErrorReporter` | `?A0xdff7525a` | RTTI `.?AVPlacedArtActionErrorReporter@?A0xdff7525a@@` |
| `RegenerationHUB` | `?A0x48c04a40` | RTTI; funções `AddRegenerationHUB(ArtDoc::Document&)`, `RegenerationHUB::EmitOnContentPropertiesChanged(Content&)` |
| `RegenerationNotifier` | `?A0x48c04a40` | RTTI |
| `DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&)` | — | nomes de `<lambda_1>`/`<lambda_2>` no RTTI, **sem export** |

Fato: `PlacedArtActionErrorReporter` e `RefineLinksCategory` **não** aparecem na tabela de exports — são
símbolos internos cujo nome vazou pelo RTTI dos lambdas/functor.

---

## 3. Imports — Fato (305 em 21 DLLs)

| DLL | # | Símbolos relevantes |
|---|---|---|
| `Document.dll` | 181 | núcleo ArtDoc: `ContentObject`, `Group`, `Path`, `FormPaint`, `VisitorBase`/`ConstVisitorBase`, `Module`, `ContentAction`, `ActionGroupCreator`, `ChangeCollector::AcceptOnChangedContent`, `Document::GetOnDocumentCreated` (boost::signals2), `GetLinksCategory`, `LinksCategory::{GetFieldIDs,AddCanChangeVariablesFunc}`, `Field`, `Category::AddListField`, `MarkReader`/`PieceInfoWriter` + `RegisterPieceInfoReader`/`RegisterPieceInfoWriter`, `Separations`, `GetAbsoluteTransformation` |
| `PDFAccessLayer.dll` | 13 | `GADict`, `GAObject`, `GADoc`, `GAName`, `DelayedUpdateLastModified` — persistência PDF+ |
| `DocumentEdit.dll` | 11 | `MakeReferencePage(Document&, const boost::filesystem::path&, size_t, bool)` → `pair<shared_ptr<const FormPaint>,bool>`; `GetLink(const FormPaint&)` → `optional<ReferencePageLink>`; `ReferencePageLink`; `GetPageBox(const FormPaint&, PageBox)`; `SetTransformedOutlines`; `SetSeparationInfo`; `InsertNewObjectOnTop`; `GetHalftoneSets`/`AddHalftoneSet` |
| `ArtSys.dll` | 9 | `Error` (severity, título/descrição/timestamp em UTF-16) |
| `DocumentLayout.dll` | 8 | visitors de `Station`/`Grid` (posicionamento em layout) |
| `boost_filesystem.dll` | 6 | `path` (`stem_v3`, `extension_v3`, `compare_v3`, `make_preferred`, conversão wide) |
| `DocumentStructuralDesign.dll` | 4 | visitor de `Station` (structural design) |
| `VariableEngine.dll` | 3 | `ExpandVariables`, `RegisterCategory`, `CDataCategory::IsPDFPlusCompatible` |
| `BasicFrameworkCoreLayer.dll` | 3 | `GBuffer`, `GName` |
| `ExtraBoostFilesystem.dll` | 3 | `FromPercentEncoding`, `ToUTF8String`, `MountURI` |
| `YAGL.dll` | 2 | `GetRectangleCompound(RectangleBase)`, `operator*` de `TransformationBase` |
| `DocumentEditSeparations.dll` | 1 | `RemoveSeparations` |
| `WS2_32.dll` | 2 | `ord#115/116` (via asio header) |
| sistema/CRT | 73 | `KERNEL32` 23, `VCRUNTIME140` 15, `api-ms-win-crt-runtime` 12, `MSVCP140` 2, `VCRUNTIME140_1` 1, `api-ms-win-crt-heap` 3, `-string` 2, `-stdio` 1 |

Nenhum import de `Qt6*`, `DocumentMarks`, `DocumentVariableData`, `DocumentDimensions` ou `NDLModel*`.

> Hipótese: o vínculo com o mundo de UI/ações é feito por **importação reversa** — `NDLModelLocal.dll`
> importa esta DLL (§4), não o contrário.

---

## 4. Dependências e direção do fluxo — Fato

Varredura de todas as DLL/EXE da instalação v24 por `DocumentPlacedArt.dll` na tabela de imports:
**um único importador** — `NDLModelLocal.dll` (8 796 592 B), com **15 símbolos**:

```
PlacedArtModule::Create
PlacedArt::GetFormInstance (const e não-const)
PlacedArt::GetClippingObject
PlacedArt::GetClippingPageBox
PlacedArt::PlacedArt?  -> via ctors de Visitor/ConstVisitor<PlacedArt>
Visitor<PlacedArt>::{ctor,dtor,EndVisit}
ConstVisitor<PlacedArt>::{ctor,dtor,EndVisit}
PlacedArtActionError::GetErrorType
DocumentPlacedArt::PlaceDocument
DocumentPlacedArt::SetClippingPageBox (livre)
DocumentPlacedArt::SetClippingCompound
```

Cadeia: `ArtPro+.exe` (UI/ribbon, string `PLACED ART INSPECTOR`) → `NDLModelLocal.dll` (ações/modelo local)
→ **`DocumentPlacedArt.dll`** → `Document.dll` + `PDFAccessLayer.dll` + `YAGL.dll`.

Fato de escopo negativo: as palavras de link de UI **não** estão neste binário.
`Relink` aparece em `NDLModelLocal.dll`, `NDLModelActionListTypes.dll`, `ArtPro+.exe`, `DocumentEdit.dll`,
`DocumentMarks.dll`, `DocumentVariableData.dll` e outros; `Replace Link` e `Update Link` apenas em
`NDLModelActionListTypes.dll`; `Missing Link` em nenhum. Nesta DLL, das palavras pedidas no alvo
(`link/relink/replace/embedded/path/status/missing`) só existem `embedded` e as strings de campo de link
(§6) — **ausência de `relink`/`replace`/`missing` aqui é fato medido, não lacuna de busca**.

---

## 5. Serialização PDF+ — Fato (strings + imports)

Strings medidas (RVA; VA = RVA + `0x180000000`):

| RVA | String | Leitura literal |
|---|---|---|
| `0x018358` | `embedded` | variante de link embutido |
| `0x018368` | `PlacedArt` | nome de tipo/chave curta |
| `0x0188F8` | `TrimBox` | nome de page box |
| `0x018900` | `ArtBox` | idem |
| `0x018908` | `BleedBox` | idem |
| `0x018918` | `CropBox` | idem |
| `0x018920` | `MediaBox` | idem |
| `0x018930` | `Esko_PlacedArt` | chave de dicionário PDF+ (prefixo Esko) |
| `0x018940` | `Private` | subdicionário |
| `0x018948` | `LastModified` | atributo |
| `0x018958` | `Cropping` | atributo/modo |
| `0x018A00` | `Unrecognized page box` | mensagem de erro de parse |
| `0x017DD0` | `DocumentPlacedArt::PlacedArtRegenerationHUB` | identificador do HUB |
| `0x018B40` | `Placed Art module` | nome do módulo |
| `0x019478` | `Placed Art` | rótulo (ASCII; **não** há cópia UTF-16) |

Imports que sustentam a serialização: `ArtDoc::RegisterPieceInfoReader` / `RegisterPieceInfoWriter`,
`ArtDoc::PieceInfoWriter::{GetDownsampleResolution}`, `MarkReader::{GetProperties,PostProcessGroup,PostProcessObject,ShouldFormBeReusable}`,
`PDFAccessLayer::{GADict,GAObject,GADoc,GAName,DelayedUpdateLastModified}`.
RTTI: `PlacedArtReader` e `PlacedArtWriter` no namespace anônimo `?A0x2e5fbcba`.

> Hipótese: o objeto grava um dicionário `Private`/`Esko_PlacedArt` com `LastModified`, `Cropping`,
> o page box de recorte (`MediaBox`/`CropBox`/`TrimBox`/`BleedBox`/`ArtBox`), o estado `embedded`
> e a referência ao `FormPaint` (via `PieceInfo`), e relê pelo `PlacedArtReader` registrado.
> Teste: xref de `0x180018930` no Ghidra → lambda registrada em `RegisterPieceInfoWriter`; comparar com
> `PlacedArtWriter::Write`.
> > Risco de leitura ingênua: `Private`/`LastModified`/`Cropping` são compartilhados com outros writers
> > Esko — a chave própria é `Esko_PlacedArt`; só o xref prova quem usa o quê.

---

## 6. Categoria de links (variáveis) — Fato + Hipótese

Strings de campo (RVA):

| RVA | String |
|---|---|
| `0x019490` | `[name1][ext1]` |
| `0x0194A0` | `[path1][name1][ext1]` |
| `0x0194B8` | `File path to the first placed art` |
| `0x0194E8` | `File name of the first placed art` |
| `0x019518` | `File extension of the first placed art` |
| `0x019550` / `0x019578` / `0x0195A0` | `File path/name/extension of the first linked image` (análogos de imagem, presentes por compartilharem a mesma categoria) |
| `0x019210` / `0x019220` / `0x019230` | `Already open` / `End of file` / `Element not found` |
| `0x019198` | `No message text available for error %d` |

Imports que sustentam: `ArtDoc::GetLinksCategory`, `LinksCategory::{GetFieldIDs,AddCanChangeVariablesFunc}`,
`Field::{AddFormat,AddVariableInformation,SetSupportsCustomFormats,SetSupportsCustomFormatsInRepeat,SetSupportsUnits,SetSupportsRepeat}`,
`Category::AddListField`, `VariableEngine::{ExpandVariables,RegisterCategory}`, `CDataCategory::IsPDFPlusCompatible`.
Símbolo interno: `DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&)` (RTTI, sem export).

> Hipótese: `RefineLinksCategory` registra os três campos "first placed art" na categoria de links, com
> formatos `[name1][ext1]` e `[path1][name1][ext1]`, marcando-os como alteráveis por variável
> (`AddCanChangeVariablesFunc`) — é o que permite a um objeto de arte colocada virar alvo de dados variáveis.
> Teste: xrefs de `0x0194B8`, `0x0194E8`, `0x019518`, `0x019490`, `0x0194A0` no Ghidra; conferir chamada a
> `LinksCategory::AddListField` / `Field::AddFormat`.
> Correlação: `DocumentVariableData.dll` tem **outra** classe `PlacedArt` (`DocumentVariableData::PlacedArt`,
> visível em `??0?$ConstVisitor@VPlacedArt@DocumentVariableData@@@ArtDoc@@`) — não confundir com
> `DocumentPlacedArt::PlacedArt`.

---

## 7. Clipping / recorte — Fato + Hipótese

API: `PlacedArt::{GetClippingObject,GetClippingPageBox,SetClippingPageBox}`, livre
`SetClippingPageBox(Content&, function<bool(const PlacedArt&)>, PageBox) → vector<size_t>` (retorna IDs dos
objetos afetados; `ContentObject::GetID → uint64` é importado) e `SetClippingCompound(PlacedArt&, shared_ptr<const YAGL::Compound>)`.
Imports: `YAGL::GetRectangleCompound`, `TransformationBase<MilliPoint> operator*`,
`ArtDoc::Path::Path(shared_ptr<const Compound>)`, `Path::SetClippingObject(bool)`, `DocumentEdit::SetTransformedOutlines`,
`Clippable::ClippingObjectChangedSelf`.

> Hipótese: o recorte é um `ArtDoc::Path` construído do retângulo do page box escolhido, transformado para o
> espaço do objeto (`GetRectangleCompound` × `GetAbsoluteTransformation`), marcado como clipping
> (`SetClippingObject(true)`) e instalado como `GetFormInstance`; `SetClippingCompound` troca só o contorno.
> Teste: decompilar `0x18000E390` e `0x18000E280`; verificar ordem `Path` → `SetClippingObject` →
> `SetTransformedOutlines` → `ClippingObjectChangedSelf`.

---

## 8. Colocação de arte (`PlaceDocument`) — Fato + Hipótese

Assinatura exportada (fato): `const PlacedArt* PlaceDocument(ArtDoc::Content&, ArtDoc::Layer*,
const boost::filesystem::path&, size_t, const PlaceParameters&, YAGL::Anchor, const YAGL::TransformationBase<MilliPoint>&)`.
`PlaceParameters` é struct de `DocumentPlacedArt` **não exportado** (layout desconhecido). `YAGL::Anchor` é enum,
valores desconhecidos.

> Hipótese: o caminho do arquivo é percent-decoded/montado (`ExtraBoostFilesystem::{FromPercentEncoding,MountURI}`),
> convertido em `FormPaint` por `DocumentEdit::MakeReferencePage`, e embrulhado em `PlacedArt(shared_ptr<const FormPaint>,
> PageBox)` — a mesma dupla de parâmetros do ctor exportado —, posicionado por `Anchor` + transformação e
> inserido na camada (`InsertNewObjectOnTop`).
> Teste: decompilar `0x18000F390`, mapear a IAT de `MakeReferencePage` e o uso dos 7 parâmetros; derivar
> `PlaceParameters` dos deslocamentos de `[rsp+…]`.

---

## 9. Regeneração — Fato + Hipótese

Fatos: string `DocumentPlacedArt::PlacedArtRegenerationHUB` (`0x017DD0`); RTTI `RegenerationHUB`,
`RegenerationNotifier`, `AddRegenerationHUB(ArtDoc::Document&)`,
`RegenerationHUB::EmitOnContentPropertiesChanged(ArtDoc::Content&, …)`; imports
`Document::GetOnDocumentCreated` (boost::signals2), `Document::GetChangeCollector`,
`ChangeCollector::AcceptOnChangedContent(VisitorBase&, ContentWhatFlags)`, `ContentAction::InvalidateObject`,
`Content::Cache`, `ContentObject::GetID`, `Content::GetDocument`, `ContentTracker::Value`; método
`PlacedArt::ContentChangedSelf` (`0x180007D70`).

> Hipótese: ao criar um `Document`, o módulo instala um HUB por documento; quando o conteúdo referenciado
> muda, o HUB percorre os `PlacedArt` e os invalida para regenerar (o `ContentChangedSelf` é o gancho do
> próprio objeto). É o mecanismo de "arte colocada desatualizada".
> Teste: xref da string `0x017DD0`; decompilar `AddRegenerationHUB` e `EmitOnContentPropertiesChanged`;
> confirmar `InvalidateObject` sobre `PlacedArt`.

---

## 10. Desconhecidos (com a pergunta objetiva)

1. **Layout de `PlaceParameters`** e semântica do `size_t` (índice de página? tamanho?) e dos valores de
   `YAGL::Anchor` — pergunta ao `ghidra` (§8).
2. **Valor de `kModuleID`**: export e dword em `0x180018B18` = `0x50417274` (`"PArt"`) — confirmar o significado
   como identificador de módulo no Ghidra.
3. **Enum `PlacedArtActionError::Type`**: apenas o ctor `(Type)` é exportado; os enumeradores não têm símbolo.
   Quantos tipos de erro existem e quais mensagens produzem? (`ghidra` + `comportamento`)
4. **Modelo de link**: existe `embedded` mas nenhum `external`/`missing`/`relink` neste binário. O estado
   "link quebrado" é representado aqui ou só em `NDLModelLocal.dll`/`ArtPro+.exe`?
5. **Rótulos de UI, atalhos, menu, colunas do painel `Placed Art`**: não há string UTF-16 nem Qt neste módulo;
   `PLACED ART INSPECTOR` só existe em `ArtPro+.exe`. Pendência de `comportamento` (CAP na v24.03.10017).
6. **Entropia por seção**: `diec -j` não a reporta; não medida.

---

## 11. Alvos nominais para o Ghidra

Exportados (VA medido):

1. `0x18000F390` — `DocumentPlacedArt::PlaceDocument` (fluxo path → `FormPaint` → `PlacedArt`).
2. `0x18000E390` — `SetClippingPageBox(Content&, function, PageBox)` (retorna IDs; percorre `Content`).
3. `0x18000E280` — `SetClippingCompound`.
4. `0x180008360` / `0x180008140` / `0x180008100` / `0x180008150` — clipping e `GetFormInstance`.
5. `0x18000D390` / `0x18000D470` — `PlacedArtModule::{Create,GetName}`; dado `0x180018B18` (`kModuleID`).
6. `0x180004E50` / `0x180005020` / `0x180007CD0` — ctors e `Clone` (campos do objeto).
7. `0x180007D70` — `ContentChangedSelf` (gatilho de regeneração).
8. `0x1800077E0` / `0x180007890` / `0x180008370` — `Accept`/`Visit`/`EndVisit` (posição na hierarquia de visitors).
9. `0x1800081E0` — `GetSeparationInfo` (tintas herdadas do form).
10. `0x18000D590` / `0x18000D810` / `0x18000D820` / `0x18000D8C0` — erro de ação e relatório.
11. `0x180008090` — `DumpInfo` (nomes/campos que o objeto expõe em diagnóstico).

Não exportados (achar por xref — não inventar endereço):

12. `RefineLinksCategory` — xref de `0x0194B8` (`File path to the first placed art`).
13. `AddRegenerationHUB` / `RegenerationHUB::EmitOnContentPropertiesChanged` — xref de `0x017DD0`.
14. `PlacedArtWriter` / `PlacedArtReader` (namespace `?A0x2e5fbcba`) e as lambdas de
    `RegisterPieceInfoWriter`/`RegisterPieceInfoReader` — xref de `0x018930` (`Esko_PlacedArt`) e da IAT desses dois imports.
15. `PlacedArtActionErrorReporter` (namespace `?A0xdff7525a`) — xrefs de `ArtSys::Error::SetSeverity`/`GetTitle`.

---

## 12. Confiança e limites

- **Alta** para identidade, exports, imports, RTTI e strings (medidos no PE, com hash).
- **Média** para o desenho funcional (hipóteses §5–§9): todas apoiadas em imports+strings+RTTI coerentes,
  nenhuma confirmada por pseudocódigo.
- **Nula** para comportamento de UI e para os estados de link: fora deste binário.
- Nenhum requisito, campo, default ou mensagem foi inventado; o que não está medido está em §10.
