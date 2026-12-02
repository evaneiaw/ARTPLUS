#include "variable_data.h"

#include <QFile>

#include <memory>
#include <utility>

namespace ArtPlus {

namespace {

// ---------------------------------------------------------------------------
// Helpers de busca no registro do template (entradas órfãs continuam no
// vetor; quem decide ignorá-las é a operação — ADR-016 D3).
// ---------------------------------------------------------------------------
VariableObjectEntry* findEntry(QVector<VariableObjectEntry>& entries, ObjectId objectId) {
    for (auto& entry : entries) {
        if (entry.objectId == objectId) return &entry;
    }
    return nullptr;
}

const VariableObjectEntry* findEntry(const QVector<VariableObjectEntry>& entries, ObjectId objectId) {
    for (const auto& entry : entries) {
        if (entry.objectId == objectId) return &entry;
    }
    return nullptr;
}

std::shared_ptr<TextObject> textObject(Document& document, ObjectId objectId) {
    return std::dynamic_pointer_cast<TextObject>(document.object(objectId));
}

// R2.4 — "Variable Data <tipo> Object <n>". Só o nome de texto foi medido;
// Barcode/Image/Placed Art reaproveitam o rótulo de UI de R2.2 e nunca são
// criados na v1 (TypeNotSupported).
QString variableTypeUiName(VariableDataType type) {
    switch (type) {
        case VariableDataType::AreaText:     return QStringLiteral("Text");
        case VariableDataType::Barcode:      return QStringLiteral("Barcode");
        case VariableDataType::ExternalFile: return QStringLiteral("Image");
        case VariableDataType::PlacedArt:    return QStringLiteral("Placed Art");
    }
    return QStringLiteral("Text");
}

} // namespace

// ---------------------------------------------------------------------------
// VariableDataTemplateCommand — uma ação de undo por operação (ADR-016 D1.8).
//
// Command::undo/redo recebem apenas o Document, então o comando guarda o
// template (estado em memória + textos alterados). O template deve sobreviver
// aos comandos da pilha — mesmo contrato de CutMarkEditCommand/CutMarkManager:
// quem cria o template (composition root) também é dono do UndoStack.
// ---------------------------------------------------------------------------
class VariableDataTemplateCommand : public Command {
public:
    struct TextChange {
        ObjectId objectId = 0;
        QString beforeText;
        QString afterText;
    };

    VariableDataTemplateCommand(VariableDataTemplate* owner, QString desc)
        : m_owner(owner), m_desc(std::move(desc)) {}

    QString description() const override { return m_desc; }

    void undo(Document& document) const override {
        applyTexts(document, false);
        if (m_setsDatabase) restoreDatabase(false);
        if (m_addsEntry) removeEntry();
    }

    void redo(Document& document) const override {
        if (m_setsDatabase) restoreDatabase(true);
        if (m_addsEntry) addEntry();
        applyTexts(document, true);
    }

    // setDatabase/template: banco e índice de registro antes/depois.
    void captureDatabase(const VariableDatabase& dbBefore, const VariableDatabase& dbAfter,
                         int recordBefore, int recordAfter) {
        m_setsDatabase = true;
        m_dbBefore = dbBefore;
        m_dbAfter = dbAfter;
        m_recordBefore = recordBefore;
        m_recordAfter = recordAfter;
    }

    // convertObject: entrada criada pela conversão. Undo a remove pelo id e
    // redo a reinsere — nunca restaura o vetor inteiro, para não apagar
    // vínculos feitos depois (bindField não empilha undo, ADR-016 D5).
    void captureAddedEntry(const VariableObjectEntry& entry) {
        m_addsEntry = true;
        m_addedEntry = entry;
    }

    // Textos expandidos: undo restaura o texto anterior, redo reaplica o valor.
    void captureTexts(QVector<TextChange> changes) { m_textChanges = std::move(changes); }

private:
    void applyTexts(Document& document, bool after) const {
        for (const auto& change : m_textChanges) {
            if (auto text = textObject(document, change.objectId)) {
                text->setText(after ? change.afterText : change.beforeText);
            }
        }
    }

