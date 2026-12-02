#pragma once

// F-019 — Barcode (`Prepress > Add Barcode`).
// ADR-019-barcode.md (D1–D9). Backend de código de barras como objeto de
// documento. A v1 cobre EAN-13 (medido em CAP-20261201-07) e Code 128
// (estático: crebar128/crebarcod128). Sem `ObjectType` novo: a representação é
// um GroupObject com PathObject (barras) + TextObject (texto legível) e a
// identidade semântica vive em metadata.Barcodes.items[].
//
// Evidência: GHIDRA-DocumentBarCode-0x180006460 (AddBarCodeAction),
// 0x18001f120 (IsBarCodeTypeSupported), 0x18005b7f0 (Regenerate),
// 0x180030940/0x1800311f0 (ratio e width+ratio), 0x18005c920 (AddCheckDigit),
// GHIDRA-ArtProBarcodes-0x180050670/0x180050ff0/0x180004c80 (EAN-13),
// CAP-20261201-07 (defaults medidos da UI).

#include "../document/document_model.h"
#include "../document/undo.h"

#include <QJsonObject>
#include <QRectF>
#include <QString>
#include <QVector>

#include <memory>
#include <optional>
#include <vector>

namespace ArtPlus {

// D1 — subconjunto fechado da v1. O enum NÃO espelha os 136 IDs nem os 39
// nomes de UI do original.
enum class BarcodeType {
    Ean13,   // medido: default da UI (CAP-20261201-07)
    Code128  // estático: crebar128/crebarcod128; comportamento não medido
};

// EAN-13: deixar a derivação de check digit explícita é decisão de dados.
// Compute = dado de 12 dígitos, dígito derivado; Verify = dado de 13, conferido.
enum class CheckDigitMode { Compute, Verify };

// D4 — erro fechado. Não existe valor para "alvo inválido": página/camada
// inválida retorna ObjectId 0 (D3/D5).
enum class BarcodeError {
    None,             // validação e encode ok
    InvalidType,      // tipo fora do subconjunto D1
    InvalidData,      // contagem/caractere/check digit inválidos (D5)
    InvalidGeometry,  // widthMm/heightMm/quietZoneModules inválidos
    EncodeUnsupported // válido para a simbologia, não implementado na v1
};

struct BarcodeSpec {
    BarcodeType type = BarcodeType::Ean13;               // R1.5 default medido
    QString code = QStringLiteral("000000000000");       // R1.5 default medido
    CheckDigitMode checkDigit = CheckDigitMode::Compute;

    double widthMm = 37.29;    // R5.5 medido (EAN-13)
    double heightMm = 25.93;   // R5.5 medido
    double rotationDeg = 0.0;  // R1.5 medido

    // 0x180030790 / 0x1800311f0 — "não definido" (std::nullopt) é estado válido.
    std::optional<double> narrowBarWidthMm;
    // 0x180030700 / 0x180030940 — idem.
    std::optional<double> narrowBarRatio;
    // Slot 2 "100 %" medido (CAP passo 6). Armazenado, não validado na v1 (Em aberto 6).
    std::optional<double> magnificationPercent = 100.0;

    // Padrão EAN-13; não medido no original (Em aberto 5) — só validação (D5.5).
    int quietZoneModules = 11;
    // TODO(F-019): tamanho de fonte não medido (ADR Limitações 7).
    double humanReadableFontSizePt = 9.0;
    Color color = Color::cmyk(0.0f, 0.0f, 0.0f, 1.0f); // swatch preto medido

    static BarcodeSpec defaultEan13();
    static BarcodeSpec defaultCode128();

