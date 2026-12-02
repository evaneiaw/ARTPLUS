---
id: ADR-023
feature: F-023
status: aprovado
data: 2026-12-01
versao_ref: 24.03.10017
---

# ADR-023 — Placed Art (`File > Place File...`, painel `Placed Art`)

## Contexto

A spec `docs/features/F-023.md` (`status: spec`, `confianca: media`, `versao_ref: 24.03.10017`)
descreve a colocação de arte de um arquivo externo no ArtPro+ v24.03.10017:

- `File > Place File...` abre o diálogo nativo **`Place File`** (checkbox `Keep link to external file`,
  **default desmarcado**) e, concluído, o diálogo próprio **`Options for placing file`** com um único
  parâmetro `Clip to:` (**default `Media Box`**), prévia da página e botões `Place` / `Don't Place`
  (`CAP-20261201-11` passos 8–10; spec §UI, R1, R2).
- A colocação insere um `DocumentPlacedArt::PlacedArt` — que **deriva de `ArtDoc::Group`** — com um
  `ArtPaint::FormPaint` da página escolhida e recorte por page box (spec R2; `GHIDRA-DocumentPlacedArt-0x180004E50`,
  `-0x18000F390`, `-0x18000E280`, `-0x18000E390`).
- O painel `Placed Art` (toggle de toolbar) lista cada objeto como **tile** (miniatura, nome, `p. 1`,
  dimensão em mm e nome da box) e a barra contextual mostra `<Clipped Placed Art>`
  (`CAP-20261201-11` passos 4–7, 11).
- `Unlink` **embute**: o tile vira `Embedded Placed Art 1`, a barra vira `Embedded Art 1`, o canvas não
  muda e o undo é a entrada literal `Unlink Placed Art`; a colocação é outra entrada, `Place PDF files`
  (`CAP-20261201-11` passos 12–14; spec R4, R7).
- A serialização PDF+ usa o dicionário `Private`/`Esko_PlacedArt` com `LastModified`, `Cropping`,
  a page box (`MediaBox`/`CropBox`/`TrimBox`/`BleedBox`/`ArtBox`) e o estado `embedded`; page box
  desconhecida emite `Unrecognized page box` (spec R6; triagem REA §5).

Evidência estática: 13 funções em `docs/reverse-engineering/F-023_GHIDRA.md`, `PlacedArt` com duas
vftables (`ListItem<ContentObject>`, `Visitable`), fábrica única `PlaceDocument`
(`0x18000F390`), módulo com tipo `PLACEDART` / categoria `IMAGES` / `kModuleID` `0x50417274`
(`"PArt"`). A triagem REA (`rag/evidence/F-023/rea/DocumentPlacedArt_v240_TRIAGE.md`) mede 53 exports,
ausência de Qt/UI no módulo, único importador `NDLModelLocal.dll` e as strings de serialização.

### Estado do clone (medido nesta sessão, somente leitura)

| Controle no original | Estado em `src/` | Arquivo:linha |
|---|---|---|
| Painel `Placed Art` (dock esquerdo, tile) | **existe como `EmptySideSection`** com placeholder `No placed art in this document`; não há árvore nem tile | `src/ui/main_window.cpp:1105-1106`, `:1121`; `src/ui/artpro/ArtProPanels.h:219-223` |
| `File > Place File...` (`Ctrl+Shift+P`) | **existe, desabilitado** (`addDisabledAction`) | `src/ui/main_window.cpp:1283` |
| Menu do painel `Edit`/`Update`/`Unlink`/`Replace...` | **não existe** (o painel não tem menu de contexto nem botão de menu) | — |
| Submenu `Placed Art` do menu de objeto | **existe vazio e desabilitado** | `src/ui/main_window.cpp:1402-1403` |
| `Options for placing file` (`Clip to:`) | **não existe** | — |
| Barra contextual `<Clipped Placed Art>` | **não existe** (nenhum controle equivalente) | — |

Infraestrutura reutilizável: `Document`/`Page`/`Layer`/`GroupObject`/`ClippingMaskObject`
(`src/document/document_model.h:300-335`, `:356-412`, `:414-497`), `Command`/`UndoStack` e
`CreateObjectsCommand` (`src/document/undo.h:16-68`), `metadata()` genérica persistida em
`root["metadata"]` (`document_serializer.cpp:338-339`), import de PDF (`src/pdf/pdf_document.h`,
`src/pdf/pdf_importer.h`), precedente de `prepress → pdf` em `src/prepress/markset_processor.cpp:7-8`.

Esta ADR decide **o backend** e a **ligação mínima** de um único controle existente. Nenhum widget,
diálogo, painel, tile, menu ou barra é criado (AGENTS.md, LEI MÁXIMA).

## Evidência que sustenta esta ADR

