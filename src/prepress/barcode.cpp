#include "barcode.h"

#include <QJsonArray>
#include <QJsonValue>

#include <algorithm>
#include <cmath>

namespace ArtPlus {

namespace {

// ADR-019 D2 permite `MarksUtils::mmToPoints` (precedente de ADR-018 D1), mas a
// conversão local evita arrastar `marks.cpp` para o alvo de teste do módulo
// (mesmo caminho adotado por bearer_bar.cpp).
constexpr double kPointsPerMm = 72.0 / 25.4;

double mmToPoints(double mm) { return mm * kPointsPerMm; }

// D3 / Em aberto 9: X/Y exatos do original não foram lidos. Origem = canto
// superior esquerdo do mediaBox com deslocamento zero (constante nomeada, não
// número de layout inventado).
constexpr double kBarcodeDefaultOffsetPt = 0.0;

// D5.5 — quiet zone padrão por simbologia (ISO/IEC 15420 e 15417). Não medida
// no original (Em aberto 5): participa apenas da validação, nunca é desenhada.
constexpr int kEan13QuietZoneMinModules = 11;
constexpr int kCode128QuietZoneMinModules = 10;

constexpr int kEan13Modules = 95;

// Espaço reservado abaixo das barras para o texto legível.
// TODO(F-019): tamanho de fonte não medido (ADR Limitações 7); a zona do texto
// é inferência declarada (fonte * 1.2 + 1 pt de folga), não observação.
constexpr double kTextGapPt = 1.0;

QString typeName(BarcodeType type) {
    switch (type) {
        case BarcodeType::Ean13:   return QStringLiteral("EAN-13");
        case BarcodeType::Code128: return QStringLiteral("Code 128");
    }
    return QString();
}

bool typeFromName(const QString& name, BarcodeType& out) {
    if (name == QStringLiteral("EAN-13")) { out = BarcodeType::Ean13; return true; }
    if (name == QStringLiteral("Code 128")) { out = BarcodeType::Code128; return true; }
    return false;
}

bool isAsciiDigit(QChar ch) {
    const ushort u = ch.unicode();
    return u >= 0x30 && u <= 0x39;
}

// Tabela Code 128 — larguras bar/space/bar/space/bar/space por valor (0..106).
// O stop (106) tem sete larguras (13 módulos). Padrão ISO/IEC 15417; só o
// Code Set B é usado nesta v1.
const char* const kCode128Widths[107] = {
    "212222", "222122", "222221", "121223", "121322", "131222", "122213",
    "122312", "132212", "221213", "221312", "231212", "112232", "122132",
    "122231", "113222", "123122", "123221", "223211", "221132", "221231",
    "213212", "223112", "312131", "311222", "321122", "321221", "312212",
    "322112", "322211", "212123", "212321", "232121", "111323", "131123",
    "131321", "112313", "132113", "132311", "211313", "231113", "231311",
    "112133", "112331", "132131", "113123", "113321", "133121", "313121",
    "211331", "231131", "213113", "213311", "213131", "311123", "311321",
    "331121", "312113", "312311", "332111", "314111", "221411", "431111",
    "111224", "111422", "121124", "121421", "141122", "141221", "112214",
    "112412", "122114", "122411", "142112", "142211", "241211", "221114",
    "413111", "241112", "134111", "111242", "121142", "121241", "114212",
    "124112", "124211", "411212", "421112", "421211", "212141", "214121",
    "412121", "111143", "111341", "131141", "114113", "114311", "411113",
    "411311", "113141", "114131", "311141", "411131", "211412", "211214",
    "211232", "2331112"
};

// EAN-13 — padrões de 7 módulos (ISO/IEC 15420).
const char* const kEan13L[10] = {
    "0001101", "0011001", "0010011", "0111101", "0100011",
    "0110001", "0101111", "0111011", "0110111", "0001011"
};
const char* const kEan13G[10] = {
    "0100111", "0110011", "0011011", "0100001", "0011101",
    "0111001", "0000101", "0010001", "0001001", "0010111"
};
const char* const kEan13R[10] = {
    "1110010", "1100110", "1101100", "1000010", "1011100",
    "1001110", "1010000", "1000100", "1001000", "1110100"
};

// Primeiro dígito → paridade dos seis dígitos da esquerda (L = ímpar, G = par).
const char* const kEan13Parity[10] = {
    "LLLLLL", "LLGLGG", "LLGGLG", "LLGGGL", "LGLLGG",
    "LGGLLG", "LGGGLL", "LGLGLG", "LGLGGL", "LGGLGL"
};

// Quantidade de módulos do símbolo (sem quiet zone), dado o tipo.
int moduleCountFor(const BarcodeSpec& spec) {
    switch (spec.type) {
        case BarcodeType::Ean13:
            return kEan13Modules;
        case BarcodeType::Code128:
            // start + N dados + check (11 cada) + stop (13)
            return 11 * (spec.code.size() + 2) + 13;
    }
    return 0;
}

int minimumQuietZoneModules(BarcodeType type) {
    switch (type) {
        case BarcodeType::Ean13:   return kEan13QuietZoneMinModules;
        case BarcodeType::Code128: return kCode128QuietZoneMinModules;
    }
    return 0;
}

void appendPattern(QVector<bool>& modules, const char* pattern) {
    for (const char* p = pattern; *p != '\0'; ++p) modules.append(*p == '1');
}

void appendWidths(QVector<bool>& modules, const char* widths) {
    bool bar = true;
    for (const char* p = widths; *p != '\0'; ++p) {
        const int count = *p - '0';
        for (int i = 0; i < count; ++i) modules.append(bar);
        bar = !bar;
    }
}

double textZoneHeightPt(const BarcodeSpec& spec) {
    const double fontSizePt = spec.humanReadableFontSizePt;
    if (fontSizePt <= 0.0) return 0.0;
    return fontSizePt * 1.2 + kTextGapPt;
}

double barAreaHeightPt(const BarcodeSpec& spec) {
    return std::max(0.0, mmToPoints(spec.heightMm) - textZoneHeightPt(spec));
}

PageId pageOfLayer(const Document& doc, LayerId layerId) {
    for (PageId pid : doc.pageOrder()) {
        auto page = doc.page(pid);
        if (!page) continue;
        for (LayerId lid : page->layers()) {
            if (lid == layerId) return pid;
        }
    }
    return 0;
}

// D3 — um único PathObject com uma subpath fechada por barra + um TextObject.
// Cria, registra no documento e na camada, e devolve os filhos para o snapshot
// de undo. `originPt` é o canto superior esquerdo usado como origem local.
bool buildContent(Document& doc,
                  const std::shared_ptr<GroupObject>& group,
                  LayerId layerId,
                  const BarcodeSpec& spec,
                  const QPointF& originPt,
                  std::shared_ptr<PathObject>& outPath,
                  std::shared_ptr<TextObject>& outText) {
    outPath.reset();
    outText.reset();
    if (!group) return false;

    Barcode temporary(spec);
    const QVector<QRectF> bars = temporary.buildBarRectsPt();
    if (bars.isEmpty()) return false;

    QTransform placement;
    placement.translate(originPt.x() + kBarcodeDefaultOffsetPt, originPt.y() + kBarcodeDefaultOffsetPt);
    if (!qFuzzyIsNull(spec.rotationDeg)) placement.rotate(spec.rotationDeg);

    auto path = std::make_shared<PathObject>();
    path->setLayerId(layerId);
    for (const QRectF& r : bars) {
        path->addMove(placement.map(r.topLeft()));
        path->addLine(placement.map(r.topRight()));
        path->addLine(placement.map(r.bottomRight()));
        path->addLine(placement.map(r.bottomLeft()));
        path->closePath();
    }
    FillStroke barFill;
    barFill.fill = spec.color;
    barFill.stroke = Color(); // None
    barFill.strokeWidth = 0.0f;
    path->fillStroke() = barFill;

    auto text = std::make_shared<TextObject>();
    text->setLayerId(layerId);
    text->setText(temporary.buildEncoding().humanReadable);
    text->setFontFamily(QStringLiteral("OCR-B")); // CAP passo 6 item 6
    text->setFontSize(static_cast<float>(spec.humanReadableFontSizePt));
    FillStroke textFill;
    textFill.fill = spec.color;
    textFill.stroke = Color(); // None
    textFill.strokeWidth = 0.0f;
    text->fillStroke() = textFill;
    // Texto à esquerda, abaixo das barras: sem QFontMetrics (proibido por D2),
    // não há centralização medida. TODO(F-019): alinhamento não medido.
    text->setTransform(placement * QTransform::fromTranslate(0.0, barAreaHeightPt(spec) + kTextGapPt));

    doc.addObject(path);
    group->addChild(path->id());
    if (auto layer = doc.layer(layerId)) layer->addObject(path->id());

    doc.addObject(text);
    group->addChild(text->id());
    if (auto layer = doc.layer(layerId)) layer->addObject(text->id());

    outPath = path;
    outText = text;
    return true;
}

void detachSide(Document& doc, ObjectId groupId,
                const std::shared_ptr<DocumentObject>& root,
                const std::vector<std::shared_ptr<DocumentObject>>& content) {
    auto group = root ? root : doc.object(groupId);
    for (const auto& obj : content) {
        if (!obj) continue;
        if (group) group->removeChild(obj->id());
        if (auto layer = doc.layer(obj->layerId())) layer->removeObject(obj->id());
        doc.removeObject(obj->id());
    }
    if (root) {
        if (auto layer = doc.layer(root->layerId())) layer->removeObject(root->id());
        doc.removeObject(root->id());
    }
}

void attachSide(Document& doc, ObjectId groupId,
                const std::shared_ptr<DocumentObject>& root,
                const std::vector<std::shared_ptr<DocumentObject>>& content) {
    if (root) {
        doc.addObject(root);
        if (auto layer = doc.layer(root->layerId())) layer->addObject(root->id());
    }
    auto group = root ? root : doc.object(groupId);
    for (const auto& obj : content) {
        if (!obj) continue;
        doc.addObject(obj);
        if (auto layer = doc.layer(obj->layerId())) layer->addObject(obj->id());
        if (group) group->addChild(obj->id());
    }
}

} // namespace

// ================================================================= BarcodeSpec

BarcodeSpec BarcodeSpec::defaultEan13() {
    return BarcodeSpec{};
}

BarcodeSpec BarcodeSpec::defaultCode128() {
    BarcodeSpec spec;
    spec.type = BarcodeType::Code128;
    // Defaults de Code 128 não foram medidos na UI (o default medido é EAN-13).
    // Reaproveita o dado medido, que é válido no Code Set B.
    spec.code = QStringLiteral("000000000000");
    return spec;
}

bool BarcodeSpec::operator==(const BarcodeSpec& other) const {
    return type == other.type &&
           code == other.code &&
           checkDigit == other.checkDigit &&
           qFuzzyCompare(widthMm + 1.0, other.widthMm + 1.0) &&
           qFuzzyCompare(heightMm + 1.0, other.heightMm + 1.0) &&
           qFuzzyCompare(rotationDeg + 1.0, other.rotationDeg + 1.0) &&
           narrowBarWidthMm == other.narrowBarWidthMm &&
           narrowBarRatio == other.narrowBarRatio &&
           magnificationPercent == other.magnificationPercent &&
           quietZoneModules == other.quietZoneModules &&
           qFuzzyCompare(humanReadableFontSizePt + 1.0, other.humanReadableFontSizePt + 1.0) &&
           color == other.color;
}

// =============================================================== BarcodeEncoder

bool BarcodeEncoder::isSupportedType(BarcodeType type) {
    switch (type) {
        case BarcodeType::Ean13:
        case BarcodeType::Code128:
            return true;
    }
    return false;
}

std::optional<int> BarcodeEncoder::computeCheckDigit(const QString& digits12) {
    if (digits12.size() != 12) return std::nullopt;
    int sum = 0;
    for (int i = 0; i < 12; ++i) {
        const QChar ch = digits12.at(i);
        if (!isAsciiDigit(ch)) return std::nullopt;
        const int digit = ch.unicode() - 0x30;
        // Pesos 3/1 da direita para a esquerda: posições ímpares (1-based da
        // esquerda) peso 1, pares peso 3.
        sum += digit * ((i % 2 == 0) ? 1 : 3);
    }
    return (10 - (sum % 10)) % 10;
}

BarcodeValidation BarcodeEncoder::validate(const BarcodeSpec& spec) {
    BarcodeValidation result;

    // 1. tipo
    if (!isSupportedType(spec.type)) {
        result.error = BarcodeError::InvalidType;
        return result;
    }

    // 2. dado — ordem fixa: tipo → dado → geometria → encode
    switch (spec.type) {
        case BarcodeType::Ean13: {
            for (QChar ch : spec.code) {
                if (!isAsciiDigit(ch)) {
                    // `BAR/INVALID CHARACTER IN NUMBER` existe no engine (R3.2),
                    // mas não foi medido neste contexto: mensagem vazia (D5).
                    result.error = BarcodeError::InvalidData;
                    return result;
                }
            }
            const int digits = spec.code.size();
            if (digits == 15 || digits == 18) {
                // EAN-13 + add-on 2/5: contagem aceita pela mensagem medida, mas
                // o desenho do add-on não foi medido (D5.2).
                result.error = BarcodeError::EncodeUnsupported;
                return result;
            }
            if (digits == 12 && spec.checkDigit == CheckDigitMode::Compute) break;
            if (digits == 13 && spec.checkDigit == CheckDigitMode::Verify) {
                const std::optional<int> expected = computeCheckDigit(spec.code.left(12));
                if (!expected || spec.code.mid(12, 1) != QString::number(*expected)) {
                    // Literal para check digit divergente não foi medido (Limitações 5).
                    result.error = BarcodeError::InvalidData;
                    return result;
                }
                break;
            }
            if (digits == 12 || digits == 13) {
                // Contagem válida com modo de check digit incoerente: não é erro
                // de contagem, então nenhuma mensagem de contagem é emitida.
                result.error = BarcodeError::InvalidData;
                return result;
            }
            result.error = BarcodeError::InvalidData;
            // Literal medido no engine (R3.2), com o `%d` substituído pela contagem.
            result.message = QStringLiteral("EAN13 REQUIRES 13, 15 OR 18 DIGITS, YOU ENTERED %1")
                                 .arg(digits);
            return result;
        }
        case BarcodeType::Code128: {
            if (spec.code.isEmpty()) {
                result.error = BarcodeError::InvalidData;
                return result;
            }
            for (QChar ch : spec.code) {
                const ushort u = ch.unicode();
                if (u >= 0x20 && u <= 0x7E) continue; // Code Set B
                if (u >= 0xF1 && u <= 0xF4) {
                    // FNC1..FNC4: gramática válida em Code 128, não implementada na v1.
                    result.error = BarcodeError::EncodeUnsupported;
                    return result;
                }
                result.error = BarcodeError::InvalidData;
                return result;
            }
            break;
        }
    }

    // 3. geometria
    const int modules = moduleCountFor(spec);
    if (spec.widthMm <= 0.0 || spec.heightMm <= 0.0 || spec.quietZoneModules < 0) {
        result.error = BarcodeError::InvalidGeometry;
        return result;
    }
    if (spec.quietZoneModules < minimumQuietZoneModules(spec.type)) {
        result.error = BarcodeError::InvalidGeometry;
        return result;
    }
    if (spec.narrowBarWidthMm) {
        // Largura estreita definida: o spec precisa caber a quantidade de
        // módulos na largura pedida (alternativa 9 descartada: nada de derivar
        // uma X-dimension da caixa medida).
        if (*spec.narrowBarWidthMm <= 0.0) {
            result.error = BarcodeError::InvalidGeometry;
            return result;
        }
        if (spec.widthMm + 1e-9 < *spec.narrowBarWidthMm * modules) {
            result.error = BarcodeError::InvalidGeometry;
            return result;
        }
    }
    if (spec.narrowBarRatio && *spec.narrowBarRatio <= 0.0) {
        result.error = BarcodeError::InvalidGeometry;
        return result;
    }

    return result;
}

BarcodeEncoding BarcodeEncoder::encode(const BarcodeSpec& spec) {
    BarcodeEncoding out;
    const BarcodeValidation validation = validate(spec);
    if (!validation.ok()) {
        out.error = validation.error;
        out.message = validation.message;
        return out;
    }

    out.quietZoneModules = spec.quietZoneModules;

    switch (spec.type) {
        case BarcodeType::Ean13: {
            QString digits = spec.code;
            if (spec.checkDigit == CheckDigitMode::Compute) {
                const std::optional<int> check = computeCheckDigit(digits);
                if (!check) {
                    out.error = BarcodeError::InvalidData;
                    return out;
                }
                digits.append(QString::number(*check));
            }

            out.humanReadable = digits.left(1) + QStringLiteral(" ") + digits.mid(1);

            const int first = digits.at(0).unicode() - 0x30;
            const QString parity = QString::fromLatin1(kEan13Parity[first]);

            appendPattern(out.modules, "101"); // guarda inicial
            for (int i = 0; i < 6; ++i) {
                const int digit = digits.at(i + 1).unicode() - 0x30;
                appendPattern(out.modules,
                              parity.at(i) == QLatin1Char('L') ? kEan13L[digit] : kEan13G[digit]);
            }
            appendPattern(out.modules, "01010"); // guarda central
            for (int i = 0; i < 6; ++i) {
                const int digit = digits.at(i + 7).unicode() - 0x30;
                appendPattern(out.modules, kEan13R[digit]);
            }
            appendPattern(out.modules, "101"); // guarda final
            break;
        }
        case BarcodeType::Code128: {
            out.humanReadable = spec.code;

            QVector<int> values;
            values.reserve(spec.code.size() + 3);
            values.append(104); // Start B
            for (QChar ch : spec.code) values.append(ch.unicode() - 0x20);

            // Check mod 103 sempre calculado pelo encoder (D5.3), nunca do usuário.
            int sum = values.at(0);
            for (int i = 1; i < values.size(); ++i) sum += values.at(i) * i;
            values.append(sum % 103);
            values.append(106); // stop

            for (int value : values) appendWidths(out.modules, kCode128Widths[value]);
            break;
        }
    }

    return out;
}

// ============================================================== BarcodeEditCommand

BarcodeEditCommand::BarcodeEditCommand(BarcodeManager* manager, ObjectId groupId)
    : m_manager(manager), m_groupId(groupId) {}

void BarcodeEditCommand::capture(Document& doc, const BarcodeSpec& before) {
    m_beforeSpec = before;
    m_hasBefore = true;
    m_beforeRoot = doc.object(m_groupId);
    m_beforeContent.clear();
    if (auto group = doc.object(m_groupId)) {
        for (ObjectId childId : group->children()) {
            if (auto child = doc.object(childId)) m_beforeContent.push_back(child);
        }
    }
}

void BarcodeEditCommand::captureAfter(Document& doc, const BarcodeSpec& after) {
    m_afterSpec = after;
    m_hasAfter = true;
    m_afterRoot = doc.object(m_groupId);
    m_afterContent.clear();
    if (auto group = doc.object(m_groupId)) {
        for (ObjectId childId : group->children()) {
            if (auto child = doc.object(childId)) m_afterContent.push_back(child);
        }
    }
}

void BarcodeEditCommand::undo(Document& doc) const {
    if (m_hasAfter) detachSide(doc, m_groupId, m_afterRoot, m_afterContent);
    if (m_hasBefore) attachSide(doc, m_groupId, m_beforeRoot, m_beforeContent);
    if (m_manager) {
        const bool present = m_hasBefore && doc.object(m_groupId) != nullptr;
        m_manager->onBarcodeRestored(m_groupId, m_beforeSpec, present);
    }
}

void BarcodeEditCommand::redo(Document& doc) const {
    if (m_hasBefore) detachSide(doc, m_groupId, m_beforeRoot, m_beforeContent);
    if (m_hasAfter) attachSide(doc, m_groupId, m_afterRoot, m_afterContent);
    if (m_manager) {
        const bool present = doc.object(m_groupId) != nullptr;
        m_manager->onBarcodeRestored(m_groupId, m_afterSpec, present);
    }
}

// ===================================================================== Barcode

Barcode::Barcode(const BarcodeSpec& spec) : m_spec(spec) {}

const BarcodeSpec& Barcode::spec() const { return m_spec; }

void Barcode::setSpecOnly(const BarcodeSpec& spec) { m_spec = spec; }

ObjectId Barcode::objectId() const { return m_groupId; }

QString Barcode::displayName() const { return QStringLiteral("Barcode"); }

BarcodeEncoding Barcode::buildEncoding() const {
    return BarcodeEncoder::encode(m_spec);
}

QVector<QRectF> Barcode::buildBarRectsPt() const {
    QVector<QRectF> rects;
    const BarcodeEncoding encoding = buildEncoding();
    if (encoding.error != BarcodeError::None || encoding.modules.isEmpty()) return rects;

    const int count = encoding.modules.size();
    const double modulePt = m_spec.narrowBarWidthMm
                                ? mmToPoints(*m_spec.narrowBarWidthMm)
                                : mmToPoints(m_spec.widthMm) / static_cast<double>(count);
    const double heightPt = barAreaHeightPt(m_spec);

    int index = 0;
    while (index < count) {
        if (!encoding.modules.at(index)) { ++index; continue; }
        const int start = index;
        while (index < count && encoding.modules.at(index)) ++index;
        rects.append(QRectF(start * modulePt, 0.0,
                            (index - start) * modulePt, heightPt));
    }
    return rects;
}

ObjectId Barcode::applyTo(Document& doc, PageId page, LayerId layer) {
    auto pageObject = doc.page(page);
    if (!pageObject) return 0; // D3/D5: alvo inválido ⇒ ObjectId 0, nada criado
    auto layerObject = doc.layer(layer);
    if (!layerObject) return 0;
    const auto& pageLayers = pageObject->layers();
    if (std::find(pageLayers.begin(), pageLayers.end(), layer) == pageLayers.end()) return 0;

    const BarcodeEncoding encoding = buildEncoding();
    if (encoding.error != BarcodeError::None) return 0;

    auto group = std::make_shared<GroupObject>();
    group->setName(displayName());
    group->setLayerId(layer);

    doc.addObject(group);
    layerObject->addObject(group->id());

    std::shared_ptr<PathObject> path;
    std::shared_ptr<TextObject> text;
    const QPointF originPt = pageObject->boxes().mediaBox.topLeft();
    if (!buildContent(doc, group, layer, m_spec, originPt, path, text)) {
        // Nada foi criado ainda além do grupo: desfaz para manter o documento intacto.
        layerObject->removeObject(group->id());
        doc.removeObject(group->id());
        return 0;
    }

    m_groupId = group->id();
    return m_groupId;
}

bool Barcode::regenerate(Document& doc) {
    if (m_groupId == 0) return false;
    auto group = std::dynamic_pointer_cast<GroupObject>(doc.object(m_groupId));
    if (!group || group->type() != ObjectType::Group) return false;
    if (buildEncoding().error != BarcodeError::None) return false; // preserva geometria anterior

    const LayerId layerId = group->layerId();
    auto layer = doc.layer(layerId);
    if (!layer) return false;
    const PageId page = pageOfLayer(doc, layerId);
    if (page == 0) return false;
    auto pageObject = doc.page(page);
    if (!pageObject) return false;

    // Regenerate substitui o conteúdo, não acumula (0x18005b7f0).
    const std::vector<ObjectId> previous = group->children();
    for (ObjectId childId : previous) {
        if (auto child = doc.object(childId)) {
            if (auto childLayer = doc.layer(child->layerId())) childLayer->removeObject(childId);
            doc.removeObject(childId);
        }
        group->removeChild(childId);
    }

    std::shared_ptr<PathObject> path;
    std::shared_ptr<TextObject> text;
    const QPointF originPt = pageObject->boxes().mediaBox.topLeft();
    return buildContent(doc, group, layerId, m_spec, originPt, path, text);
}

QJsonObject Barcode::toMetadata() const {
    QJsonObject object;
    object["groupId"] = static_cast<int>(m_groupId);
    object["type"] = typeName(m_spec.type);
    object["code"] = m_spec.code;
    object["checkDigit"] = m_spec.checkDigit == CheckDigitMode::Compute
                               ? QStringLiteral("compute")
                               : QStringLiteral("verify");
    object["widthMm"] = m_spec.widthMm;
    object["heightMm"] = m_spec.heightMm;
    object["rotationDeg"] = m_spec.rotationDeg;
    object["narrowBarWidthMm"] = m_spec.narrowBarWidthMm
                                     ? QJsonValue(*m_spec.narrowBarWidthMm)
                                     : QJsonValue(QJsonValue::Null);
    object["narrowBarRatio"] = m_spec.narrowBarRatio
                                   ? QJsonValue(*m_spec.narrowBarRatio)
                                   : QJsonValue(QJsonValue::Null);
    object["magnificationPercent"] = m_spec.magnificationPercent
                                         ? QJsonValue(*m_spec.magnificationPercent)
                                         : QJsonValue(QJsonValue::Null);
    object["quietZoneModules"] = m_spec.quietZoneModules;
    return object;
}

std::optional<Barcode> Barcode::fromMetadata(const QJsonObject& json, const Document& doc) {
    const ObjectId groupId = static_cast<ObjectId>(json.value(QStringLiteral("groupId")).toInt(0));
    if (groupId == 0) return std::nullopt;

    auto object = doc.object(groupId);
    if (!object || object->type() != ObjectType::Group) return std::nullopt;

    BarcodeSpec spec;
    BarcodeType type = BarcodeType::Ean13;
    if (!typeFromName(json.value(QStringLiteral("type")).toString(), type)) return std::nullopt;
    spec.type = type;

    if (json.contains(QStringLiteral("code"))) {
        spec.code = json.value(QStringLiteral("code")).toString(spec.code);
    }
    const QString checkMode = json.value(QStringLiteral("checkDigit")).toString();
    if (checkMode == QStringLiteral("verify")) spec.checkDigit = CheckDigitMode::Verify;
    if (json.contains(QStringLiteral("widthMm"))) {
        spec.widthMm = json.value(QStringLiteral("widthMm")).toDouble(spec.widthMm);
    }
    if (json.contains(QStringLiteral("heightMm"))) {
        spec.heightMm = json.value(QStringLiteral("heightMm")).toDouble(spec.heightMm);
    }
    if (json.contains(QStringLiteral("rotationDeg"))) {
        spec.rotationDeg = json.value(QStringLiteral("rotationDeg")).toDouble(spec.rotationDeg);
    }
    const QJsonValue narrowWidth = json.value(QStringLiteral("narrowBarWidthMm"));
    spec.narrowBarWidthMm = narrowWidth.isNull() ? std::nullopt
                                                 : std::optional<double>(narrowWidth.toDouble());
    const QJsonValue narrowRatio = json.value(QStringLiteral("narrowBarRatio"));
    spec.narrowBarRatio = narrowRatio.isNull() ? std::nullopt
                                               : std::optional<double>(narrowRatio.toDouble());
    const QJsonValue magnification = json.value(QStringLiteral("magnificationPercent"));
    spec.magnificationPercent = magnification.isNull()
                                    ? std::nullopt
                                    : std::optional<double>(magnification.toDouble());
    if (json.contains(QStringLiteral("quietZoneModules"))) {
        spec.quietZoneModules = json.value(QStringLiteral("quietZoneModules")).toInt(spec.quietZoneModules);
    }

    Barcode barcode(spec);
    barcode.m_groupId = groupId;
    return barcode;
}

// ============================================================== BarcodeManager

BarcodeManager::BarcodeManager(Document& document) : m_document(&document) {}

void BarcodeManager::setUndoStack(UndoStack* stack) { m_undoStack = stack; }

ObjectId BarcodeManager::addBarcode(PageId page, LayerId layer) {
    return addBarcode(page, layer, BarcodeSpec::defaultEan13());
}

ObjectId BarcodeManager::addBarcode(PageId page, LayerId layer, const BarcodeSpec& spec) {
    if (!m_document) return 0;

    Barcode barcode(spec);
    const ObjectId groupId = barcode.applyTo(*m_document, page, layer);
    if (groupId == 0) return 0; // D3/D7: sem página/camada válidas nada é criado

    // D6: criação = UMA ação (CreateObjectsCommand) com o grupo e os filhos.
    auto group = m_document->object(groupId);
    if (group) {
        std::vector<std::pair<ObjectId, std::shared_ptr<DocumentObject>>> snapshots;
        std::vector<std::pair<ObjectId, LayerId>> layerPerObject;
        snapshots.emplace_back(groupId, group);
        layerPerObject.emplace_back(groupId, group->layerId());
        for (ObjectId childId : group->children()) {
            if (auto child = m_document->object(childId)) {
                snapshots.emplace_back(childId, child);
                layerPerObject.emplace_back(childId, child->layerId());
            }
        }
        if (m_undoStack) {
            m_undoStack->push(std::make_unique<CreateObjectsCommand>(
                std::move(snapshots), std::move(layerPerObject), QStringLiteral("Create Barcode")));
        }
    }

    m_barcodes.append(barcode);
    return groupId;
}

Barcode* BarcodeManager::find(ObjectId groupId) {
    if (!m_document || groupId == 0) return nullptr;
    auto object = m_document->object(groupId);
    if (!object || object->type() != ObjectType::Group) return nullptr;
    for (auto& barcode : m_barcodes) {
        if (barcode.objectId() == groupId) return &barcode;
    }
    return nullptr;
}

const QVector<Barcode>& BarcodeManager::barcodes() const { return m_barcodes; }

bool BarcodeManager::applyEdit(ObjectId groupId, const BarcodeSpec& normalized) {
    if (!m_document) return false;
    Barcode* current = find(groupId);
    if (!current) return false;
    if (current->spec() == normalized) return true; // nada a fazer, sem ação de undo

    const BarcodeSpec before = current->spec();
    auto command = std::make_unique<BarcodeEditCommand>(this, groupId);
    command->capture(*m_document, before);

    Barcode updated = *current;
    updated.setSpecOnly(normalized);
    if (!updated.regenerate(*m_document)) return false; // documento intacto

    *current = updated;
    command->captureAfter(*m_document, normalized);
    if (m_undoStack) m_undoStack->push(std::move(command)); // D6: uma única ação
    return true;
}

bool BarcodeManager::setCode(ObjectId groupId, const QString& code) {
    Barcode* barcode = find(groupId);
    if (!barcode) return false;
    BarcodeSpec spec = barcode->spec();
    spec.code = code;
    if (!BarcodeEncoder::validate(spec).ok()) return false;
    return applyEdit(groupId, spec);
}

bool BarcodeManager::setType(ObjectId groupId, BarcodeType type) {
    Barcode* barcode = find(groupId);
    if (!barcode) return false;
    BarcodeSpec spec = barcode->spec();
    spec.type = type;
    if (!BarcodeEncoder::validate(spec).ok()) return false;
    return applyEdit(groupId, spec);
}

bool BarcodeManager::setNarrowBarRatio(ObjectId groupId, std::optional<double> ratio) {
    Barcode* barcode = find(groupId);
    if (!barcode) return false;
    BarcodeSpec spec = barcode->spec();
    spec.narrowBarRatio = ratio;
    if (!BarcodeEncoder::validate(spec).ok()) return false;
    return applyEdit(groupId, spec);
}

bool BarcodeManager::setNarrowBarWidthAndRatio(ObjectId groupId,
                                               std::optional<double> widthMm,
                                               std::optional<double> ratio) {
    Barcode* barcode = find(groupId);
    if (!barcode) return false;
    BarcodeSpec spec = barcode->spec();
    spec.narrowBarWidthMm = widthMm;
    spec.narrowBarRatio = ratio;
    if (!BarcodeEncoder::validate(spec).ok()) return false;
    // D6 / 0x1800311f0: largura e razão em UM comando de undo.
    return applyEdit(groupId, spec);
}

bool BarcodeManager::loadFromMetadata() {
    m_barcodes.clear();
    if (!m_document) return false;

    const QJsonObject meta = m_document->metadata();
    const QJsonValue value = meta.value(QStringLiteral("Barcodes"));
    if (value.isUndefined() || value.isNull()) return true; // documento sem a chave
    if (!value.isObject()) return false;

    const QJsonArray items = value.toObject().value(QStringLiteral("items")).toArray();
    for (const auto& entry : items) {
        auto barcode = Barcode::fromMetadata(entry.toObject(), *m_document);
        if (barcode) m_barcodes.append(*barcode);
    }
    return true;
}

bool BarcodeManager::saveToMetadata() const {
    if (!m_document) return false;
    QJsonObject meta = m_document->metadata();
    meta["Barcodes"] = toMetadata();
    m_document->setMetadata(meta);
    return true;
}

QJsonObject BarcodeManager::toMetadata() const {
    QJsonObject root;
    root["version"] = 1;
    QJsonArray items;
    for (const auto& barcode : m_barcodes) {
        if (barcode.objectId() == 0) continue;
        items.append(barcode.toMetadata());
    }
    root["items"] = items;
    return root;
}

void BarcodeManager::onBarcodeRestored(ObjectId groupId, const BarcodeSpec& spec, bool present) {
    if (!present) {
        for (int i = m_barcodes.size() - 1; i >= 0; --i) {
            if (m_barcodes.at(i).objectId() == groupId) m_barcodes.remove(i);
        }
        return;
    }
    for (auto& barcode : m_barcodes) {
        if (barcode.objectId() == groupId) {
            barcode.setSpecOnly(spec);
            return;
        }
    }
    Barcode restored(spec);
    restored.m_groupId = groupId;
    m_barcodes.append(restored);
}

} // namespace ArtPlus
