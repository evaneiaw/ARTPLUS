---
id: ADR-020
feature: F-020
status: aprovado
data: 2026-12-01
versao_ref: 24.03.10017
---

# ADR-020 — Dimensions (`Prepress > Add Dimensions` / `Marks > + > Add Dimensions Mark`)

## Contexto

A spec `docs/features/F-020.md` (`status: spec`, `confianca: media`, `versao_ref: 24.03.10017`)
descreve as cotas de produção do ArtPro+ v24.03.10017 em dois fluxos, ambos medidos na GUI:

- **Fluxo A** — `Prepress > Add Dimensions` (`Ctrl+Shift+L`): **sem diálogo**, cria um objeto de cota
  sobre o conteúdo, com uma única entrada de undo (`Undo Add Dimensions`) e tinta
  `Dimensions and text` (`CAP-20261201-08` passos 4–11).
- **Fluxo B** — `Marks > + > Add Dimensions Mark`: abre **flyout de propriedades** (não modal) e cria
  a marca da página pela `Trim Box`, exibindo `210,00 mm` × `297,00 mm` (`CAP` passos 13–14).

A evidência estática (`rag/evidence/F-020/rea/DocumentDimensions_v240_TRIAGE.md` e 28 funções em
`docs/reverse-engineering/F-020_GHIDRA.md`) fixa a identidade do objeto e o gerador:

- o tipo real é **`DocumentDimensions::Box`** (`RTTI` e vtables próprias), produzido por uma
  `Factory<Box>` **fluente** (`SetDimension`, `SetRepresentationRectangle`, `SetBoxOrigin`,
  `Set{Top,Bottom,Left,Right}Margin`, `Set{...}ClearDistance`, `SetDoMark{...}Side`,
  `SetUnit`, `SetPrecision`, `SetRemoveZeros`, `SetArrowHead`, `SetLineStyle`, `SetLineWidth`,
  `SetFont`, `SetFontSize`, `SetSeparationName`) e consumido por `GetResult()`
  (triage §2.1; `GHIDRA-DocumentDimensions-0x18000b630`).
- `GetResult` é o gerador: **um `ArtDoc::Group`**, `GetDistanceString` **12×**, `AddGridLine` **6×**,
  `AddDimensionArrow` **4×**, tudo pendurado com `Group::AddOnTop` (spec R1.2; índex Ghidra).
- a formatação numérica é delegada a `Localization.dll` (`Unit`/`Quantity`/`GetString`), com os
  fragmentos literais `[width] [unit]` e `[height] [unit]`, `unit:`, `decimals:`, `mindecimals:0;`
  (triage §2.3 e §3; spec R2.4).
- a serialização própria usa a chave PDF+ **`Esko_DimensionObject`** e o atributo
  `dimension.bounds` (`PDFPlusDimensionsBoxWriter`/`Reader`, não exportados; spec R7).

Fatos medidos que restringem o desenho desta ADR:

| Fato | Evidência |
|---|---|
| `Add Dimensions` **independe de seleção** (`enabled=True` com e sem seleção) | `CAP-20261201-08` passos 3, 5 |
| **Não existe diálogo** no fluxo A; a cota aparece direto e o documento fica `*` | `CAP` passo 6 |
| Defaults: `Arial Regular 14,00 pt`, `0,35 mm`, `1,76 mm` (4 margens), `mm`, `2` casas, zeros à direita não suprimidos, setas `←→`, `Line Style: No Line`, tinta `Dimensions and text` | `CAP` passos 7–8, 14; flyout transcrito |
| Cota desenhada: largura **abaixo** (`← 100,43 mm →`) e altura **à direita**, texto girado 90° | `CAP` passo 7, shot-10 |
| Fluxo A cria **uma** camada (`Dimension...`); fluxo B cria **duas** (`Dynamic M...`/`Legend` e `Dimensions ...`/`Dimensio…`) | `CAP` passos 7, 14; shot-11/13/22 |
| Tinta vira a 5ª separação (`#5`), swatch azul; `Ctrl+Z` volta às 4 tintas CMYK | `CAP` passos 7, 11, shot-12/17 |
| Undo do fluxo A é **uma** entrada (`Undo Add Dimensions`); `Redo` fica `enabled=False` | `CAP` passos 10–11 |
| A marca B mede a página (`Trim Box`) e aparece em `Marks` como `Dimensions Mark 1` | `CAP` passo 14 |
| O campo de tamanho da barra `<Dimensions>` **não é editável por digitação**; `Ctrl+A` é capturado pelo canvas | `CAP` passo 12; spec §Em aberto 1 |
| Nenhum arquivo foi salvo (`output/` vazio); nenhum PDF+ com o dicionário foi inspecionado | `CAP` passo 15; spec §Em aberto 9 |

No ArtPlus a UI é imutável (AGENTS.md, LEI MÁXIMA). Estado atual dos controles:

- `Prepress > Add Dimensions` é `addDisabledAction` (`src/ui/main_window.cpp:1464`);
- `Add Dimensions Mark` está **desabilitado** em `MarksSection::rebuildAddMenu`
  (`src/ui/ArtProPanels.cpp:489`, `add(..., "dimensions", false)`);
- `DocumentMarksPanel` já tem `"Dimensions"` na lista e no enum (`document_marks_panel.cpp:76, 218`),
  mas `onAddMark` (`:211-221`) responde `Add Dimensions not yet implemented`.

Esta ADR decide **o backend** e a **ligação mínima** desses controles existentes. Nada de widget,
diálogo, flyout, painel ou modo novo.

## Evidência que sustenta esta ADR

| Evidência | O que fixa |
|---|---|
| `GHIDRA-DocumentDimensions-0x18000a6d0` | `Factory(const Document&, const BoxProperties&)` — defaults vêm de `BoxProperties`, não de string |
| `GHIDRA-DocumentDimensions-0x18000d3d0` | `SetDimension(const DimensionBase<MilliPoint>&)` — 4 doubles (origem + extensão) em `Factory+0x60..+0x78` |
| `GHIDRA-DocumentDimensions-0x18000d560` | `SetRepresentationRectangle(const RectangleBase<MilliPoint>&)` — geometria persistida como retângulo |
| `GHIDRA-DocumentDimensions-0x18000b630` | `GetResult()` — um grupo; 12 textos, 6 linhas, 4 setas; `AddOnTop` |
| `GHIDRA-DocumentDimensions-0x18000b3c0` | `GetDistanceString(CoordinateBase, bool)` — mm→unidade, precisão, locale |
| `GHIDRA-DocumentDimensions-0x18000af10` | `AddDimensionArrow(pIni, pFim, coord, coord, bool, texto)` — cota + extensão + seta + texto |
| `GHIDRA-DocumentDimensions-0x18000b0d0` | `AddGridLine` — linha de grade (só usada com `SetRowHeights`/`SetColumnWidths`) |
| `GHIDRA-DocumentDimensions-0x18000d540` | `SetPrecision(size_t)` — casas decimais em `Factory+0xc0` |
| `GHIDRA-DocumentDimensions-0x18000d640` | `SetUnit(const Localization::Unit&)` — unidade em `Factory+0xa0` |
| `GHIDRA-DocumentDimensions-0x18000d550` | `SetRemoveZeros(const bool&)` |
| `GHIDRA-DocumentDimensions-0x18000d340` | `SetArrowHead(ArrowHead)` — enum em `Factory+0xc8` |
| `GHIDRA-DocumentDimensions-0x18000d520` / `-0x18000d530` | `SetLineStyle(LineStyle)` / `SetLineWidth(CoordinateBase<MilliPoint>)` |
| `GHIDRA-DocumentDimensions-0x18000d430` / `-0x18000d4f0` | `SetFont(shared_ptr<const Font>)` / `SetFontSize(double)` |
| `GHIDRA-DocumentDimensions-0x18000d5f0` | `SetSeparationName(const std::string&)` |
| `GHIDRA-DocumentDimensions-0x18000d3f0`…`-0x18000d420` | `SetDoMark{Top,Bottom,Left,Right}Side(bool)` — presença de cota por lado é opcional |
| `GHIDRA-DocumentDimensions-0x18000d350`…`-0x18000d630` | 4 `Set*Margin` + 4 `Set*ClearDistance`, `CoordinateBase<MilliPoint>` |
| `GHIDRA-DocumentDimensions-0x18000d370` | `SetBoxOrigin(BoxOrigin)` |
| `GHIDRA-DocumentDimensions-0x180011840` | leitor `dimension.bounds` — unidades `mm/cm/in/pt`, `atoi` para casas |
| `GHIDRA-DocumentDimensions-0x180016bf0` | escritor `id:dimension.bounds`, `[width] [unit]`, `[height] [unit]`, `<span variable=` |
| `GHIDRA-DocumentDimensions-0x180012620` | validador de `ArrowHead` (`Style`, `Curved`, `Small`, `Empty`, `Filled`) |
| `GHIDRA-DocumentDimensions-0x180015460` | perfil `Default` / `LineTypeFilter("Dimensions")` / `LayerAttributes("Dimensions and text")` |
| `GHIDRA-DocumentDimensions-0x18000db60` / `-0x18000dbd0` | `DimensionsModule::Create` / `GetName` = `Dimensions module` (`kModuleID` `0x44696D73`) |
| `CAP-20261201-08` | menu/atalho, ausência de diálogo, defaults, undo único, separação `#5`, camadas, cota da página |
| Triagem REA `DocumentDimensions_v240_TRIAGE.md` | `Box`, `Factory<Box>`, `Esko_DimensionObject`, 70 exports, prova de ausência de Qt/UI no módulo |