    void restoreDatabase(bool after) const {
        if (!m_owner) return;
        m_owner->m_database = after ? m_dbAfter : m_dbBefore;
        m_owner->m_currentRecord = after ? m_recordAfter : m_recordBefore;
    }

    void removeEntry() const {
        if (!m_owner) return;
        for (int i = m_owner->m_objects.size() - 1; i >= 0; --i) {
            if (m_owner->m_objects.at(i).objectId == m_addedEntry.objectId) {
                m_owner->m_objects.remove(i);
            }
        }
    }

    void addEntry() const {
        if (!m_owner) return;
        if (findEntry(m_owner->m_objects, m_addedEntry.objectId)) return; // já presente
        m_owner->m_objects.append(m_addedEntry);
    }

    VariableDataTemplate* m_owner = nullptr;
    QString m_desc;
    bool m_setsDatabase = false;
    VariableDatabase m_dbBefore;
    VariableDatabase m_dbAfter;
    int m_recordBefore = 0;
    int m_recordAfter = 0;
    bool m_addsEntry = false;
    VariableObjectEntry m_addedEntry;
    QVector<TextChange> m_textChanges;
};

// =========================================================== VariableDatabase

VariableDatabase VariableDatabase::fromCsvFile(const QString& path,
                                               const VariableCsvOptions& options,
                                               VariableDataDiagnostic* out) {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        VariableDatabase database;
        database.m_valid = false;
        database.m_sourcePath = path;
        database.m_diagnostic.code = VariableDataError::FileNotReadable;
        database.m_diagnostic.line = 0;
        database.m_diagnostic.field.clear();
        database.m_diagnostic.detail = file.errorString();
        if (out) *out = database.m_diagnostic;
        return database;
    }

    const QByteArray bytes = file.readAll();
    file.close();

    // v1: UTF-8 apenas, sem autodetecção de encoding (ADR-016 D3, "Em aberto" 10).
    VariableDatabase database = fromCsvText(QString::fromUtf8(bytes), options, out);
    database.m_sourcePath = path;
    return database;
}

