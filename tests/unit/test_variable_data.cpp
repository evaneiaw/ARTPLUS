// F-016 — Variable Data (backend) unit tests.
//
// Feature: F-016 (DocumentVariableData.dll, ArtPro+ v24.03.10017).
// Contrato: src/prepress/variable_data.h (header real — as asserções seguem o header e,
// onde divergir da ADR, a divergência é reportada ao orquestrador, não "ajustada" aqui).
// Decisão: docs/decisions/ADR-016-variable-data.md (D1 escopo, D3 contrato/erros, D5
// comportamento não medido, D6 12 casos mínimos).
//
// Cobertura: CSV → campos/registros (R1.3/R1.4), diagnóstico fail-closed (R1), template +
// undo (R1.5/R1.6), conversão de texto preservando conteúdo/cor/geometria (R2.3/R2.4/R2.7),
// conversão rejeitada (R2.1/R2.2), bindField explícito (D1.5), navegação de registro 1..N e
// fora de faixa sem tocar no documento (R4.1–R4.4), canExport (R5.1), expansão atômica
// (D1.6), lastError/lastErrorText.
//
// Sem UI: nenhum QWidget/QDialog/QMenu/QAction; QCoreApplication apenas
// (QTEST_APPLESS_MAIN). Document e UndoStack são os reais de src/document/.
// Fixtures de CSV em disco usam QTemporaryDir.

#include <QtTest/QtTest>

#include <QFile>
#include <QTemporaryDir>

#include <memory>

#include "src/prepress/variable_data.h"

using namespace ArtPlus;

namespace {

// F-016 R1.3/R1.4 — mesmo conteúdo medido em CAP-20261201-03: cabeçalho
// `Name,Price,Code` + 3 registros (`1 of 3`).
QString validCsv()
{
    return QStringLiteral("Name,Price,Code\n"
                          "Widget A,10.50,WA-001\n"
                          "Widget B,12.00,WB-002\n"
                          "Widget C,9.75,WC-003\n");
}

VariableDatabase validDatabase()
{
    VariableDataDiagnostic diagnostic;
    return VariableDatabase::fromCsvText(validCsv(), {}, &diagnostic);
}

// F-016 — objeto submetido a teste: Document real + TextObject real (sem mock).
std::shared_ptr<TextObject> addTextObject(Document& document, const QString& text)
{
    auto object = std::make_shared<TextObject>();
    object->setText(text);
    document.addObject(object);
    return object;
}

QString writeFile(const QTemporaryDir& directory, const QString& name, const QByteArray& content)
{
    const QString path = directory.filePath(name);
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) return QString();
    file.write(content);
    file.close();
    return path;
}

} // namespace

class TestVariableData_F016 : public QObject
{
    Q_OBJECT

private slots:
    // ---------------------------------------------------------------------
    // R1.3/R1.4 — cabeçalho vira campo, cada linha de dados vira registro.
    // D6 caso 1.
    // ---------------------------------------------------------------------
    void csvValidHeaderFieldsAndRecords()
    {
        VariableDataDiagnostic diagnostic;
        diagnostic.code = VariableDataError::NoRecords; // deve ser sobrescrito
        const VariableDatabase database = VariableDatabase::fromCsvText(validCsv(), {}, &diagnostic);

        QVERIFY(database.isValid());
        QCOMPARE(static_cast<int>(database.fieldNames().size()), 3);
        QCOMPARE(database.fieldNames().at(0), QStringLiteral("Name"));
        QCOMPARE(database.fieldNames().at(1), QStringLiteral("Price"));
        QCOMPARE(database.fieldNames().at(2), QStringLiteral("Code"));
        QCOMPARE(database.recordCount(), 3);

        QVERIFY(database.hasField(QStringLiteral("Name")));
        QVERIFY(database.hasField(QStringLiteral("Code")));
        QVERIFY(!database.hasField(QStringLiteral("Nope")));

        // value() por registro, com o flag `ok`.
        bool ok = false;
        QCOMPARE(database.value(1, QStringLiteral("Name"), &ok), QStringLiteral("Widget A"));
        QVERIFY(ok);
        QCOMPARE(database.value(2, QStringLiteral("Price"), &ok), QStringLiteral("12.00"));
        QVERIFY(ok);
        QCOMPARE(database.value(3, QStringLiteral("Code"), &ok), QStringLiteral("WC-003"));
        QVERIFY(ok);

        // Registro fora de 1..N e campo inexistente: valor vazio, ok = false.
        ok = true;
        QCOMPARE(database.value(4, QStringLiteral("Name"), &ok), QString());
        QVERIFY(!ok);
        ok = true;
        QCOMPARE(database.value(1, QStringLiteral("Nope"), &ok), QString());
        QVERIFY(!ok);
        ok = true;
        QCOMPARE(database.value(0, QStringLiteral("Name"), &ok), QString());
        QVERIFY(!ok);

        // recordFields() devolve nome+valor na ordem do cabeçalho.
        const QVector<VariableField> record2 = database.recordFields(2);
        QCOMPARE(static_cast<int>(record2.size()), 3);
        QCOMPARE(record2.at(0).name, QStringLiteral("Name"));
        QCOMPARE(record2.at(0).value, QStringLiteral("Widget B"));
        QCOMPARE(record2.at(1).name, QStringLiteral("Price"));
        QCOMPARE(record2.at(1).value, QStringLiteral("12.00"));
        QCOMPARE(record2.at(2).name, QStringLiteral("Code"));
        QCOMPARE(record2.at(2).value, QStringLiteral("WB-002"));

        // Fronteira: 1 e N válidos; 0 e N+1 vazios.
        QCOMPARE(static_cast<int>(database.recordFields(1).size()), 3);
        QCOMPARE(static_cast<int>(database.recordFields(3).size()), 3);
        QVERIFY(database.recordFields(0).isEmpty());
        QVERIFY(database.recordFields(4).isEmpty());

        // Banco válido não deixa diagnóstico de erro.
        QCOMPARE(database.diagnostic().code, VariableDataError::None);
        QCOMPARE(diagnostic.code, VariableDataError::None);
    }

