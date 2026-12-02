#pragma once

#include "../document/document_model.h"
#include "../document/undo.h"

#include <QJsonObject>
#include <QString>

namespace ArtPlus {

// ============================================================ TrappingFlag
// Modelo de flag de trapping v1 (ADR-015 D2/D4).
// Representa o estado binário de trapping de um documento, com provenance
// (source) e tokens de persistência para roundtrip PDF Info dict / XMP.

class TrappingFlag {
public:
    enum class Source { Default, InfoDict, Xmp };

    TrappingFlag() = default;

    bool trapped() const { return m_trapped; }
    Source source() const { return m_source; }
    QString infoDictToken() const { return m_infoDictToken; }
    QString xmpToken() const { return m_xmpToken; }

    void setTrapped(bool trapped);
    void setSource(Source s) { m_source = s; }
    void setInfoDictToken(const QString& t) { m_infoDictToken = t; }
    void setXmpToken(const QString& t) { m_xmpToken = t; }

    // F-010 §6.3 / D4: ajusta o valor de `pdf:Trapped` dentro do packet XMP
    // preservando todas as outras propriedades. Se o packet não declara a
    // propriedade, ela é inserida num `rdf:Description`/`rdf:RDF` existente;
    // um packet sem estrutura RDF reconhecível é substituído pelo mínimo
    // coerente com o estado.
    static QString withXmpTrappedValue(const QString& packet, bool trapped);
    // Packet XMP mínimo com o valor pedido; usado quando não há packet de
    // origem para preservar.
    static QString minimalXmpPacket(bool trapped);

    bool operator==(const TrappingFlag& o) const {
        return m_trapped == o.m_trapped &&
               m_source == o.m_source &&
               m_infoDictToken == o.m_infoDictToken &&
               m_xmpToken == o.m_xmpToken;
    }
    bool operator!=(const TrappingFlag& o) const { return !(*this == o); }

    // JSON serialization/deserialization for Document metadata persistence
    QJsonObject toJson() const {
        QJsonObject o;
        o["trapped"] = m_trapped;
        o["source"] = static_cast<int>(m_source);
        if (!m_infoDictToken.isEmpty()) o["infoDictToken"] = m_infoDictToken;
        if (!m_xmpToken.isEmpty()) o["xmpToken"] = m_xmpToken;
        return o;
    }
    static TrappingFlag fromJson(const QJsonObject& json) {
        TrappingFlag f;
        if (json.contains("trapped")) f.m_trapped = json["trapped"].toBool(false);
        if (json.contains("source")) f.m_source = static_cast<Source>(json["source"].toInt(static_cast<int>(Source::Default)));
        if (json.contains("infoDictToken")) f.m_infoDictToken = json["infoDictToken"].toString();
        if (json.contains("xmpToken")) f.m_xmpToken = json["xmpToken"].toString();
        return f;
    }

private:
    bool m_trapped = false;
    Source m_source = Source::Default;
    QString m_infoDictToken;
    QString m_xmpToken;
};

// ============================================================ TrappingToggleCommand
// Comando único de undo/redo para toggle da flag de trapping.
// Captura o estado antes e depois; undo restaura o estado anterior,
// redo aplica o novo estado.

class TrappingManager;

class TrappingToggleCommand : public Command {
public:
    TrappingToggleCommand(TrappingManager* manager,
                          const TrappingFlag& before,
                          const TrappingFlag& after);
    QString description() const override { return QStringLiteral("Toggle Trapping"); }
    void undo(Document& doc) const override;
    void redo(Document& doc) const override;

private:
    TrappingManager* m_manager = nullptr;
    TrappingFlag m_before;
    TrappingFlag m_after;
};

// ============================================================ TrappingManager
// Dono do estado de trapping de um Document.
// Responsável por criação/toggling, sincronização com metadados do documento
// e gravação em PDF Info dict / XMP.

class TrappingManager : public QObject {
    Q_OBJECT

public:
    explicit TrappingManager(Document& document);
    ~TrappingManager() override = default;

    void setUndoStack(UndoStack* stack) { m_undoStack = stack; }

    bool isTrapped() const { return m_flag.trapped(); }
    const TrappingFlag& flag() const { return m_flag; }

    // UMA ação de undo (se stack presente). Se o estado já for o desejado,
    // não empilha comando.
    void setTrapped(bool trapped);

    void loadFromPdfTokens(bool fromInfo, bool fromXmp,
                          const QString& infoToken = QString(),
                          const QString& xmpToken = QString());
    void saveToPdfTokens(QString& infoToken, QString& xmpToken) const;
    static void saveToPdfTokens(const TrappingFlag& flag,
                                QString& infoToken, QString& xmpToken);

    QJsonObject toMetadata() const;
    // `json` é o objeto dentro de metadata["Trapping"].
    bool loadFromMetadata(const QJsonObject& json);
    // Lê metadata["Trapping"] do Document associado; sem chave => default.
    bool loadFromMetadata();
    bool saveToMetadata() const; // grava m_flag.toJson() em m_document->metadata()["Trapping"]

signals:
    void trappingStateChanged(bool trapped);

private:
    friend class TrappingToggleCommand;

    // Aplica uma flag ao manager, atualizando metadados e estado interno.
    void applyFlag(const TrappingFlag& flag);

    Document* m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    TrappingFlag m_flag;
};

} // namespace ArtPlus
