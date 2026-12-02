// F-018 — Variáveis backend unit tests.
// Evidence: docs/features/F-018.md, ADR-018-variables.md (D7), laudo
// docs/audit/F-018-audit-20261201-r1.md (§Divergências 13 e 14).
// Subsistema Gvv* do ArtPro+ v24.03.10017: 27 funções exportadas em VariablesViewLayer.dll.
// Este teste cobre funcionalidades backend sem QWidget/QDialog/QMenu/QAction.
//
// Contrato honesto do código em 2026-12-01 (o que este arquivo assegura):
//  - `Variable` nasce desabilitada (`m_enabled = false`, ADR-018 D6); `addVariable` habilita (D7.1).
//  - `loadFromMetadata`, `saveToMetadata` e `UpdateGraph` devolvem `false` (TODO(F-018), laudo r1
//    §Divergências 7 e 8): nenhum deles é testado como sucesso.
//  - `setParams` grava por grupo, mas NÃO empilha `VariableEditCommand` (D6 pendente) e não há
//    getter de params por grupo no header — por isso só o contrato de erro é verificável.
//  - Não há estado de erro observável (`s_hasError` é privado, sem accessor) nem leitura de
//    `SetShowVariableNames`: esses grupos da D7 ficam registrados como lacuna, não como PASS.
//
// Tolerância declarada pela ADR-018 D7 para o módulo (usada nas comparações numéricas reais).

#include <QtTest/QtTest>
#include <QJsonArray>
#include <QJsonObject>
#include <QRectF>

#include "src/prepress/variables.h"

using namespace ArtPlus;

static constexpr double kVariablesTolPt_F018 = 0.03;

class TestVariablesF018 : public QObject {
    Q_OBJECT
private slots:
    // F-018: Testa igualdade de GvVariant com valores double.
    void testVariantEquality() {
        GvVariant v1(3.14);
        GvVariant v2(3.14);
        QCOMPARE(v1, v2);
    }

    // F-018: Testa variante default (vazia).
    void testVariantDefault() {
        GvVariant v;
        QVERIFY(v.isEmpty());
    }

    // F-018: Testa ParseExpression com expressão booleana simples.
    void testParseExpressionAnd() {
        int flags = 0;
        bool ok = VariablesPlugin::ParseExpression(QString("true && false"), flags);
        QVERIFY(ok);
        QCOMPARE(flags, 1);
    }

    // F-018: Testa que VariablesAreEnabled retorna false inicialmente.
    void testVariablesAreInitiallyDisabled() {
        QVERIFY(!VariablesPlugin::VariablesAreEnabled());
    }

    // F-018: Testa formatação de valor no GvVariant.
    void testFormatForDisplay() {
        GvVariant v(2.5);
        QString displayed = VariablesPlugin::FormatForDisplay(v);
        QVERIFY(!displayed.isEmpty());
    }

    // -----------------------------------------------------------------------
    // Novos slots — cobrem ADR-018 D7 e o contrato honesto das partes pendentes.
    // -----------------------------------------------------------------------

    // F-018 / ADR-018 D2 — discriminação de tipo do GvVariant.
    void testVariantTypeDiscrimination_F018() {
        QVERIFY(GvVariant().type == GvVariant::Empty);
        QVERIFY(GvVariant(1).type == GvVariant::Int);
        QVERIFY(GvVariant(1.0).type == GvVariant::Double);
        QVERIFY(GvVariant(QStringLiteral("x")).type == GvVariant::String);

        // Tipos diferentes nunca são iguais, mesmo com valor textual equivalente.
        QVERIFY(GvVariant(1) != GvVariant(1.0));
        QVERIFY(GvVariant(QStringLiteral("1")) != GvVariant(1));
        QVERIFY(GvVariant() == GvVariant());

        QVERIFY(GvVariant(2.5) == GvVariant(2.5));
        QVERIFY(GvVariant(2.5) != GvVariant(2.6));
    }

