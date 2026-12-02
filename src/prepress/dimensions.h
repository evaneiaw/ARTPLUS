#pragma once

// F-020 — Dimensions (`Prepress > Add Dimensions` / `Marks > + > Add Dimensions Mark`).
// ADR-020-dimensions.md (D1–D9). Backend de cotas de produção como objeto de
// documento. A v1 cobre:
//   - Fluxo A: cota sobre a caixa medida (seleção > conteúdo da página), criada
//     direto, sem diálogo, com os defaults medidos (CAP-20261201-08 passos 4–11);
//   - Fluxo B: marca da página pela page box (default TrimBox, medido), mesma
//     geometria e mesmo motor (CAP passos 13–14).
// Sem `ObjectType` novo: a representação é um GroupObject com um PathObject
// (linhas de cota, linhas de extensão e chevrons) + um TextObject por rótulo; a
// identidade semântica vive em metadata.Dimensions.items[] (D8).
//
// Evidência: GHIDRA-DocumentDimensions-0x18000b630 (GetResult: 1 grupo, textos,
// linhas, setas), -0x18000b3c0 (GetDistanceString), -0x18000af10
// (AddDimensionArrow), -0x18000d3d0 (SetDimension), -0x18000d560
// (SetRepresentationRectangle), -0x18000d5f0 (SetSeparationName),
// -0x180011840/-0x180016bf0 (leitor/escritor de `dimension.bounds`),
// CAP-20261201-08 (menus, defaults, undo único, tinta `Dimensions and text`).

#include "../document/document_model.h"
#include "../document/undo.h"

#include <QJsonObject>
#include <QJsonValue>
#include <QLocale>
#include <QLineF>
#include <QPointF>
#include <QPolygonF>
#include <QRectF>
#include <QString>
#include <QVector>

#include <optional>

namespace ArtPlus {

// D1 — unidades reconhecidas pelo leitor medido (mm/cm/in/pt).
enum class DimensionUnit { Millimeter, Centimeter, Inch, Point };

// D1 — único pictograma medido no flyout (`←→`, setas para fora).
enum class DimensionArrowHead { Outward };

// D1 — referência medida do seletor "ponto no centro-baixo".
enum class DimensionBoxOrigin { CenterBottom };

// D4 — erro fechado. Só contém casos com evidência; "alvo inválido" NÃO é erro
// de enum: criação sem alvo devolve ObjectId 0 com InvalidGeometry/InvalidPage.
enum class DimensionError {
    None,
    InvalidPage,          // PageId inexistente/sem página
    InvalidGeometry,      // caixa vazia/invertida, lado nenhum marcado, valores negativos
    UnsupportedUnit,      // fora de mm/cm/in/pt (exceção medida "Unsupported Unit")
    UnsupportedFont,      // família vazia (exceção medida "Unsupported Font")
    UnsupportedArrowHead, // fora de Outward ("Unsupported Arrowhead Style")
    NonMatchingType,      // metadata de outro tipo (leitor: "Non-matching type")
    NonMatchingGroup,     // metadata aponta grupo inexistente (leitor: "Non-matching group")
    MissingUndoStack      // pré-condição interna do ArtPlus: sem pilha não se muta o
                          // Document (não existe no original; nenhuma mensagem emitida)
};

// D4 — parâmetros da cota. Unidades de entrada em mm (sufixo `Mm`); a borda
// converte para pt do documento com 72/25,4 (D5.1).
struct DimensionSpec {
    // R1.4 — presença de cota por lado (default medido: largura abaixo, altura à direita).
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
    int lineStyle = 0;                    // TODO(F-020): "No Line"; 3 variantes sem nome
    double lineWidthMm = 0.35;            // medido
    DimensionArrowHead arrowHead = DimensionArrowHead::Outward;      // medido
    DimensionBoxOrigin boxOrigin = DimensionBoxOrigin::CenterBottom; // medido (pictograma)

