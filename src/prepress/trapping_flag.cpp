#include "trapping_flag.h"

#include <QJsonDocument>
#include <QRegularExpression>

namespace ArtPlus {

namespace {

// Valor do token /Trapped do Info dict. A leitura isola a chave: um "false"
// em outro campo do token não participa da decisão (F-010 §6 / D4).
enum class TokenValue { Unknown, True, False };

TokenValue parseInfoTrappedToken(const QString& token) {
    static const QRegularExpression re(
        QStringLiteral("/Trapped\\s*/?\\s*(true|false|unknown)\\b"),
        QRegularExpression::CaseInsensitiveOption);
    const QRegularExpressionMatch match = re.match(token);
    if (!match.hasMatch()) return TokenValue::Unknown;
    const QString value = match.captured(1).toLower();
    if (value == QStringLiteral("true")) return TokenValue::True;
    if (value == QStringLiteral("false")) return TokenValue::False;
    return TokenValue::Unknown; // /Unknown ou texto não reconhecível
}

// Propriedade pdf:Trapped dentro do packet XMP (elemento ou atributo).
struct XmpTrapped {
    bool hasProperty = false; // o packet declara pdf:Trapped
    bool valueKnown = false;  // o valor é True/False reconhecível
    bool value = false;
};

XmpTrapped parseXmpTrapped(const QString& packet) {
    XmpTrapped out;
    static const QRegularExpression elementValue(
        QStringLiteral("pdf:Trapped\\s*>\\s*([^<]*?)\\s*<"),
        QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression attributeValue(
        QStringLiteral("pdf:Trapped\\s*=\\s*[\"']([^\"']*)[\"']"),
        QRegularExpression::CaseInsensitiveOption);
    QRegularExpressionMatch match = elementValue.match(packet);
    if (!match.hasMatch()) match = attributeValue.match(packet);
    if (!match.hasMatch()) return out;
    out.hasProperty = true;
    const QString value = match.captured(1).trimmed().toLower();
    if (value == QStringLiteral("true")) {
        out.valueKnown = true;
        out.value = true;
    } else if (value == QStringLiteral("false")) {
        out.valueKnown = true;
        out.value = false;
    }
    return out;
}

} // namespace

// ============================================================ TrappingFlag

void TrappingFlag::setTrapped(bool trapped) {
    m_trapped = trapped;
    // F-010 §6 / D1: um token herdado da importação não pode contradizer o
    // novo estado. O token Info incoerente é descartado (o exportador grava
    // /Trapped /True|/False a partir da flag); o packet XMP é reescrito no
    // lugar, preservando as demais propriedades.
    if (!m_infoDictToken.isEmpty()) {
        const TokenValue value = parseInfoTrappedToken(m_infoDictToken);
        if (value != TokenValue::Unknown && (value == TokenValue::True) != trapped)
            m_infoDictToken.clear();
    }
    if (!m_xmpToken.isEmpty()) {
        const XmpTrapped xmp = parseXmpTrapped(m_xmpToken);
        if (xmp.hasProperty && xmp.valueKnown && xmp.value != trapped)
            m_xmpToken = withXmpTrappedValue(m_xmpToken, trapped);
    }
}

QString TrappingFlag::minimalXmpPacket(bool trapped) {
    return QStringLiteral(
        "<?xpacket begin=\"\uFEFF\"?><x:xmpmeta xmlns:x=\"adobe:ns:meta/\">"
        "<rdf:RDF xmlns:rdf=\"http://www.w3.org/1999/02/22-rdf-syntax-ns#\">"
        "<rdf:Description rdf:about=\"\" xmlns:pdf=\"http://ns.adobe.com/pdf/\">"
        "<pdf:Trapped>%1</pdf:Trapped></rdf:Description></rdf:RDF>"
        "</x:xmpmeta><?xpacket end=\"w\"?>")
        .arg(trapped ? QStringLiteral("True") : QStringLiteral("False"));
}

QString TrappingFlag::withXmpTrappedValue(const QString& packet, bool trapped) {
    if (packet.isEmpty()) return minimalXmpPacket(trapped);
    // Packet sem marcação XML não é XMP: nada a reescrever nem a preservar.
    if (!packet.contains(QLatin1Char('<'))) return packet;

    const QString value = trapped ? QStringLiteral("True") : QStringLiteral("False");

    static const QRegularExpression elementValue(
        QStringLiteral("(pdf:Trapped\\s*>\\s*)([^<]*?)(\\s*<)"),
        QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression attributeValue(
        QStringLiteral("(pdf:Trapped\\s*=\\s*[\"'])([^\"']*)([\"'])"),
        QRegularExpression::CaseInsensitiveOption);
    static const QRegularExpression selfClosingValue(
        QStringLiteral("<pdf:Trapped\\s*/>"),
        QRegularExpression::CaseInsensitiveOption);

    if (elementValue.match(packet).hasMatch()) {
        QString out = packet;
        out.replace(elementValue, QStringLiteral("\\1") + value + QStringLiteral("\\3"));
        return out;
    }
    if (attributeValue.match(packet).hasMatch()) {
        QString out = packet;
        out.replace(attributeValue, QStringLiteral("\\1") + value + QStringLiteral("\\3"));
        return out;
    }
    if (selfClosingValue.match(packet).hasMatch()) {
        QString out = packet;
        out.replace(selfClosingValue,
                    QStringLiteral("<pdf:Trapped>%1</pdf:Trapped>").arg(value));
        return out;
    }

    // Propriedade ausente: insere dentro do rdf:Description existente,
    // garantindo o namespace pdf.
    const int descriptionStart =
        packet.indexOf(QStringLiteral("<rdf:Description"), 0, Qt::CaseInsensitive);
    if (descriptionStart >= 0) {
        QString out = packet;
        int tagEnd = out.indexOf(QLatin1Char('>'), descriptionStart);
        if (tagEnd < 0) return out; // packet malformado: não altera nada
        if (!out.contains(QStringLiteral("xmlns:pdf="), Qt::CaseInsensitive))
            out.insert(tagEnd, QStringLiteral(" xmlns:pdf=\"http://ns.adobe.com/pdf/\""));
        const int descriptionEnd =
            out.indexOf(QStringLiteral("</rdf:Description"), tagEnd, Qt::CaseInsensitive);
        if (descriptionEnd < 0) return out;
        out.insert(descriptionEnd,
                   QStringLiteral("<pdf:Trapped>%1</pdf:Trapped>").arg(value));
        return out;
    }

    // Sem rdf:Description, mas com rdf:RDF: acrescenta uma descrição nova.
    const int rdfEnd = packet.indexOf(QStringLiteral("</rdf:RDF"), 0, Qt::CaseInsensitive);
    if (rdfEnd >= 0) {
        QString out = packet;
        out.insert(rdfEnd,
                   QStringLiteral("<rdf:Description rdf:about=\"\" "
                                  "xmlns:pdf=\"http://ns.adobe.com/pdf/\">"
                                  "<pdf:Trapped>%1</pdf:Trapped></rdf:Description>").arg(value));
        return out;
    }

    // Estrutura RDF ausente: não há onde inserir sem corromper o packet.
    return packet;
}

// ============================================================ TrappingToggleCommand

TrappingToggleCommand::TrappingToggleCommand(TrappingManager* manager,
                                             const TrappingFlag& before,
                                             const TrappingFlag& after)
    : m_manager(manager), m_before(before), m_after(after) {}

void TrappingToggleCommand::undo(Document& doc) const {
    if (m_manager) {
        m_manager->applyFlag(m_before);
    }
}

void TrappingToggleCommand::redo(Document& doc) const {
    if (m_manager) {
        m_manager->applyFlag(m_after);
    }
}

// ============================================================ TrappingManager

TrappingManager::TrappingManager(Document& document) : m_document(&document) {
    // m_flag initialized to default (trapped=false, source=Default, tokens empty)
}

void TrappingManager::applyFlag(const TrappingFlag& flag) {
    m_flag = flag;
    // Persist the new flag state into Document metadata["Trapping"]
    if (m_document) {
        QJsonObject meta = m_document->metadata();
        meta["Trapping"] = flag.toJson();
        m_document->setMetadata(meta);
        // Mark document as modified so save reflects the change
        m_document->setModified(true);
    }
    emit trappingStateChanged(m_flag.trapped());
}

void TrappingManager::setTrapped(bool trapped) {
    // Se já estiver no estado desejado, não faz nada (nenhuma ação de undo)
    if (m_flag.trapped() == trapped) return;

    // Captura o estado antes da mudança
    const TrappingFlag before = m_flag;
    // Aplica o novo estado. TrappingFlag::setTrapped invalida tokens
    // importados que contradigam o novo valor (F-010 §6 / D1).
    m_flag.setTrapped(trapped);

    // Empilha comando de undo se houver stack presente
    if (m_undoStack) {
        const TrappingFlag after = m_flag;
        auto cmd = std::make_unique<TrappingToggleCommand>(this, before, after);
        m_undoStack->push(std::move(cmd));
    }
    // O push apenas registra o comando; o estado já foi aplicado acima.
    if (m_document) {
        QJsonObject meta = m_document->metadata();
        meta["Trapping"] = m_flag.toJson();
        m_document->setMetadata(meta);
        m_document->setModified(true);
    }

    emit trappingStateChanged(m_flag.trapped());
}

void TrappingManager::loadFromPdfTokens(bool fromInfo, bool fromXmp,
                                        const QString& infoToken,
                                        const QString& xmpToken) {
    // F-010 §6 / D4: cada fonte é lida pelo valor da sua propriedade
    // (/Trapped no Info, pdf:Trapped no XMP), nunca por varredura de texto.
    // Os tokens completos ficam guardados para permitir reescrever o PDF
    // preservando Info/XMP de origem.
    m_flag.setInfoDictToken(infoToken);
    m_flag.setXmpToken(xmpToken);

    if (!fromInfo && !fromXmp) {
        // Nenhuma fonte de trapping; flag permanece false, source = Default.
        m_flag.setTrapped(false);
        m_flag.setSource(TrappingFlag::Source::Default);
        return;
    }

    const TokenValue infoValue = fromInfo ? parseInfoTrappedToken(infoToken)
                                          : TokenValue::Unknown;
    const XmpTrapped xmpValue = fromXmp ? parseXmpTrapped(xmpToken) : XmpTrapped();

    if (fromXmp) {
        m_flag.setSource(TrappingFlag::Source::Xmp);
        if (xmpValue.hasProperty) {
            if (xmpValue.valueKnown) {
                m_flag.setTrapped(xmpValue.value);
            } else {
                // Propriedade com valor não reconhecível: não inventa true.
                m_flag.setTrapped(false);
                m_flag.setSource(TrappingFlag::Source::Default);
            }
            return;
        }
        // Packet sem pdf:Trapped: o XMP não decide trapping; usa o Info
        // quando ele existe (o packet continua guardado para exportação).
        if (infoValue != TokenValue::Unknown) {
            m_flag.setTrapped(infoValue == TokenValue::True);
            return;
        }
        m_flag.setTrapped(false);
        m_flag.setSource(TrappingFlag::Source::Default);
        return;
    }

    // Somente Info dict.
    if (infoValue != TokenValue::Unknown) {
        m_flag.setSource(TrappingFlag::Source::InfoDict);
        m_flag.setTrapped(infoValue == TokenValue::True);
        return;
    }
    m_flag.setTrapped(false);
    m_flag.setSource(TrappingFlag::Source::Default);
}

void TrappingManager::saveToPdfTokens(QString& infoToken, QString& xmpToken) const {
    saveToPdfTokens(m_flag, infoToken, xmpToken);
}

void TrappingManager::saveToPdfTokens(const TrappingFlag& flag,
                                     QString& infoToken, QString& xmpToken) {
    // F-010 §6 / D1: os tokens são derivados do estado atual (`trapped()`),
    // nunca reciclados de um token importado que possa contradizê-lo.
    if (!flag.trapped()) {
        // Sem trapping: não há token a gravar. O exportador escreve
        // /Trapped /False e pdf:Trapped False a partir da própria flag.
        infoToken.clear();
        xmpToken.clear();
        return;
    }

    // Info: conserva o token de origem somente quando ele já indica trapping;
    // caso contrário grava a forma canônica do PDF.
    const QString infoSource = flag.infoDictToken();
    const bool infoIndicaTrue =
        parseInfoTrappedToken(infoSource) == TokenValue::True;
    infoToken = infoIndicaTrue ? infoSource : QStringLiteral("/Trapped /True");

    // XMP: reescreve apenas o valor de pdf:Trapped; o restante do packet
    // (CreatorTool, datas, outras propriedades) é preservado.
    const QString xmpSource = flag.xmpToken();
    xmpToken = xmpSource.isEmpty()
        ? QString()
        : TrappingFlag::withXmpTrappedValue(xmpSource, true);
}

bool TrappingManager::saveToMetadata() const {
    if (!m_document) return false;

    QJsonObject meta = m_document->metadata();
    // Ensure the "Trapping" key exists with current flag state
    meta["Trapping"] = m_flag.toJson();
    m_document->setMetadata(meta);
    return true;
}

// Helper: carrega um objeto JSON que é o valor de metadata["Trapping"].
bool TrappingManager::loadFromMetadata(const QJsonObject& json) {
    if (!json.contains(QStringLiteral("trapped")) &&
        !json.contains(QStringLiteral("source")) &&
        !json.contains(QStringLiteral("infoDictToken")) &&
        !json.contains(QStringLiteral("xmpToken"))) {
        m_flag = TrappingFlag(); // objeto vazio/desconhecido => default
        return true;
    }
    m_flag = TrappingFlag::fromJson(json);
    return true;
}

// Exported wrapper used by main_window open flow
bool TrappingManager::loadFromMetadata() {
    if (!m_document) return false;
    const QJsonObject meta = m_document->metadata();
    if (!meta.contains(QStringLiteral("Trapping"))) {
        // documento novo/sem trapping: zero flag
        m_flag = TrappingFlag();
        return true;
    }
    return loadFromMetadata(meta.value(QStringLiteral("Trapping")).toObject());
}

} // namespace ArtPlus
