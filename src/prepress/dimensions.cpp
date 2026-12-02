#include "dimensions.h"

#include <QJsonArray>
#include <QSet>
#include <QTransform>

namespace ArtPlus {

namespace {

// D5.1 — 72/25,4 é a definição de ponto PDF (não é inferência do binário):
// o fator DAT_18001e530/DAT_18001e540 não foi resolvido (Em aberto 8).
// Conversão local pelo mesmo motivo de barcode.cpp/bearer_bar.cpp: o alvo de
// teste do módulo não precisa arrastar marks.cpp.
constexpr double kPointsPerMm = 72.0 / 25.4;

double mmToPoints(double mm) { return mm * kPointsPerMm; }
double pointsToMm(double pt) { return pt / kPointsPerMm; }

// D5.4 — altura de texto aproximada por 0,7 x corpo (QFontMetrics é proibido
// em D2; centralização horizontal por largura não é expressável em TextObject).
constexpr double kTextHeightFactor = 0.7;

// D5.7 — chevron de Outward: construção geométrica DECLARADA (o tamanho da
// seta não foi decodificado do binário).
constexpr double kArrowLengthFactor = 6.0;
constexpr double kArrowOpeningFactor = 2.0;

// D3 — nomes de camada a partir do prefixo medido + literais da triagem
// (`Dimension...`, `Dynamic M...`; nome íntegro não lido, Em aberto 10).
const char kContentLayerName[] = "Dimensions";
const char kPageMarkParentLayerName[] = "Dynamic Marks";

QString boxTypeName(PageBoxType type) {
    switch (type) {
        case PageBoxType::MediaBox: return QStringLiteral("MediaBox");
        case PageBoxType::CropBox:  return QStringLiteral("CropBox");
        case PageBoxType::BleedBox: return QStringLiteral("BleedBox");
        case PageBoxType::TrimBox:  return QStringLiteral("TrimBox");
        case PageBoxType::ArtBox:   return QStringLiteral("ArtBox");
    }
    return QStringLiteral("TrimBox");
}

bool boxTypeFromName(const QString& name, PageBoxType& out) {
    if (name == QStringLiteral("MediaBox")) { out = PageBoxType::MediaBox; return true; }
    if (name == QStringLiteral("CropBox"))  { out = PageBoxType::CropBox;  return true; }
    if (name == QStringLiteral("BleedBox")) { out = PageBoxType::BleedBox; return true; }
    if (name == QStringLiteral("TrimBox"))  { out = PageBoxType::TrimBox;  return true; }
    if (name == QStringLiteral("ArtBox"))   { out = PageBoxType::ArtBox;   return true; }
    return false;
}

QRectF pageBoxRect(const PageBoxes& boxes, PageBoxType type) {
    switch (type) {
        case PageBoxType::MediaBox: return boxes.mediaBox;
        case PageBoxType::CropBox:  return boxes.cropBox;
        case PageBoxType::BleedBox: return boxes.bleedBox;
        case PageBoxType::TrimBox:  return boxes.trimBox;
        case PageBoxType::ArtBox:   return boxes.artBox;
    }
    return boxes.trimBox;
}

bool unitFromName(const QString& name, DimensionUnit& out) {
    if (name == QStringLiteral("mm")) { out = DimensionUnit::Millimeter; return true; }
    if (name == QStringLiteral("cm")) { out = DimensionUnit::Centimeter; return true; }
    if (name == QStringLiteral("in")) { out = DimensionUnit::Inch;       return true; }
    if (name == QStringLiteral("pt")) { out = DimensionUnit::Point;      return true; }
    return false;
}

QString arrowHeadName(DimensionArrowHead head) {
    switch (head) {
        case DimensionArrowHead::Outward: return QStringLiteral("outward");
    }
    return QString();
}

bool arrowHeadFromName(const QString& name, DimensionArrowHead& out) {
    if (name == QStringLiteral("outward")) { out = DimensionArrowHead::Outward; return true; }
    return false;
}

QString boxOriginName(DimensionBoxOrigin origin) {
    switch (origin) {
        case DimensionBoxOrigin::CenterBottom: return QStringLiteral("centerBottom");
    }
    return QString();
}

bool boxOriginFromName(const QString& name, DimensionBoxOrigin& out) {
    if (name == QStringLiteral("centerBottom")) { out = DimensionBoxOrigin::CenterBottom; return true; }
    return false;
}

// Mistura dos dois eixos usada para decidir qual rótulo (largura/altura) um
// lado carrega: lados horizontais medem a largura, verticais a altura.
QRectF uniteOrTake(QRectF current, bool& hasValue, const QRectF& candidate) {
    if (candidate.width() <= 0.0 || candidate.height() <= 0.0) return current;
    if (!hasValue) {
        hasValue = true;
        return candidate;
    }
    return current.united(candidate);
}

// D8 — metadata.Dimensions é opcional; restaurar "antes" pode significar
// remover a chave (documento sem registro de cotas).
QJsonObject metadataWithDimensions(const Document& doc, const QJsonValue& value) {
    QJsonObject meta = doc.metadata();
    if (value.isUndefined() || value.isNull()) {
        meta.remove(QStringLiteral("Dimensions"));
    } else {
        meta[QStringLiteral("Dimensions")] = value;
    }
    return meta;
}

} // namespace

// =============================================================== DimensionSpec

DimensionSpec DimensionSpec::defaults() {
    // R3 / CAP-20261201-08: os defaults medidos vivem num único lugar.
    return DimensionSpec{};
}

bool DimensionSpec::operator==(const DimensionSpec& other) const {
    return markTop == other.markTop &&
           markBottom == other.markBottom &&
           markLeft == other.markLeft &&
           markRight == other.markRight &&
           qFuzzyCompare(marginTopMm + 1.0, other.marginTopMm + 1.0) &&
           qFuzzyCompare(marginBottomMm + 1.0, other.marginBottomMm + 1.0) &&
           qFuzzyCompare(marginLeftMm + 1.0, other.marginLeftMm + 1.0) &&
           qFuzzyCompare(marginRightMm + 1.0, other.marginRightMm + 1.0) &&
           qFuzzyCompare(clearDistanceTopMm + 1.0, other.clearDistanceTopMm + 1.0) &&
           qFuzzyCompare(clearDistanceBottomMm + 1.0, other.clearDistanceBottomMm + 1.0) &&
           qFuzzyCompare(clearDistanceLeftMm + 1.0, other.clearDistanceLeftMm + 1.0) &&
           qFuzzyCompare(clearDistanceRightMm + 1.0, other.clearDistanceRightMm + 1.0) &&
           unit == other.unit &&
           precision == other.precision &&
           removeZeros == other.removeZeros &&
           lineStyle == other.lineStyle &&
           qFuzzyCompare(lineWidthMm + 1.0, other.lineWidthMm + 1.0) &&
           arrowHead == other.arrowHead &&
           boxOrigin == other.boxOrigin &&
           fontFamily == other.fontFamily &&
           qFuzzyCompare(fontSizePt + 1.0, other.fontSizePt + 1.0) &&
           separationName == other.separationName &&
           qFuzzyCompare(rotationDeg + 1.0, other.rotationDeg + 1.0);
}

// ========================================================== DimensionFormatter

QString DimensionFormatter::unitSuffix(DimensionUnit unit) {
    switch (unit) {
        case DimensionUnit::Millimeter: return QStringLiteral("mm");
        case DimensionUnit::Centimeter: return QStringLiteral("cm");
        case DimensionUnit::Inch:       return QStringLiteral("in");
        case DimensionUnit::Point:      return QStringLiteral("pt");
    }
    return QString();
}

double DimensionFormatter::toUnit(double valueMm, DimensionUnit unit) {
    switch (unit) {
        case DimensionUnit::Millimeter: return valueMm;
        case DimensionUnit::Centimeter: return valueMm / 10.0;
        case DimensionUnit::Inch:       return valueMm / 25.4;
        case DimensionUnit::Point:      return mmToPoints(valueMm);
    }
    return valueMm;
}

QString DimensionFormatter::formatDistance(double valueMm, DimensionUnit unit, int precision,
                                           bool removeZeros, const QLocale& locale) {
    // Unidade fora do enum fechado: `DimensionBuilder::validate` já devolve
    // UnsupportedUnit; aqui não há texto formatado possível.
    const QString suffix = unitSuffix(unit);
    if (suffix.isEmpty()) return QString();
    if (precision < 0) return QString();

    // D5.5 / R2.6 (F-020.md:153) — `[valor] [unidade]` SEM separador de milhar.
    // `QLocale::toString(double, 'f', precision)` insere o separador de grupo do
    // locale (pt_BR ⇒ "1.234,50"); `OmitGroupSeparator` é a opção de SAÍDA que
    // desliga só o separador de milhar (`RejectGroupSeparator` é de entrada,
    // usada por toDouble), preservando separador decimal e precisão.
    QLocale numberLocale(locale);
    numberLocale.setNumberOptions(locale.numberOptions() | QLocale::OmitGroupSeparator);

    QString number = numberLocale.toString(toUnit(valueMm, unit), 'f', precision);
    if (number.isEmpty()) return QString();

    if (removeZeros && precision > 0) {
        // Piso `mindecimals:0` (R2.4): remove zeros à direita e o separador
        // sobrando, sem chegar a negativo.
        const QString decimal = numberLocale.decimalPoint();
        while (number.endsWith(QLatin1Char('0'))) number.chop(1);
        if (number.endsWith(decimal)) number.chop(1);
    }

    // R2.6 — valor, um espaço, unidade; sem separador de milhar.
    return number + QLatin1Char(' ') + suffix;
}

// ============================================================ DimensionBuilder

DimensionError DimensionBuilder::validate(const DimensionSpec& spec, QString* message) {
    const auto fail = [message](DimensionError error, const QString& text) {
        if (message) *message = text;
        return error;
    };
    if (message) message->clear();

    // D4 — mensagem só com literal medido; InvalidGeometry/InvalidPage ficam vazias.
    switch (spec.unit) {
        case DimensionUnit::Millimeter:
        case DimensionUnit::Centimeter:
        case DimensionUnit::Inch:
        case DimensionUnit::Point:
            break;
        default:
            return fail(DimensionError::UnsupportedUnit, QStringLiteral("Unsupported Unit"));
    }
    switch (spec.arrowHead) {
        case DimensionArrowHead::Outward:
            break;
        default:
            return fail(DimensionError::UnsupportedArrowHead,
                        QStringLiteral("Unsupported Arrowhead Style"));
    }
    // A7 — `BoxOrigin` só tem o pictograma medido; os demais valores não têm
    // erro dedicado no original (não inventamos literal).
    switch (spec.boxOrigin) {
        case DimensionBoxOrigin::CenterBottom:
            break;
        default:
            return fail(DimensionError::InvalidGeometry, QString());
    }

    if (spec.fontFamily.trimmed().isEmpty()) {
        return fail(DimensionError::UnsupportedFont, QStringLiteral("Unsupported Font"));
    }

    if (!(spec.markTop || spec.markBottom || spec.markLeft || spec.markRight)) {
        return fail(DimensionError::InvalidGeometry, QString());
    }
    if (spec.precision < 0) return fail(DimensionError::InvalidGeometry, QString());
    if (spec.fontSizePt <= 0.0) return fail(DimensionError::InvalidGeometry, QString());
    if (spec.lineWidthMm < 0.0) return fail(DimensionError::InvalidGeometry, QString());
    if (spec.marginTopMm < 0.0 || spec.marginBottomMm < 0.0 ||
        spec.marginLeftMm < 0.0 || spec.marginRightMm < 0.0) {
        return fail(DimensionError::InvalidGeometry, QString());
    }
    if (spec.clearDistanceTopMm < 0.0 || spec.clearDistanceBottomMm < 0.0 ||
        spec.clearDistanceLeftMm < 0.0 || spec.clearDistanceRightMm < 0.0) {
        return fail(DimensionError::InvalidGeometry, QString());
    }
    // Sem nome de tinta não há `Color::spot` válida (decisão do ArtPlus; o
    // original não tem literal medido para esse caminho — mensagem vazia).
    if (spec.separationName.trimmed().isEmpty()) {
        return fail(DimensionError::InvalidGeometry, QString());
    }

    return DimensionError::None;
}

DimensionGeometry DimensionBuilder::build(const DimensionSpec& spec, const QRectF& targetPt) {
    DimensionGeometry geometry;
    geometry.error = validate(spec, &geometry.message);
    if (!geometry.ok()) return geometry;

    geometry.targetPt = targetPt.normalized();
    if (geometry.targetPt.width() <= 0.0 || geometry.targetPt.height() <= 0.0) {
        geometry.error = DimensionError::InvalidGeometry;
        geometry.message.clear();
        return geometry;
    }

    const QRectF t = geometry.targetPt;
    // TODO(F-020): `lineStyle` é código opaco e não altera o desenho na v1
    // (D5.6 — o default medido "No Line" coexiste com traço visível).
    const double lineWidthPt = mmToPoints(spec.lineWidthMm);
    const double arrowLengthPt = kArrowLengthFactor * lineWidthPt;
    const double arrowOpeningPt = kArrowOpeningFactor * lineWidthPt;
    // Rótulos no locale default da aplicação (= locale do sistema); testes
    // podem fixar QLocale::setDefault.
    const QLocale labelLocale;

    // Caixa de representação: medida + margem dos lados marcados (D9.3). Os
    // rótulos ficam fora dela — o retângulo de representação do original
    // (SetRepresentationRectangle) guarda a cota, não as anotações.
    QRectF bounds = t;

    // Seta `Outward`: chevron com o bico na ponta da linha, aberto para dentro.
    const auto addChevron = [&](const QPointF& tip, const QPointF& outwardDir) {
        const QPointF perp(-outwardDir.y(), outwardDir.x());
        const QPointF base1 = tip - outwardDir * arrowLengthPt + perp * (arrowOpeningPt / 2.0);
        const QPointF base2 = tip - outwardDir * arrowLengthPt - perp * (arrowOpeningPt / 2.0);
        QPolygonF chevron;
        chevron << base1 << tip << base2;
        geometry.arrowHeads.append(chevron);
    };

    const auto addHorizontal = [&](bool above) {
        const double marginPt = mmToPoints(above ? spec.marginTopMm : spec.marginBottomMm);
        const double clearMm = above ? spec.clearDistanceTopMm : spec.clearDistanceBottomMm;
        const double y = above ? (t.top() - marginPt) : (t.bottom() + marginPt);

        geometry.dimensionLines.append(QLineF(t.left(), y, t.right(), y));
        geometry.extensionLines.append(QLineF(t.left(), t.top(), t.left(), y));
        geometry.extensionLines.append(QLineF(t.right(), t.bottom(), t.right(), y));
        addChevron(QPointF(t.left(), y), QPointF(-1.0, 0.0));
        addChevron(QPointF(t.right(), y), QPointF(1.0, 0.0));

        const double offsetPt = mmToPoints(clearMm) + kTextHeightFactor * spec.fontSizePt;
        DimensionLabel label;
        label.text = DimensionFormatter::formatDistance(pointsToMm(t.width()), spec.unit,
                                                        spec.precision, spec.removeZeros,
                                                        labelLocale);
        label.anchorPt = QPointF((t.left() + t.right()) / 2.0,
                                 above ? (y - offsetPt) : (y + offsetPt));
        label.rotationDeg = 0.0;
        geometry.labels.append(label);

        if (above) bounds.setTop(y);
        else bounds.setBottom(y);
    };

    const auto addVertical = [&](bool leftSide) {
        const double marginPt = mmToPoints(leftSide ? spec.marginLeftMm : spec.marginRightMm);
        const double clearMm = leftSide ? spec.clearDistanceLeftMm : spec.clearDistanceRightMm;
        const double x = leftSide ? (t.left() - marginPt) : (t.right() + marginPt);

        geometry.dimensionLines.append(QLineF(x, t.top(), x, t.bottom()));
        geometry.extensionLines.append(QLineF(t.left(), t.top(), x, t.top()));
        geometry.extensionLines.append(QLineF(t.right(), t.bottom(), x, t.bottom()));
        addChevron(QPointF(x, t.top()), QPointF(0.0, -1.0));
        addChevron(QPointF(x, t.bottom()), QPointF(0.0, 1.0));

        const double offsetPt = mmToPoints(clearMm) + kTextHeightFactor * spec.fontSizePt;
        DimensionLabel label;
        label.text = DimensionFormatter::formatDistance(pointsToMm(t.height()), spec.unit,
                                                        spec.precision, spec.removeZeros,
                                                        labelLocale);
        label.anchorPt = QPointF(leftSide ? (x - offsetPt) : (x + offsetPt),
                                 (t.top() + t.bottom()) / 2.0);
        label.rotationDeg = 90.0; // medido: texto de altura girado 90° (CAP passo 7)
        geometry.labels.append(label);

        if (leftSide) bounds.setLeft(x);
        else bounds.setRight(x);
    };

    // A ordem bottom→right é a única combinação medida (D1/A2); top/left usam a
    // mesma construção espelhada, declarada como extensão não medida.
    if (spec.markBottom) addHorizontal(false);
    if (spec.markRight) addVertical(false);
    if (spec.markTop) addHorizontal(true);
    if (spec.markLeft) addVertical(true);

    if (geometry.dimensionLines.isEmpty()) {
        geometry.error = DimensionError::InvalidGeometry;
        geometry.message.clear();
        return geometry;
    }

    geometry.boundsPt = bounds.normalized();
    return geometry;
}

// =============================================================== DimensionMark

DimensionMark::DimensionMark(const DimensionSpec& spec) : m_spec(spec) {}

const DimensionSpec& DimensionMark::spec() const { return m_spec; }

void DimensionMark::setSpecOnly(const DimensionSpec& spec) { m_spec = spec; }

ObjectId DimensionMark::objectId() const { return m_groupId; }

QString DimensionMark::displayName() const { return m_displayName; }

QJsonObject DimensionMark::toMetadata() const {
    QJsonObject item;
    item["groupId"] = static_cast<int>(m_groupId);
    item["kind"] = m_pageMark ? QStringLiteral("pageMark") : QStringLiteral("content");
    item["pageMark"] = m_pageMark;
    item["name"] = m_displayName;
    item["referenceBox"] = m_pageMark ? QJsonValue(boxTypeName(m_referenceBox))
                                      : QJsonValue(QJsonValue::Null);

    // `dimension.bounds` medido (0x180011840/0x180016bf0) equivale ao retângulo
    // da cota em mm; as linhas são recomputadas pelo builder (R7.4).
    QJsonObject boundsMm;
    boundsMm["x"] = m_boundsMm.x();
    boundsMm["y"] = m_boundsMm.y();
    boundsMm["w"] = m_boundsMm.width();
    boundsMm["h"] = m_boundsMm.height();
    item["boundsMm"] = boundsMm;

    QJsonObject sides;
    sides["top"] = m_spec.markTop;
    sides["bottom"] = m_spec.markBottom;
    sides["left"] = m_spec.markLeft;
    sides["right"] = m_spec.markRight;
    item["sides"] = sides;

    QJsonObject marginMm;
    marginMm["top"] = m_spec.marginTopMm;
    marginMm["bottom"] = m_spec.marginBottomMm;
    marginMm["left"] = m_spec.marginLeftMm;
    marginMm["right"] = m_spec.marginRightMm;
    item["marginMm"] = marginMm;

    QJsonObject clearDistanceMm;
    clearDistanceMm["top"] = m_spec.clearDistanceTopMm;
    clearDistanceMm["bottom"] = m_spec.clearDistanceBottomMm;
    clearDistanceMm["left"] = m_spec.clearDistanceLeftMm;
    clearDistanceMm["right"] = m_spec.clearDistanceRightMm;
    item["clearDistanceMm"] = clearDistanceMm;

    const QString unit = DimensionFormatter::unitSuffix(m_spec.unit);
    item["unit"] = unit.isEmpty() ? QJsonValue(QJsonValue::Null) : QJsonValue(unit);
    item["precision"] = m_spec.precision;
    item["removeZeros"] = m_spec.removeZeros;
    item["lineStyle"] = m_spec.lineStyle;
    item["lineWidthMm"] = m_spec.lineWidthMm;
    item["arrowHead"] = arrowHeadName(m_spec.arrowHead);
    item["boxOrigin"] = boxOriginName(m_spec.boxOrigin);
    item["fontFamily"] = m_spec.fontFamily;
    item["fontSizePt"] = m_spec.fontSizePt;
    item["separationName"] = m_spec.separationName;

    QJsonArray layerIds;
    for (LayerId layerId : m_layerIds) layerIds.append(static_cast<int>(layerId));
    item["layerIds"] = layerIds;

    return item;
}

std::optional<DimensionMark> DimensionMark::fromMetadata(const QJsonObject& json,
                                                        const Document& doc) {
    const ObjectId groupId = static_cast<ObjectId>(json.value(QStringLiteral("groupId")).toInt(0));
    // D8 — grupo inexistente/tipo divergente: item descartado. O erro
    // (NonMatchingGroup/NonMatchingType) é a classificação do leitor medido.
    if (groupId == 0) return std::nullopt;
    auto object = doc.object(groupId);
    if (!object) return std::nullopt;
    if (object->type() != ObjectType::Group) return std::nullopt;

    DimensionSpec spec = DimensionSpec::defaults();

    const QJsonObject sides = json.value(QStringLiteral("sides")).toObject();
    if (!sides.isEmpty()) {
        spec.markTop = sides.value(QStringLiteral("top")).toBool(spec.markTop);
        spec.markBottom = sides.value(QStringLiteral("bottom")).toBool(spec.markBottom);
        spec.markLeft = sides.value(QStringLiteral("left")).toBool(spec.markLeft);
        spec.markRight = sides.value(QStringLiteral("right")).toBool(spec.markRight);
    }

    const QJsonObject marginMm = json.value(QStringLiteral("marginMm")).toObject();
    spec.marginTopMm = marginMm.value(QStringLiteral("top")).toDouble(spec.marginTopMm);
    spec.marginBottomMm = marginMm.value(QStringLiteral("bottom")).toDouble(spec.marginBottomMm);
    spec.marginLeftMm = marginMm.value(QStringLiteral("left")).toDouble(spec.marginLeftMm);
    spec.marginRightMm = marginMm.value(QStringLiteral("right")).toDouble(spec.marginRightMm);

    const QJsonObject clearDistanceMm = json.value(QStringLiteral("clearDistanceMm")).toObject();
    spec.clearDistanceTopMm =
        clearDistanceMm.value(QStringLiteral("top")).toDouble(spec.clearDistanceTopMm);
    spec.clearDistanceBottomMm =
        clearDistanceMm.value(QStringLiteral("bottom")).toDouble(spec.clearDistanceBottomMm);
    spec.clearDistanceLeftMm =
        clearDistanceMm.value(QStringLiteral("left")).toDouble(spec.clearDistanceLeftMm);
    spec.clearDistanceRightMm =
        clearDistanceMm.value(QStringLiteral("right")).toDouble(spec.clearDistanceRightMm);

    DimensionUnit unit = spec.unit;
    if (unitFromName(json.value(QStringLiteral("unit")).toString(), unit)) spec.unit = unit;
    spec.precision = json.value(QStringLiteral("precision")).toInt(spec.precision);
    spec.removeZeros = json.value(QStringLiteral("removeZeros")).toBool(spec.removeZeros);
    spec.lineStyle = json.value(QStringLiteral("lineStyle")).toInt(spec.lineStyle);
    spec.lineWidthMm = json.value(QStringLiteral("lineWidthMm")).toDouble(spec.lineWidthMm);

    DimensionArrowHead arrowHead = spec.arrowHead;
    if (arrowHeadFromName(json.value(QStringLiteral("arrowHead")).toString(), arrowHead)) {
        spec.arrowHead = arrowHead;
    }
    DimensionBoxOrigin boxOrigin = spec.boxOrigin;
    if (boxOriginFromName(json.value(QStringLiteral("boxOrigin")).toString(), boxOrigin)) {
        spec.boxOrigin = boxOrigin;
    }

    if (json.contains(QStringLiteral("fontFamily"))) {
        spec.fontFamily = json.value(QStringLiteral("fontFamily")).toString(spec.fontFamily);
    }
    spec.fontSizePt = json.value(QStringLiteral("fontSizePt")).toDouble(spec.fontSizePt);
    if (json.contains(QStringLiteral("separationName"))) {
        spec.separationName =
            json.value(QStringLiteral("separationName")).toString(spec.separationName);
    }

    DimensionMark mark(spec);
    mark.m_groupId = groupId;
    mark.m_pageMark = json.value(QStringLiteral("pageMark")).toBool(false);
    mark.m_displayName = json.value(QStringLiteral("name")).toString();
    PageBoxType referenceBox = mark.m_referenceBox;
    if (boxTypeFromName(json.value(QStringLiteral("referenceBox")).toString(), referenceBox)) {
        mark.m_referenceBox = referenceBox;
    }

    const QJsonObject boundsMm = json.value(QStringLiteral("boundsMm")).toObject();
    mark.m_boundsMm = QRectF(boundsMm.value(QStringLiteral("x")).toDouble(),
                             boundsMm.value(QStringLiteral("y")).toDouble(),
                             boundsMm.value(QStringLiteral("w")).toDouble(),
                             boundsMm.value(QStringLiteral("h")).toDouble());

    const QJsonArray layerIds = json.value(QStringLiteral("layerIds")).toArray();
    for (const auto& entry : layerIds) {
        mark.m_layerIds.append(static_cast<LayerId>(entry.toInt(0)));
    }

    return mark;
}

// ======================================================= DimensionCreateCommand

// D6 — uma única ação por criação. COMPÕE um CreateObjectsCommand (semântica
// de ids e z-order já usada pelo projeto) e acrescenta o que ele não restaura:
// separações e metadata.Dimensions. A camada criada permanece após o undo
// (limitação L5: `Page` não expõe remoção de camada).
class DimensionCreateCommand : public Command {
public:
    DimensionCreateCommand(std::vector<std::pair<ObjectId, std::shared_ptr<DocumentObject>>> snapshots,
                           std::vector<std::pair<ObjectId, LayerId>> layerPerObject,
                           std::vector<Separation::Entry> beforeSeparations,
                           std::vector<Separation::Entry> afterSeparations,
                           QJsonValue beforeMetadata,
                           QJsonValue afterMetadata,
                           DimensionManager* manager,
                           ObjectId groupId,
                           DimensionMark mark,
                           const QString& description)
        : m_create(std::move(snapshots), std::move(layerPerObject), description),
          m_beforeSeparations(std::move(beforeSeparations)),
          m_afterSeparations(std::move(afterSeparations)),
          m_beforeMetadata(std::move(beforeMetadata)),
          m_afterMetadata(std::move(afterMetadata)),
          m_manager(manager),
          m_groupId(groupId),
          m_mark(std::move(mark)),
          m_description(description) {}