VariableDatabase VariableDatabase::fromCsvText(const QString& text,
                                               const VariableCsvOptions& options,
                                               VariableDataDiagnostic* out) {
    VariableDatabase database;

    const auto fail = [&database, out](VariableDataError code, int line,
                                       const QString& field, const QString& detail) {
        database.m_valid = false;
        database.m_fieldNames.clear();
        database.m_records.clear();
        database.m_diagnostic.code = code;
        database.m_diagnostic.line = line;
        database.m_diagnostic.field = field;
        database.m_diagnostic.detail = detail;
        if (out) *out = database.m_diagnostic;
    };

    QString body = text;
    if (!body.isEmpty() && body.at(0) == QChar(0xFEFF)) body.remove(0, 1); // BOM

    if (body.isEmpty()) {
        fail(VariableDataError::EmptyFile, 0, QString(),
             QStringLiteral("database file is empty"));
        return database;
    }

    // Linhas numeradas (1-based) preservando a posição original para o
    // diagnóstico; só o CR do par CRLF e um separador final são removidos —
    // o conteúdo da célula é lido literalmente (sem trim, sem aspas/escape).
    QVector<QPair<int, QString>> lines;
    {
        const QStringList raw = body.split(QLatin1Char('\n'));
        const bool endsWithNewline = body.endsWith(QLatin1Char('\n'));
        for (int i = 0; i < raw.size(); ++i) {
            QString line = raw.at(i);
            if (line.endsWith(QLatin1Char('\r'))) line.chop(1);
            if (i == raw.size() - 1 && line.isEmpty() && endsWithNewline) continue; // terminador
            if (options.skipEmptyLines && line.isEmpty()) continue;
            lines.append(qMakePair(i + 1, line));
        }
    }

    if (lines.isEmpty()) {
        fail(VariableDataError::EmptyFile, 0, QString(),
             QStringLiteral("database has no lines"));
        return database;
    }

    const int headerLineNumber = lines.first().first;
    const QString headerLine = lines.first().second;
    if (headerLine.isEmpty()) {
        fail(VariableDataError::MissingHeader, headerLineNumber, QString(),
             QStringLiteral("first line has no columns"));
        return database;
    }

    // R1.3 — as colunas do cabeçalho tornam-se os campos do registro.
    const QStringList fieldNames = headerLine.split(options.separator);
    for (const QString& name : fieldNames) {
        if (name.isEmpty()) {
            fail(VariableDataError::EmptyFieldName, headerLineNumber, name,
                 QStringLiteral("header has an empty column name"));
            return database;
        }
    }
    for (int i = 0; i < fieldNames.size(); ++i) {
        if (fieldNames.indexOf(fieldNames.at(i)) != i) {
            fail(VariableDataError::DuplicateFieldName, headerLineNumber, fieldNames.at(i),
                 QStringLiteral("header repeats the column name"));
            return database;
        }
    }

    // R1.4 — cada linha de dados é um registro. Fail-closed: uma linha com
    // contagem de colunas diferente invalida o banco inteiro (ADR-016 D5).
    QVector<QVector<QString>> records;
    for (int i = 1; i < lines.size(); ++i) {
        const int lineNumber = lines.at(i).first;
        const QStringList cells = lines.at(i).second.split(options.separator);
        if (cells.size() != fieldNames.size()) {
            fail(VariableDataError::WrongColumnCount, lineNumber, QString(),
                 QStringLiteral("expected %1 columns, found %2")
                     .arg(fieldNames.size())
                     .arg(cells.size()));
            return database;
        }
        records.append(cells.toVector());
    }

    if (records.isEmpty()) {
        fail(VariableDataError::NoRecords, headerLineNumber, QString(),
             QStringLiteral("header is valid but there are no data rows"));
        return database;
    }

    database.m_valid = true;
    database.m_fieldNames = fieldNames;
    database.m_records = records;
    database.m_diagnostic = VariableDataDiagnostic(); // None
    if (out) *out = database.m_diagnostic;
    return database;
}

bool VariableDatabase::isValid() const { return m_valid; }

QString VariableDatabase::sourcePath() const { return m_sourcePath; }

QStringList VariableDatabase::fieldNames() const { return m_fieldNames; }

int VariableDatabase::recordCount() const {
    return m_valid ? m_records.size() : 0;
}

bool VariableDatabase::hasField(const QString& field) const {
    return m_valid && m_fieldNames.contains(field);
}

QVector<VariableField> VariableDatabase::recordFields(int recordNumber) const {
    QVector<VariableField> fields;
    if (!m_valid || recordNumber < 1 || recordNumber > m_records.size()) return fields;

    const QVector<QString>& row = m_records.at(recordNumber - 1);
    const int count = qMin(m_fieldNames.size(), row.size()); // iguais por construção
    fields.reserve(count);
    for (int i = 0; i < count; ++i) {
        VariableField field;
        field.name = m_fieldNames.at(i);
        field.value = row.at(i);
        fields.append(field);
    }
    return fields;
}

QString VariableDatabase::value(int recordNumber, const QString& field, bool* ok) const {
    if (ok) *ok = false;
    if (!m_valid || recordNumber < 1 || recordNumber > m_records.size()) return QString();

    const int column = m_fieldNames.indexOf(field);
    if (column < 0) return QString();

    if (ok) *ok = true;
    return m_records.at(recordNumber - 1).at(column);
}

const VariableDataDiagnostic& VariableDatabase::diagnostic() const { return m_diagnostic; }

// =========================================================== VariableDataTemplate

VariableDataTemplate::VariableDataTemplate(Document& document)
    : m_document(&document) {}

VariableDataTemplate::~VariableDataTemplate() = default;

void VariableDataTemplate::setUndoStack(UndoStack* stack) { m_undoStack = stack; }