| Evidência | O que fixa |
|---|---|
| `CAP-20261201-11` passos 7–11 | `File > Place File...` habilitado; diálogo nativo com `Keep link` (default desmarcado); `Options for placing file` com `Clip to: Media Box`; tile `test_vector.pdf` / `p. 1` / `210,00 × 297,00 mm` / `Media Box` |
| `CAP-20261201-11` passos 12–14 | Menu do painel com `Update`/`Unlink`/`Replace...` habilitados e `Edit` desabilitado; `Unlink` → `Embedded Placed Art 1`; undo `Unlink Placed Art` e `Place PDF files` |
| `CAP-20261201-11` passo 11 | O canvas não muda: a arte colocada coincide com a página atual |
| `GHIDRA-DocumentPlacedArt-0x18000F390` | `PlaceDocument(Content&, Layer*, path, size_t, PlaceParameters&, Anchor, Transformation)` — única fábrica; insere na camada |
| `GHIDRA-DocumentPlacedArt-0x180004E50` | ctor `PlacedArt(shared_ptr<const FormPaint>, PageBox)`; deriva de `ArtDoc::Group` |
| `GHIDRA-DocumentPlacedArt-0x18000E390` | `SetClippingPageBox(Content&, function<bool(const PlacedArt&)>, PageBox) → vector<size_t>` (IDs afetados) |
| `GHIDRA-DocumentPlacedArt-0x18000E280` | `SetClippingCompound(PlacedArt&, shared_ptr<const Compound>)` — troca só o contorno |
| `GHIDRA-DocumentPlacedArt-0x180008100` / `-0x180008140` | recorte é um **filho** do objeto; leitura da page box de recorte |
| `GHIDRA-DocumentPlacedArt-0x180008090` | `DumpInfo()` = par `PlacedArt`/`embedded`, **não** distingue link |
| `GHIDRA-DocumentPlacedArt-0x18000D820` | `ReportPlacedArtActionError` publica `PlacedArtActionError` (enum `Type` sem enumeradores exportados) |
| `GHIDRA-DocumentPlacedArt-0x1800128D0` / `-0x18000D1D0` | registro do módulo: `PLACEDART`, `IMAGES`, `Placed Art`, `PArt` |
| Triagem REA §5 | strings `Esko_PlacedArt`, `Private`, `LastModified`, `Cropping`, `embedded`, `MediaBox…ArtBox`, `Unrecognized page box` |
| Triagem REA §3–§4 | módulo sem Qt/UI; único importador `NDLModelLocal.dll`; `Relink`/`Replace Link`/`Missing Link` ausentes deste DLL |
| Spec §Em aberto 1–10 | lacunas declaradas que esta ADR **não** preenche por inferência (ver Limitações) |

## Decisão

### D1 — Escopo da v1

Entra na v1:

1. **Modelo** `PlacedArt` (registro de metadata + grupo no documento): nome, arquivo de origem,
   página (1-based na exibição, 0-based na API), page box de recorte, **link vs embutido**,
   `LastModified` da origem e tamanho da box.
2. **Colocação a partir de PDF, uma página**: `placeFile(page, spec)` importa a página escolhida,
   materializa o conteúdo como filhos de um `GroupObject` e insere no topo da camada corrente.
3. **Recorte por page box**: `MediaBox`, `CropBox`, `BleedBox`, `TrimBox`, `ArtBox` (nomes medidos);
   default `MediaBox` (medido). Recorte materializado como `ClippingMaskObject` filho.
4. **`Unlink` (embutir)**: muda o estado para `embedded`, renomeia para `Embedded Placed Art N` e
   limpa a referência ao arquivo — **uma** entrada de undo `Unlink Placed Art`.
5. **Undo por ação**: colocação = `Place PDF files`; unlink = `Unlink Placed Art` (literais medidos).
6. **Metadata** `metadata.PlacedArt` com roundtrip no `.artplus` e os nomes de campo da evidência
   (`Cropping`, `embedded`, `LastModified`).
7. **Ligação mínima** de **um** controle existente: `File > Place File...` (D7).

Fica **fora** da v1 (declarado, não silenciado):

- `Update` e `Replace...` — habilitados no original, **nunca abertos** (spec R5, Em aberto 2);
- **link quebrado / `missing link`** — não testado; as palavras não existem no DLL (spec §Exceções,
  Em aberto 3);
- `Edit` do painel — permaneceu desabilitado em todos os estados medidos (Em aberto 4);
- `PlaceParameters`, índice/anchor e transformação de colocação (Em aberto 8);
- leitura/escrita efetiva do payload PDF+ `Esko_PlacedArt` (Em aberto 9);
- regeneração (`PlacedArtRegenerationHUB`) (Em aberto 10);
- fontes não-PDF do diálogo (`tif/tiff/psd/jpg/jpeg/ct/lp/ard/cf2/...`; Em aberto 5) — o import do
  clone só entende PDF;
- painel com tiles, menu do painel `Edit/Update/Unlink/Replace...` e barra `<Clipped Placed Art>` —
  **não existem controles equivalentes em `src/ui`** e criá-los viola a LEI MÁXIMA (Limitações L1–L2);
- campos de variável de link (`File path/name/extension of the first placed art`, triagem §6) e
  `DocumentVariableData::PlacedArt`, que é **outra** classe (triagem §6).

### D2 — Fronteira de módulo: `src/prepress/placed_art.h/.cpp`

Novos arquivos: `src/prepress/placed_art.h`, `src/prepress/placed_art.cpp`.

Motivo de classe nova (o que já existe **não** serve):

| Existente | Por que não serve |
|---|---|
| `GroupObject` (`document_model.h:300-306`) | contêiner genérico sem nome de arquivo, página, box, modo link/embedded nem metadata; não identifica arte colocada |
| `ClippingMaskObject` (`:310-335`) | só geometria de recorte; não é objeto de colocação |
| `PdfImporter` (`src/pdf/pdf_importer.h:26-33`) | importa **todas** as páginas para um `Document` novo; não cria grupo, não recorta, não grava metadata nem undo |
| `VariableDataType::PlacedArt` (`src/prepress/variable_data.h:33,50`; `.cpp:35-42`) | é rótulo de tipo de dado variável, explicitamente **não suportado** na v1; não há modelo |
| `MarksEngine`/`MarkSettings` (`src/prepress/marks.h`) | marcas de página por preset; não importa arte |

Dependências **permitidas** (lista fechada):

