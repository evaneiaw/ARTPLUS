#pragma once

// F-016 — Variable Data (backend).
// ADR-016-variable-data.md, D3 (contrato de dados). Backend-only do
// DocumentVariableData.dll (v24.03.10017): CSV → campos/registros, estado de
// template por documento, conversão de texto em objeto variável, navegação de
// registro, vínculo explícito objeto→campo e expansão explícita.
//
// Fronteira (ADR-016 D2): prepress → document. Sem QtWidgets, sem src/ui/,
// sem src/pdf/, sem src/color/, sem src/automation/ e sem incluir variables.h
// (F-018, ADR-016 D7). Nenhuma chamada nativa a DocumentVariableData.dll.
//
// Fora da v1 (ADR-016 D1/L1-L5, declarado e não stub): PDF/VT
// (ExpandDocument/PDFVTExport), barcode/ExternalFile/PlacedArt, políticas de
// cor, Checks/Preflight, Variable Data Messages, persistência e toda a UI.
//
// Evidencia: rag/evidence/F-016/ (50 GHIDRA-DocumentVariableData-* +
// CAP-20261201-03/04/05).

#include "../document/document_model.h"
#include "../document/undo.h"

#include <QChar>
#include <QString>
#include <QStringList>
#include <QVector>

namespace ArtPlus {

class VariableDataTemplateCommand; // comando interno de undo (variable_data.cpp)

// R2.2 — os 4 tipos de mark do binário (strings getMarkType, triagem §6.1).
enum class VariableDataType { AreaText, Barcode, ExternalFile, PlacedArt };

enum class VariableDataError {
    None,
    FileNotReadable,      // QFile não abre
    EmptyFile,            // arquivo vazio
    MissingHeader,        // primeira linha sem campos
    EmptyFieldName,       // cabeçalho com coluna de nome vazio
    DuplicateFieldName,   // duas colunas com o mesmo nome
    WrongColumnCount,     // linha de dados com nº de colunas != cabeçalho
    NoRecords,            // cabeçalho válido e zero linhas de dados
    DatabaseInvalid,      // VariableDatabase::isValid() == false
    DatabaseMissing,      // operação exige template e não há banco
    TemplateAlreadySet,   // segunda criação de template no mesmo documento (R1, exceção medida)
    RecordOutOfRange,     // índice fora de 1..N
    ObjectNotFound,       // ObjectId inexistente no Document
    ObjectWrongType,      // objeto não é ObjectType::Text
    TypeNotSupported,     // Barcode/ExternalFile/PlacedArt na v1
    AlreadyVariableObject,// objeto já convertido (não duplica linha)
    FieldNotFound,        // campo inexistente no cabeçalho
    FieldNameEmpty,       // bindField com nome vazio
    ObjectNotVariable,    // bindField/expand em objeto não convertido
    BindingMissing        // expansão sem vínculo
};

struct VariableDataDiagnostic {
    VariableDataError code = VariableDataError::None;
    int line = 0;         // 1-based; 0 = não aplicável
    QString field;
    QString detail;
};

struct VariableField {
    QString name;         // nome da coluna
    QString value;        // valor no registro
};

struct VariableCsvOptions {
    QChar separator = QLatin1Char(','); // v1: vírgula (sem autodetecção)
    bool skipEmptyLines = true;         // linhas totalmente vazias ignoradas
};

class VariableDatabase {
public:
    // R1.3/R1.4. CSV UTF-8, primeira linha = cabeçalho, vírgula como separador.
    static VariableDatabase fromCsvFile(const QString& path,
                                        const VariableCsvOptions& options = {},
                                        VariableDataDiagnostic* out = nullptr);
    static VariableDatabase fromCsvText(const QString& text,
                                        const VariableCsvOptions& options = {},
                                        VariableDataDiagnostic* out = nullptr);

    bool isValid() const;
    QString sourcePath() const;
    QStringList fieldNames() const;
    int recordCount() const;                  // 0 se inválido
    bool hasField(const QString& field) const;
    QVector<VariableField> recordFields(int recordNumber) const; // 1..N; vazio se inválido
    QString value(int recordNumber, const QString& field, bool* ok = nullptr) const;
    const VariableDataDiagnostic& diagnostic() const;

private:
    bool m_valid = false;
    QString m_sourcePath;
    QStringList m_fieldNames;
    QVector<QVector<QString>> m_records;
    VariableDataDiagnostic m_diagnostic;
};

struct VariableObjectEntry {
    ObjectId objectId = 0;
    VariableDataType type = VariableDataType::AreaText;
    int ordinal = 1;               // n de "Variable Data <tipo> Object <n>", inicia em 1
    QString displayName;           // "Variable Data Text Object 1" (R2.4)
    QString boundField;            // vazio até bindField()
};

class VariableDataTemplate {
public:
    explicit VariableDataTemplate(Document& document);
    ~VariableDataTemplate();
    void setUndoStack(UndoStack* stack);       // nullptr = opera sem undo

    // R1 — estado de template
    bool setDatabase(const VariableDatabase& database); // uma ação de undo
    bool hasDatabase() const;
    const VariableDatabase* database() const;
    int recordCount() const;

    // R4 — navegação (sem undo na v1; ver D5/R4.5)
    int currentRecord() const;                 // 1..N; 0 = sem registro
    bool setCurrentRecord(int recordNumber);   // fora de faixa: false, índice inalterado
    bool firstRecord();
    bool previousRecord();
    bool nextRecord();
    bool lastRecord();
    QVector<VariableField> currentFields() const; // R4.3

    // R2/R3 — conversão e registro de objetos
    bool convertObject(ObjectId objectId, VariableDataType type);
    const QVector<VariableObjectEntry>& variableObjects() const; // registro; entradas órfãs são ignoradas
    const VariableObjectEntry* variableObject(ObjectId objectId) const;

    // Vínculo explícito (D1.5) — não inferido de UI/nome
    bool bindField(ObjectId objectId, const QString& fieldName);
    QString boundField(ObjectId objectId) const;

    // R5.1 — predicado, não exportação
    bool canExport() const;

    // Expansão explícita (D1.6). Atômica: valida tudo antes de alterar.
    bool expandObject(ObjectId objectId);      // uma ação de undo
    bool expandCurrentRecord();                // uma ação de undo para todos os objetos

    VariableDataError lastError() const;
    QString lastErrorText() const;             // mensagem própria do ArtPlus (sem paridade com o original)

private:
    friend class VariableDataTemplateCommand;

    Document* m_document = nullptr;
    UndoStack* m_undoStack = nullptr;
    VariableDatabase m_database;
    int m_currentRecord = 0;
    QVector<VariableObjectEntry> m_objects;
    VariableDataError m_lastError = VariableDataError::None;
};

} // namespace ArtPlus
