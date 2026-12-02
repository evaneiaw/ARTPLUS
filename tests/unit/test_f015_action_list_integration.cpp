// F-015 — Action List Integration & Prepress Automation. Unit tests.
// Evidence: docs/features/F-015.md (R1), ADR-017-action-list-integration.md
//
// Escopo real testado (leitura de src/automation/action_list.* e
// src/prepress/automation_engine.*):
//   1. ActionListEngine: ActionType (valores de contrato de arquivo + os tipos
//      de Automation Engine de R1), serializacao/roundtrip de Action e
//      ActionList, isValid/validationError, gravacao, variaveis,
//      saveList/loadList/deleteList e falha honesta de play/playAction/batch
//      (nenhum deles finge sucesso hoje).
//   2. AutomationEngineAdapter desconectado: estado, mapeamento URI<->path,
//      workflows vazios e erros honestos (nullopt/false/{}).
//
// F-015 R1 — acoes de Automation Engine:
//   - `ActionListEngine::ActionType` (escopo de classe; a spec §5.1 escreve
//     `Action::Type`) expoe `AutomationConnect` (75), `AutomationSync` (76) e
//     `AutomationWorkflow` (77), cada um com valor unico, distinto do sentinela
//     de "desconhecido" (`Unknown = 998`, `Custom = 999`) e de todos os demais
//     tipos, e sobrevivendo a toJson/fromJson (Action e ActionList). O int e o
//     contrato de arquivo: `Action::toJson` grava `static_cast<int>(type)`.
//   - `Group` (35) e `Ungroup` (36) tem valores distintos (regressao: o header
//     declarava os dois como 35, o que tornava agrupamento/desagrupamento
//     indistinguiveis no arquivo).
//   - `Action` nao tem campos dedicados `automationHost`/`workflowName`/
//     `syncResources`: os parametros de automacao viajam em `Action::parameters`
//     (QJsonObject, ADR-017 D1). `createAction` preenche somente os defaults
//     declarados desses tres tipos e nao mexe nos tipos de producao.
//   - Nao existe `format_version` no JSON (o campo serializado e "version",
//     string livre, default "1.0" em startRecording) — divergencia com ADR-017 D3.
//   - `validate()` sempre devolve valid=true (stub); a checagem real de nome/
//     acoes existe em ActionList::isValid()/validationError().

#include <QtTest/QtTest>

#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSet>
#include <QTemporaryDir>
#include <QVariant>

#include "../../src/automation/action_list.h"
#include "../../src/prepress/automation_engine.h"
#include "../../src/document/document_model.h"

using namespace ArtPlus;

namespace {

QByteArray compactJson(const QJsonObject& obj) {
    return QJsonDocument(obj).toJson(QJsonDocument::Compact);
}

QJsonObject paramsSample() {
    QJsonObject inner;
    inner["nested"] = 1;
    QJsonObject params;
    params["count"] = 3;
    params["label"] = QStringLiteral("bleed");
    params["inner"] = inner;
    return params;
}

} // namespace

class TestF015ActionListIntegration : public QObject {
    Q_OBJECT

private slots:
    // -----------------------------------------------------------------------
    // ActionType — valores serializados como int, portanto sao contrato de
    // arquivo (Action::toJson grava static_cast<int>(type)).
    // -----------------------------------------------------------------------
    void actionTypeProducaoTemValorEstavel_F015() {
        QCOMPARE(static_cast<int>(ActionListEngine::ActionType::StepRepeat), 40);
        QCOMPARE(static_cast<int>(ActionListEngine::ActionType::Imposition), 41);
        QCOMPARE(static_cast<int>(ActionListEngine::ActionType::Marks), 42);
        QCOMPARE(static_cast<int>(ActionListEngine::ActionType::CutCreaseLines), 43);
        QCOMPARE(static_cast<int>(ActionListEngine::ActionType::Custom), 999);
    }

    void actionTypeDefaultEhCustom_F015() {
        ActionListEngine::Action action;
        QCOMPARE(static_cast<int>(action.type),
                 static_cast<int>(ActionListEngine::ActionType::Custom));
        QVERIFY(action.enabled);
        QVERIFY(!action.continueOnError);
        QCOMPARE(action.repeatCount, 1);
        QCOMPARE(action.delayMs, 0);
    }