## Decisão

### D1 — Escopo da v1

Entra na v1:

1. **Backend** `src/prepress/dimensions.h/.cpp`: caixa de cotas a partir do **bounds do conteúdo**,
   com linhas de cota, linhas de extensão, setas e rótulos de texto, em **um** objeto de documento.
2. **Marca da página** (fluxo B): mesma geometria, alimentada pela **`Trim Box`** vigente da página.
3. **Formatação** de distância com unidade (`mm/cm/in/pt`), precisão e supressão de zeros.
4. **Separação e camada**: cria/usa a tinta `Dimensions and text` e as camadas de cota.
5. **Undo**: **uma** ação por criação, nos dois fluxos.
6. **Ligação mínima** de dois controles que já existem em `src/ui` (D7).

Fica **fora** da v1 (declarado, não silenciado):

- edição do valor medido por qualquer caminho (a barra do original ignora digitação; Em aberto 1);
- a grade interna (`AddGridLine`, `SetRowHeights`, `SetColumnWidths`) — nenhum dos dois fluxos
  medidos desenha grade (Em aberto 2);
- os ramos não decodificados de `GetResult` (~3.000 linhas de pseudocódigo), inclusive a combinação
  exata de `DoMark*Side` por lado (Em aberto 2) — a v1 implementa **somente** o par medido
  `bottom` + `right`;
- variantes de `Arrows`, `Line Style`, `Decimals`, `Remove trailing zeros`, `Margins &
  Positioning`, `Expand`, `No Tags`, `None` e troca de `Trim Box` — nenhuma foi variada na GUI
  (Em aberto 3);
- undo da marca dinâmica como comportamento medido (Em aberto 4) — a v1 aplica a mesma regra do
  fluxo A por simetria, com rótulo interno declarado;
- o dicionário PDF+ `Esko_DimensionObject` / `format` / `LastModified` / `Source` (Em aberto 9);
- flyout de propriedades, barra contextual `<Dimensions>`, modo `Dynamic Marks` e linha
  `Dimensions Mark 1` no painel `Marks` — **não existem controles equivalentes em `src/ui`** e criar
  qualquer um viola a LEI MÁXIMA;
- ligação com `NDLModelLocal.dll` (`DimensionsImpl::AddDimensions`,
  `DynamicMarkImpl::AddDimensionsMark`) — fora do escopo medido (Em aberto 11).

### D2 — Fronteira de módulo: `src/prepress/dimensions.h/.cpp`

Novos arquivos:

- `src/prepress/dimensions.h`
- `src/prepress/dimensions.cpp`

Motivo de classe nova (o que já existe **não** serve):

| Existente | Por que não serve |
|---|---|
| `MarksEngine` / `MarkSettings` (`src/prepress/marks.h:148-246`) | é um motor de **presets estáticos** de página: `MarkType` não tem `Dimensions` (lista em `:150-167`) e `MarkSettings` não tem unidade, precisão, zeros, lados, margens, `clearDistance`, seta, estilo de linha nem fonte. `applyMarks` posiciona marcas por preset — não mede conteúdo nem formata texto |
| `CutMark` / `CutMarkManager` (`src/prepress/cut_mark.h:112-181`) | modelo de parâmetros e undo de **cut mark** (`referenceKind`, `orientation`, `lineTypes`); não mede caixa de conteúdo nem produz rótulos |
| `Barcode` / `BarcodeManager` (`src/prepress/barcode.h`) | domínio distinto (simbologia/encode), sem relação com cotas |
| `MarksUtils` (`marks.h:289-327`) | útil apenas como utilitário (`mmToPoints`/`pointsToMm`), não como modelo |

Dependências **permitidas** (lista fechada):

| Dependência | Uso |
|---|---|
| `src/document/document_model.h` | `Document`, `Page`, `PageBoxes`, `Layer`, `GroupObject`, `PathObject`, `TextObject`, `ObjectId`, `Color`, `Separation`, `PageBoxType` |
| `src/document/undo.h` | `Command`, `UndoStack` e **composição** de `CreateObjectsCommand` (D6) |
| `src/prepress/marks.h` | **somente** `MarksUtils::mmToPoints` / `pointsToMm` (precedente ADR-018 D1, ADR-019 D2) |
| Qt 6.8.3 Core/Gui | `QString`, `QRectF`, `QPointF`, `QLineF`, `QPolygonF`, `QVector`, `QJsonObject`, `QLocale`, `QTransform` |
| STL | `std::optional`, `std::vector`, `std::shared_ptr` |

Dependências **proibidas**: `src/ui/**` (nenhum `QWidget`, `QAction`, `QMenu`, `QPainter`,
`QFontMetrics`, `QFont`), `src/pdf/**` (nenhuma mudança de import/export), `src/color/**`,
`src/automation/**`, qualquer DLL nativa do ArtPro+ (`DocumentDimensions.dll`,
`DocumentMarks.dll`, `NDLModelLocal.dll`, `Localization.dll`) e qualquer `QLibrary`/`LoadLibrary`.

### D3 — Representação no documento: `GroupObject` de objetos existentes

A cota é gravada como **um `GroupObject` raiz** (sem `ObjectType` novo), com:

1. **um `PathObject`** contendo, em subpaths separadas, as linhas de cota, as linhas de extensão e os
   chevrons das setas — `stroke = Color::spot("Dimensions and text")`,
   `strokeWidth = lineWidthPt` (0,35 mm → **0,9921 pt**), `fill` ausente;
2. **um `TextObject` por rótulo medido** — largura e altura — com
   `fontFamily = "Arial"`, `bold = false`, `fontSize = 14.0f` (pt, sem conversão: `SetFontSize`
   grava `double` em `Factory+0x138`, sem unidade), `fill = Color::spot("Dimensions and text")` e
   rotação de 90° no rótulo de altura via `DocumentObject::transform()`
   (medido: texto vertical girado, `CAP` passo 7).

Geometria e posição:

- coordenadas do documento em **ponto PDF** (`1/72"`), o mesmo espaço de `PageBoxes`; o `DimensionSpec`
  fala **mm** e a borda converte com `MarksUtils::mmToPoints` (D5);
- `rotationDeg` explícito no spec (default `0,00°`, medido);
- o grupo é inserido **no topo** (`Group::AddOnTop` medido; spec R1.2) na camada criada/indicada;
- `boundsPt` do grupo = caixa medida expandida **somente** pelas margens dos lados marcados
  (`margin*Mm` de D4; 1,76 mm no default medido) — **sem deslocamento de rótulos**. O rótulo **não
  entra** no retângulo de representação: `DimensionLabel::anchorPt` é calculado para fora de
  `boundsPt` (D5.4), mas o texto não alarga nem desloca a caixa. Esta é a regra que D9.3 asserta e é
  o que a implementação faz; isso materializa o `SetRepresentationRectangle` (retângulo de
  representação) e permite seleção, zoom e hit-test com as regras existentes.