bool VariableDataTemplate::setDatabase(const VariableDatabase& database) {
    m_lastError = VariableDataError::None;

    // D5: segunda criação de template falha (exceção medida — o item do menu
    // fica cinza em documento já template). Estado anterior preservado.
    if (hasDatabase()) {
        m_lastError = VariableDataError::TemplateAlreadySet;
        return false;
    }
    if (!database.isValid()) {
        m_lastError = VariableDataError::DatabaseInvalid;
        return false;
    }

    const VariableDatabase databaseBefore = m_database; // inválido
    const int recordBefore = m_currentRecord;

    m_database = database;
    m_currentRecord = database.recordCount() > 0 ? 1 : 0; // R1.4/R4.1: "Record 1 of N"

    if (m_undoStack) {
        // R1.6: a conversão em template é desfazível (SetTemplateAsAction).
        // TODO(F-016): o rótulo de undo não foi medido na UI (spec R1.6); usa
        // o nome do comando de menu, que é contrato próprio do ArtPlus.
        auto command = std::make_unique<VariableDataTemplateCommand>(
            this, QStringLiteral("Convert To Variable Data Template"));
        command->captureDatabase(databaseBefore, m_database, recordBefore, m_currentRecord);
        m_undoStack->push(std::move(command));
    }
    return true;
}

bool VariableDataTemplate::hasDatabase() const { return m_database.isValid(); }

const VariableDatabase* VariableDataTemplate::database() const { return &m_database; }

int VariableDataTemplate::recordCount() const { return m_database.recordCount(); }

int VariableDataTemplate::currentRecord() const { return m_currentRecord; }

bool VariableDataTemplate::setCurrentRecord(int recordNumber) {
    m_lastError = VariableDataError::None;

    const int total = recordCount();
    if (recordNumber < 1 || recordNumber > total) {
        m_lastError = VariableDataError::RecordOutOfRange; // índice anterior preservado
        return false;
    }

    // R4.4: a troca de registro não toca no canvas. D5: sem undo na v1
    // (R4.5 é inferência; revisitar em F-016a).
    m_currentRecord = recordNumber;
    return true;
}

bool VariableDataTemplate::firstRecord() { return setCurrentRecord(1); }

bool VariableDataTemplate::previousRecord() { return setCurrentRecord(m_currentRecord - 1); }

bool VariableDataTemplate::nextRecord() { return setCurrentRecord(m_currentRecord + 1); }

bool VariableDataTemplate::lastRecord() { return setCurrentRecord(recordCount()); }

QVector<VariableField> VariableDataTemplate::currentFields() const {
    // R4.3 — lista de campos do registro corrente (vazia com 0 = sem registro).
    return m_database.recordFields(m_currentRecord);
}

bool VariableDataTemplate::convertObject(ObjectId objectId, VariableDataType type) {
    m_lastError = VariableDataError::None;

    if (!hasDatabase()) {
        m_lastError = VariableDataError::DatabaseMissing;
        return false;
    }

    std::shared_ptr<DocumentObject> object = m_document ? m_document->object(objectId) : nullptr;
    if (!object) {
        m_lastError = VariableDataError::ObjectNotFound;
        return false;
    }
    if (object->type() != ObjectType::Text) {
        m_lastError = VariableDataError::ObjectWrongType;
        return false;
    }
    // D1.3/L5: na v1 só o caso medido (Text Box → AreaText) é aceito.
    if (type != VariableDataType::AreaText) {
        m_lastError = VariableDataError::TypeNotSupported;
        return false;
    }
    if (findEntry(m_objects, objectId)) {
        m_lastError = VariableDataError::AlreadyVariableObject; // sem linha duplicada
        return false;
    }

    VariableObjectEntry entry;
    entry.objectId = objectId;
    entry.type = type;
    entry.ordinal = m_objects.size() + 1; // R2.4: n inicia em 1
    entry.displayName = QStringLiteral("Variable Data %1 Object %2")
                            .arg(variableTypeUiName(type))
                            .arg(entry.ordinal);
    entry.boundField.clear();

    // R2.7: a conversão não altera o texto, a cor nem a geometria do objeto.
    m_objects.append(entry);

    if (m_undoStack) {
        // R2.6: "Undo Create Variable Data Text Object" (medido).
        auto command = std::make_unique<VariableDataTemplateCommand>(
            this, QStringLiteral("Create Variable Data %1 Object").arg(variableTypeUiName(type)));
        command->captureAddedEntry(entry);
        m_undoStack->push(std::move(command));
    }
    return true;
}