    // F-015 R1: os tres tipos de Automation Engine existem, tem valor unico e
    // nao colidem com nenhum outro tipo do enum. Colisao aqui nao e detalhe de
    // estilo: o int do enum e o que vai para o arquivo, logo dois nomes com o
    // mesmo int tornam a acao irrecuperavel no roundtrip.
    void actionTypeAutomationTemValorUnicoEExiste_F015() {
        using AT = ActionListEngine::ActionType;

        const QVector<int> declarados{
            static_cast<int>(AT::NewDocument),
            static_cast<int>(AT::OpenDocument),
            static_cast<int>(AT::SaveDocument),
            static_cast<int>(AT::ExportPDF),
            static_cast<int>(AT::SelectAll),
            static_cast<int>(AT::DeselectAll),
            static_cast<int>(AT::SelectObjects),
            static_cast<int>(AT::SelectByColor),
            static_cast<int>(AT::SelectByLayer),
            static_cast<int>(AT::SelectByType),
            static_cast<int>(AT::InvertSelection),
            static_cast<int>(AT::Move),
            static_cast<int>(AT::Scale),
            static_cast<int>(AT::Rotate),
            static_cast<int>(AT::Skew),
            static_cast<int>(AT::FlipHorizontal),
            static_cast<int>(AT::FlipVertical),
            static_cast<int>(AT::Delete),
            static_cast<int>(AT::Duplicate),
            static_cast<int>(AT::Copy),
            static_cast<int>(AT::Paste),
            static_cast<int>(AT::Cut),
            static_cast<int>(AT::Group),
            static_cast<int>(AT::Ungroup),
            static_cast<int>(AT::StepRepeat),
            static_cast<int>(AT::Imposition),
            static_cast<int>(AT::Marks),
            static_cast<int>(AT::CutCreaseLines),
            static_cast<int>(AT::Trapping),
            static_cast<int>(AT::Separations),
            static_cast<int>(AT::ConvertColor),
            static_cast<int>(AT::ApplyProfile),
            static_cast<int>(AT::Simulate),
            static_cast<int>(AT::Zoom),
            static_cast<int>(AT::Pan),
            static_cast<int>(AT::FitPage),
            static_cast<int>(AT::NextPage),
            static_cast<int>(AT::PrevPage),
            static_cast<int>(AT::Wait),
            static_cast<int>(AT::Message),
            static_cast<int>(AT::Condition),
            static_cast<int>(AT::Loop),
            static_cast<int>(AT::CallActionList),
            static_cast<int>(AT::Import),
            static_cast<int>(AT::Export),
            static_cast<int>(AT::Print),
            // F-015 R1
            static_cast<int>(AT::AutomationConnect),
            static_cast<int>(AT::AutomationSync),
            static_cast<int>(AT::AutomationWorkflow),
            static_cast<int>(AT::Unknown),
            static_cast<int>(AT::Custom),
        };

        QSet<int> unicos;
        for (int valor : declarados) {
            unicos.insert(valor);
        }
        QCOMPARE(static_cast<int>(unicos.size()),
                 static_cast<int>(declarados.size()));

        // Regressao Group/Ungroup (o header declarava os dois como 35).
        QVERIFY2(static_cast<int>(AT::Group) != static_cast<int>(AT::Ungroup),
                 "Group e Ungroup tem o mesmo valor: o arquivo nao distingue "
                 "agrupar de desagrupar");

        const int connect = static_cast<int>(AT::AutomationConnect);
        const int sync = static_cast<int>(AT::AutomationSync);
        const int workflow = static_cast<int>(AT::AutomationWorkflow);
        QVERIFY2(connect != sync,
                 "AutomationConnect e AutomationSync tem o mesmo valor");
        QVERIFY2(connect != workflow,
                 "AutomationConnect e AutomationWorkflow tem o mesmo valor");
        QVERIFY2(sync != workflow,
                 "AutomationSync e AutomationWorkflow tem o mesmo valor");

        // Sentinela de "desconhecido": `Unknown = 998` e `Custom = 999` (default
        // de `Action`, ADR-017 D1). Um tipo de automacao nunca pode ser o
        // sentinela — senao a acao "desconhecida" e a acao de Automation
        // virariam o mesmo valor no arquivo.
        const ActionListEngine::Action defaultAction;
        for (int valor : {connect, sync, workflow}) {
            QVERIFY2(valor != static_cast<int>(AT::Unknown),
                     "tipo de Automation Engine igual a Unknown");
            QVERIFY2(valor != static_cast<int>(AT::Custom),
                     "tipo de Automation Engine igual a Custom");
            QVERIFY2(valor != static_cast<int>(defaultAction.type),
                     "tipo de Automation Engine igual ao default de Action "
                     "(sentinela de desconhecido)");
        }
    }

    // -----------------------------------------------------------------------
    // Serializacao Action
    // -----------------------------------------------------------------------
    void actionJsonRoundTripPreservaTodosOsCampos_F015() {
        ActionListEngine::Action action;
        action.type = ActionListEngine::ActionType::Marks;
        action.name = QStringLiteral("Add cut marks");
        action.description = QStringLiteral("marca de corte 0.5 mm");
        action.parameters = paramsSample();
        action.enabled = false;
        action.continueOnError = true;
        action.repeatCount = 4;
        action.delayMs = 250;

        const QJsonObject json = action.toJson();
        QCOMPARE(json["type"].toInt(),
                 static_cast<int>(ActionListEngine::ActionType::Marks));
        QCOMPARE(json["enabled"].toBool(), false);
        QCOMPARE(json["continueOnError"].toBool(), true);
        QCOMPARE(json["repeatCount"].toInt(), 4);
        QCOMPARE(json["delayMs"].toInt(), 250);
        QCOMPARE(compactJson(json["parameters"].toObject()), compactJson(paramsSample()));

        const ActionListEngine::Action back =
            ActionListEngine::Action::fromJson(json);
        QCOMPARE(static_cast<int>(back.type), static_cast<int>(action.type));
        QCOMPARE(back.name, action.name);
        QCOMPARE(back.description, action.description);
        QCOMPARE(back.enabled, action.enabled);
        QCOMPARE(back.continueOnError, action.continueOnError);
        QCOMPARE(back.repeatCount, action.repeatCount);
        QCOMPARE(back.delayMs, action.delayMs);
        QCOMPARE(compactJson(back.parameters), compactJson(action.parameters));
    }