Separação e camadas (R5, medido):

- a tinta é a separação spot **`Dimensions and text`**; se ainda não existir em
  `Document::separationInfo()`, é acrescentada ao final (vira `#5` após os 4 canais CMYK, como medido)
  com `Separation::Entry::Type::Spot`, `tint = 1.0` e **`cmykEquivalent` vazio** — a cor exata do
  swatch azul não foi medida;
- **Fluxo A** cria **uma** camada `"Dimensions"` acima da camada corrente (prefixo medido
  `Dimension...` + literal `Dimensions` da triagem; nome íntegro não lido, Em aberto 10);
- **Fluxo B** cria **duas** camadas: `"Dynamic Marks"` e `"Dimensions"` (prefixo medido `Dynamic M...`
  e literal `Dimensions`), na ordem observada;
- `Layer::color()` **não** é definida (cor de camada não medida); `printable`/`visible` ficam nos
  defaults do modelo;
- `Layer` do ArtPlus é plano por página e não tem campo de **tipo** (`Dimensio…`, `Legend`); a
  tipagem observada não é representável e fica declarada como limitação (L6).

Precedente de metadata: `metadata.DocumentMarks` (ADR-001 D4, ADR-018 D4) e `metadata.Barcodes`
(ADR-019 D3). A cota usa `metadata.Dimensions` (D8).

### D4 — Contrato de dados e de erro

```cpp
namespace ArtPlus {

// D1 — unidades reconhecidas pelo leitor medido (mm/cm/in/pt).
enum class DimensionUnit { Millimeter, Centimeter, Inch, Point };

// D1 — único pictograma medido no flyout (`←→`, setas para fora).
enum class DimensionArrowHead { Outward };

// D1 — referência medida do seletor "ponto no centro-baixo".
enum class DimensionBoxOrigin { CenterBottom };

// Erro fechado. Só contém casos com evidência; "alvo inválido" NÃO é erro de enum:
// criação sem alvo devolve ObjectId 0 com InvalidGeometry/InvalidPage.
enum class DimensionError {
    None,
    InvalidPage,          // PageId inexistente/sem página
    InvalidGeometry,      // caixa vazia/invertida, lado nenhum marcado, valores negativos
    UnsupportedUnit,      // fora de mm/cm/in/pt (exceção medida "Unsupported Unit")
    UnsupportedFont,      // família vazia (exceção medida "Unsupported Font")
    UnsupportedArrowHead, // fora de Outward ("Unsupported Arrowhead Style")
    NonMatchingType,      // metadata de outro tipo (leitor: "Non-matching type")
    NonMatchingGroup,     // metadata aponta grupo inexistente (leitor: "Non-matching group")
    MissingUndoStack      // pré-condição interna do ArtPlus: sem pilha não se muta o Document
                          // (não existe no original; nenhuma mensagem é emitida)
};

struct DimensionSpec {
    // R1.4 — presença de cota por lado (Default medido: largura abaixo, altura à direita).
    bool markTop = false;
    bool markBottom = true;
    bool markLeft = false;
    bool markRight = true;

    // R3 — margens medidas (distância da caixa medida ao eixo da cota).
    double marginTopMm = 1.76;
    double marginBottomMm = 1.76;
    double marginLeftMm = 1.76;
    double marginRightMm = 1.76;

    // R1.4 — folga até o texto. Semântica inferida pela spec (R1 nota); valor NÃO medido.
    double clearDistanceTopMm = 0.0;    // TODO(F-020): não medido
    double clearDistanceBottomMm = 0.0; // TODO(F-020): não medido
    double clearDistanceLeftMm = 0.0;   // TODO(F-020): não medido
    double clearDistanceRightMm = 0.0;  // TODO(F-020): não medido

    // R2/R3 — formatação.
    DimensionUnit unit = DimensionUnit::Millimeter; // medido: mm
    int precision = 2;                              // medido: 2
    bool removeZeros = false;                       // medido: desmarcado

    // R3 — traço e seta.
    int lineStyle = 0;                    // TODO(F-020): "No Line"; 3 variantes sem nome no switch
    double lineWidthMm = 0.35;            // medido
    DimensionArrowHead arrowHead = DimensionArrowHead::Outward; // medido
    DimensionBoxOrigin boxOrigin = DimensionBoxOrigin::CenterBottom; // medido (pictograma)

    // R3 — fonte (Arial Regular 14,00 pt) e tinta.
    QString fontFamily = QStringLiteral("Arial");
    double fontSizePt = 14.0;
    QString separationName = QStringLiteral("Dimensions and text");
    double rotationDeg = 0.0;             // medido: 0,00°

    static DimensionSpec defaults();      // == os valores acima, num único lugar

    // Acréscimo de contrato (D4.1): comparação campo a campo, usada por round-trip
    // de metadata (D9.9) e pelos testes de defaults (D9.2).
    bool operator==(const DimensionSpec& other) const;
    bool operator!=(const DimensionSpec& other) const { return !(*this == other); }
};

struct DimensionLabel {
    QString text;                 // já formatado: "100,43 mm"
    QPointF anchorPt;             // em pt, coordenadas do documento
    double rotationDeg = 0.0;     // 90 no rótulo de altura
};

// Geometria pura (sem Document), em pontos do documento.
struct DimensionGeometry {
    DimensionError error = DimensionError::None;
    QString message;              // só literal medido; vazio quando não medido
    QRectF targetPt;              // caixa medida (conteúdo ou page box)
    QRectF boundsPt;              // caixa de representação (medida + margens dos lados
                                  // marcados; rótulo FORA — D3/D9.3)
    QVector<QLineF> dimensionLines;   // uma por lado marcado
    QVector<QLineF> extensionLines;   // duas por lado marcado
    QVector<QPolygonF> arrowHeads;    // chevrons de Outward
    QVector<DimensionLabel> labels;   // largura e altura
    bool ok() const { return error == DimensionError::None; }
};

class DimensionFormatter {
public:
    // Converte mm para a unidade e formata "[valor] [unidade]" (R2.1-R2.6).
    static QString formatDistance(double valueMm, DimensionUnit unit, int precision,
                                  bool removeZeros, const QLocale& locale);
    static QString unitSuffix(DimensionUnit unit); // "mm", "cm", "in", "pt"
    static double  toUnit(double valueMm, DimensionUnit unit);
};

class DimensionBuilder {
public:
    static DimensionError validate(const DimensionSpec& spec, QString* message = nullptr);
    // targetPt = caixa medida em pt no espaço do documento.
    static DimensionGeometry build(const DimensionSpec& spec, const QRectF& targetPt);
};

struct DimensionResult {
    ObjectId groupId = 0;                       // 0 = nada criado
    DimensionError error = DimensionError::None;
    QString message;                            // literal medido (D4) ou vazio
    bool ok() const { return groupId != 0 && error == DimensionError::None; }
};

class DimensionMark {
public:
    DimensionMark() = default;
    explicit DimensionMark(const DimensionSpec& spec);
    const DimensionSpec& spec() const;
    void setSpecOnly(const DimensionSpec& spec); // só grava; NÃO toca o Document

    ObjectId objectId() const;                   // grupo no documento; 0 = nunca aplicada
    QString  displayName() const;                // "Dimensions Mark N" (fluxo B)

    // Acréscimos de contrato (D4.1): D8 exige `pageMark`/`referenceBox`/`layerIds`/`boundsMm`
    // na metadata e na carga; os getters são só de leitura e não mutam o Document.
    bool isPageMark() const;                     // fluxo B
    PageBoxType referenceBox() const;            // caixa de referência da marca (default TrimBox)
    const QVector<LayerId>& layerIds() const;    // camadas criadas pela cota
    QRectF boundsMm() const;                     // dimension.bounds persistido

    QJsonObject toMetadata() const;
    static std::optional<DimensionMark> fromMetadata(const QJsonObject& json, const Document& doc);

private:
    friend class DimensionManager;               // monta a marca nos fluxos A/B
    friend class DimensionCreateCommand;         // restaura a marca no undo/redo (D6)
    DimensionSpec m_spec = DimensionSpec::defaults();
    ObjectId      m_groupId = 0;
    QString       m_displayName;
    QRectF        m_boundsMm;                    // dimension.bounds persistido
    bool          m_pageMark = false;
    PageBoxType   m_referenceBox = PageBoxType::TrimBox; // caixa de referência (fluxo B)
    QVector<LayerId> m_layerIds;                 // camadas criadas (D3/D8)
};

// Acréscimo de contrato (D4.1/D6): comando de undo interno do módulo. Declarado aqui
// (forward-declare) e **definido em `dimensions.cpp`** — não é API pública do módulo;
// `DimensionManager` e `DimensionMark` só o referenciam por `friend`.
class DimensionCreateCommand;

class DimensionManager {
public:
    explicit DimensionManager(Document& document);
    void setUndoStack(UndoStack* stack);

    // Fluxo A — alvo = seleção (se houver) senão conteúdo da página (D5.3).
    DimensionResult addDimensions(PageId page);
    DimensionResult addDimensions(PageId page, const QRectF& targetPt, const DimensionSpec& spec);

    // Fluxo B — marca do inteiro da página por page box (default TrimBox, medido).
    DimensionResult addDimensionsMark(PageId page, const QString& name = QString());
    DimensionResult addDimensionsMark(PageId page, PageBoxType box, const QString& name,
                                      const DimensionSpec& spec);

    DimensionMark* find(ObjectId groupId);
    const QVector<DimensionMark>& marks() const;

    bool loadFromMetadata();     // metadata.Dimensions; ausente ⇒ zero cotas
    bool saveToMetadata() const;

private:
    QRectF  measureTarget(PageId page) const;   // seleção > conteúdo; vazio ⇒ InvalidGeometry
    Document*  m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    QVector<DimensionMark> m_marks;
};

} // namespace ArtPlus
```