    // R1.3 — leitura de arquivo em disco (parser real, QTemporaryDir).
    void csvValidFromFile()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        const QString path = writeFile(directory, QStringLiteral("database.csv"),
                                       validCsv().toUtf8());
        QVERIFY(!path.isEmpty());

        VariableDataDiagnostic diagnostic;
        const VariableDatabase database = VariableDatabase::fromCsvFile(path, {}, &diagnostic);

        QVERIFY(database.isValid());
        QCOMPARE(database.sourcePath(), path);
        QCOMPARE(database.recordCount(), 3);
        QCOMPARE(database.value(2, QStringLiteral("Price")), QStringLiteral("12.00"));
        QCOMPARE(diagnostic.code, VariableDataError::None);
    }

    // R1.4 / header `skipEmptyLines = true` — linhas totalmente vazias não viram registro
    // e não deslocam a numeração lógica dos registros.
    void csvSkipsEmptyLinesByDefault()
    {
        const QString text = QStringLiteral("Name,Price,Code\n"
                                            "\n"
                                            "Widget A,10.50,WA-001\n"
                                            "\n"
                                            "Widget B,12.00,WB-002\n"
                                            "Widget C,9.75,WC-003\n"
                                            "\n");
        const VariableDatabase database = VariableDatabase::fromCsvText(text);

        QVERIFY(database.isValid());
        QCOMPARE(database.recordCount(), 3);
        QCOMPARE(database.value(1, QStringLiteral("Name")), QStringLiteral("Widget A"));
        QCOMPARE(database.value(3, QStringLiteral("Name")), QStringLiteral("Widget C"));
    }

    // R1 — arquivo inexistente/ilegível: banco inválido, FileNotReadable, nada criado.
    void csvUnreadableFileFailsClosed()
    {
        QTemporaryDir directory;
        QVERIFY(directory.isValid());
        const QString path = directory.filePath(QStringLiteral("missing.csv"));

        VariableDataDiagnostic diagnostic;
        const VariableDatabase database = VariableDatabase::fromCsvFile(path, {}, &diagnostic);

        QVERIFY(!database.isValid());
        QCOMPARE(database.diagnostic().code, VariableDataError::FileNotReadable);
        QCOMPARE(diagnostic.code, VariableDataError::FileNotReadable);
        QCOMPARE(diagnostic.line, 0);                 // 0 = não aplicável
        QVERIFY(!diagnostic.detail.isEmpty());        // erro do QFile preservado
        QCOMPARE(database.recordCount(), 0);
        QVERIFY(database.fieldNames().isEmpty());
        QVERIFY(database.recordFields(1).isEmpty());
    }

    // R1 — arquivo/CSV vazio: EmptyFile.
    void csvEmptyFailsClosed()
    {
        VariableDataDiagnostic diagnostic;
        const VariableDatabase empty = VariableDatabase::fromCsvText(QString(), {}, &diagnostic);
        QVERIFY(!empty.isValid());
        QCOMPARE(empty.diagnostic().code, VariableDataError::EmptyFile);
        QCOMPARE(diagnostic.code, VariableDataError::EmptyFile);
        QCOMPARE(diagnostic.line, 0);
        QVERIFY(!diagnostic.detail.isEmpty());
        QCOMPARE(empty.recordCount(), 0);

        // Só terminadores de linha também não formam cabeçalho nem registro.
        const VariableDatabase onlyNewlines = VariableDatabase::fromCsvText(QStringLiteral("\n\n"));
        QVERIFY(!onlyNewlines.isValid());
        QCOMPARE(onlyNewlines.diagnostic().code, VariableDataError::EmptyFile);
    }

    // R1 + contrato de `MissingHeader` ("primeira linha sem campos").
    //
    // Observação de contrato (não é falha de teste): como R1.3 define "primeira linha =
    // cabeçalho", um CSV *sem* linha de cabeçalho não é detectável — o conteúdo da primeira
    // linha vira cabeçalho. `MissingHeader` só é alcançável quando a primeira linha existe e
    // está vazia, o que exige `skipEmptyLines = false` (com o default a linha vazia é pulada).
    void csvMissingHeaderFailsClosed()
    {
        VariableCsvOptions options;
        options.skipEmptyLines = false;

        VariableDataDiagnostic diagnostic;
        const VariableDatabase database =
            VariableDatabase::fromCsvText(QStringLiteral("\nName,Price\nWidget A,10.50\n"),
                                          options, &diagnostic);

        QVERIFY(!database.isValid());
        QCOMPARE(database.diagnostic().code, VariableDataError::MissingHeader);
        QCOMPARE(diagnostic.line, 1);
        QCOMPARE(database.recordCount(), 0);
        QVERIFY(database.fieldNames().isEmpty());

        // Contrato declarado (R1.3): sem cabeçalho explícito, a 1ª linha É o cabeçalho.
        const VariableDatabase headerless = VariableDatabase::fromCsvText(
            QStringLiteral("Widget A,10.50,WA-001\nWidget B,12.00,WB-002\n"));
        QVERIFY(headerless.isValid());
        QCOMPARE(static_cast<int>(headerless.fieldNames().size()), 3);
        QCOMPARE(headerless.fieldNames().at(0), QStringLiteral("Widget A"));
        QCOMPARE(headerless.recordCount(), 1);
    }

    // R1 — coluna de cabeçalho com nome vazio: EmptyFieldName.
    void csvEmptyFieldNameFailsClosed()
    {
        VariableDataDiagnostic diagnostic;
        const VariableDatabase database = VariableDatabase::fromCsvText(
            QStringLiteral("Name,,Code\nWidget A,10.50,WA-001\n"), {}, &diagnostic);

        QVERIFY(!database.isValid());
        QCOMPARE(database.diagnostic().code, VariableDataError::EmptyFieldName);
        QCOMPARE(diagnostic.code, VariableDataError::EmptyFieldName);
        QCOMPARE(diagnostic.line, 1);
        QVERIFY(!diagnostic.detail.isEmpty());
        QCOMPARE(database.recordCount(), 0);
        QVERIFY(database.fieldNames().isEmpty());
    }

    // R1 — duas colunas com o mesmo nome: DuplicateFieldName, campo identificado.
    void csvDuplicateFieldNameFailsClosed()
    {
        VariableDataDiagnostic diagnostic;
        const VariableDatabase database = VariableDatabase::fromCsvText(
            QStringLiteral("Name,Price,Name\nWidget A,10.50,WA-001\n"), {}, &diagnostic);

        QVERIFY(!database.isValid());
        QCOMPARE(database.diagnostic().code, VariableDataError::DuplicateFieldName);
        QCOMPARE(diagnostic.line, 1);
        QCOMPARE(diagnostic.field, QStringLiteral("Name"));
        QCOMPARE(database.recordCount(), 0);
        QVERIFY(database.fieldNames().isEmpty());
    }

    // R1 / D5 — linha de dados com nº de colunas diferente invalida o banco INTEIRO
    // (fail-closed, nenhum registro parcial) e aponta a linha 1-based.
    void csvWrongColumnCountFailsClosed()
    {
        VariableDataDiagnostic diagnostic;
        const VariableDatabase database = VariableDatabase::fromCsvText(
            QStringLiteral("Name,Price,Code\nWidget A,10.50,WA-001\nWidget B,12.00\n"),
            {}, &diagnostic);

        QVERIFY(!database.isValid());
        QCOMPARE(database.diagnostic().code, VariableDataError::WrongColumnCount);
        QCOMPARE(diagnostic.line, 3);                 // 1-based, contando o cabeçalho
        QCOMPARE(database.recordCount(), 0);          // nada parcial

        bool ok = true;
        QCOMPARE(database.value(1, QStringLiteral("Name"), &ok), QString());
        QVERIFY(!ok);

        // Fronteira: uma coluna a mais também reprova.
        const VariableDatabase tooMany = VariableDatabase::fromCsvText(
            QStringLiteral("Name,Code\nWidget A,WA-001,EXTRA\n"));
        QVERIFY(!tooMany.isValid());
        QCOMPARE(tooMany.diagnostic().code, VariableDataError::WrongColumnCount);
        QCOMPARE(tooMany.diagnostic().line, 2);
    }

    // R1 — cabeçalho válido e zero linhas de dados: NoRecords.
    void csvNoRecordsFailsClosed()
    {
        VariableDataDiagnostic diagnostic;
        const VariableDatabase database =
            VariableDatabase::fromCsvText(QStringLiteral("Name,Price,Code\n"), {}, &diagnostic);

        QVERIFY(!database.isValid());
        QCOMPARE(database.diagnostic().code, VariableDataError::NoRecords);
        QCOMPARE(diagnostic.code, VariableDataError::NoRecords);
        QCOMPARE(database.recordCount(), 0);
        QVERIFY(database.fieldNames().isEmpty());
    }

    // Header `VariableCsvOptions::separator` — o separador declarado é o usado na leitura.
    void csvSeparatorOptionIsHonored()
    {
        VariableCsvOptions options;
        options.separator = QLatin1Char(';');

        const VariableDatabase database = VariableDatabase::fromCsvText(
            QStringLiteral("Name;Price\nWidget A;10.50\n"), options);

        QVERIFY(database.isValid());
        QCOMPARE(static_cast<int>(database.fieldNames().size()), 2);
        QCOMPARE(database.fieldNames().at(1), QStringLiteral("Price"));
        QCOMPARE(database.value(1, QStringLiteral("Price")), QStringLiteral("10.50"));
    }

    // ---------------------------------------------------------------------
    // R1.5/R1.6 — estado de template no documento e segunda criação rejeitada.
    // D6 caso 3.
    // ---------------------------------------------------------------------
    void templateSetDatabaseAndSecondCreationRejected()
    {
        Document document;
        UndoStack stack;
        VariableDataTemplate variableTemplate(document);
        variableTemplate.setUndoStack(&stack);

        // Antes: sem banco, sem registro, predicado de exportação falso.
        QVERIFY(!variableTemplate.hasDatabase());
        QCOMPARE(variableTemplate.recordCount(), 0);
        QCOMPARE(variableTemplate.currentRecord(), 0);
        QVERIFY(variableTemplate.currentFields().isEmpty());
        QVERIFY(!variableTemplate.canExport());
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QVERIFY(variableTemplate.lastErrorText().isEmpty());

        // R1.5/R4.1 — template: banco associado, registro corrente 1, total 3.
        QVERIFY(variableTemplate.setDatabase(validDatabase()));
        QVERIFY(variableTemplate.hasDatabase());
        QVERIFY(variableTemplate.database() != nullptr);
        QVERIFY(variableTemplate.database()->isValid());
        QCOMPARE(variableTemplate.database()->recordCount(), 3);
        QCOMPARE(variableTemplate.recordCount(), 3);
        QCOMPARE(variableTemplate.currentRecord(), 1);
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QVERIFY(variableTemplate.lastErrorText().isEmpty());

        // Exceção medida (R1): documento já template — segunda criação falha e o estado
        // anterior é preservado.
        variableTemplate.nextRecord();
        QCOMPARE(variableTemplate.currentRecord(), 2);
        QVERIFY(!variableTemplate.setDatabase(validDatabase()));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::TemplateAlreadySet);
        QVERIFY(!variableTemplate.lastErrorText().isEmpty());
        QVERIFY(variableTemplate.hasDatabase());
        QCOMPARE(variableTemplate.recordCount(), 3);
        QCOMPARE(variableTemplate.currentRecord(), 2);
        QCOMPARE(variableTemplate.currentFields().at(0).value, QStringLiteral("Widget B"));

        // Banco inválido: DatabaseInvalid, documento não vira template.
        Document otherDocument;
        VariableDataTemplate otherTemplate(otherDocument);
        const VariableDatabase invalid; // default: isValid() == false
        QVERIFY(!otherTemplate.setDatabase(invalid));
        QCOMPARE(otherTemplate.lastError(), VariableDataError::DatabaseInvalid);
        QVERIFY(!otherTemplate.hasDatabase());
        QCOMPARE(otherTemplate.currentRecord(), 0);
    }

    // R1.6/D1.8 — a criação do template empilha UMA ação de undo e volta ao estado anterior.
    void templateUndoRedo()
    {
        Document document;
        UndoStack stack;
        VariableDataTemplate variableTemplate(document);
        variableTemplate.setUndoStack(&stack);

        QVERIFY(!stack.canUndo());
        QVERIFY(variableTemplate.setDatabase(validDatabase()));
        QVERIFY(stack.canUndo());
        QVERIFY(stack.undoDescription().contains(QStringLiteral("Variable Data Template")));

        // undo: documento deixa de ser template, nenhum registro corrente.
        stack.undo(document);
        QVERIFY(!variableTemplate.hasDatabase());
        QCOMPARE(variableTemplate.recordCount(), 0);
        QCOMPARE(variableTemplate.currentRecord(), 0);
        QVERIFY(variableTemplate.currentFields().isEmpty());

        // redo: banco e registro 1 restaurados.
        QVERIFY(stack.canRedo());
        stack.redo(document);
        QVERIFY(variableTemplate.hasDatabase());
        QCOMPARE(variableTemplate.recordCount(), 3);
        QCOMPARE(variableTemplate.currentRecord(), 1);
        QCOMPARE(variableTemplate.currentFields().at(0).value, QStringLiteral("Widget A"));
    }

    // ---------------------------------------------------------------------
    // R2.3/R2.4/R2.7 — conversão de Text → AreaText preserva texto, cor e geometria.
    // D6 caso 6.
    // ---------------------------------------------------------------------
    void convertTextObjectPreservesContent()
    {
        Document document;
        UndoStack stack;
        VariableDataTemplate variableTemplate(document);
        variableTemplate.setUndoStack(&stack);
        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        text->setFontFamily(QStringLiteral("Enfocus Sans Bold"));
        text->setFontSize(24.0f);
        text->setBold(true);
        text->fillStroke().fill = Color::cmyk(0.0f, 1.0f, 1.0f, 0.0f); // vermelho medido
        QTransform transform;
        transform.translate(71.32, 10.16);
        transform.rotate(0.0);
        text->setTransform(transform);
        const ObjectId textId = text->id();
        QVERIFY(textId != 0);

        const Color fillBefore = text->fillStroke().fill;
        const Color strokeBefore = text->fillStroke().stroke;
        const QTransform transformBefore = text->transform();
        const QString fontBefore = text->fontFamily();
        const float sizeBefore = text->fontSize();

        QVERIFY(variableTemplate.convertObject(textId, VariableDataType::AreaText));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);

        // R3/R2.4 — linha do painel: nome e ordinal medidos.
        QCOMPARE(static_cast<int>(variableTemplate.variableObjects().size()), 1);
        const VariableObjectEntry* entry = variableTemplate.variableObject(textId);
        QVERIFY(entry != nullptr);
        QCOMPARE(entry->objectId, textId);
        QCOMPARE(entry->type, VariableDataType::AreaText);
        QCOMPARE(entry->ordinal, 1);
        QCOMPARE(entry->displayName, QStringLiteral("Variable Data Text Object 1"));
        QVERIFY(entry->boundField.isEmpty());

        // R2.7 — conteúdo, cor e geometria intactos.
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));
        QVERIFY(text->fillStroke().fill == fillBefore);
        QVERIFY(text->fillStroke().stroke == strokeBefore);
        QVERIFY(text->transform() == transformBefore);
        QCOMPARE(text->fontFamily(), fontBefore);
        QCOMPARE(text->fontSize(), sizeBefore);
        QVERIFY(text->bold());

        // A conversão é backend: não marca o documento como modificado (ADR-016 D4).
        QVERIFY(!document.modified());

        // R2.6 — a conversão é uma ação de undo nomeada.
        QVERIFY(stack.canUndo());
        QVERIFY(stack.undoDescription().contains(QStringLiteral("Create Variable Data Text Object")));

        stack.undo(document);
        QVERIFY(variableTemplate.variableObjects().isEmpty());
        QVERIFY(variableTemplate.variableObject(textId) == nullptr);
        QVERIFY(!variableTemplate.canExport());
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));

        stack.redo(document);
        QCOMPARE(static_cast<int>(variableTemplate.variableObjects().size()), 1);
        QCOMPARE(variableTemplate.variableObject(textId)->displayName,
                 QStringLiteral("Variable Data Text Object 1"));
        QVERIFY(variableTemplate.canExport());
    }

    // R2.4 — segundo objeto convertido recebe ordinal 2 (numeração inicia em 1).
    void convertSecondObjectIncrementsOrdinal()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);
        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        auto first = addTextObject(document, QStringLiteral("One"));
        auto second = addTextObject(document, QStringLiteral("Two"));

        QVERIFY(variableTemplate.convertObject(first->id(), VariableDataType::AreaText));
        QVERIFY(variableTemplate.convertObject(second->id(), VariableDataType::AreaText));

        QCOMPARE(static_cast<int>(variableTemplate.variableObjects().size()), 2);
        QCOMPARE(variableTemplate.variableObject(first->id())->ordinal, 1);
        QCOMPARE(variableTemplate.variableObject(second->id())->ordinal, 2);
        QCOMPARE(variableTemplate.variableObject(second->id())->displayName,
                 QStringLiteral("Variable Data Text Object 2"));
    }

    // R2.1/R2.2 + D3 — conversão rejeitada, cada motivo com seu código, sem registro criado.
    // D6 caso 7.
    void convertRejectedCases()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        auto path = std::make_shared<PathObject>();
        document.addObject(path);

        // Sem template: DatabaseMissing.
        QVERIFY(!variableTemplate.convertObject(text->id(), VariableDataType::AreaText));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::DatabaseMissing);
        QVERIFY(variableTemplate.variableObjects().isEmpty());

        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        // Objeto inexistente: ObjectNotFound.
        QVERIFY(!variableTemplate.convertObject(0xFFFFFFFEu, VariableDataType::AreaText));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::ObjectNotFound);

        // Objeto que não é Text: ObjectWrongType.
        QVERIFY(!variableTemplate.convertObject(path->id(), VariableDataType::AreaText));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::ObjectWrongType);

        // Tipos fora da v1: TypeNotSupported (R2.2 preserva o enum, não converte).
        QVERIFY(!variableTemplate.convertObject(text->id(), VariableDataType::Barcode));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::TypeNotSupported);
        QVERIFY(!variableTemplate.convertObject(text->id(), VariableDataType::ExternalFile));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::TypeNotSupported);
        QVERIFY(!variableTemplate.convertObject(text->id(), VariableDataType::PlacedArt));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::TypeNotSupported);

        QVERIFY(variableTemplate.variableObjects().isEmpty());
        QVERIFY(!variableTemplate.canExport());

        // Conversão repetida: AlreadyVariableObject, sem linha duplicada.
        QVERIFY(variableTemplate.convertObject(text->id(), VariableDataType::AreaText));
        QVERIFY(!variableTemplate.convertObject(text->id(), VariableDataType::AreaText));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::AlreadyVariableObject);
        QCOMPARE(static_cast<int>(variableTemplate.variableObjects().size()), 1);
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));
    }

    // ---------------------------------------------------------------------
    // D1.5 — vínculo explícito objeto → campo (não inferido de nome de objeto/UI).
    // D6 caso 8 (parte de vínculo).
    // ---------------------------------------------------------------------
    void bindFieldRules()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);
        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        auto path = std::make_shared<PathObject>();
        document.addObject(path);

        // Objeto ainda não convertido (existe no documento): ObjectNotVariable.
        QVERIFY(!variableTemplate.bindField(text->id(), QStringLiteral("Name")));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::ObjectNotVariable);
        QVERIFY(variableTemplate.boundField(text->id()).isEmpty());

        QVERIFY(variableTemplate.convertObject(text->id(), VariableDataType::AreaText));

        // Vínculo válido.
        QVERIFY(variableTemplate.bindField(text->id(), QStringLiteral("Name")));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QCOMPARE(variableTemplate.boundField(text->id()), QStringLiteral("Name"));

        // Campo inexistente: FieldNotFound e vínculo anterior preservado.
        QVERIFY(!variableTemplate.bindField(text->id(), QStringLiteral("Nope")));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::FieldNotFound);
        QVERIFY(!variableTemplate.lastErrorText().isEmpty());
        QCOMPARE(variableTemplate.boundField(text->id()), QStringLiteral("Name"));

        // Nome vazio: FieldNameEmpty e vínculo anterior preservado.
        QVERIFY(!variableTemplate.bindField(text->id(), QString()));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::FieldNameEmpty);
        QCOMPARE(variableTemplate.boundField(text->id()), QStringLiteral("Name"));

        // Objeto não variável: ObjectNotVariable, nada alterado.
        QVERIFY(!variableTemplate.bindField(path->id(), QStringLiteral("Name")));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::ObjectNotVariable);
        QVERIFY(variableTemplate.boundField(path->id()).isEmpty());

        // Objeto variável removido do Document: entrada órfã é ignorada (ADR-016 D3).
        const ObjectId textId = text->id();
        document.removeObject(textId);
        QVERIFY(!variableTemplate.bindField(textId, QStringLiteral("Price")));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::ObjectNotVariable);
        QCOMPARE(static_cast<int>(variableTemplate.variableObjects().size()), 1); // registro mantido
    }

    // ---------------------------------------------------------------------
    // R4.1–R4.4 — navegação 1..N, campos do registro corrente, fora de faixa preserva
    // o índice e NADA no documento muda (canvas/objetos variáveis).
    // D6 caso 4 e 5.
    // ---------------------------------------------------------------------
    void recordNavigationAndCanvasUnchanged()
    {
        Document document;
        UndoStack stack;
        VariableDataTemplate variableTemplate(document);
        variableTemplate.setUndoStack(&stack);
        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        QVERIFY(variableTemplate.convertObject(text->id(), VariableDataType::AreaText));

        const size_t objectCountBefore = document.objectIds().size();
        const QString textBefore = text->text();
        const int undoDepthRecord = stack.canUndo() ? 1 : 0;
        QCOMPARE(undoDepthRecord, 1);

        // 1 of 3.
        QCOMPARE(variableTemplate.currentRecord(), 1);
        QCOMPARE(static_cast<int>(variableTemplate.currentFields().size()), 3);
        QCOMPARE(variableTemplate.currentFields().at(0).value, QStringLiteral("Widget A"));
        QCOMPARE(variableTemplate.currentFields().at(1).value, QStringLiteral("10.50"));
        QCOMPARE(variableTemplate.currentFields().at(2).value, QStringLiteral("WA-001"));

        // 1 -> 2 -> 3; R4.3: campos acompanham o registro.
        QVERIFY(variableTemplate.nextRecord());
        QCOMPARE(variableTemplate.currentRecord(), 2);
        QCOMPARE(variableTemplate.currentFields().at(0).value, QStringLiteral("Widget B"));
        QCOMPARE(variableTemplate.currentFields().at(1).value, QStringLiteral("12.00"));
        QCOMPARE(variableTemplate.currentFields().at(2).value, QStringLiteral("WB-002"));

        QVERIFY(variableTemplate.nextRecord());
        QCOMPARE(variableTemplate.currentRecord(), 3);
        QCOMPARE(variableTemplate.currentFields().at(0).value, QStringLiteral("Widget C"));
        QCOMPARE(variableTemplate.currentFields().at(1).value, QStringLiteral("9.75"));
        QCOMPARE(variableTemplate.currentFields().at(2).value, QStringLiteral("WC-003"));

        // Fronteira superior: `>` em 3 falha e preserva o índice 3.
        QVERIFY(!variableTemplate.nextRecord());
        QCOMPARE(variableTemplate.lastError(), VariableDataError::RecordOutOfRange);
        QCOMPARE(variableTemplate.currentRecord(), 3);

        // Fora de faixa explícito: 0 e N+1 falham e preservam o índice.
        QVERIFY(!variableTemplate.setCurrentRecord(0));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::RecordOutOfRange);
        QCOMPARE(variableTemplate.currentRecord(), 3);

        QVERIFY(!variableTemplate.setCurrentRecord(4));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::RecordOutOfRange);
        QCOMPARE(variableTemplate.currentRecord(), 3);

        // Volta explícita e fronteira inferior.
        QVERIFY(variableTemplate.setCurrentRecord(2));
        QCOMPARE(variableTemplate.currentRecord(), 2);
        QVERIFY(variableTemplate.firstRecord());
        QCOMPARE(variableTemplate.currentRecord(), 1);
        QVERIFY(!variableTemplate.previousRecord());
        QCOMPARE(variableTemplate.lastError(), VariableDataError::RecordOutOfRange);
        QCOMPARE(variableTemplate.currentRecord(), 1);
        QVERIFY(variableTemplate.lastRecord());
        QCOMPARE(variableTemplate.currentRecord(), 3);
        QVERIFY(variableTemplate.previousRecord());
        QCOMPARE(variableTemplate.currentRecord(), 2);

        // R4.4 — documento inalterado: mesmo texto, mesmos objetos, mesmo registro de
        // objetos variáveis, nenhuma ação de undo nova (D5: navegação não empilha undo).
        QCOMPARE(text->text(), textBefore);
        QCOMPARE(document.objectIds().size(), objectCountBefore);
        QCOMPARE(static_cast<int>(variableTemplate.variableObjects().size()), 1);
        QCOMPARE(variableTemplate.variableObjects().at(0).displayName,
                 QStringLiteral("Variable Data Text Object 1"));
        QVERIFY(stack.undoDescription().contains(QStringLiteral("Create Variable Data Text Object")));
        QVERIFY(!document.modified());
    }

    // ---------------------------------------------------------------------
    // R5.1 — canExport() é predicado: conta apenas objetos variáveis que ainda existem.
    // D6 caso 11.
    // ---------------------------------------------------------------------
    void canExportPredicate()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);

        // Sem banco e sem objetos.
        QVERIFY(!variableTemplate.canExport());

        QVERIFY(variableTemplate.setDatabase(validDatabase()));
        QVERIFY(!variableTemplate.canExport()); // template sem objeto variável

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        QVERIFY(variableTemplate.convertObject(text->id(), VariableDataType::AreaText));
        QVERIFY(variableTemplate.canExport()); // 1 objeto

        // Objeto removido do Document: a entrada continua no registro, mas é órfã e não conta.
        const ObjectId textId = text->id();
        document.removeObject(textId);
        QVERIFY(!variableTemplate.canExport());
        QCOMPARE(static_cast<int>(variableTemplate.variableObjects().size()), 1);
        QVERIFY(variableTemplate.variableObject(textId) != nullptr);

        // Um segundo objeto vivo volta a habilitar.
        auto other = addTextObject(document, QStringLiteral("Other"));
        QVERIFY(variableTemplate.convertObject(other->id(), VariableDataType::AreaText));
        QVERIFY(variableTemplate.canExport());
    }

    // ---------------------------------------------------------------------
    // D1.6 — expansão explícita de um objeto: valor do campo no registro ativo, undo/redo.
    // D6 caso 8.
    // ---------------------------------------------------------------------
    void expandObjectAndUndoRedo()
    {
        Document document;
        UndoStack stack;
        VariableDataTemplate variableTemplate(document);
        variableTemplate.setUndoStack(&stack);
        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        QVERIFY(variableTemplate.convertObject(text->id(), VariableDataType::AreaText));
        QVERIFY(variableTemplate.bindField(text->id(), QStringLiteral("Price")));
        QVERIFY(variableTemplate.setCurrentRecord(2)); // Widget B / 12.00 / WB-002

        QVERIFY(variableTemplate.expandObject(text->id()));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QCOMPARE(text->text(), QStringLiteral("12.00"));

        QVERIFY(stack.undoDescription().contains(QStringLiteral("Expand")));
        stack.undo(document);
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));

        stack.redo(document);
        QCOMPARE(text->text(), QStringLiteral("12.00"));

        // Navegar de registro não reexpande (R4.4): o texto só muda por expansão explícita.
        QVERIFY(variableTemplate.setCurrentRecord(3));
        QCOMPARE(text->text(), QStringLiteral("12.00"));
        QVERIFY(variableTemplate.expandObject(text->id()));
        QCOMPARE(text->text(), QStringLiteral("9.75"));

        // Expandir com o valor já aplicado é sucesso idempotente, sem nova ação de undo.
        const QString undoDescription = stack.undoDescription();
        QVERIFY(variableTemplate.expandObject(text->id()));
        QCOMPARE(stack.undoDescription(), undoDescription);
        QCOMPARE(text->text(), QStringLiteral("9.75"));
    }

    // D1.6/D3 — falhas de expansão de um objeto: texto intacto e erro correto.
    void expandObjectFailures()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        const ObjectId textId = text->id();

        // Sem banco/registro: DatabaseMissing.
        QVERIFY(!variableTemplate.expandObject(textId));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::DatabaseMissing);
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));

        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        // Objeto não convertido: ObjectNotVariable.
        QVERIFY(!variableTemplate.expandObject(textId));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::ObjectNotVariable);
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));

        // Convertido, mas sem vínculo: BindingMissing (nada alterado).
        QVERIFY(variableTemplate.convertObject(textId, VariableDataType::AreaText));
        QVERIFY(!variableTemplate.expandObject(textId));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::BindingMissing);
        QVERIFY(!variableTemplate.lastErrorText().isEmpty());
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));

        // Objeto inexistente no Document: ObjectNotVariable, nada alterado.
        QVERIFY(!variableTemplate.expandObject(0xFFFFFFFDu));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::ObjectNotVariable);
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));
    }

    // D3 — célula vazia é valor válido: a expansão grava texto vazio.
    void expandEmptyCellWritesEmptyText()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);
        const VariableDatabase database = VariableDatabase::fromCsvText(
            QStringLiteral("Name,Code\n,WC-001\n"));
        QVERIFY(database.isValid());
        QVERIFY(variableTemplate.setDatabase(database));

        auto text = addTextObject(document, QStringLiteral("placeholder"));
        QVERIFY(variableTemplate.convertObject(text->id(), VariableDataType::AreaText));
        QVERIFY(variableTemplate.bindField(text->id(), QStringLiteral("Name")));

        bool ok = false;
        QCOMPARE(database.value(1, QStringLiteral("Name"), &ok), QString());
        QVERIFY(ok);

        QVERIFY(variableTemplate.expandObject(text->id()));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QVERIFY(text->text().isEmpty());
    }

    // ---------------------------------------------------------------------
    // D3/D1.8 — expandCurrentRecord() é ATÔMICA: um objeto sem vínculo impede a expansão de
    // TODOS e não empilha ação; com todos válidos, expande em uma única ação de undo.
    // D6 caso 9.
    // ---------------------------------------------------------------------
    void expandCurrentRecordIsAtomic()
    {
        Document document;
        UndoStack stack;
        VariableDataTemplate variableTemplate(document);
        variableTemplate.setUndoStack(&stack);
        QVERIFY(variableTemplate.setDatabase(validDatabase()));

        auto bound = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        auto unbound = addTextObject(document, QStringLiteral("Second Text"));
        QVERIFY(variableTemplate.convertObject(bound->id(), VariableDataType::AreaText));
        QVERIFY(variableTemplate.convertObject(unbound->id(), VariableDataType::AreaText));
        QVERIFY(variableTemplate.bindField(bound->id(), QStringLiteral("Name")));
        QVERIFY(variableTemplate.setCurrentRecord(2)); // Widget B

        // Falha: o 2º objeto não tem vínculo.
        const QString undoBefore = stack.undoDescription();
        QVERIFY(!variableTemplate.expandCurrentRecord());
        QCOMPARE(variableTemplate.lastError(), VariableDataError::BindingMissing);
        QCOMPARE(bound->text(), QStringLiteral("ArtPlus Text Test")); // nenhum texto mudou
        QCOMPARE(unbound->text(), QStringLiteral("Second Text"));
        QCOMPARE(stack.undoDescription(), undoBefore);                // nenhuma ação nova

        // Sucesso: ambos vinculados → os dois textos mudam na mesma ação.
        QVERIFY(variableTemplate.bindField(unbound->id(), QStringLiteral("Code")));
        QVERIFY(variableTemplate.expandCurrentRecord());
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QCOMPARE(bound->text(), QStringLiteral("Widget B"));
        QCOMPARE(unbound->text(), QStringLiteral("WB-002"));

        // Uma única ação restaura os dois textos.
        QVERIFY(stack.undoDescription().contains(QStringLiteral("Expand")));
        stack.undo(document);
        QCOMPARE(bound->text(), QStringLiteral("ArtPlus Text Test"));
        QCOMPARE(unbound->text(), QStringLiteral("Second Text"));

        stack.redo(document);
        QCOMPARE(bound->text(), QStringLiteral("Widget B"));
        QCOMPARE(unbound->text(), QStringLiteral("WB-002"));
    }

    // Sem banco/registro corrente: expandCurrentRecord falha sem tocar nos textos.
    void expandCurrentRecordWithoutDatabaseFails()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);

        auto text = addTextObject(document, QStringLiteral("ArtPlus Text Test"));
        QVERIFY(!variableTemplate.expandCurrentRecord());
        QCOMPARE(variableTemplate.lastError(), VariableDataError::DatabaseMissing);
        QCOMPARE(text->text(), QStringLiteral("ArtPlus Text Test"));
    }

    // ---------------------------------------------------------------------
    // lastError/lastErrorText — contrato do header: código do último erro e mensagem própria
    // do ArtPlus (não reivindica as strings `CSV: …` do binário, "Em aberto" 10).
    // ---------------------------------------------------------------------
    void lastErrorAndMessageLifecycle()
    {
        Document document;
        VariableDataTemplate variableTemplate(document);

        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QVERIFY(variableTemplate.lastErrorText().isEmpty());

        // Sucesso não deixa erro pendente (setDatabase válido).
        QVERIFY(variableTemplate.setDatabase(validDatabase()));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QVERIFY(variableTemplate.lastErrorText().isEmpty());

        // Falha: código e texto preenchidos.
        QVERIFY(!variableTemplate.setCurrentRecord(99));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::RecordOutOfRange);
        const QString outOfRangeText = variableTemplate.lastErrorText();
        QVERIFY(!outOfRangeText.isEmpty());

        // Erros distintos têm mensagens distintas.
        QVERIFY(!variableTemplate.setDatabase(validDatabase()));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::TemplateAlreadySet);
        const QString alreadySetText = variableTemplate.lastErrorText();
        QVERIFY(!alreadySetText.isEmpty());
        QVERIFY(alreadySetText != outOfRangeText);

        // Sucesso subsequente limpa o erro.
        QVERIFY(variableTemplate.setCurrentRecord(1));
        QCOMPARE(variableTemplate.lastError(), VariableDataError::None);
        QVERIFY(variableTemplate.lastErrorText().isEmpty());
    }
};

QTEST_APPLESS_MAIN(TestVariableData_F016)
#include "test_variable_data.moc"