    void actionJsonDeObjetoVazioUsaDefaults_F015() {
        const ActionListEngine::Action action =
            ActionListEngine::Action::fromJson(QJsonObject());
        QCOMPARE(static_cast<int>(action.type), 0); // NewDocument (toInt() == 0)
        QVERIFY(action.name.isEmpty());
        QVERIFY(action.parameters.isEmpty());
        // toBool()/toInt() sem chave: enabled vira false, repeatCount vira 0.
        QVERIFY(!action.enabled);
        QCOMPARE(action.repeatCount, 0);
    }

    // F-015 R1: o tipo de Automation Engine precisa sobreviver a toJson/fromJson
    // (o formato grava o int do enum, nao o nome) e os tres precisam sair como
    // inteiros distintos no arquivo.
    void actionJsonRoundTripPreservaTiposDeAutomation_F015() {
        using AT = ActionListEngine::ActionType;
        const QVector<AT> tipos{AT::AutomationConnect, AT::AutomationSync,
                                AT::AutomationWorkflow};

        QVector<int> serializados;
        for (AT tipo : tipos) {
            ActionListEngine::Action action;
            action.type = tipo;
            action.name = QStringLiteral("automation");
            action.description = QStringLiteral("F-015 R1");
            action.parameters = paramsSample();
            action.continueOnError = true;
            action.repeatCount = 2;
            action.delayMs = 100;

            const QJsonObject json = action.toJson();
            QCOMPARE(json["type"].toInt(), static_cast<int>(tipo));
            QCOMPARE(json["repeatCount"].toInt(), 2);
            QCOMPARE(json["delayMs"].toInt(), 100);
            QCOMPARE(json["continueOnError"].toBool(), true);
            QCOMPARE(compactJson(json["parameters"].toObject()),
                     compactJson(paramsSample()));

            const ActionListEngine::Action back =
                ActionListEngine::Action::fromJson(json);
            QCOMPARE(static_cast<int>(back.type), static_cast<int>(tipo));
            QCOMPARE(back.name, action.name);
            QCOMPARE(back.description, action.description);
            QCOMPARE(compactJson(back.parameters), compactJson(action.parameters));
            QCOMPARE(back.repeatCount, action.repeatCount);
            QCOMPARE(back.delayMs, action.delayMs);
            QVERIFY(back.continueOnError);

            serializados.append(json["type"].toInt());
        }

        // Tres tipos distintos => tres inteiros distintos gravados.
        QSet<int> distintos;
        for (int valor : serializados) {
            distintos.insert(valor);
        }
        QCOMPARE(static_cast<int>(distintos.size()), 3);
    }

    // -----------------------------------------------------------------------
    // Serializacao ActionList
    // -----------------------------------------------------------------------
    void actionListJsonRoundTripPreservaMetadadosEAcoes_F015() {
        ActionListEngine::ActionList list;
        list.name = QStringLiteral("Batch imposition");
        list.description = QStringLiteral("F-015 roundtrip");
        list.author = QStringLiteral("User");
        list.created = QDateTime(QDate(2026, 11, 30), QTime(10, 20, 30));
        list.modified = QDateTime(QDate(2026, 11, 30), QTime(11, 45, 0));
        list.version = QStringLiteral("1.0");
        list.tags = QStringList{QStringLiteral("prepress"), QStringLiteral("f015")};

        ActionListEngine::Action a1;
        a1.type = ActionListEngine::ActionType::StepRepeat;
        a1.name = QStringLiteral("repeat");
        a1.parameters = paramsSample();
        ActionListEngine::Action a2;
        a2.type = ActionListEngine::ActionType::CutCreaseLines;
        a2.name = QStringLiteral("cut");
        list.actions = QVector<ActionListEngine::Action>{a1, a2};

        const QJsonDocument doc = list.toJson();
        QVERIFY(doc.isObject());
        const QJsonObject root = doc.object();
        QCOMPARE(root["version"].toString(), QStringLiteral("1.0"));
        QCOMPARE(static_cast<int>(root["actions"].toArray().size()), 2);
        QCOMPARE(static_cast<int>(root["tags"].toArray().size()), 2);

        const ActionListEngine::ActionList back =
            ActionListEngine::ActionList::fromJson(doc);
        QCOMPARE(back.name, list.name);
        QCOMPARE(back.description, list.description);
        QCOMPARE(back.author, list.author);
        QCOMPARE(back.version, list.version);
        QCOMPARE(back.created, list.created);
        QCOMPARE(back.modified, list.modified);
        QCOMPARE(back.tags, list.tags);
        QCOMPARE(static_cast<int>(back.actions.size()), 2);
        QCOMPARE(static_cast<int>(back.actions[0].type),
                 static_cast<int>(ActionListEngine::ActionType::StepRepeat));
        QCOMPARE(compactJson(back.actions[0].parameters), compactJson(paramsSample()));
        QCOMPARE(static_cast<int>(back.actions[1].type),
                 static_cast<int>(ActionListEngine::ActionType::CutCreaseLines));
    }