Regras do contrato:

- erros são **retornados**, nunca lançados (o `Command`/`Document` do projeto não usam exceções);
- `message` só é preenchida com literal **medido**: `Unsupported Unit`, `Unsupported Font`,
  `Unsupported Arrowhead Style`, `Non-matching type`, `Non-matching group`. Para
  `InvalidGeometry`/`InvalidPage` a mensagem fica **vazia** — não existe literal medido para esse
  caminho no original e nenhum texto é inventado;
- `lineStyle` é **código opaco** (o `switch` de `param_2+0xc4` tem 3 variantes sem nome, spec R5.3);
  a v1 armazena `0` e **não** interpreta o valor (D5.5);
- `clearDistance*` existe porque os setters existem (R1.4), mas o **valor** e a semântica exata não
  foram decodificados: default `0` com `TODO(F-020)` e uso declarado em D5.4.

#### D4.1 — Acréscimos de contrato registrados na implementação (2026-12-01)

Três acréscimos ao contrato acima foram necessários e ficam registrados aqui para o gate de
auditoria — nenhum muda direção de dependência (D2), `metadata.Dimensions` (D8) nem os três pontos
de UI (D7):

1. **`DimensionMark` carrega `m_referenceBox` e `m_layerIds`**, além dos getters somente-leitura
   `isPageMark()`, `referenceBox()`, `layerIds()` e `boundsMm()`. Motivo: D8 exige `pageMark`,
   `referenceBox` e `layerIds` no item de metadata e a reemissão da marca precisa da caixa de
   referência — sem eles a marca não saberia de qual page box reemitir a cota (D8 §`kind`/`pageMark`/
   `referenceBox`). Nenhum getter muta o Document; `friend class DimensionManager` continua sendo o
   único caminho de escrita dos membros.
2. **`DimensionCreateCommand` é classe interna do módulo**: `class DimensionCreateCommand;`
   declarada em `dimensions.h` e **definida em `dimensions.cpp`** (não é API exportada do módulo).
   `DimensionManager` e `DimensionMark` a declaram como `friend` para que o comando componha
   `CreateObjectsCommand`, restaure separações/metadata e mantenha `m_marks` coerente ao fim de
   undo/redo (D6).
3. **`DimensionSpec::operator==` / `operator!=`** (comparação campo a campo). Motivo: round-trip de
   metadata (D9.9) e asserção de defaults (D9.2) sem comparar campo por campo em cada teste. Não é
   persistência nem lógica de negócio.

### D5 — Unidades, conversão e formatação

1. **Unidade de entrada:** mm em todo o `DimensionSpec` (sufixo `Mm` no nome). Geometria e
   `PageBoxes` em **pt**; a borda converte com `MarksUtils::mmToPoints`, fator **72/25,4**
   (`2.834645669…`). O fator `DAT_18001e530/DAT_18001e540` do binário não foi resolvido (Em aberto 8);
   72/25,4 é a definição de ponto PDF, não uma inferência do binário (D5.1 declarado).
2. **Unidades da cota:** `mm`, `cm`, `in`, `pt` (exatamente as reconhecidas pelo leitor,
   `GHIDRA-DocumentDimensions-0x180011840`). Conversão a partir de mm: `cm = mm/10`,
   `in = mm/25,4`, `pt = mm × 72/25,4`. Unidade fora do enum ⇒ `UnsupportedUnit`.
3. **Alvo do fluxo A** (Em aberto 5 — o original não foi provado):
   1. seleção não vazia ⇒ união de `transform().mapRect(boundingBox())` dos objetos selecionados;
   2. seleção vazia ⇒ união equivalente de **todos** os objetos das camadas da página, excluindo os
      grupos registrados em `metadata.Dimensions` (a própria cota não se mede);
   3. união vazia ⇒ `InvalidGeometry`, nada criado, nenhum comando empilhado.
   Visibilidade/lock **não** filtram (não medido); a política fica declarada em A5.
4. **Rótulos:** largura = `formatDistance(targetPt.width()→mm)`; altura =
   `formatDistance(targetPt.height()→mm)`. O rótulo é ancorado no **ponto médio** da linha de cota e
   deslocado para fora por `clearDistance + 0,7 × fontSizePt` (aproximação de altura de texto
   **declarada**: `QFontMetrics` é proibido em D2; centralização horizontal por largura não é
   expressável em `TextObject` — limitação L4). O rótulo de altura recebe rotação de 90°
   (medido).
5. **Formatação** (`DimensionFormatter`):
   - valor = `toUnit(valueMm, unit)`, formatado com `QLocale::toString(value, 'f', precision)`;
   - separador decimal vem do `QLocale` recebido (medido: **vírgula**, `100,43 mm`). Nos testes o
     locale é passado explicitamente; na aplicação, `QLocale::system()`. O literal `English` do
     escritor é tratado como parte do template do original, **não** como locale de número
     (o valor medido usa vírgula);
   - `removeZeros = true` remove zeros à direita e o separador sobrando, respeitando o piso
     `mindecimals:0` (mínimo 0 casas); `false` mantém exatamente `precision` casas (medido);
   - resultado = `"[valor] [unidade]"`, unidade sufixada com **um espaço** (medido). Os fragmentos
     `[width] [unit]` / `[height] [unit]` (R2.4) descrevem exatamente esse formato.
6. **`lineStyle` não altera o desenho na v1.** O flyout mediu `Line Style: No Line` **e** a cota é
   desenhada com traço visível (`CAP` passo 14, shot-19/20/23). Como nenhum valor foi variado e o
   significado do rótulo é ambíguo, a v1 desenha sempre a geometria medida com
   `lineWidthMm` e apenas **armazena** o código (limitação L3). Suprimir o traço por causa do rótulo
   `No Line` seria afirmar semântica não medida.
7. **Setas `Outward`:** chevron desenhado com comprimento `6 × lineWidthPt` e abertura
   `2 × lineWidthPt` — **construção geométrica declarada**, não medida (o binário não teve o
   tamanho decodificado); qualquer outro valor ⇒ `UnsupportedArrowHead`.
8. **`boxOrigin`:** `CenterBottom` é o único pictograma medido; a v1 fixa essa origem e **não**
   reancora a cota quando a caixa da página muda (limitação L2).

### D6 — Undo: uma ação por criação