    // R3 — fonte (Arial Regular 14,00 pt) e tinta.
    QString fontFamily = QStringLiteral("Arial");
    double fontSizePt = 14.0;
    QString separationName = QStringLiteral("Dimensions and text");
    // TODO(F-020): rotação do grupo não medida além de 0,00° (Em aberto 3).
    // Armazenada; não aplicada na v1 (campo inerte, como `lineStyle`).
    double rotationDeg = 0.0;

    static DimensionSpec defaults(); // == os valores acima, num único lugar

    // Apenas comparação de campos (usada por round-trip de metadata e testes).
    bool operator==(const DimensionSpec& other) const;
    bool operator!=(const DimensionSpec& other) const { return !(*this == other); }
};

struct DimensionLabel {
    QString text;              // já formatado: "100,43 mm"
    QPointF anchorPt;          // em pt, coordenadas do documento
    double rotationDeg = 0.0;  // 90 no rótulo de altura
};

// Geometria pura (sem Document), em pontos do documento.
struct DimensionGeometry {
    DimensionError error = DimensionError::None;
    QString message;                  // só literal medido; vazio quando não medido
    QRectF targetPt;                  // caixa medida (conteúdo ou page box)
    QRectF boundsPt;                  // caixa de representação (medida + margens marcadas)
    QVector<QLineF> dimensionLines;   // uma por lado marcado
    QVector<QLineF> extensionLines;   // duas por lado marcado
    QVector<QPolygonF> arrowHeads;    // chevrons de Outward
    QVector<DimensionLabel> labels;   // largura (lados horizontais) e altura (verticais)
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
    ObjectId groupId = 0;          // 0 = nada criado
    DimensionError error = DimensionError::None;
    QString message;               // literal medido (D4) ou vazio
    bool ok() const { return groupId != 0 && error == DimensionError::None; }
};

class DimensionMark {
public:
    DimensionMark() = default;
    explicit DimensionMark(const DimensionSpec& spec);
    const DimensionSpec& spec() const;
    void setSpecOnly(const DimensionSpec& spec); // só grava; NÃO toca o Document

    ObjectId objectId() const;   // grupo no documento; 0 = nunca aplicada
    QString  displayName() const; // "Dimensions Mark N" (fluxo B); vazio no fluxo A

    // D8 — a marca precisa saber a caixa de referência para reemitir a cota e
    // distinguir fluxo A de fluxo B. Getters de leitura (não mutam o Document).
    bool isPageMark() const { return m_pageMark; }
    PageBoxType referenceBox() const { return m_referenceBox; }
    const QVector<LayerId>& layerIds() const { return m_layerIds; }
    QRectF boundsMm() const { return m_boundsMm; }

    QJsonObject toMetadata() const;
    static std::optional<DimensionMark> fromMetadata(const QJsonObject& json, const Document& doc);

private:
    friend class DimensionManager;
    friend class DimensionCreateCommand;
    DimensionSpec m_spec = DimensionSpec::defaults();
    ObjectId      m_groupId = 0;
    QString       m_displayName;
    QRectF        m_boundsMm;                     // dimension.bounds persistido
    bool          m_pageMark = false;
    // D8 exige `referenceBox`/`layerIds` na metadata; são estado da marca e por
    // isso vivem aqui (D4 não lista estes dois membros — ver relatório).
    PageBoxType   m_referenceBox = PageBoxType::TrimBox;
    QVector<LayerId> m_layerIds;
};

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
    friend class DimensionCreateCommand;
    // Fim de undo/redo: mantém `m_marks` coerente com o documento (mesmo padrão
    // de CutMarkManager::onMarkRestored / BearerBarManager::onMarkRestored).
    void onDimensionRestored(ObjectId groupId, const DimensionMark& mark, bool present);

    QRectF measureTarget(PageId page) const;   // seleção > conteúdo; vazio ⇒ InvalidGeometry

    Document*  m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    QVector<DimensionMark> m_marks;
};

} // namespace ArtPlus