    // F-015 R1: uma lista com os tres tipos de Automation preserva tipo e ordem
    // no roundtrip do documento inteiro (nao so no Action isolado).
    void actionListJsonRoundTripPreservaAcoesDeAutomation_F015() {
        using AT = ActionListEngine::ActionType;
        const QVector<AT> tipos{AT::AutomationConnect, AT::AutomationSync,
                                AT::AutomationWorkflow};

        ActionListEngine::ActionList list;
        list.name = QStringLiteral("Automation batch");
        list.author = QStringLiteral("User");
        list.version = QStringLiteral("1.0");
        for (AT tipo : tipos) {
            ActionListEngine::Action action;
            action.type = tipo;
            action.name = QStringLiteral("automation");
            action.parameters = paramsSample();
            list.actions.append(action);
        }

        const ActionListEngine::ActionList back =
            ActionListEngine::ActionList::fromJson(list.toJson());
        QCOMPARE(static_cast<int>(back.actions.size()), 3);
        for (int i = 0; i < static_cast<int>(tipos.size()); ++i) {
            QCOMPARE(static_cast<int>(back.actions[i].type),
                     static_cast<int>(tipos[i]));
            QCOMPARE(compactJson(back.actions[i].parameters),
                     compactJson(paramsSample()));
        }
        QVERIFY(back.isValid());
    }

    void actionListFromJsonNuloRetornaListaVazia_F015() {
        const ActionListEngine::ActionList list =
            ActionListEngine::ActionList::fromJson(QJsonDocument());
        QVERIFY(list.name.isEmpty());
        QVERIFY(list.actions.isEmpty());
        QVERIFY(!list.isValid());
    }

    void actionListIsValidEValidationError_F015() {
        ActionListEngine::ActionList list;
        QVERIFY(!list.isValid());
        QCOMPARE(list.validationError(), QStringLiteral("Name is empty"));

        list.name = QStringLiteral("only name");
        QVERIFY(!list.isValid());
        QCOMPARE(list.validationError(), QStringLiteral("No actions defined"));

        ActionListEngine::Action action;
        action.type = ActionListEngine::ActionType::Marks;
        list.actions.append(action);
        QVERIFY(list.isValid());
        QVERIFY(list.validationError().isEmpty());
    }

    // -----------------------------------------------------------------------
    // Fabrica e catalogo de acoes
    // -----------------------------------------------------------------------
    void createActionPreservaTipoEParametros_F015() {
        const ActionListEngine::Action action = ActionListEngine::createAction(
            ActionListEngine::ActionType::CutCreaseLines, paramsSample());
        QCOMPARE(static_cast<int>(action.type),
                 static_cast<int>(ActionListEngine::ActionType::CutCreaseLines));
        QCOMPARE(compactJson(action.parameters), compactJson(paramsSample()));
        // createAction nao preenche nome: contrato atual.
        QVERIFY(action.name.isEmpty());
    }

    void availableActionsContemTiposDeProducao_F015() {
        const QStringList actions = ActionListEngine::availableActions();
        QVERIFY(!actions.isEmpty());
        for (const QString& expected :
             {QStringLiteral("StepRepeat"), QStringLiteral("Imposition"),
              QStringLiteral("Marks"), QStringLiteral("CutCreaseLines"),
              QStringLiteral("Trapping"), QStringLiteral("Wait")}) {
            QVERIFY2(actions.contains(expected),
                     qPrintable(QStringLiteral("acao ausente no catalogo: %1").arg(expected)));
        }
    }

    // F-015 R1: a fabrica aceita os tres tipos de Automation sem trocar o tipo
    // nem descartar/alterar os parametros explicitos do chamador.
    void createActionPreservaTiposDeAutomation_F015() {
        using AT = ActionListEngine::ActionType;

        QJsonObject connectParams = paramsSample();
        connectParams["automationHost"] = QStringLiteral("datacenter://ae.local");
        const ActionListEngine::Action connect =
            ActionListEngine::createAction(AT::AutomationConnect, connectParams);
        QCOMPARE(static_cast<int>(connect.type), static_cast<int>(AT::AutomationConnect));
        QCOMPARE(compactJson(connect.parameters), compactJson(connectParams));

        QJsonObject syncParams = paramsSample();
        syncParams["syncResources"] = true;
        const ActionListEngine::Action sync =
            ActionListEngine::createAction(AT::AutomationSync, syncParams);
        QCOMPARE(static_cast<int>(sync.type), static_cast<int>(AT::AutomationSync));
        QCOMPARE(compactJson(sync.parameters), compactJson(syncParams));

        QJsonObject workflowParams = paramsSample();
        workflowParams["workflowName"] = QStringLiteral("WF-Prepress");
        workflowParams["automationHost"] = QStringLiteral("datacenter://ae.local");
        const ActionListEngine::Action workflow =
            ActionListEngine::createAction(AT::AutomationWorkflow, workflowParams);
        QCOMPARE(static_cast<int>(workflow.type),
                 static_cast<int>(AT::AutomationWorkflow));
        QCOMPARE(compactJson(workflow.parameters), compactJson(workflowParams));
    }