- **Criação (fluxo A e B):** um único `DimensionCreateCommand`, empilhado **uma vez** por operação,
  que **compõe** um `CreateObjectsCommand` (`src/document/undo.h:55-68`) para o grupo e os filhos
  (mesma semântica de ids e z-order já usada pelo projeto) e acrescenta:
  - snapshot da lista de separações anterior (`Document::separationInfo()`), restaurada no undo
    (medido: `Separations` volta às 4 tintas CMYK, `CAP` passo 11) — mesmo mecanismo de
    `ApplyMarkSetCommand` (`src/prepress/markset_commands.h:21-44`);
  - snapshot de `metadata.Dimensions` anterior;
  - a(s) camada(s) criada(s) (id, nome, página, posição na ordem).
- `description()`: `"Add Dimensions"` (rótulo medido, `Undo Add Dimensions`) no fluxo A;
  `"Add Dimensions Mark"` no fluxo B — este último **declarado**, não medido (A4).
- **Limite de plataforma:** o undo remove objetos, restaura separação e metadata, mas **não remove a
  camada criada** — `Page` só expõe `addLayer` (`document_model.h:394-412`), sem remoção, e
  `ApplyMarkSetCommand` tem a mesma limitação. A camada vazia permanece após o undo; resolver isso
  exigiria API nova em `src/document` e ADR própria (limitação L5).
- **Edição:** **não implementada** na v1. Nenhum setter deste módulo muta o documento depois da
  criação; `DimensionMark::setSpecOnly` grava apenas o objeto em memória (montagem), como
  `BearerBar::setParams`/`Barcode::setSpecOnly`. Quando houver caminho medido de edição
  (`CAP` passo 12 não o encontrou), o comando deve ser modelado em `CutMarkEditCommand`
  (`cut_mark.h:80-99`), preservando ids por `std::shared_ptr` dos próprios objetos — `clone()` gera
  ids novos e não serve.
- **Classe interna (D4.1):** `DimensionCreateCommand` é forward-declarada em `dimensions.h` e
  definida em `dimensions.cpp`; não entra no contrato público do módulo. `DimensionMark::m_referenceBox`
  e `m_layerIds` são escritos por ela (via `friend`) para restaurar/reemitir a marca em redo.
- É proibido mutar o documento sem `push`: se `UndoStack` não foi definido, `addDimensions*` devolve
  `DimensionResult{groupId = 0, error = MissingUndoStack}` e **não** toca no documento. A UI sempre
  define a pilha no mesmo ponto em que os outros managers a recebem; `CutMarkManager` é mais
  permissivo (`cut_mark.cpp:348-353`), mas ADR-019 D6 fixou a regra estrita e a v1 a segue.

### D7 — UI: ligar **somente** dois controles existentes

| Controle existente | Arquivo:linha | Mudança permitida |
|---|---|---|
| `Prepress > Add Dimensions` (`Ctrl+Shift+L`) | `src/ui/main_window.cpp:1464` | deixa de ser `addDisabledAction`; passa a `addMenuAction(prepress, tr("Add Dimensions"), "addDimensionsAct", QKeySequence("Ctrl+Shift+L"), true, [this]{ addDimensions(); })`, espelhando `Add Barcode` (`:1459-1461`) |
| `Marks > + > Add Dimensions Mark` (controle vivo) | `src/ui/artpro/ArtProPanels.cpp:490` (**compilada**, `CMakeLists.txt:84`) e `src/ui/ArtProPanels.cpp:490` (**cópia morta**, não compilada) | `add(..., "dimensions", false)` → `true` + `connect(action, &QAction::triggered, this, &MarksSection::addDimensionsMarkRequested)`; **um** sinal novo em `MarksSection`, no padrão de `addCutMarkRequested`/`addBearerBarRequested` (`:494-495`) — sinal não é widget e não altera layout/estilo. A **mesma** ligação mínima foi aplicada nas duas cópias (ver D7.1) |
| `Marks > + > Dimensions` (enum já existente) | `src/ui/document_marks_panel.cpp:211-221` | o ramo `markType == 2` (`"Dimensions"`) passa a chamar `DimensionManager` em vez de `Add %1 not yet implemented`; os demais índices ficam intactos |

Regras:

- **Nenhum** widget, diálogo, flyout, painel, campo, combo, ícone, texto, ordem, tamanho ou estilo
  novo/alterado. Em particular, o flyout de propriedades do fluxo B **não é recriado**: ele não
  existe em `src/ui` e a LEI MÁXIMA proíbe criá-lo (limitação L1).
- Membros de **lógica** permitidos em `ArtPlusMainWindow` (não são UI): `DimensionManager
  m_dimensionManager{m_document};` junto aos demais managers (`main_window.h:332-340`),
  `void addDimensions();` / `void addDimensionsMark();` junto a `addBarcode()`
  (`main_window.h:232-237`) e `m_dimensionManager.setUndoStack(...)` no mesmo ponto em que os
  outros managers recebem a pilha.
- `DocumentMarksPanel` **não é instanciado** no shell atual (grep em `src/ui`: só as próprias
  declarações e um comentário em `marks.h:75`); a linha da tabela é mantida porque o controle e o
  enum já existem, mas o caminho efetivo é `MarksSection`.
- **`src/ui/ArtProPanels.*` é cópia morta (D7.1).** A árvore tem duas cópias do mesmo par
  (`ArtProPanels.cpp/.h`): `src/ui/artpro/ArtProPanels.*`, que é a **compilada** (`CMakeLists.txt:84-85`),
  e `src/ui/ArtProPanels.*`, que **não está em nenhum alvo do `CMakeLists.txt`** e por isso não
  entra no binário. A ligação mínima de `:490`/`:496` foi aplicada **igualmente nas duas** para não
  deixar divergência silenciosa entre cópias (a cópia morta ainda é referência de leitura dos demais
  painéis). Isso **não** autoriza corrigir/remover a duplicação: consolidar as cópias mexe na árvore
  de UI e exige decisão do proprietário (LEI MÁXIMA).
- Sem documento, página ou camada válidos ⇒ não cria nada e não empilha comando
  (`DimensionResult.groupId == 0`), sem mensagem inventada.
- A ligação `ui → prepress` é nova e, por atravessar módulos, exige revisão do orquestrador antes de
  `implementacao` (AGENTS.md §6.8). O diff precisa ficar restrito às linhas acima + declarações de
  lógica; qualquer pixel diferente é reprovação.

#### D7.1 — Duas cópias de `ArtProPanels` na árvore (registro do estado real)

A árvore `src/ui` tem **duas** cópias do mesmo painel:

| Caminho | Situação | Efeito |
|---|---|---|
| `src/ui/artpro/ArtProPanels.cpp/.h` | **compilada** — listada em `CMakeLists.txt:84-85` | é o código que roda no binário |
| `src/ui/ArtProPanels.cpp/.h` | **cópia morta** — ausente de todos os alvos do `CMakeLists.txt` | não entra no binário; permanece como referência de leitura |

- A mesma ligação mínima (`:490` `add(..., "dimensions", true)` + `:496` `connect(... &
  MarksSection::addDimensionsMarkRequested)`, e o sinal correspondente no header) foi aplicada nas
  **duas** cópias, para que a cópia morta não divirja da compilada nem induza a erro quem a leia
  como fonte.
- **Somente a cópia `src/ui/artpro/` altera comportamento.** Qualquer alteração futura aplicada
  apenas em `src/ui/ArtProPanels.cpp` é inerte — este é um risco real de falso positivo em
  auditoria visual e fica registrado aqui.
- **Consolidar ou remover a duplicação não é desta ADR.** Mexe na árvore de UI e exige decisão do
  proprietário (LEI MÁXIMA); a v1 apenas mantém as duas cópias idênticas no ponto de ligação.

### D8 — Metadata e o que **não** persiste

Forma (decisão do ArtPlus, **não** observação do original):

```json
"metadata": {
  "Dimensions": {
    "version": 1,
    "items": [
      { "groupId": 42, "kind": "content", "pageMark": false, "name": "",
        "referenceBox": null,
        "boundsMm": { "x": 12.5, "y": 40.0, "w": 100.43, "h": 30.62 },
        "sides": { "top": false, "bottom": true, "left": false, "right": true },
        "marginMm": { "top": 1.76, "bottom": 1.76, "left": 1.76, "right": 1.76 },
        "clearDistanceMm": { "top": 0.0, "bottom": 0.0, "left": 0.0, "right": 0.0 },
        "unit": "mm", "precision": 2, "removeZeros": false,
        "lineStyle": 0, "lineWidthMm": 0.35, "arrowHead": "outward",
        "boxOrigin": "centerBottom", "fontFamily": "Arial", "fontSizePt": 14.0,
        "separationName": "Dimensions and text",
        "layerIds": [7, 8] }
    ]
  }
}
```