| Dependência | Uso |
|---|---|
| `src/document/document_model.h` | `Document`, `Page`, `PageBoxes`, `Layer`, `GroupObject`, `ClippingMaskObject`, `DocumentObject`, `ObjectId`, `PageId`, `LayerId`, `QTransform` |
| `src/document/undo.h` | `Command`, `UndoStack` e **composição** de `CreateObjectsCommand` (D6) |
| `src/pdf/pdf_document.h` / `src/pdf/pdf_importer.h` | abrir o PDF de origem e importar a página em um `Document` de rascunho (precedente `markset_processor.cpp:7-8`) |
| Qt 6.8.3 Core/Gui | `QString`, `QRectF`, `QTransform`, `QVector`, `QJsonObject`, `QFileInfo`, `QDateTime` |
| STL | `std::optional`, `std::vector`, `std::function`, `std::shared_ptr` |

Dependências **proibidas**: `src/ui/**` (nenhum `QWidget`, `QAction`, `QMenu`, `QFileDialog`,
`QPainter`), `src/color/**`, `src/automation/**`, `src/document/document_serializer.*` (a persistência
é por `Document::metadata()`, já existente), qualquer DLL nativa do ArtPro+
(`DocumentPlacedArt.dll`, `NDLModelLocal.dll`, `DocumentEdit.dll`, `PDFAccessLayer.dll`) e qualquer
`QLibrary`/`LoadLibrary`.

### D3 — Representação: `GroupObject` + `metadata.PlacedArt` (sem `ObjectType` novo)

O objeto é um **`GroupObject` raiz** com:

1. `name()` = nome de arquivo (`test_vector.pdf`) no modo **link**; `Embedded Placed Art N` no modo
   **embutido** (medido após `Unlink`);
2. **filhos materializados**: os objetos da página importada (`PathObject`, `TextObject`,
   `ImageObject`, `ClippingMaskObject`, `OpacityMaskObject`) **clonados** do `Document` de rascunho
   para o documento real, com `parentId` = id do grupo e `layerId` = camada de inserção;
3. **um `ClippingMaskObject`** filho, retângulo da page box escolhida transformado por
   `spec.placement`, registrado em `GroupObject::clipMaskIds()` — é o equivalente ArtPlus de
   "filho marcado como objeto de recorte" (`GetClippingObject`);
4. `transform()` = `spec.placement` (identidade na v1, ver L5).

Por que **não** criar `ObjectType::PlacedArt`:

- `ObjectType` (`document_model.h:41-48`) é consultado por seleção, hit-test, z-order, `clone`,
  `expander`, `z_order_restructurer` e exportação; um tipo novo obrigaria a mexer em `src/document`
  e `src/pdf` sem nenhuma evidência de serialização (Em aberto 9) — mesmo raciocínio de ADR-001
  (alternativa 3), ADR-018 (alternativa 2), ADR-019 (alternativa 1) e ADR-020 (alternativa 1);
- a herança medida (`PlacedArt : ArtDoc::Group`) é **preservada** pelo `GroupObject` + registro;
- a identidade "isto é arte colocada" fica em `metadata.PlacedArt` (id do grupo), que é o mesmo
  mecanismo de `metadata.DocumentMarks`/`metadata.Barcodes`/`metadata.Dimensions`
  (`document_serializer.cpp:338-339`; ADR-001 D4, ADR-018 D4, ADR-019 D3, ADR-020 D8);
- degradação: sem a metadata o desenho continua correto (grupo + recorte), só se perde a identidade.

**Modo link vs embutido (decisão explícita, com divergência declarada).** O checkbox
`Keep link to external file` tem default **desmarcado** (medido), mas o seu estado no instante do
`Place` **não foi transcrito** (Em aberto 1) e o único fluxo medido de ponta a ponta é o **vinculado**
(tile com nome de arquivo + `Unlink` habilitado → `Embedded Placed Art 1`). Como `src/ui` **não tem**
o checkbox, a v1 fixa o default da API em **`Linked`**, reproduzindo o único estado observado do
objeto criado, e mantém `Embedded` disponível na API e nos testes. Se um CAP futuro confirmar
`embedded` como default de criação, muda-se **somente** a constante do adaptador de UI (D7), sem
tocar no modelo. O vínculo na v1 é **de metadata**: o conteúdo é sempre materializado (D1.2), e a
referência serve para `LastModified`/`Update` futuros (L7).

### D4 — Contrato de dados e de erro