    // F-015 R1/§5.1: sem parametros, createAction preenche somente os defaults
    // declarados do tipo e nao contamina os tipos de producao.
    void createActionPreencheDefaultsDeAutomation_F015() {
        using AT = ActionListEngine::ActionType;

        const ActionListEngine::Action connect =
            ActionListEngine::createAction(AT::AutomationConnect);
        QCOMPARE(static_cast<int>(connect.type), static_cast<int>(AT::AutomationConnect));
        QVERIFY(connect.parameters.contains(QStringLiteral("automationHost")));

        const ActionListEngine::Action sync =
            ActionListEngine::createAction(AT::AutomationSync);
        QCOMPARE(static_cast<int>(sync.type), static_cast<int>(AT::AutomationSync));
        QVERIFY(sync.parameters.contains(QStringLiteral("syncResources")));
        QVERIFY(sync.parameters.value(QStringLiteral("syncResources")).isBool());
        QCOMPARE(sync.parameters.value(QStringLiteral("syncResources")).toBool(), false);

        const ActionListEngine::Action workflow =
            ActionListEngine::createAction(AT::AutomationWorkflow);
        QCOMPARE(static_cast<int>(workflow.type),
                 static_cast<int>(AT::AutomationWorkflow));
        QVERIFY(workflow.parameters.contains(QStringLiteral("workflowName")));
        QVERIFY(workflow.parameters.contains(QStringLiteral("automationHost")));

        // Tipos de producao continuam sem parametros implicitos.
        const ActionListEngine::Action marks =
            ActionListEngine::createAction(AT::Marks);
        QCOMPARE(static_cast<int>(marks.type), static_cast<int>(AT::Marks));
        QVERIFY(marks.parameters.isEmpty());
    }

    // F-015 R1: o catalogo publica as tres acoes de Automation exatamente uma
    // vez cada e nao tem nomes duplicados (nome duplicado tornaria a acao
    // ambigua para quem monta a lista pela UI).
    void availableActionsExpoeAcoesDeAutomationSemDuplicatas_F015() {
        const QStringList actions = ActionListEngine::availableActions();
        QVERIFY(!actions.isEmpty());

        QSet<QString> unicos;
        for (const QString& acao : actions) {
            unicos.insert(acao);
        }
        QCOMPARE(static_cast<int>(unicos.size()), static_cast<int>(actions.size()));

        for (const QString& nome : {QStringLiteral("AutomationConnect"),
                                    QStringLiteral("AutomationSync"),
                                    QStringLiteral("AutomationWorkflow")}) {
            QVERIFY2(actions.contains(nome),
                     qPrintable(QStringLiteral(
                         "F-015 R1: availableActions() nao expoe %1").arg(nome)));
            QCOMPARE(static_cast<int>(actions.count(nome)), 1);
        }
    }

    // -----------------------------------------------------------------------
    // Gravacao
    // -----------------------------------------------------------------------
    void gravacaoIniciaNomeiaEPara_F015() {
        ActionListEngine engine;
        QVERIFY(!engine.isRecording());

        engine.startRecording(QStringLiteral("Minha lista"));
        QVERIFY(engine.isRecording());
        QCOMPARE(engine.recordingName(), QStringLiteral("Minha lista"));

        const ActionListEngine::ActionList recorded = engine.recordedList();
        QCOMPARE(recorded.name, QStringLiteral("Minha lista"));
        QCOMPARE(recorded.author, QStringLiteral("User"));
        QCOMPARE(recorded.version, QStringLiteral("1.0"));
        QVERIFY(recorded.actions.isEmpty());
        QVERIFY(recorded.created.isValid());

        engine.stopRecording();
        QVERIFY(!engine.isRecording());
        QVERIFY(engine.recordedList().modified.isValid());
    }

    void gravacaoDefaultUsaUntitled_F015() {
        ActionListEngine engine;
        engine.startRecording();
        QCOMPARE(engine.recordingName(), QStringLiteral("Untitled"));
        engine.stopRecording();
    }