- `boundsMm` é o equivalente ArtPlus do atributo medido `dimension.bounds` (retângulo da cota em mm,
  `GHIDRA-DocumentDimensions-0x180011840`/`-0x180016bf0`); a **geometria das linhas é recomputada**
  pelo builder, como no original (R7.4: linhas/setas são recomputadas de `BoxProperties`, não
  persistidas).
- `kind`/`pageMark`/`referenceBox` distinguem fluxo A de fluxo B (a marca precisa saber a caixa de
  referência para reemitir a cota); `name` guarda `Dimensions Mark N` (medido na lista `Marks`).
- `groupId` inexistente ou tipo divergente na carga ⇒ item descartado (`NonMatchingGroup` /
  `NonMatchingType`); documento sem a chave carrega com zero cotas.
- `format`, `DocumentMarks.version` e o formato do `.artplus` **não** mudam: a chave é opcional e
  nenhum leitor ramifica por ela (política de ADR-018 D4 / ADR-019 D3).

O que **não** persiste (declarado, não silenciado):

1. dicionário PDF+ **`Esko_DimensionObject`** — nenhum PDF+ salvo foi inspecionado (Em aberto 9) e o
   pipeline do ArtPlus não escreve `PieceInfo`; a chave existe só como identidade de tipo na
   evidência estática;
2. template de rich-text `<span variable="…">` com `format`, `unit:`, `decimals:`,
   `mindecimals:0;` — decisão de formatação vive em `DimensionSpec`/`DimensionFormatter`;
3. `LastModified` e `Source` (metadados de edição do original);
4. grade (`SetRowHeights`, `SetColumnWidths`, `AddGridLine`);
5. variantes não medidas de `ArrowHead`, `BoxOrigin` e `LineStyle` (só o código opaco `lineStyle`);
6. cor exata do spot (`cmykEquivalent` vazio), cor de camada, tipo/legenda da camada e aninhamento
   `Dynamic M...` → `Dimensions ...`;
7. geometria individual de linhas/setas/rótulos (recomputada), offsets de texto aproximados;
8. `lineStyle` é gravado, mas não aplicado (D5.6).

### D9 — Testabilidade sem GUI

Alvo `DimensionsF020Tests` (`tests/unit/test_dimensions.cpp`), sem instanciar widget, com tolerância
declarada `kDimensionTolPt = 0.03` (mesma ordem de ADR-019 D9):

1. **Formatação** — `100.43 mm`, unidade mm, precisão 2, `QLocale(pt_BR)` ⇒ `"100,43 mm"`;
   `cm` ⇒ `"10,04 cm"`; `in` ⇒ `"3,95 in"`; `pt` ⇒ `"284,68 pt"` (100,43 × 72/25,4 = 284,6838…,
   fórmula de D5.2 — o valor `284,64` era erro de conta);
   `removeZeros = true` sobre `100.00` ⇒ `"100 mm"` (piso 0 casas); precisão 0/3 respeitada;
   unidade sufixada com um espaço e sem separador de milhar.
2. **Defaults** — `DimensionSpec::defaults()` == `mm`, `2`, `removeZeros=false`, margens `1.76` nos
   4 lados, `lineWidthMm=0.35`, `fontFamily="Arial"`, `fontSizePt=14`, `separationName` ==
   `"Dimensions and text"`, `markBottom && markRight`, seta `Outward` (R3/CAP).
3. **Geometria da caixa de conteúdo** — dois objetos com bboxes conhecidas ⇒ `targetPt` = união;
   `boundsPt` excede `targetPt` em `1.76 mm` nos lados marcados (± `kDimensionTolPt`); uma
   `dimensionLine` e duas `extensionLines` por lado marcado; rótulos `"100,43 mm"`/`"30,62 mm"`
   coerentes com a caixa.
4. **Marca da página** — `PageBoxes::trimBox` de `210 × 297 mm` ⇒ rótulos `"210,00 mm"` e
   `"297,00 mm"` e `referenceBox == TrimBox`; troca de `trimBox` no fixture muda o resultado.
5. **Alvo e erro** — página inexistente ⇒ `InvalidPage`; seleção e conteúdo vazios ⇒
   `InvalidGeometry`, `groupId == 0` e documento inalterado; spec sem lado marcado, margem/linha
   negativas, `precision < 0` ⇒ `InvalidGeometry`; unidade inválida ⇒ `UnsupportedUnit` com
   `message == "Unsupported Unit"`; seta fora de `Outward` ⇒ `UnsupportedArrowHead` com
   `message == "Unsupported Arrowhead Style"`.
6. **Representação** — após criar, o grupo tem 1 `PathObject` + 2 `TextObject`;
   `strokeWidth ≈ 0.9921 pt`; `stroke.spotName == "Dimensions and text"`;
   `layerId` dos filhos == camada criada; o texto de altura tem rotação de 90° no `transform`;
   o grupo é o **último** de `zOrderTopLevel()`.
7. **Separação** — `separationInfo()` ganha **uma** entrada `Dimensions and text` (Spot) no fim;
   criar duas cotas **não** duplica a entrada.
8. **Undo/redo** — após `addDimensions` há exatamente **1** comando; `undo` remove grupo e filhos,
   restaura `separationInfo()` e `metadata.Dimensions`; `redo` recria com os mesmos ids e mesma
   ordem. A camada criada **permanece** (limite D6/L5) e o teste asserta essa política em vez de
   mascará-la.
9. **Metadata** — `saveToMetadata`/`loadFromMetadata` round-trip de todos os campos de
   `DimensionSpec` + `boundsMm`; documento sem `metadata.Dimensions` ⇒ zero cotas; `groupId`
   inexistente é descartado (`NonMatchingGroup`); tipo divergente ⇒ `NonMatchingType`.
10. **Sem GUI** — nenhum teste inclui `src/ui/**` nem instancia `QWidget`; o alvo depende só de
    `src/prepress/dimensions.cpp`, `src/document/**` e Qt Core/Gui.