```cpp
namespace ArtPlus {

// Nomes de page box medidos no binário (Triagem REA §5; spec R2.3).
enum class PlacedArtClipBox { MediaBox, CropBox, BleedBox, TrimBox, ArtBox };

// "Keep link to external file": desmarcado = Embedded, marcado = Linked.
enum class PlacedArtMode { Embedded, Linked };

// Erro fechado: só casos com evidência ou pré-condição interna do ArtPlus.
enum class PlacedArtError {
    None,
    FileNotFound,        // origem inexistente (espelha OpenError::FileNotFound, ADR-014)
    FileAccessDenied,    // sem permissão de leitura
    FileInvalid,         // PDF inválido/criptografado (PdfDocument::isEncrypted)
    UnsupportedFile,     // extensão não-PDF: o import do clone não cobre (L8)
    PageOutOfRange,      // pageIndex fora de [0, pageCount)
    UnrecognizedPageBox, // nome de box fora das 5 medidas -> "Unrecognized page box"
    InvalidDocument,     // sem página ou sem camada de destino
    AlreadyEmbedded,     // Unlink sobre objeto já embutido (estado interno; sem literal medido)
    NotPlacedArt,        // groupId não é arte colocada (sem literal medido)
    MissingUndoStack     // sem pilha não se muta o Document (regra de ADR-019 D6/ADR-020 D6)
};

struct PlacedArtSpec {
    QString sourcePath;                    // caminho absoluto da origem
    int pageIndex = 0;                     // 0-based; o tile mostra "p. <pageIndex+1>"
    PlacedArtClipBox clipBox = PlacedArtClipBox::MediaBox; // default medido
    PlacedArtMode mode = PlacedArtMode::Linked;            // D3 (divergência declarada)
    QTransform placement;                  // identidade na v1 (L5)

    static PlacedArtSpec defaults();
    bool operator==(const PlacedArtSpec& other) const;
    bool operator!=(const PlacedArtSpec& other) const { return !(*this == other); }
};

// Dados do tile do painel (não é widget): permite testar a apresentação sem GUI.
struct PlacedArtTile {
    QString displayName;      // "test_vector.pdf" | "Embedded Placed Art 1"
    int pageNumber = 1;       // 1-based, como exibido
    QRectF sizePt;            // dimensão da box de recorte, em pt do documento
    PlacedArtClipBox clipBox = PlacedArtClipBox::MediaBox;
};

struct PlacedArtResult {
    ObjectId groupId = 0;     // 0 = nada criado
    PlacedArtError error = PlacedArtError::None;
    QString message;          // só literal medido: "Unrecognized page box"
    bool ok() const { return groupId != 0 && error == PlacedArtError::None; }
};

class PlacedArt {
public:
    ObjectId groupId() const;
    QString displayName() const;              // nome atual do grupo
    QString sourcePath() const;               // vazio quando embutido
    int pageIndex() const;
    PlacedArtClipBox clipBox() const;
    PlacedArtMode mode() const;
    bool embedded() const;
    ObjectId clippingObjectId() const;        // filho de recorte; 0 se ausente
    QRectF sizePt() const;                    // dimensão da box (pt)
    QString lastModified() const;             // ISO-8601 da origem; vazio se indisponível
    PlacedArtTile tile() const;
    QPair<QString, QString> dumpInfo() const; // {"PlacedArt", "embedded"|"linked"}

    QJsonObject toMetadata() const;
    static std::optional<PlacedArt> fromMetadata(const QJsonObject& json, const Document& doc,
                                                 QString* message = nullptr);
};

class PlacedArtManager {
public:
    explicit PlacedArtManager(Document& document);
    void setUndoStack(UndoStack* stack);

    PlacedArtResult placeFile(PageId page, const PlacedArtSpec& spec);

    // Embute: mode=Embedded, nome "Embedded Placed Art N", sourcePath limpo; 1 entrada de undo.
    bool unlink(ObjectId groupId);

    // Equivalente de SetClippingPageBox(Content&, predicate, PageBox): percorre a página,
    // aplica a box aos PlacedArt que satisfazem o predicado e devolve os IDs afetados.
    QVector<ObjectId> setClippingPageBox(
        PageId page, PlacedArtClipBox box,
        const std::function<bool(const PlacedArt&)>& predicate = {});

    // Equivalente de SetClippingCompound(PlacedArt&, Compound): troca só o contorno.
    bool setClippingPath(ObjectId groupId, const QRectF& rectPt);

    PlacedArt* find(ObjectId groupId);
    const QVector<PlacedArt>& placedArts() const;
    PlacedArtTile tile(ObjectId groupId) const;

    bool loadFromMetadata();     // ausente => zero objetos
    bool saveToMetadata() const;

private:
    Document* m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    QVector<PlacedArt> m_items;
};

QString placedArtClipBoxName(PlacedArtClipBox box);                    // "MediaBox"...
std::optional<PlacedArtClipBox> placedArtClipBoxFromName(const QString& name);

} // namespace ArtPlus
```

Regras do contrato:

- erros são **retornados**, nunca lançados (o `Command`/`Document` do projeto não usam exceções);
- `message` só recebe literal **medido** (`Unrecognized page box`); `FileNotFound`/`PageOutOfRange`/
  `AlreadyEmbedded`/`NotPlacedArt` ficam com `message` vazia — não existe literal medido para esses
  caminhos no original e nenhum texto é inventado (`PlacedArtActionError::Type` não foi decodificado,
  spec §Exceções);