    // F-018 / ADR-018 D6 — `Variable` nasce desabilitada; só `addVariable` habilita.
    void testVariableDefaultIsDisabled_F018() {
        Variable fresh;
        QVERIFY(!fresh.enabled());
        QVERIFY(fresh.name().isEmpty());
        QVERIFY(fresh.value().isEmpty());
        QVERIFY(fresh.value().type == GvVariant::Empty);
        QCOMPARE(fresh.displayIndex(), 0);
        QCOMPARE(fresh.displayName(), QStringLiteral("Var 0"));

        // Construtor parametrizado também não habilita (o flag é field, não derivado do nome).
        Variable named(QStringLiteral("escala"), GvVariant(1.5), 7);
        QVERIFY(!named.enabled());
        QCOMPARE(named.displayIndex(), 7);
        QCOMPARE(named.displayName(), QStringLiteral("Var 7"));

        named.setEnabled(true);
        QVERIFY(named.enabled());
        named.setEnabled(false);
        QVERIFY(!named.enabled());

        named.setName(QStringLiteral("outro"));
        QCOMPARE(named.name(), QStringLiteral("outro"));
        named.setValue(GvVariant(9));
        QCOMPARE(named.value().i, 9);
        QVERIFY(named.value().type == GvVariant::Int);
    }

    // F-018 / ADR-018 D7.1 — defaults de `addVariable`: habilitada, nome vazio, "Var 1".
    void testAddVariableDefaults_F018() {
        // Defaults declarados em VariablesParams ("showNames == false", TrimBox).
        VariablesParams defaults;
        QVERIFY(!defaults.enabled);
        QVERIFY(!defaults.showNames);
        QVERIFY(defaults.name.isEmpty());
        QVERIFY(defaults.value.isEmpty());
        QVERIFY(defaults.referenceBox == PageBoxType::TrimBox);
        QVERIFY(defaults.graphSegments.isEmpty());

        VariablesPlugin plugin;
        QVERIFY(!plugin.params().enabled);
        QVERIFY(!plugin.params().showNames);
        QVERIFY(plugin.params().referenceBox == PageBoxType::TrimBox);

        Document doc;
        VariablesManager manager(doc);
        QVERIFY(manager.variables().isEmpty());

        QVERIFY(manager.addVariable(0));                       // PageId 0 é aceito hoje
        QCOMPARE(static_cast<int>(manager.variables().size()), 1);

        const Variable& first = manager.variables().at(0);
        QVERIFY(first.enabled());                              // addVariable habilita (D7.1)
        QVERIFY(first.name().isEmpty());                       // nome é definido depois
        QVERIFY(first.value().isEmpty());                      // value == GvVariant()
        QCOMPARE(first.displayIndex(), 1);
        QCOMPARE(first.displayName(), QStringLiteral("Var 1"));

        QVERIFY(manager.addVariable(0));
        QCOMPARE(static_cast<int>(manager.variables().size()), 2);
        QCOMPARE(manager.variables().at(1).displayIndex(), 2);
        QCOMPARE(manager.variables().at(1).displayName(), QStringLiteral("Var 2"));
        QVERIFY(manager.variables().at(1).enabled());

        // addVariable ainda não grava nada no documento (ADR-018 D4 pendente).
        QVERIFY(doc.metadata().isEmpty());
    }