## Mapeamento binário → ArtPlus

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| `0x18000a6d0` `Factory(const Document&, const BoxProperties&)` | `DimensionSpec::defaults()` / `DimensionManager::addDimensions*` | defaults medidos de R3; `BoxProperties` não tipado campo a campo |
| `0x18000d3d0` `SetDimension(DimensionBase)` | `DimensionManager::measureTarget` + `DimensionBuilder::build` | caixa medida (conteúdo/seleção) em mm → pt |
| `0x18000d560` `SetRepresentationRectangle` | `DimensionGeometry::boundsPt` / `boundsMm` na metadata | retângulo de representação persistido |
| `0x18000d370` `SetBoxOrigin` | `DimensionSpec::boxOrigin` (`CenterBottom` medido) | outros valores não medidos |
| `0x18000b630` `GetResult` | `DimensionBuilder::build` + `DimensionMark`/aplicação | um grupo; v1 desenha só o par bottom+right |
| `0x18000b3c0` `GetDistanceString` | `DimensionFormatter::formatDistance` | mm→unidade, precisão, locale, `[valor] [unidade]` |
| `0x18000af10` `AddDimensionArrow` | `DimensionGeometry::dimensionLines`/`extensionLines`/`arrowHeads` + `labels` | cota + extensão + seta + texto |
| `0x18000b0d0` `AddGridLine` | **não implementado** (grade fora da v1) | `SetRowHeights`/`SetColumnWidths` sem comportamento medido |
| `0x18000d540` `SetPrecision` | `DimensionSpec::precision` | `size_t` → `int` |
| `0x18000d640` `SetUnit` | `DimensionSpec::unit` + `DimensionFormatter` | `mm/cm/in/pt` |
| `0x18000d550` `SetRemoveZeros` | `DimensionSpec::removeZeros` | piso `mindecimals:0` |
| `0x18000d340` `SetArrowHead` | `DimensionSpec::arrowHead` + validação | `Outward` único medido |
| `0x18000d520` `SetLineStyle` | `DimensionSpec::lineStyle` (opaco) + `TODO(F-020)` | 3 variantes sem nome; não aplicado |
| `0x18000d530` `SetLineWidth` | `DimensionSpec::lineWidthMm` → `strokeWidthPt` | 0,35 mm = 0,9921 pt |
| `0x18000d430` / `0x18000d4f0` `SetFont`/`SetFontSize` | `DimensionSpec::fontFamily`/`fontSizePt` | Arial Regular 14,00 pt medido |
| `0x18000d5f0` `SetSeparationName` | `DimensionSpec::separationName` + spot no documento | `Dimensions and text` |
| `0x18000d3f0`…`0x18000d420` `SetDoMark*Side` | `DimensionSpec::markTop/Bottom/Left/Right` | bottom+right medido |
| `0x18000d350`…`0x18000d630` `Set*Margin`/`Set*ClearDistance` | `DimensionSpec::margin*Mm`/`clearDistance*Mm` | margem 1,76 mm medida; folga não medida |
| `0x180011840` leitor `dimension.bounds` | `DimensionMark::fromMetadata` / `loadFromMetadata` | `atoi` de casas; unidades `mm/cm/in/pt` |
| `0x180016bf0` escritor `id:dimension.bounds` | `DimensionMark::toMetadata`/`saveToMetadata` | **não** escreve PDF+ (D8) |
| `0x180012620` validador de `ArrowHead` | `DimensionBuilder::validate` | `Style`/`Curved`/`Small`/`Empty`/`Filled` não mapeados numericamente |
| `0x180015460` perfil `Default.Dimensions and text` | nome do grupo + nome das camadas + separação | nomes completos de camada não lidos |
| `0x18000a390` `Box(PrivateKey, BoxProperties)` | `DimensionMark(const DimensionSpec&)` | objeto a partir dos parâmetros |
| `0x18000b360` `Box::Clone` | snapshot de metadata/undo por `std::shared_ptr` | `clone()` geraria ids novos (D6) |
| `0x18000adb0` `Box::Accept` (visitor) | **não implementado** | sem visitante no modelo do ArtPlus |
| `0x18000db60` `DimensionsModule::Create` | `DimensionManager` (registro no núcleo) | sem registro de módulo no ArtPlus; manager ligado à UI |
| `0x18000dbd0` `GetName` (`Dimensions module`) | — | nome de módulo não usado |
| `DocumentMarks::PDFPlusDimensionsMark::GetBox` (DocumentMarks.dll) | `DimensionManager::addDimensionsMark` | fluxo B: marca consome a mesma geometria |
| `NDLModelLocal::DimensionsImpl::AddDimensions` / `DynamicMarkImpl::AddDimensionsMark` | `DimensionManager::addDimensions` / `addDimensionsMark` | camada que decide defaults não modelada (A11) |

## Alternativas descartadas

1. **Criar `ObjectType::Dimension` no núcleo do documento.** Descartada pelos mesmos motivos de
   ADR-001 (alternativa 3), ADR-018 (alternativa 2) e ADR-019 (alternativa 1): `ObjectType` é
   consultado por seleção, hit-test, `clone`, exportação e todos os `switch` de `src/document`; um
   tipo novo obrigaria a mexer em `src/pdf` sem nenhuma evidência de serialização (Em aberto 9). O
   grupo + `metadata.Dimensions` cobre a v1 e degrada bem: sem metadata, o desenho continua correto.
2. **Reaproveitar `MarksEngine` com um preset "Dimensions".** Descartada: `MarkType` não tem
   dimensões e `MarkSettings` só carrega `weight/offset/color/length` + sub-settings de marcas
   estáticas (`marks.h:148-191`). Acrescentar unidade/precisão/zeros/lados/fonte/seta mudaria o
   contrato de **todas** as marcas e ainda faltaria a medição da caixa de conteúdo — que é
   `SetDimension`, não preset.
3. **Usar só `CreateObjectsCommand` para o undo.** Descartada: ele não restaura a separação criada
   (`#5`) nem `metadata.Dimensions`, e o undo medido exige que a tinta desapareça
   (`CAP` passo 11). `ApplyMarkSetCommand` já mostra que restaurar separações é responsabilidade de
   comando próprio; a v1 **compõe** `CreateObjectsCommand` e acrescenta o resto (D6).
4. **Adiar a camada própria e criar a cota na camada corrente.** Descartada: `Layers` ganha linha
   nova nos dois fluxos medidos (`CAP` passos 7, 14). Criar na camada corrente seria divergência
   visível e barata de evitar, ainda que o undo não remova a camada (D6/L5).
5. **Implementar edição/flyout na v1.** Descartada por evidência e por LEI MÁXIMA: nenhum gesto de
   edição do valor foi provado (`CAP` passo 12: digitação ignorada, `Ctrl+A` capturado pelo canvas) e
   não existe controle equivalente em `src/ui`. Criar painel/diálogo é proibido.
6. **Reproduzir os 4 lados + grade (`GetResult` completo).** Descartada: a ordem/condição por lado e
   o papel de `SetRowHeights`/`SetColumnWidths` não foram decodificados (~3.000 linhas; Em aberto 2),
   e nenhum fluxo medido desenha grade. A v1 desenha o par medido (`bottom`+`right`) e mantém os
   bools no spec para quando o comportamento for medido.
7. **Escrever o dicionário PDF+ `Esko_DimensionObject`.** Descartada: nenhum PDF+ com cotas foi
   salvo/aberto (Em aberto 9) e não há caminho de `PieceInfo` no serializador do ArtPlus. Escrever
   `format`/`dimension.bounds` "por semelhança de strings" seria inventar esquema.
8. **Renderizar/medir texto com `QPainter`/`QFontMetrics` no backend.** Descartada por D2: o módulo é
   de modelo, o original não tem Qt (`triage §1`, `§3.1`) e o texto precisa ser objeto do documento,
   não pintura. A consequência (centralização e altura aproximadas) está declarada em D5.4/L4.
9. **Tratar `Line Style: No Line` como "não desenhar linha".** Descartada: a cota é visivelmente
   desenhada com esse default (`CAP` shot-19/23). O rótulo do flyout não tem semântica medida; a v1
   armazena o valor e desenha o traço medido (D5.6).
10. **Regeneração automática da marca quando a `Trim Box` muda.** Descartada na v1: não há hook de
    mudança de page box nem comportamento medido; `CutMark::regenerate` (ADR-015) é o precedente
    para uma fase seguinte, com comando de edição próprio. Fica como limitação L2, não como stub
    silencioso.

## Consequências

Arquivos afetados:

| Arquivo | Ação |
|---|---|
| `src/prepress/dimensions.h` | novo (D2, D4) |
| `src/prepress/dimensions.cpp` | novo (geometria, formatação, representação, undo) |
| `CMakeLists.txt` | adicionar os dois fontes à biblioteca; alvo `DimensionsF020Tests` **só** quando `tests/unit/test_dimensions.cpp` existir (referenciar teste ausente quebra o configure — precedente ADR-019) |
| `src/ui/main_window.cpp` | **somente** `:1464` (habilitar + `addDimensions()`) e o membro de lógica |
| `src/ui/main_window.h` | membro `DimensionManager` + declarações `addDimensions()`/`addDimensionsMark()` (lógica, sem UI) |
| `src/ui/artpro/ArtProPanels.cpp` (**compilada**, `CMakeLists.txt:84`) e `src/ui/ArtProPanels.cpp` (**cópia morta**, fora do `CMakeLists.txt`) | **somente** `:490` (`enabled=true` + `connect`); sinal novo em `MarksSection`; **mesma** ligação mínima nas duas cópias (D7.1) |
| `src/ui/artpro/ArtProPanels.h` e `src/ui/ArtProPanels.h` | declaração do sinal `addDimensionsMarkRequested` (sem widget), idem nas duas cópias |
| `src/ui/document_marks_panel.cpp` | **somente** `:211-221` (ramo `markType == 2`) |
| `src/document/**` | **nenhuma** mudança: `metadata()`, `addObject`, `removeObject`, `separationInfo` e `undo.h` já bastam. `Page::removeLayer` **não** será criado (L5) |
| `src/pdf/**` | **nenhuma** mudança nesta feature |
| `tests/unit/test_dimensions.cpp` | entregue pelo agente `testes` (D9) |