- unidades: coordenadas em **pt** (ponto PDF, 1/72") no modelo e nos `QRectF`, como `PageBoxes`;
  a conversão para mm só existe na exibição (`PlacedArtTile::sizePt` → mm na borda de UI/teste,
  fator 72/25,4 = 2,834645669…, mesma definição de ADR-020 D5.1);
- `pageIndex` é 0-based na API e 1-based no rótulo `p. N` (medido `p. 1`);
- sem página, sem camada ou sem `UndoStack` ⇒ `InvalidDocument`/`MissingUndoStack`, `groupId == 0`
  e **nenhuma** mutação do documento.

### D5 — Colocação: import da página, materialização e recorte

1. **Fonte:** `PDF::PdfDocument::open(spec.sourcePath)`; falha → `FileInvalid` (ou `FileNotFound`/
   `FileAccessDenied` pela checagem de `QFileInfo`, espelhando `PdfOpenHandler::open`). Extensão não
   `.pdf` → `UnsupportedFile` (L8).
2. **Página:** `spec.pageIndex` fora de `[0, pageCount)` → `PageOutOfRange`.
3. **Import:** `PdfImporter::import(pdf, scratch)` em um `Document` de rascunho (reuso integral, sem
   alterar `src/pdf`); apenas os objetos da página `pageIndex` são considerados (L9 — PDFs
   multipágina são parseados inteiros, sem efeito no resultado).
4. **Materialização:** cada objeto da camada da página de rascunho é **clonado** (`clone()`) para o
   documento real, recebe `parentId` = id do grupo, `layerId` = camada de destino e é adicionado ao
   grupo (`addChild`). Objetos de recorte/máscara do import mantêm a relação existente.
5. **Camada de destino:** `page->layers().back()` — topo da página, o mesmo critério de
   `InsertNewObjectOnTop` já usado por `cut_mark.cpp:200`, `bearer_bar.cpp:280` e
   `main_window.cpp:2912`.
6. **Recorte:** retângulo da box escolhida de `PDF::PdfDocument::pageGeometry(pageIndex)` (campos
   `mediaBox`/`cropBox`/`bleedBox`/`trimBox`/`artBox`, `pdf_document.h:15-24`), transformado por
   `spec.placement`, convertido em `ClippingMaskObject` (Move/Line/Line/Line/Close) e registrado em
   `clipMaskIds()` do grupo. `setClippingPath` substitui só a geometria (equivalente a
   `SetClippingCompound`); `setClippingPageBox` recalcula a box de N objetos e devolve os IDs.
7. **Posição:** `spec.placement` = identidade (default). No CAP a arte colocada **coincide** com a
   página atual e o canvas não muda (passo 11), o que é consistente com colocação na origem; o
   anchor/`PlaceParameters` real não foi derivado (Em aberto 8) → `TODO(F-023)`.
8. **Estado do documento:** `setModified(true)` na colocação e no unlink; o comando guarda o valor
   anterior e o restaura no undo.

### D6 — Undo: uma ação por operação

- **Colocação:** um `PlacedArtCreateCommand` empilhado **uma vez**, que **compõe**
  `CreateObjectsCommand` (`undo.h:55-68`) com o grupo, os filhos e o objeto de recorte (mesma
  semântica de ids/z-order/layer já usada pelo projeto), e acrescenta:
  - snapshot de `metadata.PlacedArt` anterior;
  - snapshot do flag `modified()`;
  - entrada em `m_items`.
  `description()` = **`"Place PDF files"`** (literal medido, `Undo Place PDF files`).
- **Unlink:** um `PlacedArtUnlinkCommand` com `name`/`mode`/`sourcePath`/metadata antes e depois;
  `description()` = **`"Unlink Placed Art"`** (literal medido).
- **Recorte** (`setClippingPageBox`/`setClippingPath`): uma entrada própria com a geometria anterior
  e posterior do `ClippingMaskObject`; `description()` = `"Clip Placed Art"` — **declarado**, não
  medido (nenhum undo de recorte foi capturado).
- É proibido mutar o documento sem `push`: sem `UndoStack` definido, `placeFile`/`unlink` devolvem
  `MissingUndoStack`/`false` e não tocam no documento (regra estrita de ADR-019 D6, seguida por
  ADR-020 D6).
- **Limite de plataforma:** o undo remove os objetos, mas **não** cria/remove camada (a v1 não cria
  camada: usa a corrente, como medido — spec R1 §Camadas). `Page` não tem `removeLayer`; nada a
  resolver aqui.

### D7 — UI: ligar **somente** `File > Place File...`

| Controle existente | Arquivo:linha | Mudança permitida |
|---|---|---|
| `File > Place File...` (`Ctrl+Shift+P`) | `src/ui/main_window.cpp:1283` | deixa de ser `addDisabledAction`; passa a `addMenuAction(m_fileMenu, tr("Place File..."), "placeFileAct", QKeySequence("Ctrl+Shift+P"), true, [this]{ placeFile(); })`, espelhando `Export To > PDF...` (`:1266-1269`) |

Regras:

- **Nenhum** widget, diálogo, painel, tile, menu, item, ícone, texto, ordem, tamanho ou estilo novo.
  Em particular **não** se cria `Options for placing file`, o menu do painel nem a barra
  `<Clipped Placed Art>` (L1–L3).
- `placeFile()` (método de **lógica** em `ArtPlusMainWindow`) usa
  `QFileDialog::getOpenFileName(this, tr("Place File"), dir, tr("PDF Files (*.pdf)"))` — o **mesmo
  padrão já existente** no arquivo (`main_window.cpp:2461`, `:2479`, `:2539`), que abre o diálogo
  nativo do sistema como o `Place File` do original; nenhuma classe de diálogo nova é introduzida.
  O título `Place File` é o literal medido do diálogo nativo.
- Membros de lógica permitidos: `PlacedArtManager m_placedArtManager{m_document};` junto aos demais
  managers (`main_window.h:340-346`), `void placeFile();` junto a `addBarcode()`/`addDimensions()`
  (`main_window.h:238-242`) e `m_placedArtManager.setUndoStack(&m_history);` no mesmo ponto de
  `main_window.cpp:842-846`.
- Modo e box no adaptador: `PlacedArtMode::Linked` + `PlacedArtClipBox::MediaBox` (D3/D5), com
  `TODO(F-023)` no ponto onde o checkbox/`Clip to:` do original deveriam entrar.
- O submenu `Placed Art` do menu de objeto (`:1402-1403`) **fica como está** (vazio e desabilitado):
  preenchê-lo é criar UI, não ligar controle existente.
- Sem documento/página ⇒ não chama o manager, não cria nada, nenhuma mensagem inventada.
- A ligação `ui → prepress` é nova e, por atravessar módulos, **exige revisão do orquestrador** antes
  de `implementacao` (AGENTS.md §6.8). O diff precisa ficar restrito às linhas acima + declarações de
  lógica; qualquer pixel diferente é reprovação.

### D8 — Metadata e o que **não** persiste

Forma (decisão do ArtPlus, **não** observação do original):

```json
"metadata": {
  "PlacedArt": {
    "version": 1,
    "items": [
      {
        "groupId": 42,
        "name": "test_vector.pdf",
        "sourcePath": "H:/Desktop/ArtPlus/tools/reference_capture/F-023/input/test_vector.pdf",
        "page": 1,
        "Cropping": "MediaBox",
        "embedded": false,
        "LastModified": "2026-11-17T20:11:00",
        "clipObjectId": 43,
        "sizePt": { "x": 0.0, "y": 0.0, "w": 595.2756, "h": 841.8898 }
      }
    ]
  }
}
```

- `metadata.PlacedArt` é o análogo ArtPlus do dicionário medido `Private`/`Esko_PlacedArt`; os nomes
  de campo `Cropping`, `embedded` e `LastModified` são os **medidos** na triagem §5 e são mantidos
  literalmente para rastreabilidade.
- `Cropping` usa exatamente os nomes de box do binário (`MediaBox`, `CropBox`, `BleedBox`, `TrimBox`,
  `ArtBox`); qualquer outro valor na carga descarta o item com `message == "Unrecognized page box"`
  (exceção medida).
- `groupId` inexistente ou de tipo diferente de `Group` ⇒ item descartado (`NotPlacedArt`);
  documento sem a chave carrega com zero objetos.
- `format` e o formato do `.artplus` **não** mudam: a chave é opcional e nenhum leitor ramifica por
  ela (política de ADR-018 D4 / ADR-019 D3 / ADR-020 D8).
- `sizePt` é derivado da box de recorte no momento da colocação (não é re-medido no desenho).

O que **não** persiste (declarado, não silenciado):

1. dicionário PDF+ `Esko_PlacedArt` em si — o pipeline do ArtPlus não escreve `PieceInfo` e nenhum
   PDF+ com o dicionário foi inspecionado (Em aberto 9);
2. `LastModified` **do original** (semântica não decodificada): a v1 grava o `QFileInfo::lastModified`
   da origem, e `""` quando indisponível;
3. `FormPaint`/referência de página como objeto PDF — o conteúdo é materializado (L7);
4. categorias de link `IMAGES` e campos de variável (`[path1][name1][ext1]`, triagem §6);
5. `PlacedArtActionError::Type` e suas mensagens (não decodificados).

### D9 — Testabilidade sem GUI

Alvo `PlacedArtF023Tests` (`tests/unit/test_placed_art.cpp`), sem instanciar widget, tolerância
declarada `kPlacedArtTolPt = 0.03` (mesma ordem de ADR-019 D9 / ADR-020 D9):

1. **Colocação de uma página** — `test_vector.pdf` (fixture de 1 página, `Media Box 210 × 297 mm` =
   595,2756 × 841,8898 pt): `placeFile` cria **1** `GroupObject` com filhos > 0 e **1**
   `ClippingMaskObject`; `groupId != 0`; `clipMaskIds()` contém o filho de recorte; `modified() == true`;
   exatamente **1** comando com `description() == "Place PDF files"`.
2. **Página e nome** — `tile().pageNumber == 1`; `tile().displayName == "test_vector.pdf"`;
   `tile().sizePt` ≈ 595,2756 × 841,8898 pt (± `kPlacedArtTolPt`), que a borda formata como
   `210,00 × 297,00 mm` (medido no CAP).
3. **Recorte por box** — fixture com `TrimBox` menor que `MediaBox`: `clipBox == TrimBox` ⇒ o
   retângulo do `ClippingMaskObject` iguala `trimBox` (± tolerância) e `sizePt` = dimensão do
   `TrimBox`; `setClippingPageBox` devolve **só** os IDs que satisfazem o predicado; box desconhecida
   em `fromMetadata` ⇒ `UnrecognizedPageBox` e mensagem literal.
4. **Unlink** — `unlink(groupId)` ⇒ `mode() == Embedded`, `displayName == "Embedded Placed Art 1"`,
   `sourcePath()` vazio, filhos e recorte **inalterados** (mesmas contagens/ids), `embedded() == true`,
   `dumpInfo().second == "embedded"`, **1** comando `"Unlink Placed Art"`; `unlink` de novo ⇒ `false`
   (`AlreadyEmbedded`) e nenhum comando novo.
5. **Undo/redo** — undo da colocação remove grupo, filhos e recorte, restaura `metadata.PlacedArt`
   e `modified()`; redo recria com **os mesmos ids** e a mesma ordem; undo do unlink restaura nome,
   modo e `sourcePath`.
6. **Metadata roundtrip** — `saveToMetadata` → `DocumentSerializer::toJson` → `fromJson` →
   `loadFromMetadata` preserva `name`, `sourcePath`, `page`, `Cropping`, `embedded`, `LastModified`,
   `sizePt`; documento sem `metadata.PlacedArt` ⇒ zero objetos; `groupId` inexistente é descartado.
7. **Erros** — arquivo inexistente ⇒ `FileNotFound`; `pageIndex` fora do intervalo ⇒
   `PageOutOfRange`; extensão não-PDF ⇒ `UnsupportedFile`; sem `UndoStack` ⇒ `MissingUndoStack` com
   documento e metadata inalterados.
8. **Sem GUI** — nenhum teste inclui `src/ui/**` nem instancia `QWidget`/`QFileDialog`; o alvo
   depende só de `src/prepress/placed_art.cpp`, `src/pdf/**` (import) e `src/document/**`.

## Alternativas descartadas

1. **Criar `ObjectType::PlacedArt` no núcleo do documento.** Descartada pelos mesmos motivos de
   ADR-001 (alternativa 3), ADR-018 (alternativa 2), ADR-019 (alternativa 1) e ADR-020 (alternativa 1):
   `ObjectType` é consultado por seleção, hit-test, z-order, `clone`, `expander`, `z_order_restructurer`
   e exportação; um tipo novo obrigaria a mexer em `src/document` e `src/pdf` sem evidência de
   serialização (Em aberto 9). Grupo + metadata preserva a herança medida e degrada bem.
2. **Referenciar a página do PDF em vez de materializar (link "de verdade").** Descartada na v1: o
   clone não tem cache de `FormPaint`/referência de página, o `Update`/`Replace` não foi medido
   (Em aberto 2) e o link quebrado não foi testado (Em aberto 3). Materializar sempre garante desenho
   correto e mantém o vínculo apenas como metadata (L7).
3. **Reaproveitar `PdfImporter::import` gravando direto no documento real.** Descartada: o importer
   cria páginas e camadas próprias (`pdf_importer.cpp:345-362`), o que poluiria o documento com uma
   página por arte colocada. A v1 importa em um `Document` de rascunho e move só os objetos da página.
4. **Criar o diálogo `Options for placing file` e o menu do painel `Edit/Update/Unlink/Replace...`.**
   Descartada por LEI MÁXIMA: não existem controles equivalentes em `src/ui`; criá-los é redesenhar a
   interface. O recorte fica fixo em `MediaBox` (default medido) e o menu fica ausente (L1–L3).
5. **Fixar o default em `Embedded` porque o checkbox medido está desmarcado.** Descartada como
   default da v1 **apenas** porque o estado do checkbox no `Place` não foi transcrito (Em aberto 1) e
   o único objeto observado é o vinculado (`test_vector.pdf` + `Unlink`); a alternativa fica
   registrada e é reversível em uma constante do adaptador de UI (D3/D7).
6. **Reutilizar `MarksEngine`/`MarkSettings`.** Descartada: presets de marcas de página, sem import de
   arte, recorte por box, nome de arquivo ou modo link/embutido (`marks.h:148-246`).
7. **Escrever o dicionário PDF+ `Esko_PlacedArt`.** Descartada: nenhum PDF+ com o dicionário foi
   salvo/aberto (Em aberto 9) e o serializador do ArtPlus não escreve `PieceInfo`; inventar o esquema
   a partir de strings seria fabricar evidência.
8. **Importar `tif/jpg/psd/ct/lp/ard/cf2` na v1.** Descartada: `src/pdf` só entende PDF; os demais
   formatos exigiriam decoder novo sem evidência de comportamento no clone (Em aberto 5). A UI aceita
   só PDF e devolve `UnsupportedFile` (L8).

## Consequências

Arquivos afetados:

| Arquivo | Ação |
|---|---|
| `src/prepress/placed_art.h` | novo (D2, D4) |
| `src/prepress/placed_art.cpp` | novo (import/materialização, recorte, undo, metadata) |
| `CMakeLists.txt` | adicionar os dois fontes à biblioteca; alvo `PlacedArtF023Tests` **só** quando `tests/unit/test_placed_art.cpp` existir (referenciar teste ausente quebra o configure — precedente ADR-019/ADR-020) |
| `src/ui/main_window.cpp` | **somente** `:1283` (habilitar + `placeFile()`) e `setUndoStack` no bloco `:842-846` |
| `src/ui/main_window.h` | membro `PlacedArtManager` + declaração `void placeFile();` (lógica, sem UI) |
| `src/document/**` | **nenhuma** mudança: `metadata()`, `addObject`, `GroupObject`, `ClippingMaskObject` e `undo.h` já bastam |
| `src/pdf/**` | **nenhuma** mudança: `PdfDocument::open/pageGeometry` e `PdfImporter::import` são reusados como estão |
| `tests/unit/test_placed_art.cpp` | entregue pelo agente `testes` (D9) |

Impacto e risco:

- **Risco de fidelidade (médio, declarado).** A superfície de UI, o tile, o `Unlink` e as duas
  entradas de undo são medidos; o default de link, a transformação/anchor, o `Update`/`Replace`, o
  link quebrado, a regeneração e o payload PDF+ **não** foram medidos. O gate `--stage audit` não pode
  tratar esta entrega como paridade visual pixel a pixel.
- **`File > Place File...` passa a modificar o documento** pela UI: primeiro comando de `File` que
  insere conteúdo externo. Regressão aqui aparece no título modificado (`*`), no z-order, na camada
  corrente e no contador de undo.
- **Divergência declarada de modo:** o clone cria vinculado por default (D3), enquanto o checkbox do
  original está desmarcado (embutido) por default. É uma constante do adaptador, coberta por teste e
  registrada para CAP.
- **Metadata aditiva e opcional:** documentos antigos carregam com zero objetos; `format` e o formato
  do `.artplus` não mudam; nenhuma migração é necessária.
- **Custo de import:** PDF multipágina é parseado inteiro para colocar uma página (L9). Sem efeito
  funcional; otimização exige função nova em `src/pdf` e ADR própria.

## Mapeamento binário → ArtPlus

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| `0x18000F390` `PlaceDocument(Content&, Layer*, path, size_t, PlaceParameters&, Anchor, Transformation)` | `PlacedArtManager::placeFile(PageId, const PlacedArtSpec&)` | única fábrica: abre PDF, importa página, cria grupo + recorte e insere no topo da camada; `PlaceParameters`/`Anchor`/transformação não derivados (L5) |
| `0x180004E50` `PlacedArt::PlacedArt(shared_ptr<const FormPaint>, PageBox)` | `PlacedArtManager::placeFile` (montagem do grupo) + `PlacedArt` (registro) | herança `ArtDoc::Group` → `GroupObject`; `FormPaint` → filhos materializados (L7) |
| `0x18000E280` `SetClippingCompound(PlacedArt&, shared_ptr<const Compound>)` | `PlacedArtManager::setClippingPath(ObjectId, const QRectF&)` | troca só o contorno do `ClippingMaskObject` |
| `0x18000E390` `SetClippingPageBox(Content&, function<bool(const PlacedArt&)>, PageBox) → vector<size_t>` | `PlacedArtManager::setClippingPageBox(PageId, PlacedArtClipBox, predicate) → QVector<ObjectId>` | percorre a página, aplica a box aos que satisfazem o predicado e devolve IDs afetados |
| `0x180008090` `PlacedArt::DumpInfo()` | `PlacedArt::dumpInfo()` | par `{"PlacedArt", "embedded"|"linked"}`; o original retorna sempre `embedded` e **não** distingue link (spec R6.4) |
| `0x180007CD0` `PlacedArt::Clone(CloneStrategy&)` | **não implementado na v1** | `GroupObject::clone()` é rasa (copia ids dos filhos, `document_model.cpp:178-194`); clone profundo de PlacedArt não tem fluxo de UI medido |
| `0x1800077E0` `PlacedArt::Accept(VisitorBase&)` | **não implementado** | ArtPlus não tem hierarquia de visitantes; iteração por `PlacedArtManager::placedArts()` |
| `0x180008100` `PlacedArt::GetClippingObject()` | `PlacedArt::clippingObjectId()` / `GroupObject::clipMaskIds()` | recorte é filho do objeto |
| `0x180008140` `PlacedArt::GetClippingPageBox()` | `PlacedArt::clipBox()` | leitura do `Cropping` da metadata |
| `0x1800081E0` `PlacedArt::GetSeparationInfo()` | **não implementado na v1** | separações do conteúdo importado vêm do `PdfImporter`/`Document::separationInfo()`; nenhuma API nova (L10) |
| `0x18000D820` `ReportPlacedArtActionError(const ContentObject&, const PlacedArtActionError&)` | `PlacedArtResult::error/message` + `PlacedArtError` | erros retornados, não publicados como `ContentAction`; `Type` não decodificado → nenhuma mensagem inventada |
| `0x1800128D0` registro `PLACEDART`/`IMAGES`/`Placed Art` | `metadata.PlacedArt` + `PlacedArt` (identidade) | sem registro de módulo no ArtPlus; a identidade é a chave de metadata |
| `0x18000D1D0` `PlacedArtModule::PlacedArtModule` (`kModuleID` `PArt`) | `PlacedArtManager` (construção/registro em memória) | `kModuleID`/categoria de links não usados |

## Limitações

| # | Limitação | Origem |
|---|---|---|
| L1 | O painel `Placed Art` do clone é `EmptySideSection` com placeholder (`main_window.cpp:1105-1106`) e **não** vira árvore de tiles: trocar o widget é redesenhar a UI (LEI MÁXIMA). Os dados do tile ficam em `PlacedArt::tile()`/`PlacedArtTile` para teste e uso futuro | estado do clone |
| L2 | O menu do painel `Edit`/`Update`/`Unlink`/`Replace...` **não existe** em `src/ui`; `Unlink` só é acessível pela API/testes. `Edit` estava desabilitado mesmo no original | `CAP-20261201-11` passos 6, 12; Em aberto 4 |
| L3 | Sem `Options for placing file`, o recorte fica fixo em `MediaBox` (default medido) e sem o checkbox `Keep link`, o modo fica fixo em `Linked` (D3). A escolha de box existe só na API | `CAP` passos 8–10; Em aberto 1 |
| L4 | `Update`, `Replace...` e link quebrado/`missing link` **fora da v1**: nunca abertos/testados; as palavras `Relink`/`Replace Link`/`Update Link` não existem neste DLL | spec R5; Em aberto 2, 3 |
| L5 | `PlaceParameters`, `YAGL::Anchor` e a transformação de colocação não foram derivados: v1 usa identidade (arte na origem), coerente com o canvas que não muda no CAP | Em aberto 8; `CAP` passo 11 |
| L6 | O dicionário PDF+ `Private`/`Esko_PlacedArt` **não** é escrito; a persistência é `metadata.PlacedArt` no `.artplus`. Nenhum PDF+ com o dicionário foi inspecionado | spec R6; Em aberto 9 |
| L7 | O vínculo é **de metadata**: o conteúdo é sempre materializado; não há re-leitura do arquivo externo nem `FormPaint` referenciado | D1/D3; Em aberto 2, 7 |
| L8 | Só PDF é importável; `tif/tiff/psd/jpg/jpeg/ct/lp/ard/cf2/...` do `Place File` original devolvem `UnsupportedFile`; o filtro do diálogo mostra só `*.pdf` | `CAP` passo 8; Em aberto 5 |
| L9 | PDF multipágina é parseado inteiro para colocar uma página (sem filtro de página no `PdfImporter`); sem efeito no resultado, custo declarado | `pdf_importer.cpp:328-362` |
| L10 | `GetSeparationInfo` e a regeneração (`PlacedArtRegenerationHUB`) não são reproduzidas; não há sinal de "arte desatualizada" | Em aberto 10; triagem §9 |
| L11 | `PlacedArtActionError::Type` e suas mensagens não foram decodificados: `PlacedArtError` é enum próprio do ArtPlus e só `Unrecognized page box` usa literal medido | spec §Exceções |
| L12 | Clone de `PlacedArt` não é profundo (`GroupObject::clone` copia ids dos filhos) e não é exposto na v1 | `document_model.cpp:178-194` |

## Estado

aprovado