    // -----------------------------------------------------------------------
    // Reproducao — hoje nao executa nada e deve dizer isso (F-015 §8: falha
    // nao e silencio; nada de fingir sucesso).
    // -----------------------------------------------------------------------
    void playFalhaHonestaSemFingirExecucao_F015() {
        ActionListEngine engine;
        ActionListEngine::ActionList list;
        list.name = QStringLiteral("stub");
        ActionListEngine::Action action;
        action.type = ActionListEngine::ActionType::Marks;
        list.actions.append(action);

        int progressCalls = 0;
        engine.setProgressCallback(
            [&progressCalls](int, const QString&) { ++progressCalls; });

        ActionListEngine::ExecutionContext ctx;
        const ActionListEngine::Result result = engine.play(list, ctx);

        QVERIFY(!result.success);
        QVERIFY(!result.error.isEmpty());
        QCOMPARE(result.actionsExecuted, 0);
        QCOMPARE(result.actionsFailed, 0);
        QCOMPARE(progressCalls, 0);
    }

    // Cobertura adicional (laudo r2, item 4): lista vazia tambem precisa falhar
    // com erro visivel e sem disparar o callback de progresso — nada foi
    // executado, entao anunciar progresso seria falso positivo.
    void playListaVaziaFalhaComErroSemCallback_F015() {
        ActionListEngine engine;
        const ActionListEngine::ActionList emptyList;

        int progressCalls = 0;
        engine.setProgressCallback(
            [&progressCalls](int, const QString&) { ++progressCalls; });

        ActionListEngine::ExecutionContext ctx;
        const ActionListEngine::Result result = engine.play(emptyList, ctx);

        QVERIFY(!result.success);
        QVERIFY2(!result.error.isEmpty(),
                 "play() de lista vazia retornou sem mensagem de erro (F-015 §8)");
        QCOMPARE(result.actionsExecuted, 0);
        QCOMPARE(result.actionsFailed, 0);
        QCOMPARE(progressCalls, 0);
    }

    void playActionFalhaHonesta_F015() {
        ActionListEngine engine;
        ActionListEngine::Action action;
        action.type = ActionListEngine::ActionType::Wait;
        ActionListEngine::ExecutionContext ctx;
        const ActionListEngine::Result result = engine.playAction(action, ctx);
        QVERIFY(!result.success);
        // Laudo r2 (item 4): falha honesta exige erro explicito, nao so
        // success=false — sem mensagem o chamador nao sabe que nada rodou.
        QVERIFY2(!result.error.isEmpty(),
                 "playAction reportou falha sem mensagem de erro (F-015 §8)");
        QCOMPARE(result.actionsExecuted, 0);
    }

    void batchProcessReportaTotalSemFingirSucesso_F015() {
        ActionListEngine engine;
        ActionListEngine::ActionList list;
        list.name = QStringLiteral("batch");
        ActionListEngine::ExecutionContext ctx;
        const ActionListEngine::BatchResult result = engine.batchProcess(
            list, QStringList{QStringLiteral("a.pdf"), QStringLiteral("b.pdf")}, ctx);
        QCOMPARE(result.total, 2);
        QCOMPARE(result.succeeded, 0);
        QCOMPARE(result.failed, 0);
        QVERIFY(result.errors.isEmpty());
    }

    void validateListaValidaNaoReportaErro_F015() {
        ActionListEngine engine;
        ActionListEngine::ActionList list;
        list.name = QStringLiteral("valid");
        ActionListEngine::Action action;
        action.type = ActionListEngine::ActionType::Marks;
        list.actions.append(action);

        const ActionListEngine::ValidationResult vr = engine.validate(list);
        QVERIFY(vr.valid);
        QVERIFY(vr.errors.isEmpty());
    }