Impacto e risco:

- **Risco de fidelidade (médio, declarado).** A UI, os defaults e o efeito no documento são medidos;
  a geometria exata das linhas (início/fim), o tamanho das setas, a folga do texto, a semântica de
  `Margin` × `ClearDistance` e os enums não foram medidos. O gate `--stage audit` **não** pode tratar
  esta entrega como paridade visual pixel a pixel com o original.
- **`Add Dimensions` passa a modificar o documento** pela UI, criando camada, separação e grupo. É o
  primeiro comando de `Prepress` que cria **separação** pela UI; regressão aqui aparece em
  `Separations`, `Layers` e no contador de undo.
- **Undo parcial:** objeto, separação e metadata voltam; a camada fica (L5). Isso é uma divergência
  conhecida do "desfaz a marca inteira" medido e está coberta por teste (D9.8) em vez de escondida.
- **Texto aproximado:** altura/centralização sem métricas (L4). Os números exibidos (`100,43 mm`,
  `30,62 mm`) são corretos; a caixa do texto pode diferir da do original.
- **Metadata aditiva e opcional:** documentos antigos carregam com zero cotas; `format` e
  `DocumentMarks.version` não mudam; nenhuma migração é necessária.
- **Contrato que atravessa módulos:** `prepress → document` já é a direção de `bearer_bar`,
  `cut_mark`, `barcode` e `markset`. A ligação `ui → prepress` é nova **apenas** nos três pontos de
  D7 e exige revisão do orquestrador antes de `implementacao` (AGENTS.md §6.8), porque a LEI MÁXIMA
  exige diff restrito ao que está declarado.

## Limitações (declaradas, não bloqueantes da v1)

1. **Flyout e barra contextual não existem no ArtPlus.** O fluxo B do original abre um flyout
   (12 controles) e o fluxo A expõe a barra `<Dimensions>` (8 controles), ambos desenho nativo fora
   da árvore UIA (`CAP` §Erros e limites 5). Criar qualquer um viola a LEI MÁXIMA; a v1 usa os
   defaults medidos e o `DimensionSpec` já expõe os campos que uma UI futura consumiria.
2. **Marca "dinâmica" é estática na v1.** A cota é calculada da `Trim Box` **na criação** e não é
   reavaliada se a caixa da página mudar (sem hook medido; regeneração exige comando de edição —
   alternativa 10).
3. **`Line Style` não é aplicado.** O default medido (`No Line`) coexiste com traço desenhado; a v1
   armazena o código e desenha o traço medido (D5.6). Os 3 valores do `switch` não têm nome.
4. **Texto sem métricas.** Altura de texto aproximada por `0,7 × fontSizePt` e ausência de
   centralização horizontal por largura (D5.4). O conteúdo e a rotação estão corretos; a caixa pode
   divergir.
5. **Undo não remove a camada criada.** `Page` não tem remoção de camada e `ApplyMarkSetCommand` tem
   a mesma limitação; resolver exige API nova em `src/document` e ADR própria.
6. **Tipo/legenda da camada e aninhamento não representados.** `Layer` é plano e não tem `Type`
   (`Dimensio…`, `Legend`), então `Dynamic M...` → `Dimensions ...` não existe como hierarquia.
   Nome íntegro das camadas não lido (Em aberto 10); a v1 usa `"Dimensions"`/`"Dynamic Marks"` a
   partir do prefixo + literais medidos.
7. **Cor exata não medida.** O swatch azul da tinta não gerou valor CMYK/RGB; `Separation::Entry`
   fica com `cmykEquivalent` vazio e a cor de camada no default do modelo.
8. **Undo da marca dinâmica não medido** (Em aberto 4): rótulo interno `Add Dimensions Mark` é
   declaração de projeto; o comportamento simétrico ao fluxo A é política, não observação.
9. **Alvo sem seleção não provado** (Em aberto 5): a política "seleção → conteúdo da página" é
   declarada em D5.3 e registrada em A5; não é afirmação sobre o original.
10. **Edição do valor não implementada** (Em aberto 1): nenhum caminho de edição medido; nenhum
    setter muta o documento depois da criação.
11. **Grade, `Expand`, `No Tags`, `None`, `Trim Box` alternativo e variantes de `Arrows`/`Decimals`/
    `Remove trailing zeros`/`Margins & Positioning`** permanecem sem comportamento medido
    (Em aberto 3); os campos existem no spec, inertes.
12. **Defaults `hardcoded` × perfil** (Em aberto 6): `DimensionSpec::defaults()` é constante do
    código; não lê `BoxProperties`, perfil de importação nem preferência. Medido em um único
    documento (`test_text.pdf`, `ISO Coated v2 300% (ECI)`).
13. **PDF+ não escrito** (Em aberto 9): `Esko_DimensionObject`, `format`, `dimension.bounds`,
    `LastModified`, `Source` não são emitidos; a persistência da v1 é `metadata.Dimensions`.
14. **Painel `Marks` não lista a cota.** `MarksSection::refresh` recebe `CutMarkManager` e
    `BearerBarManager` (`ArtProPanels.cpp:497`); incluir `DimensionManager` mudaria a assinatura do
    painel — além da ligação mínima autorizada em D7. A marca existe no documento e na metadata
    (`name = "Dimensions Mark N"`), mas não na lista; fica para autorização do orquestrador.
15. **`DimensionsModule` não é registrado** como módulo: o ArtPlus não tem registro de módulos; o
    manager é instanciado pelo dono da UI, como os demais managers.

## Ambiguidades registradas (não decididas em silêncio)

| # | Ambiguidade (spec) | Efeito nesta ADR |
|---|---|---|
| A1 | Em aberto 1 — edição do valor medido | D6 não implementa edição; nenhum setter pós-criação |
| A2 | Em aberto 2 — ramos de `GetResult` / grade | D1/D5 implementam só `bottom`+`right`; grade fora |
| A3 | Em aberto 3 — `Arrows`, `Line Style`, `Decimals`, zeros, margens, `Expand`, `No Tags`, `None`, `Trim Box` | defaults medidos + campos no spec; nenhum variado por UI; `lineStyle` não aplicado (D5.6) |
| A4 | Em aberto 4 — undo da marca dinâmica | D6 aplica a mesma regra por simetria; rótulo `Add Dimensions Mark` declarado (L8) |
| A5 | Em aberto 5 — alvo sem seleção | D5.3 fixa seleção → conteúdo da página → `InvalidGeometry`; política declarada, não observada |
| A6 | Em aberto 6 — defaults hardcoded × perfil | `DimensionSpec::defaults()` constante (L12) |
| A7 | Em aberto 7 — valores numéricos dos enums | `lineStyle` opaco; `ArrowHead`/`BoxOrigin` só com o valor medido; validação rejeita o resto |
| A8 | Em aberto 8 — fator de conversão | 72/25,4 (definição de ponto PDF); `DAT_…` não resolvido (D5.1) |
| A9 | Em aberto 9 — artefato salvo | nenhuma chave PDF+ escrita; persistência em `metadata.Dimensions` (D8) |
| A10 | Em aberto 10 — nomes truncados em `Layers` | nomes `"Dimensions"`/`"Dynamic Marks"` declarados (D3/L6) |
| A11 | Em aberto 11 — `NDLModelLocal` | defaults e decisão de camada movidos para `DimensionManager`; a camada do original não é modelada |

Se qualquer ambiguidade for resolvida com evidência contrária, o delta fica restrito a
`src/prepress/dimensions.*` (geometria/formatação/nomes) e aos textos literais de `message`. O
contrato do manager (D4), a chave `metadata.Dimensions` (D8) e os três pontos de UI (D7) não mudam.

## Estado

aprovado (arquitetura, 2026-12-01)

Feature: **F-020**.

---

_(Gate da etapa: `python scripts/gate.py --feature F-020 --stage adr` — saída e exit code colados no
handoff do agente `arquitetura`.)_