    bool operator==(const BarcodeSpec& other) const;
    bool operator!=(const BarcodeSpec& other) const { return !(*this == other); }
};

struct BarcodeValidation {
    BarcodeError error = BarcodeError::None;
    QString message; // literal medido quando existe (D5); vazio quando não medido
    bool ok() const { return error == BarcodeError::None; }
};

struct BarcodeEncoding {
    BarcodeError error = BarcodeError::None;
    QString message;
    QVector<bool> modules;     // true = barra, false = espaço, na ordem do símbolo
    int quietZoneModules = 0;  // declarado, não desenhado (D3/D5.5)
    QString humanReadable;     // texto legível gerado
};

class BarcodeEncoder {
public:
    static bool isSupportedType(BarcodeType type);              // 0x18001f120
    static BarcodeValidation validate(const BarcodeSpec& spec); // Parameters::Validate
    static BarcodeEncoding encode(const BarcodeSpec& spec);     // GenerateBarcodeObjects
    static std::optional<int> computeCheckDigit(const QString& digits12); // 0x180050ff0
};

class BarcodeManager;

// D6 — edição: UMA ação por operação. Modelada em BearerBarEditCommand.
// O snapshot usa os próprios shared_ptr dos objetos (mesmo mecanismo de
// bearer_bar.cpp); `DocumentObject::clone()` gera ids novos e não serve para
// restaurar a mesma subárvore sob o mesmo groupId.
class BarcodeEditCommand : public Command {
public:
    BarcodeEditCommand(BarcodeManager* manager, ObjectId groupId);
    void capture(Document& doc, const BarcodeSpec& before);
    void captureAfter(Document& doc, const BarcodeSpec& after);

    QString description() const override { return QStringLiteral("Edit Barcode"); }
    void undo(Document& doc) const override;
    void redo(Document& doc) const override;

private:
    BarcodeManager* m_manager = nullptr; // precisa sobreviver ao comando (como BearerBarEditCommand)
    ObjectId m_groupId = 0;
    BarcodeSpec m_beforeSpec;
    BarcodeSpec m_afterSpec;
    bool m_hasBefore = false;
    bool m_hasAfter = false;

    std::shared_ptr<DocumentObject> m_beforeRoot;
    std::shared_ptr<DocumentObject> m_afterRoot;
    std::vector<std::shared_ptr<DocumentObject>> m_beforeContent;
    std::vector<std::shared_ptr<DocumentObject>> m_afterContent;
};

class Barcode {
public:
    Barcode() = default;
    explicit Barcode(const BarcodeSpec& spec);

    const BarcodeSpec& spec() const;
    void setSpecOnly(const BarcodeSpec& spec); // só grava; não regenera, não toca o Document

    ObjectId objectId() const;
    QString displayName() const;

    // Geometria pura (sem Document): barras em pontos, origem local (0,0).
    BarcodeEncoding buildEncoding() const;
    QVector<QRectF> buildBarRectsPt() const;

    ObjectId applyTo(Document& doc, PageId page, LayerId layer); // 0 = nada criado
    bool regenerate(Document& doc);                             // substitui, não acumula (0x18005b7f0)

    QJsonObject toMetadata() const;
    static std::optional<Barcode> fromMetadata(const QJsonObject& json, const Document& doc);

private:
    friend class BarcodeManager;
    BarcodeSpec m_spec;
    ObjectId m_groupId = 0;
};

class BarcodeManager {
public:
    explicit BarcodeManager(Document& document);
    void setUndoStack(UndoStack* stack);

    // Add Barcode: cria com defaults medidos e empilha UMA ação.
    ObjectId addBarcode(PageId page, LayerId layer);
    ObjectId addBarcode(PageId page, LayerId layer, const BarcodeSpec& spec);

    Barcode* find(ObjectId groupId);
    const QVector<Barcode>& barcodes() const;

    // Cada setter valida antes e empilha UMA ação (D6); false = recusado.
    bool setCode(ObjectId groupId, const QString& code);
    bool setType(ObjectId groupId, BarcodeType type);
    bool setNarrowBarRatio(ObjectId groupId, std::optional<double> ratio);
    bool setNarrowBarWidthAndRatio(ObjectId groupId,
                                   std::optional<double> widthMm,
                                   std::optional<double> ratio);

    bool loadFromMetadata();
    bool saveToMetadata() const;
    QJsonObject toMetadata() const;

private:
    friend class BarcodeEditCommand;
    void onBarcodeRestored(ObjectId groupId, const BarcodeSpec& spec, bool present);
    bool applyEdit(ObjectId groupId, const BarcodeSpec& normalized);

    Document* m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    QVector<Barcode> m_barcodes;
};

} // namespace ArtPlus