const QVector<VariableObjectEntry>& VariableDataTemplate::variableObjects() const {
    return m_objects;
}

const VariableObjectEntry* VariableDataTemplate::variableObject(ObjectId objectId) const {
    return findEntry(m_objects, objectId);
}

bool VariableDataTemplate::bindField(ObjectId objectId, const QString& fieldName) {
    m_lastError = VariableDataError::None;

    VariableObjectEntry* entry = findEntry(m_objects, objectId);
    if (!entry || !m_document || !m_document->object(objectId)) {
        // Entrada órfã é ignorada (ADR-016 D3); não converter também cai aqui.
        m_lastError = VariableDataError::ObjectNotVariable;
        return false;
    }
    if (fieldName.isEmpty()) {
        m_lastError = VariableDataError::FieldNameEmpty; // vínculo anterior preservado
        return false;
    }
    if (!m_database.hasField(fieldName)) {
        m_lastError = VariableDataError::FieldNotFound;  // vínculo anterior preservado
        return false;
    }

    // D5: bindField não empilha ação de undo (vínculo não observado na UI).
    entry->boundField = fieldName;
    return true;
}

QString VariableDataTemplate::boundField(ObjectId objectId) const {
    const VariableObjectEntry* entry = findEntry(m_objects, objectId);
    return entry ? entry->boundField : QString();
}

bool VariableDataTemplate::canExport() const {
    // R5.1 — predicado de habilitação: ≥ 1 objeto variável vivo. Não exporta.
    if (!m_document) return false;
    for (const auto& entry : m_objects) {
        if (m_document->object(entry.objectId)) return true;
    }
    return false;
}

bool VariableDataTemplate::expandObject(ObjectId objectId) {
    m_lastError = VariableDataError::None;

    if (!m_document || !hasDatabase() || m_currentRecord < 1) {
        m_lastError = VariableDataError::DatabaseMissing; // sem banco/registro: nada alterado
        return false;
    }

    const VariableObjectEntry* entry = findEntry(m_objects, objectId);
    if (!entry) {
        m_lastError = VariableDataError::ObjectNotVariable;
        return false;
    }
    std::shared_ptr<TextObject> text = textObject(*m_document, objectId);
    if (!text) {
        m_lastError = VariableDataError::ObjectNotVariable; // objeto removido/órfão
        return false;
    }
    if (entry->boundField.isEmpty()) {
        m_lastError = VariableDataError::BindingMissing;    // nada alterado
        return false;
    }

    bool valueOk = false;
    const QString value = m_database.value(m_currentRecord, entry->boundField, &valueOk);
    if (!valueOk) {
        m_lastError = VariableDataError::FieldNotFound;
        return false;
    }

    const QString before = text->text();
    if (before == value) return true; // célula vazia/valor igual: nada a desfazer

    text->setText(value); // R2.7/D1.6: substitui pelo valor do campo no registro ativo

    if (m_undoStack) {
        // TODO(F-016): rótulo de undo da expansão não foi medido (L4);
        // contrato próprio do ArtPlus.
        auto command = std::make_unique<VariableDataTemplateCommand>(
            this, QStringLiteral("Expand Variable Data"));
        command->captureTexts({VariableDataTemplateCommand::TextChange{objectId, before, value}});
        m_undoStack->push(std::move(command));
    }
    return true;
}