    // -----------------------------------------------------------------------
    // Persistencia em arquivo
    // -----------------------------------------------------------------------
    void saveLoadRoundTripEmArquivo_F015() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("list.json"));

        ActionListEngine::ActionList list;
        list.name = QStringLiteral("disk");
        list.author = QStringLiteral("User");
        list.version = QStringLiteral("1.0");
        list.created = QDateTime(QDate(2026, 11, 30), QTime(8, 0, 0));
        list.modified = list.created;
        list.tags = QStringList{QStringLiteral("f015")};
        ActionListEngine::Action action;
        action.type = ActionListEngine::ActionType::Trapping;
        action.name = QStringLiteral("trap");
        action.parameters = paramsSample();
        list.actions.append(action);

        ActionListEngine engine;
        engine.saveList(list, path);
        QVERIFY2(QFile::exists(path), "saveList nao gravou o arquivo");

        QFile raw(path);
        QVERIFY(raw.open(QIODevice::ReadOnly));
        const QJsonDocument parsed = QJsonDocument::fromJson(raw.readAll());
        raw.close();
        QVERIFY(parsed.isObject());
        QCOMPARE(static_cast<int>(parsed.object()["actions"].toArray().size()), 1);

        const ActionListEngine::ActionList loaded = engine.loadList(path);
        QCOMPARE(loaded.name, QStringLiteral("disk"));
        QCOMPARE(loaded.tags, list.tags);
        QCOMPARE(static_cast<int>(loaded.actions.size()), 1);
        QCOMPARE(static_cast<int>(loaded.actions[0].type),
                 static_cast<int>(ActionListEngine::ActionType::Trapping));
        QCOMPARE(compactJson(loaded.actions[0].parameters), compactJson(paramsSample()));
    }

    void loadListDeArquivoInexistenteRetornaListaVazia_F015() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        ActionListEngine engine;
        const ActionListEngine::ActionList loaded =
            engine.loadList(dir.filePath(QStringLiteral("nao_existe.json")));
        QVERIFY(loaded.name.isEmpty());
        QVERIFY(loaded.actions.isEmpty());
        QVERIFY(!loaded.isValid());
    }

    void deleteListRemoveArquivoEFalhaSeAusente_F015() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString path = dir.filePath(QStringLiteral("tmp.json"));

        ActionListEngine engine;
        ActionListEngine::ActionList list;
        list.name = QStringLiteral("tmp");
        engine.saveList(list, path);
        QVERIFY(QFile::exists(path));

        QVERIFY(engine.deleteList(path));
        QVERIFY(!QFile::exists(path));
        QVERIFY(!engine.deleteList(path));
    }

    // -----------------------------------------------------------------------
    // Variaveis do engine
    // -----------------------------------------------------------------------
    void variaveisSetGetClear_F015() {
        ActionListEngine engine;
        QVERIFY(!engine.getVariable(QStringLiteral("missing")).isValid());

        engine.setVariable(QStringLiteral("Job_Name"), QStringLiteral("JOB-42"));
        QCOMPARE(engine.getVariable(QStringLiteral("Job_Name")).toString(),
                 QStringLiteral("JOB-42"));

        engine.setVariable(QStringLiteral("Job_Name"), 7);
        QCOMPARE(engine.getVariable(QStringLiteral("Job_Name")).toInt(), 7);

        engine.clearVariables();
        QVERIFY(!engine.getVariable(QStringLiteral("Job_Name")).isValid());
    }

    // -----------------------------------------------------------------------
    // AutomationEngineAdapter — estado desconectado (F-015 R2/R3 e §8)
    // -----------------------------------------------------------------------
    void adapterDesconectadoPorPadrao_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const ConnectionProperties& props = adapter.connectionProperties();
        QVERIFY(!props.connected);
        QCOMPARE(props.serverName, QStringLiteral("No Connection"));
        QVERIFY(!props.version.has_value());
        QVERIFY(props.authMethods.empty());
        QVERIFY(adapter.getAuthenticationMethods().empty());
        QVERIFY(!adapter.getServerVersion().has_value());
    }

    void connectComUriNaoFingeConexao_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        ParamsConnect params;
        params.serverUri = QStringLiteral("  datacenter://ae.local  ");
        params.username = QStringLiteral("user");

        const ConnectionProperties props = adapter.connect(params);
        // v1 nao tem servidor: connect() nao pode reportar connected=true.
        QVERIFY(!props.connected);
        QVERIFY(!adapter.connectionProperties().connected);
        QCOMPARE(adapter.connectionProperties().serverName,
                 QStringLiteral("datacenter://ae.local"));
        QVERIFY(!adapter.getServerVersion().has_value());
    }

    void connectComUriVaziaMantemNoConnection_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);
        const ConnectionProperties props = adapter.connect(ParamsConnect{});
        QVERIFY(!props.connected);
        QCOMPARE(props.serverName, QStringLiteral("No Connection"));
    }

    void disconnectSemConexaoPreviaNaoDisparaCallback_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        int lost = 0;
        adapter.setCallbackOnConnectionLost([&lost]() { ++lost; });

        // Nunca houve conexao real: o callback nao pode ser disparado.
        adapter.disconnect();
        QCOMPARE(lost, 0);

        ParamsConnect params;
        params.serverUri = QStringLiteral("datacenter://ae.local");
        adapter.connect(params);
        adapter.disconnect();
        QCOMPARE(lost, 0);
        QCOMPARE(adapter.connectionProperties().serverName, QStringLiteral("No Connection"));
    }

    void syncResourcesSemServidorRetornaNullopt_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        SyncResourcesParams params;
        params.pathOrUri = QStringLiteral("datacenter://ae.local/job/1");
        params.direction = SyncDirection::Upload;
        QVERIFY(!adapter.syncResources(params).has_value());

        SyncResourcesParams empty;
        QVERIFY(!adapter.syncResources(empty).has_value());
    }

    void syncUriFromServerFalhaSemServidor_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);
        QVERIFY(!adapter.syncUriFromServer(QStringLiteral("datacenter://ae.local/job/1")));
        QVERIFY(!adapter.syncUriFromServer(QString()));
    }

    void mapeamentoUriLocalRoundTrip_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);
        const QString root = QStringLiteral("C:/Jobs/2026");

        // Sem mapeamento registrado a resposta e nullopt (F-011 E5 / F-015 §8).
        QVERIFY(!adapter.mapPathToDataCenterUri(root + QStringLiteral("/a.pdf")).has_value());

        QVERIFY(adapter.setUriMapping(root, QStringLiteral("datacenter://ae/jobs/2026/")));

        const auto asUri = adapter.mapPathToDataCenterUri(root + QStringLiteral("/a.pdf"));
        QVERIFY(asUri.has_value());
        QCOMPARE(asUri.value(), QStringLiteral("datacenter://ae/jobs/2026/a.pdf"));

        const auto rootUri = adapter.mapPathToDataCenterUri(root);
        QVERIFY(rootUri.has_value());
        QCOMPARE(rootUri.value(), QStringLiteral("datacenter://ae/jobs/2026"));

        const auto exact = adapter.mapDataCenterUriToPath(
            QStringLiteral("datacenter://ae/jobs/2026"));
        QVERIFY(exact.has_value());
        QCOMPARE(exact.value(), root);

        // Sem fallback, subcaminho nao resolve.
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("datacenter://ae/jobs/2026/a.pdf"))
                     .has_value());
        // Com fallback, o prefixo registrado e estendido.
        const auto withFallback = adapter.mapDataCenterUriToPath(
            QStringLiteral("datacenter://ae/jobs/2026/a.pdf"), true);
        QVERIFY(withFallback.has_value());
        QCOMPARE(withFallback.value(), QStringLiteral("C:/Jobs/2026/a.pdf"));

        adapter.clearUriMappings();
        QVERIFY(!adapter.mapPathToDataCenterUri(root + QStringLiteral("/a.pdf")).has_value());
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("datacenter://ae/jobs/2026/a.pdf"), true)
                     .has_value());
    }

    void setUriMappingRejeitaEntradaVazia_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);
        QVERIFY(!adapter.setUriMapping(QString(), QStringLiteral("datacenter://ae/x")));
        QVERIFY(!adapter.setUriMapping(QStringLiteral("C:/Jobs"), QString()));
        QVERIFY(!adapter.setUriMapping(QStringLiteral("   "), QStringLiteral("  ")));
    }

    void workflowsVaziosSemServidor_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(adapter.registerWorkflowCategory());
        QVERIFY(adapter.getWorkflows().empty());
        QVERIFY(adapter.getWorkflowParameters(QStringLiteral("inexistente")).empty());
        QVERIFY(!adapter.loadWorkflowVariables(QStringLiteral("inexistente")));
        adapter.refreshSmartNames(); // no-op offline, nao pode quebrar estado
        QVERIFY(adapter.getWorkflows().empty());
    }

    void estadoDeRecursoELinkIndisponivelSemServidor_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);
        QVERIFY(!adapter.isResourceUpToDate(QStringLiteral("C:/Jobs/2026/a.pdf")).has_value());
        QVERIFY(!adapter.isLinkUpToDate(QStringLiteral("C:/Jobs/2026/a.pdf")).has_value());
        QVERIFY(!adapter.AESyncDirectory().has_value());
        QVERIFY(!adapter.getDotGainCurves().size());
        QVERIFY(adapter.getDotShapes().empty());
    }

    void metadadosDeWorkspaceEJobIndisponiveisSemServidor_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);
        QVERIFY(!adapter.getMyWorkspaceSettings().has_value());
        QVERIFY(!adapter.getJobInfo(QStringLiteral("C:/Jobs/2026/a.pdf")).has_value());
        QVERIFY(!adapter.getProductInfo(QStringLiteral("C:/Jobs/2026/a.pdf")).has_value());
        QVERIFY(!adapter.getJobBarcodeProperties(QStringLiteral("C:/Jobs/2026/a.pdf"))
                     .has_value());
    }

    // F-015 §8: nome duplicado de metodo de impressao falha (F-011 E4).
    void metodosDeImpressaoPadraoEDuplicata_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const std::vector<PrintingMethod> standard = adapter.getPrintingMethods();
        QCOMPARE(static_cast<int>(standard.size()), 9);
        for (const PrintingMethod& method : standard) {
            QVERIFY2(!method.custom, qPrintable(method.name));
        }

        QVERIFY(adapter.addPrintingMethod(QStringLiteral("CustomMethod")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 10);
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("CustomMethod")));
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("  ")));
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("Offset")));

        // Os 9 padrao nao sao removiveis; o custom e.
        QVERIFY(!adapter.removePrintingMethod(QStringLiteral("Offset")));
        QVERIFY(adapter.removePrintingMethod(QStringLiteral("CustomMethod")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 9);

        adapter.addPrintingMethod(QStringLiteral("Temp"));
        adapter.refreshPrintingMethods();
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 9);
    }

    void jobETaskIdRejeitamVazioEPreservamTrim_F015() {
        Document doc;
        AutomationEngineAdapter adapter(doc);
        QVERIFY(!adapter.setJobId(QString()));
        QVERIFY(!adapter.setJobId(QStringLiteral("   ")));
        QVERIFY(adapter.setJobId(QStringLiteral("  JOB-42  ")));
        QVERIFY(!adapter.setTaskId(QString()));
        QVERIFY(adapter.setTaskId(QStringLiteral(" TASK-7 ")));
        // disconnect() limpa job/task e volta ao estado "No Connection".
        adapter.disconnect();
        QCOMPARE(adapter.connectionProperties().serverName, QStringLiteral("No Connection"));
        QVERIFY(adapter.setJobId(QStringLiteral("JOB-1")));
    }
};

QTEST_APPLESS_MAIN(TestF015ActionListIntegration)
#include "test_f015_action_list_integration.moc"