    // F-018 — `find()` por nome, incluindo a borda de todas as variáveis sem nome.
    void testFindAndRename_F018() {
        Document doc;
        VariablesManager manager(doc);
        QVERIFY(manager.find(QString()) == nullptr);
        QVERIFY(manager.find(QStringLiteral("inexistente")) == nullptr);

        QVERIFY(manager.addVariable(0));
        QVERIFY(manager.addVariable(0));

        Variable* unnamed = manager.find(QString());
        QVERIFY(unnamed != nullptr);
        QCOMPARE(unnamed->displayIndex(), 1);   // nome vazio ⇒ devolve a primeira

        const VariablesManager& cmanager = manager;
        const Variable* cunnamed = cmanager.find(QString());
        QVERIFY(cunnamed != nullptr);
        QCOMPARE(cunnamed->displayIndex(), 1);

        unnamed->setName(QStringLiteral("largura"));
        QVERIFY(manager.find(QStringLiteral("largura")) != nullptr);
        QVERIFY(cmanager.find(QStringLiteral("largura")) != nullptr);
        QCOMPARE(cmanager.find(QStringLiteral("largura"))->displayIndex(), 1);
        QVERIFY(cmanager.find(QStringLiteral("Largura")) == nullptr); // comparação sensível a caixa
        QVERIFY(manager.find(QStringLiteral("inexistente")) == nullptr);
    }

    // F-018 / ADR-018 D7.3 — Get/SetVariableName.
    void testGetSetVariableName_F018() {
        const QString key = QStringLiteral("F018.name.slot");
        QCOMPARE(VariablesPlugin::GetVariableName(key), QString());   // ainda não definido

        VariablesPlugin::SetVariableName(key, QStringLiteral("Escala"));
        QCOMPARE(VariablesPlugin::GetVariableName(key), QStringLiteral("Escala"));

        VariablesPlugin::SetVariableName(key, QStringLiteral("Escala 2"));
        QCOMPARE(VariablesPlugin::GetVariableName(key), QStringLiteral("Escala 2"));

        // Borda: varName vazio é rejeitado e não cria entrada.
        VariablesPlugin::SetVariableName(QString(), QStringLiteral("lixo"));
        QCOMPARE(VariablesPlugin::GetVariableName(QString()), QString());

        // Borda: renomear para vazio é indistinguível de "não definido" (não há flag de definição).
        VariablesPlugin::SetVariableName(QStringLiteral("F018.name.empty"), QString());
        QVERIFY(VariablesPlugin::GetVariableName(QStringLiteral("F018.name.empty")).isEmpty());
    }

    // F-018 / ADR-018 D7.4 — Get/SetValue com os três tipos suportados.
    void testGetSetValue_F018() {
        const QString key = QStringLiteral("F018.value.slot");
        QVERIFY(VariablesPlugin::GetValue(key).isEmpty());
        QVERIFY(VariablesPlugin::GetValue(key).type == GvVariant::Empty);

        VariablesPlugin::SetValue(key, GvVariant(42));
        GvVariant got = VariablesPlugin::GetValue(key);
        QVERIFY(got.type == GvVariant::Int);
        QCOMPARE(got.i, 42);
        QVERIFY(got == GvVariant(42));

        VariablesPlugin::SetValue(key, GvVariant(3.14));
        got = VariablesPlugin::GetValue(key);
        QVERIFY(got.type == GvVariant::Double);
        QVERIFY(qAbs(got.d - 3.14) <= kVariablesTolPt_F018);

        VariablesPlugin::SetValue(key, GvVariant(QStringLiteral("texto")));
        got = VariablesPlugin::GetValue(key);
        QVERIFY(got.type == GvVariant::String);
        QCOMPARE(got.s, QStringLiteral("texto"));

        // Borda: varName vazio não grava (contrato de erro da ADR).
        VariablesPlugin::SetValue(QString(), GvVariant(1));
        QVERIFY(VariablesPlugin::GetValue(QString()).isEmpty());
    }