bool VariableDataTemplate::expandCurrentRecord() {
    m_lastError = VariableDataError::None;

    if (!m_document || !hasDatabase() || m_currentRecord < 1) {
        m_lastError = VariableDataError::DatabaseMissing;
        return false;
    }

    // Expansão atômica: valida todos os objetos antes de alterar qualquer texto
    // (ADR-016 D3 — "expandCurrentRecord com qualquer objeto inválido: nenhum
    // texto alterado").
    QVector<VariableDataTemplateCommand::TextChange> changes;
    for (const auto& entry : m_objects) {
        std::shared_ptr<TextObject> text = textObject(*m_document, entry.objectId);
        if (!text) continue; // entrada órfã é ignorada
        if (entry.boundField.isEmpty()) {
            m_lastError = VariableDataError::BindingMissing;
            return false;
        }
        bool valueOk = false;
        const QString value = m_database.value(m_currentRecord, entry.boundField, &valueOk);
        if (!valueOk) {
            m_lastError = VariableDataError::FieldNotFound;
            return false;
        }
        if (text->text() != value) {
            changes.append(VariableDataTemplateCommand::TextChange{entry.objectId,
                                                                  text->text(), value});
        }
    }

    if (changes.isEmpty()) return true; // nada a alterar, nenhuma ação de undo

    for (const auto& change : changes) {
        if (auto text = textObject(*m_document, change.objectId)) {
            text->setText(change.afterText);
        }
    }

    if (m_undoStack) {
        auto command = std::make_unique<VariableDataTemplateCommand>(
            this, QStringLiteral("Expand Variable Data"));
        command->captureTexts(changes);
        m_undoStack->push(std::move(command)); // uma única ação
    }
    return true;
}

VariableDataError VariableDataTemplate::lastError() const { return m_lastError; }

QString VariableDataTemplate::lastErrorText() const {
    // Mensagens próprias do ArtPlus; não reivindicam as strings `CSV: …` do
    // binário (spec F-016 "Em aberto" 10 / ADR-016 D3).
    switch (m_lastError) {
        case VariableDataError::None:
            return QString();
        case VariableDataError::FileNotReadable:
            return QStringLiteral("Variable data: database file cannot be read.");
        case VariableDataError::EmptyFile:
            return QStringLiteral("Variable data: database file is empty.");
        case VariableDataError::MissingHeader:
            return QStringLiteral("Variable data: CSV has no header line.");
        case VariableDataError::EmptyFieldName:
            return QStringLiteral("Variable data: CSV header has an empty column name.");
        case VariableDataError::DuplicateFieldName:
            return QStringLiteral("Variable data: CSV header repeats a column name.");
        case VariableDataError::WrongColumnCount:
            return QStringLiteral("Variable data: a CSV data line has the wrong number of columns.");
        case VariableDataError::NoRecords:
            return QStringLiteral("Variable data: CSV has a header but no records.");
        case VariableDataError::DatabaseInvalid:
            return QStringLiteral("Variable data: database is not valid.");
        case VariableDataError::DatabaseMissing:
            return QStringLiteral("Variable data: this document has no variable data database.");
        case VariableDataError::TemplateAlreadySet:
            return QStringLiteral("Variable data: this document is already a variable data template.");
        case VariableDataError::RecordOutOfRange:
            return QStringLiteral("Variable data: record number is out of range.");
        case VariableDataError::ObjectNotFound:
            return QStringLiteral("Variable data: object not found.");
        case VariableDataError::ObjectWrongType:
            return QStringLiteral("Variable data: object type cannot be converted.");
        case VariableDataError::TypeNotSupported:
            return QStringLiteral("Variable data: variable data type not supported in this version.");
        case VariableDataError::AlreadyVariableObject:
            return QStringLiteral("Variable data: object is already a variable data object.");
        case VariableDataError::FieldNotFound:
            return QStringLiteral("Variable data: field not found in database.");
        case VariableDataError::FieldNameEmpty:
            return QStringLiteral("Variable data: field name is empty.");
        case VariableDataError::ObjectNotVariable:
            return QStringLiteral("Variable data: object is not a variable data object.");
        case VariableDataError::BindingMissing:
            return QStringLiteral("Variable data: object has no bound field.");
    }
    return QString();
}

} // namespace ArtPlus