    QString description() const override { return m_description; }

    void undo(Document& doc) const override {
        m_create.undo(doc);
        doc.setSeparationInfo(m_beforeSeparations);
        doc.setMetadata(metadataWithDimensions(doc, m_beforeMetadata));
        if (m_manager) m_manager->onDimensionRestored(m_groupId, m_mark, false);
    }

    void redo(Document& doc) const override {
        m_create.redo(doc);
        doc.setSeparationInfo(m_afterSeparations);
        doc.setMetadata(metadataWithDimensions(doc, m_afterMetadata));
        if (m_manager) m_manager->onDimensionRestored(m_groupId, m_mark, true);
    }

private:
    CreateObjectsCommand m_create;
    std::vector<Separation::Entry> m_beforeSeparations;
    std::vector<Separation::Entry> m_afterSeparations;
    QJsonValue m_beforeMetadata;
    QJsonValue m_afterMetadata;
    DimensionManager* m_manager = nullptr; // precisa sobreviver ao comando (como BearerBarEditCommand)
    ObjectId m_groupId = 0;
    DimensionMark m_mark;
    QString m_description;
};

// ============================================================ DimensionManager

DimensionManager::DimensionManager(Document& document) : m_document(&document) {}

void DimensionManager::setUndoStack(UndoStack* stack) { m_undoStack = stack; }

namespace {

// D3 — a cota é um GroupObject (sem ObjectType novo) com um PathObject
// (cotas/extensões/setas) e um TextObject por rótulo, na camada da cota.
ObjectId createRepresentation(Document& doc,
                              LayerId layerId,
                              const DimensionSpec& spec,
                              const DimensionGeometry& geometry) {
    auto layer = doc.layer(layerId);
    if (!layer) return 0;

    auto group = std::make_shared<GroupObject>();
    // R1.5 — o grupo recebe o nome do estilo `Default.Dimensions and text`; o
    // prefixo `Default.` é o caminho do perfil, não o nome do objeto.
    group->setName(spec.separationName);
    group->setLayerId(layerId);

    const Color ink = Color::spot(spec.separationName);

    auto path = std::make_shared<PathObject>();
    path->setLayerId(layerId);
    for (const QLineF& line : geometry.dimensionLines) {
        path->addMove(line.p1());
        path->addLine(line.p2());
    }
    for (const QLineF& line : geometry.extensionLines) {
        path->addMove(line.p1());
        path->addLine(line.p2());
    }
    for (const QPolygonF& chevron : geometry.arrowHeads) {
        if (chevron.isEmpty()) continue;
        path->addMove(chevron.first());
        for (int i = 1; i < chevron.size(); ++i) path->addLine(chevron.at(i));
    }
    FillStroke stroke;
    stroke.stroke = ink;
    stroke.fill = Color(); // None: a cota não tem preenchimento (D3)
    stroke.strokeWidth = static_cast<float>(mmToPoints(spec.lineWidthMm));
    path->fillStroke() = stroke;

    doc.addObject(group);
    group->setParentId(0);
    layer->addObject(group->id());

    doc.addObject(path);
    path->setParentId(group->id());
    group->addChild(path->id());
    layer->addObject(path->id());

    for (const DimensionLabel& label : geometry.labels) {
        auto text = std::make_shared<TextObject>();
        text->setLayerId(layerId);
        text->setText(label.text);
        text->setFontFamily(spec.fontFamily);
        text->setFontSize(static_cast<float>(spec.fontSizePt));
        text->setBold(false);
        FillStroke fill;
        fill.fill = ink;
        fill.stroke = Color(); // None
        fill.strokeWidth = 0.0f;
        text->fillStroke() = fill;

        // O rótulo de altura gira 90° (medido); a âncora é o ponto médio da
        // linha de cota deslocado para fora.
        QTransform placement;
        placement.translate(label.anchorPt.x(), label.anchorPt.y());
        if (!qFuzzyIsNull(label.rotationDeg)) placement.rotate(label.rotationDeg);
        text->setTransform(placement);

        doc.addObject(text);
        text->setParentId(group->id());
        group->addChild(text->id());
        layer->addObject(text->id());
    }

    return group->id();
}

// D3/R5 — cria a camada de cota acima da camada corrente (fim da ordem da página).
LayerId appendLayer(Document& doc, Page& page, const QString& name) {
    auto layer = std::make_shared<Layer>(name);
    doc.addLayer(layer);
    page.addLayer(layer->id());
    return layer->id();
}

// D3/R5.1 — a tinta `Dimensions and text` vira separação spot no fim da lista
// (medido: `#5` após os 4 canais CMYK). `cmykEquivalent` vazio: a cor exata do
// swatch azul não foi medida (L7).
void ensureSeparation(Document& doc, const QString& name) {
    std::vector<Separation::Entry> info = doc.separationInfo();
    for (const auto& entry : info) {
        if (entry.name == name) return;
    }
    Separation::Entry entry;
    entry.type = Separation::Type::Spot;
    entry.name = name;
    entry.tint = 1.0f;
    info.push_back(entry);
    doc.setSeparationInfo(info);
}

} // namespace

QRectF DimensionManager::measureTarget(PageId page) const {
    if (!m_document) return QRectF();
    auto pageObject = m_document->page(page);
    if (!pageObject) return QRectF();

    // D5.3 — a própria cota não se mede: exclui os grupos registrados em
    // metadata.Dimensions e os filhos deles.
    QSet<ObjectId> excluded;
    const QJsonArray items = m_document->metadata()
                                 .value(QStringLiteral("Dimensions"))
                                 .toObject()
                                 .value(QStringLiteral("items"))
                                 .toArray();
    for (const auto& entry : items) {
        const ObjectId groupId =
            static_cast<ObjectId>(entry.toObject().value(QStringLiteral("groupId")).toInt(0));
        if (groupId == 0) continue;
        excluded.insert(groupId);
        if (auto group = m_document->object(groupId)) {
            for (ObjectId child : group->children()) excluded.insert(child);
        }
    }

    QRectF result;
    bool hasValue = false;
    const auto include = [&](const std::shared_ptr<DocumentObject>& object) {
        if (!object) return;
        if (excluded.contains(object->id())) return;
        if (object->type() == ObjectType::Group) return; // GroupObject::boundingBox() é vazio
        const QRectF box = object->transform().mapRect(object->boundingBox());
        result = uniteOrTake(result, hasValue, box);
    };

    const std::vector<ObjectId> selection = m_document->selectedObjects();
    if (!selection.empty()) {
        for (ObjectId id : selection) include(m_document->object(id));
        return hasValue ? result : QRectF();
    }

    for (LayerId layerId : pageObject->layers()) {
        auto layer = m_document->layer(layerId);
        if (!layer) continue;
        for (ObjectId id : layer->objects()) include(m_document->object(id));
    }
    return hasValue ? result : QRectF();
}

DimensionResult DimensionManager::addDimensions(PageId page) {
    DimensionResult result;
    if (!m_document) return result;
    result.error = DimensionError::InvalidPage;

    auto pageObject = m_document->page(page);
    if (!pageObject) return result;

    result.error = DimensionError::MissingUndoStack;
    if (!m_undoStack) return result; // D6: sem pilha não se muta o Document

    result.error = DimensionError::InvalidGeometry;
    const QRectF target = measureTarget(page);
    if (target.isEmpty()) return result; // D5.3.3: união vazia, nada criado

    return addDimensions(page, target, DimensionSpec::defaults());
}

DimensionResult DimensionManager::addDimensions(PageId page, const QRectF& targetPt,
                                                const DimensionSpec& spec) {
    DimensionResult result;

    auto pageObject = m_document ? m_document->page(page) : nullptr;
    if (!pageObject) {
        result.error = DimensionError::InvalidPage;
        return result;
    }
    if (!m_undoStack) {
        result.error = DimensionError::MissingUndoStack;
        return result;
    }

    result.error = DimensionBuilder::validate(spec, &result.message);
    if (result.error != DimensionError::None) return result;

    const DimensionGeometry geometry = DimensionBuilder::build(spec, targetPt);
    if (!geometry.ok()) {
        result.error = geometry.error;
        result.message = geometry.message;
        return result;
    }

    const QJsonValue beforeMetadata =
        m_document->metadata().value(QStringLiteral("Dimensions"));
    const std::vector<Separation::Entry> beforeSeparations = m_document->separationInfo();

    // Fluxo A: UMA camada de cota acima da camada corrente (medido).
    const LayerId layerId = appendLayer(*m_document, *pageObject, QString::fromLatin1(kContentLayerName));
    ensureSeparation(*m_document, spec.separationName);

    const ObjectId groupId =
        createRepresentation(*m_document, layerId, spec, geometry);
    if (groupId == 0) {
        result.error = DimensionError::InvalidGeometry;
        return result;
    }

    DimensionMark mark(spec);
    mark.m_groupId = groupId;
    mark.m_boundsMm = QRectF(pointsToMm(geometry.boundsPt.x()),
                             pointsToMm(geometry.boundsPt.y()),
                             pointsToMm(geometry.boundsPt.width()),
                             pointsToMm(geometry.boundsPt.height()));
    mark.m_pageMark = false;
    mark.m_layerIds.append(layerId);
    m_marks.append(mark);

    // D8 — persistência aditiva em metadata.Dimensions (o snapshot "depois" do
    // comando precisa refletir o estado já gravado).
    saveToMetadata();

    std::vector<std::pair<ObjectId, std::shared_ptr<DocumentObject>>> snapshots;
    std::vector<std::pair<ObjectId, LayerId>> layerPerObject;
    if (auto group = m_document->object(groupId)) {
        snapshots.emplace_back(groupId, group);
        layerPerObject.emplace_back(groupId, group->layerId());
        for (ObjectId childId : group->children()) {
            if (auto child = m_document->object(childId)) {
                snapshots.emplace_back(childId, child);
                layerPerObject.emplace_back(childId, child->layerId());
            }
        }
    }

    const QJsonValue afterMetadata = m_document->metadata().value(QStringLiteral("Dimensions"));
    const std::vector<Separation::Entry> afterSeparations = m_document->separationInfo();

    m_undoStack->push(std::make_unique<DimensionCreateCommand>(
        std::move(snapshots), std::move(layerPerObject), beforeSeparations, afterSeparations,
        beforeMetadata, afterMetadata, this, groupId, mark,
        // Rótulo medido no fluxo A (`Undo Add Dimensions`).
        QStringLiteral("Add Dimensions")));

    result.groupId = groupId;
    result.error = DimensionError::None;
    result.message.clear();
    return result;
}

DimensionResult DimensionManager::addDimensionsMark(PageId page, const QString& name) {
    return addDimensionsMark(page, PageBoxType::TrimBox, name, DimensionSpec::defaults());
}

DimensionResult DimensionManager::addDimensionsMark(PageId page, PageBoxType box,
                                                   const QString& name,
                                                   const DimensionSpec& spec) {
    DimensionResult result;

    auto pageObject = m_document ? m_document->page(page) : nullptr;
    if (!pageObject) {
        result.error = DimensionError::InvalidPage;
        return result;
    }
    if (!m_undoStack) {
        result.error = DimensionError::MissingUndoStack;
        return result;
    }

    result.error = DimensionBuilder::validate(spec, &result.message);
    if (result.error != DimensionError::None) return result;

    // R4 — a marca mede a page box vigente (default TrimBox, medido).
    const QRectF target = pageBoxRect(pageObject->boxes(), box);
    const DimensionGeometry geometry = DimensionBuilder::build(spec, target);
    if (!geometry.ok()) {
        result.error = geometry.error;
        result.message = geometry.message;
        return result;
    }

    const QJsonValue beforeMetadata =
        m_document->metadata().value(QStringLiteral("Dimensions"));
    const std::vector<Separation::Entry> beforeSeparations = m_document->separationInfo();

    // Fluxo B: DUAS camadas (medido: `Dynamic M...`/`Legend` e `Dimensions ...`),
    // na ordem observada na captura.
    const LayerId parentLayerId =
        appendLayer(*m_document, *pageObject, QString::fromLatin1(kPageMarkParentLayerName));
    const LayerId layerId = appendLayer(*m_document, *pageObject, QString::fromLatin1(kContentLayerName));
    ensureSeparation(*m_document, spec.separationName);

    const ObjectId groupId = createRepresentation(*m_document, layerId, spec, geometry);
    if (groupId == 0) {
        result.error = DimensionError::InvalidGeometry;
        return result;
    }

    QString displayName = name;
    if (displayName.isEmpty()) {
        int pageMarks = 0;
        for (const auto& mark : m_marks) {
            if (mark.m_pageMark) ++pageMarks;
        }
        displayName = QStringLiteral("Dimensions Mark %1").arg(pageMarks + 1); // medido: "Dimensions Mark 1"
    }

    DimensionMark mark(spec);
    mark.m_groupId = groupId;
    mark.m_displayName = displayName;
    mark.m_boundsMm = QRectF(pointsToMm(geometry.boundsPt.x()),
                             pointsToMm(geometry.boundsPt.y()),
                             pointsToMm(geometry.boundsPt.width()),
                             pointsToMm(geometry.boundsPt.height()));
    mark.m_pageMark = true;
    mark.m_referenceBox = box;
    mark.m_layerIds.append(parentLayerId);
    mark.m_layerIds.append(layerId);
    m_marks.append(mark);

    saveToMetadata();

    std::vector<std::pair<ObjectId, std::shared_ptr<DocumentObject>>> snapshots;
    std::vector<std::pair<ObjectId, LayerId>> layerPerObject;
    if (auto group = m_document->object(groupId)) {
        snapshots.emplace_back(groupId, group);
        layerPerObject.emplace_back(groupId, group->layerId());
        for (ObjectId childId : group->children()) {
            if (auto child = m_document->object(childId)) {
                snapshots.emplace_back(childId, child);
                layerPerObject.emplace_back(childId, child->layerId());
            }
        }
    }

    const QJsonValue afterMetadata = m_document->metadata().value(QStringLiteral("Dimensions"));
    const std::vector<Separation::Entry> afterSeparations = m_document->separationInfo();

    // Undo da marca dinâmica NÃO foi medido (Em aberto 4); a v1 aplica a mesma
    // regra do fluxo A por simetria (A4) e o rótulo abaixo é declaração de projeto.
    m_undoStack->push(std::make_unique<DimensionCreateCommand>(
        std::move(snapshots), std::move(layerPerObject), beforeSeparations, afterSeparations,
        beforeMetadata, afterMetadata, this, groupId, mark,
        QStringLiteral("Add Dimensions Mark")));

    result.groupId = groupId;
    result.error = DimensionError::None;
    result.message.clear();
    return result;
}

DimensionMark* DimensionManager::find(ObjectId groupId) {
    if (!m_document || groupId == 0) return nullptr;
    auto object = m_document->object(groupId);
    if (!object || object->type() != ObjectType::Group) return nullptr;
    for (auto& mark : m_marks) {
        if (mark.objectId() == groupId) return &mark;
    }
    return nullptr;
}

const QVector<DimensionMark>& DimensionManager::marks() const { return m_marks; }

void DimensionManager::onDimensionRestored(ObjectId groupId, const DimensionMark& mark,
                                           bool present) {
    if (!present) {
        for (int i = m_marks.size() - 1; i >= 0; --i) {
            if (m_marks.at(i).objectId() == groupId) m_marks.remove(i);
        }
        return;
    }
    for (auto& existing : m_marks) {
        if (existing.objectId() == groupId) {
            existing = mark;
            return;
        }
    }
    m_marks.append(mark);
}

bool DimensionManager::loadFromMetadata() {
    m_marks.clear();
    if (!m_document) return false;

    const QJsonValue value = m_document->metadata().value(QStringLiteral("Dimensions"));
    if (value.isUndefined() || value.isNull()) return true; // documento sem a chave
    if (!value.isObject()) return false;

    const QJsonArray items = value.toObject().value(QStringLiteral("items")).toArray();
    for (const auto& entry : items) {
        auto mark = DimensionMark::fromMetadata(entry.toObject(), *m_document);
        // Item com grupo ausente ou tipo divergente é descartado (D8:
        // NonMatchingGroup / NonMatchingType); a carga continua.
        if (mark) m_marks.append(*mark);
    }
    return true;
}

bool DimensionManager::saveToMetadata() const {
    if (!m_document) return false;

    // D8 / L13 — o dicionário PDF+ `Esko_DimensionObject` (com `format`,
    // `LastModified` e `Source`) NÃO é emitido: nenhum PDF+ com cotas foi
    // inspecionado (Em aberto 9) e o serializador do ArtPlus não escreve
    // PieceInfo. O equivalente gravado aqui é `boundsMm` (o `dimension.bounds`
    // medido, em mm); as linhas são recomputadas pelo builder (R7.4).
    // TODO(F-020): escrever `Esko_DimensionObject` + `dimension.bounds` quando
    // existir um artefato salvo que prove o esquema.
    QJsonObject dimension;
    dimension["version"] = 1; // D8 — versão do esquema ArtPlus (não muda `format`)
    QJsonArray items;
    for (const auto& mark : m_marks) {
        if (mark.objectId() == 0) continue;
        items.append(mark.toMetadata());
    }
    dimension["items"] = items;

    QJsonObject meta = m_document->metadata();
    meta[QStringLiteral("Dimensions")] = dimension;
    m_document->setMetadata(meta);
    return true;
}

} // namespace ArtPlus