    // F-018 / ADR-018 D7.5 — formato exato de exibição (não basta "não vazio").
    void testFormatForDisplayContract_F018() {
        // D7.5: 3.14 ⇒ "3,14" (vírgula decimal, duas casas fixas).
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(3.14)), QStringLiteral("3,14"));
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(2.5)), QStringLiteral("2,50"));
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(-1.5)), QStringLiteral("-1,50"));
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(0.0)), QStringLiteral("0,00"));
        // Sem separador de milhar (QString::number não agrupa).
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(1234.5)), QStringLiteral("1234,50"));

        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(42)), QStringLiteral("42"));
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(-7)), QStringLiteral("-7"));
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(0)), QStringLiteral("0"));

        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(QStringLiteral("Texto"))),
                 QStringLiteral("Texto"));
        QCOMPARE(VariablesPlugin::FormatForDisplay(GvVariant(QStringLiteral(""))), QString());

        // Variante vazia não inventa texto.
        QVERIFY(VariablesPlugin::FormatForDisplay(GvVariant()).isEmpty());
    }

    // F-018 / ADR-018 D7.2 e D7.8 — Register/Initialize habilitam, Finalize desabilita.
    void testRegisterInitializeFinalize_F018() {
        VariablesPlugin::Finalize();
        QVERIFY(!VariablesPlugin::VariablesAreEnabled());
        QVERIFY(!VariablesPlugin::GvvVariablesEnabler(0));

        VariablesPlugin::Initialize();
        QVERIFY(VariablesPlugin::VariablesAreEnabled());
        QVERIFY(VariablesPlugin::GvvVariablesEnabler(0));

        VariablesPlugin::Finalize();
        QVERIFY(!VariablesPlugin::VariablesAreEnabled());

        VariablesPlugin::Register();
        QVERIFY(VariablesPlugin::VariablesAreEnabled());

        VariablesPlugin::Finalize();   // restaura o estado global para os demais slots
        QVERIFY(!VariablesPlugin::VariablesAreEnabled());
    }

    // F-018 / ADR-018 D7.6 — estado de erro.
    // LACUNA: `s_hasError` é privado e não há accessor (nem em VariablesParams), portanto a
    // limpeza em si não é observável. O que este slot prova é a ausência de efeito colateral.
    void testCleanupErrorsHasNoObservableEffect_F018() {
        const QString nameKey = QStringLiteral("F018.err.name");
        const QString valueKey = QStringLiteral("F018.err.value");
        VariablesPlugin::SetVariableName(nameKey, QStringLiteral("Alvo"));
        VariablesPlugin::SetValue(valueKey, GvVariant(7.5));

        VariablesPlugin::UpdateErrorState();
        QCOMPARE(VariablesPlugin::GetVariableName(nameKey), QStringLiteral("Alvo"));
        QVERIFY(VariablesPlugin::GetValue(valueKey).type == GvVariant::Double);

        VariablesPlugin::CleanupErrors();
        VariablesPlugin::CleanupErrors();   // idempotente: segunda chamada não altera estado
        QCOMPARE(VariablesPlugin::GetVariableName(nameKey), QStringLiteral("Alvo"));
        QVERIFY(qAbs(VariablesPlugin::GetValue(valueKey).d - 7.5) <= kVariablesTolPt_F018);
    }

    // F-018 / ADR-018 D7.7 — janela de seleção (backend: sem UI, sem efeito).
    // LACUNA: backend-only por EXISTENCE-FIRST (CAP-20261129-01); comportamento por filtro
    // exigiria UI. Verificável apenas que não altera o estado do subsistema.
    void testSelectionWindowHasNoObservableEffect_F018() {
        const QString key = QStringLiteral("F018.sel.name");
        VariablesPlugin::SetVariableName(key, QStringLiteral("Selecionada"));
        VariablesPlugin::Finalize();
        const bool enabledBefore = VariablesPlugin::VariablesAreEnabled();

        VariablesPlugin::ShowVariableSelectionWindow(QStringLiteral("escala"), 0);
        VariablesPlugin::ShowVariableSelectionWindow(QString(), 0);
        ChangeVariableClicked(key);            // função livre delega para o membro estático

        QCOMPARE(VariablesPlugin::VariablesAreEnabled(), enabledBefore);
        QCOMPARE(VariablesPlugin::GetVariableName(key), QStringLiteral("Selecionada"));
    }

    // F-018 — `SetShowVariableNames` não tem leitura pública (`s_showNames` privado).
    // LACUNA declarada: só é possível provar que a chamada não corrompe o restante do estado.
    void testSetShowVariableNamesHasNoObservableEffect_F018() {
        const QString key = QStringLiteral("F018.show.name");
        VariablesPlugin::SetVariableName(key, QStringLiteral("Visivel"));
        VariablesPlugin::SetShowVariableNames(true);
        QCOMPARE(VariablesPlugin::GetVariableName(key), QStringLiteral("Visivel"));
        VariablesPlugin::SetShowVariableNames(false);
        QCOMPARE(VariablesPlugin::GetVariableName(key), QStringLiteral("Visivel"));
    }

    // F-018 — ParseExpression: casos verdadeiros e falsos do contrato atual.
    void testParseExpressionEdge_F018() {
        int flags = -1;
        QVERIFY(!VariablesPlugin::ParseExpression(QString(), flags));     // vazia ⇒ falha
        QCOMPARE(flags, 0);

        flags = -1;
        QVERIFY(!VariablesPlugin::ParseExpression(QStringLiteral("   "), flags));
        QCOMPARE(flags, 0);

        flags = -1;
        QVERIFY(!VariablesPlugin::ParseExpression(QStringLiteral("a + b"), flags)); // '+' inválido
        QCOMPARE(flags, 0);

        flags = -1;
        QVERIFY(!VariablesPlugin::ParseExpression(QStringLiteral("(a && b"), flags)); // '(' sem par
        QCOMPARE(flags, 0);

        flags = -1;
        QVERIFY(!VariablesPlugin::ParseExpression(QStringLiteral("a && b)"), flags));  // ')' órfão
        QCOMPARE(flags, 0);

        flags = -1;
        QVERIFY(VariablesPlugin::ParseExpression(QStringLiteral("true"), flags));      // literal
        QCOMPARE(flags, 1);

        flags = -1;
        QVERIFY(VariablesPlugin::ParseExpression(QStringLiteral("(a && !b) || c"), flags));
        QCOMPARE(flags, 1);
    }

    // F-018 / ADR-018 D4 — persistência ainda não existe: `loadFromMetadata` devolve `false`
    // e NÃO limpa a lista; `saveToMetadata` devolve `false` e NÃO grava no documento.
    // Laudo r1 §Divergências 8 (antes ambos fingiam sucesso).
    void testPersistenceReportsNotImplemented_F018() {
        Document doc;
        VariablesManager manager(doc);
        QVERIFY(manager.addVariable(0));
        manager.find(QString())->setName(QStringLiteral("Persistida"));

        const int countBefore = static_cast<int>(manager.variables().size());
        const QJsonObject metadataBefore = doc.metadata();

        QVERIFY(!manager.loadFromMetadata());                 // não finge sucesso
        QCOMPARE(static_cast<int>(manager.variables().size()), countBefore); // e não limpa
        QCOMPARE(manager.variables().at(0).name(), QStringLiteral("Persistida"));

        QVERIFY(!manager.saveToMetadata());
        QVERIFY(doc.metadata() == metadataBefore);            // nada gravado no documento
        QCOMPARE(static_cast<int>(manager.variables().size()), countBefore);
        QCOMPARE(manager.variables().at(0).name(), QStringLiteral("Persistida"));
    }

    // F-018 — `toMetadata()` está implementado e descreve a fatia "variables"; ele NÃO é
    // persistência (saveToMetadata devolve false). Serializa só name/enabled por enquanto.
    void testToMetadataShape_F018() {
        Document doc;
        VariablesManager manager(doc);
        QVERIFY(manager.addVariable(0));
        manager.find(QString())->setName(QStringLiteral("Largura"));

        const QJsonObject root = manager.toMetadata();
        QVERIFY(root.contains(QStringLiteral("DocumentMarks")));
        const QJsonObject marks = root.value(QStringLiteral("DocumentMarks")).toObject();
        QCOMPARE(marks.value(QStringLiteral("version")).toInt(), 1);

        const QJsonArray vars = marks.value(QStringLiteral("variables")).toArray();
        QCOMPARE(static_cast<int>(vars.size()), 1);
        const QJsonObject entry = vars.at(0).toObject();
        QCOMPARE(entry.value(QStringLiteral("name")).toString(), QStringLiteral("Largura"));
        QCOMPARE(entry.value(QStringLiteral("enabled")).toBool(), true);
        // Lacuna da D4 (declarada, não asseverada aqui): `value`/`expression`/`referenceBox`
        // ainda não são serializados; fixar a ausência travaria a implementação da D4.
    }

    // F-018 / ADR-018 D6 — `setParams`: groupId 0 é recusado; groupId válido grava na tabela
    // interna, mas NENHUM `VariableEditCommand` é empilhado (undo pendente) e o header não
    // expõe getter de params por grupo, logo o roundtrip não é verificável.
    void testSetParamsContract_F018() {
        Document doc;
        VariablesManager manager(doc);
        UndoStack stack;
        manager.setUndoStack(&stack);

        VariablesParams params;
        params.enabled = true;
        params.name = QStringLiteral("Escala");
        params.value = GvVariant(1.5);
        params.showNames = true;
        params.referenceBox = PageBoxType::MediaBox;

        QVERIFY(!manager.setParams(0, params));   // borda: groupId inválido
        QVERIFY(!stack.canUndo());                // nada empilhado

        QVERIFY(manager.setParams(7, params));    // grava na tabela interna
        QVERIFY(!stack.canUndo());                // honesto: D6 (uma ação de undo) pendente
        QVERIFY(manager.variables().isEmpty());   // não cria Variable
        QVERIFY(doc.metadata().isEmpty());        // não persiste no documento
    }

    // F-018 / ADR-018 D3 — `UpdateGraph` só pode devolver true com gráfico produzido; não há
    // geometria medida, então o contrato honesto é `false` (laudo r1 §Divergências 7).
    void testUpdateGraphIsHonest_F018() {
        QVERIFY(!VariablesPlugin::UpdateGraph(QRectF(10.0, 20.0, 100.0, 50.0)));
        QVERIFY(!VariablesPlugin::UpdateGraph(QRectF()));

        // `UpdateGraphIncludingSaveImpossible` é void e sem efeito observável: só se prova
        // que ele não liga/desliga o subsistema.
        VariablesPlugin::Finalize();
        VariablesPlugin::UpdateGraphIncludingSaveImpossible(QRectF(0.0, 0.0, 10.0, 10.0));
        QVERIFY(!VariablesPlugin::VariablesAreEnabled());

        VariablesPlugin::Initialize();
        VariablesPlugin::UpdateGraphIncludingSaveImpossible(QRectF(0.0, 0.0, 10.0, 10.0));
        QVERIFY(VariablesPlugin::VariablesAreEnabled());

        VariablesPlugin::Finalize();
    }

    // F-018 — `GetExpressionFromVariableName` é void/TODO: não deve alterar nome nem valor.
    void testGetExpressionFromVariableNameHasNoEffect_F018() {
        const QString key = QStringLiteral("F018.expr.name");
        VariablesPlugin::SetVariableName(key, QStringLiteral("Original"));
        VariablesPlugin::SetValue(key, GvVariant(11));

        VariablesPlugin::GetExpressionFromVariableName(key, 0);
        VariablesPlugin::GetExpressionFromVariableName(key, 1);

        QCOMPARE(VariablesPlugin::GetVariableName(key), QStringLiteral("Original"));
        QCOMPARE(VariablesPlugin::GetValue(key).i, 11);
    }
};

QTEST_APPLESS_MAIN(TestVariablesF018)
#include "test_variables.moc"
