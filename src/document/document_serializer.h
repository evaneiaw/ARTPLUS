#pragma once

#include "document_model.h"
#include <QByteArray>
#include <QIODevice>
#include <QJsonObject>
#include <QJsonDocument>
#include <memory>
#include <vector>

namespace ArtPlus {

// Serialize/deserialize the ArtPlus document model to a JSON file (.artplus).
// The format is stable and versioned; unknown keys are preserved on round-trip.
class DocumentSerializer {
public:
    static QJsonObject toJson(const Document& doc);
    static bool fromJson(const QJsonObject& json, Document& out);

    static bool save(const Document& doc, const QString& filePath);

    // Serialize `doc` into an already-open device. Returns false when the device
    // does not accept the whole payload (E10: a partial write is a failure, never
    // a fake success). Does not close or flush the device.
    static bool saveToDevice(QIODevice& device, const Document& doc);

    static bool load(const QString& filePath, Document& out);

    // Integrity check between two documents (same structure/counts).
    struct IntegrityReport {
        bool ok = true;
        QStringList differences;
    };
    static IntegrityReport compare(const Document& a, const Document& b);
};

} // namespace ArtPlus
