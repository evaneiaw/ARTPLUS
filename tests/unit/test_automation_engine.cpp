// F-011 — Automation Engine / DataCenter integration adapter unit tests.
//
// Object under test: ArtPlus::AutomationEngineAdapter
// (src/prepress/automation_engine.h/.cpp), the v1 disconnected adapter defined by
// F-011 and ADR-017-automation-engine.md.
//
// Evidence backing the expectations asserted here:
//   R1/R2/R3/R5/R14 — GHIDRA-DocumentAutomationEngine-0x180014310, -0x1800143f0,
//                     -0x180014400, -0x180014460, -0x1800144a0
//   R6/R7/R13/R15   — 0x180065b30, 0x1800546f0, 0x1800542b0, 0x180054de0, 0x180053f00
//   R8              — 0x18000bbb0, 0x180066700, 0x1800666a0, 0x180065c50,
//                     0x180065ce0, 0x180065d60, 0x180065dd0
//   R10 / E4        — 0x1800618a0, 0x1800618d0, 0x180061920, 0x180061940, CAP-20261126-01
//   R11/R12         — 0x180065b90, 0x180065a40
//   R4/R9           — 0x180014420, 0x180012c80
//
// v1 rule: no network server exists, so every server-backed operation returns
// nullopt / empty / false instead of pretending success (F-011 E2, E8; spec §9).
// The 9 standard printing methods and the local URI<->path cache work offline.
//
// Deliberately NOT asserted because it is not observable through the public API:
//   · the stored job/task id values (m_jobId/m_taskId have no getter — only the
//     boolean contract of setJobId()/setTaskId() can be checked);
//   · the connection-lost callback firing (R14). It requires
//     ConnectionProperties::connected == true, which connect() never sets in v1
//     (documented in docs/audit/F-011-audit-20261201-r1.md, divergência 5).

#include <QtTest/QtTest>

#include <cstddef>
#include <vector>

#include "../../src/document/document_model.h"
#include "../../src/prepress/automation_engine.h"

using namespace ArtPlus;

namespace {

// CAP-20261126-01: the nine printing methods in the order observed in the
// "Printing Methods" tab of Edit > Options.
const std::vector<QString>& standardMethodNames() {
    static const std::vector<QString> names = {
        QStringLiteral("Offset"),   QStringLiteral("Gravure"),
        QStringLiteral("Flexo"),    QStringLiteral("Letterpress"),
        QStringLiteral("ScreenPrinting"), QStringLiteral("InkJet"),
        QStringLiteral("Toner"),    QStringLiteral("Thermal"),
        QStringLiteral("ElectroInk"),
    };
    return names;
}

bool allMethodsAreStandard(const std::vector<PrintingMethod>& methods) {
    for (const PrintingMethod& method : methods) {
        if (method.custom) {
            return false;
        }
    }
    return true;
}

} // namespace

class TestAutomationEngineAdapter : public QObject {
    Q_OBJECT

private slots:
    // -----------------------------------------------------------------------
    // R1/R3/R4/R5/R15 — estado padrão do adaptador desconectado
    // -----------------------------------------------------------------------
    void estadoDesconectadoPadrao_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const ConnectionProperties& props = adapter.connectionProperties();
        QVERIFY(!props.connected);
        QCOMPARE(props.serverName, QStringLiteral("No Connection"));
        QVERIFY(!props.version.has_value());
        QVERIFY(props.authMethods.empty());

        QVERIFY(adapter.getAuthenticationMethods().empty());
        QVERIFY(!adapter.getServerVersion().has_value());
        QVERIFY(!adapter.AESyncDirectory().has_value());
        QVERIFY(!adapter.getMyWorkspaceSettings().has_value());
    }

    // -----------------------------------------------------------------------
    // R1 / E1 — connect() com URI não finge conexão; URI vazia mantém o rótulo
    // -----------------------------------------------------------------------
    void connectComUriNaoReportaConexao_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        ParamsConnect params;
        params.serverUri = QStringLiteral("  datacenter://ae.local  ");
        params.username = QStringLiteral("operator");
        params.password = QStringLiteral("secret");
        params.useTunneling = true;

        const ConnectionProperties returned = adapter.connect(params);
        QVERIFY(!returned.connected);
        QCOMPARE(returned.serverName, QStringLiteral("datacenter://ae.local"));
        QVERIFY(!returned.version.has_value());
        QVERIFY(returned.authMethods.empty());

        const ConnectionProperties& stored = adapter.connectionProperties();
        QVERIFY(!stored.connected);
        QCOMPARE(stored.serverName, QStringLiteral("datacenter://ae.local"));
        QVERIFY(!adapter.getServerVersion().has_value());
        QVERIFY(adapter.getAuthenticationMethods().empty());

        // URI vazia volta ao rótulo observado no estado desconectado.
        const ConnectionProperties emptyConnect = adapter.connect(ParamsConnect{});
        QCOMPARE(emptyConnect.serverName, QStringLiteral("No Connection"));
        QVERIFY(!emptyConnect.connected);

        ParamsConnect blank;
        blank.serverUri = QStringLiteral("   ");
        const ConnectionProperties blankConnect = adapter.connect(blank);
        QCOMPARE(blankConnect.serverName, QStringLiteral("No Connection"));
        QVERIFY(!blankConnect.connected);
        QVERIFY(!adapter.connectionProperties().connected);
    }

    // -----------------------------------------------------------------------
    // R2/R14 — disconnect() restaura o estado desconectado sem falso callback
    // -----------------------------------------------------------------------
    void disconnectVoltaAoEstadoDesconectadoSemDispararCallback_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        int lostCount = 0;
        adapter.setCallbackOnConnectionLost([&lostCount]() { ++lostCount; });

        // Nunca houve conexão real: o callback não pode disparar.
        adapter.disconnect();
        QCOMPARE(lostCount, 0);

        ParamsConnect params;
        params.serverUri = QStringLiteral("datacenter://ae.local");
        adapter.connect(params);
        adapter.disconnect();
        // connect() v1 nunca atinge connected=true, então R14 é inalcançável.
        QCOMPARE(lostCount, 0);

        const ConnectionProperties& props = adapter.connectionProperties();
        QVERIFY(!props.connected);
        QCOMPARE(props.serverName, QStringLiteral("No Connection"));
        QVERIFY(!props.version.has_value());
        QVERIFY(props.authMethods.empty());

        // disconnect() é idempotente.
        adapter.disconnect();
        QCOMPARE(lostCount, 0);
        QCOMPARE(adapter.connectionProperties().serverName, QStringLiteral("No Connection"));
        QVERIFY(!adapter.getServerVersion().has_value());
    }

    // -----------------------------------------------------------------------
    // R6 / E2 — syncResources() sem servidor
    // -----------------------------------------------------------------------
    void syncResourcesRetornaNulloptSemServidor_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        SyncResourcesParams upload;
        upload.pathOrUri = QStringLiteral("datacenter://ae.local/job/42");
        upload.direction = SyncDirection::Upload;
        QVERIFY(!adapter.syncResources(upload).has_value());

        SyncResourcesParams download;
        download.pathOrUri = QStringLiteral("C:/Jobs/2026/a.pdf");
        download.direction = SyncDirection::Download;
        QVERIFY(!adapter.syncResources(download).has_value());

        // F-011:E2 — nem com o caminho preenchido há resultado de sincronismo.
        SyncResourcesParams blank;
        blank.pathOrUri = QStringLiteral("   ");
        QVERIFY(!adapter.syncResources(blank).has_value());
        QVERIFY(!adapter.syncResources(SyncResourcesParams{}).has_value());
    }

    // -----------------------------------------------------------------------
    // R13 / E2 — syncUriFromServer() continua falso mesmo com mapeamento local
    // -----------------------------------------------------------------------
    void syncUriFromServerFalsoSemServidor_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(!adapter.syncUriFromServer(QStringLiteral("datacenter://ae.local/job/42")));
        QVERIFY(!adapter.syncUriFromServer(QString()));
        QVERIFY(!adapter.syncUriFromServer(QStringLiteral("   ")));

        // Um Cache local de URI não substitui a consulta ao servidor.
        QVERIFY(adapter.setUriMapping(QStringLiteral("C:/Jobs/2026"),
                                      QStringLiteral("datacenter://ae/jobs/2026")));
        QVERIFY(!adapter.syncUriFromServer(QStringLiteral("datacenter://ae/jobs/2026")));
    }

    // -----------------------------------------------------------------------
    // R7 / E5 — sem mapeamento registrado as duas direções devolvem nullopt
    // -----------------------------------------------------------------------
    void mapeamentoSemRegistroRetornaNullopt_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(!adapter.mapPathToDataCenterUri(QString()).has_value());
        QVERIFY(!adapter.mapPathToDataCenterUri(QStringLiteral("   ")).has_value());
        QVERIFY(!adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/2026/a.pdf")).has_value());

        QVERIFY(!adapter.mapDataCenterUriToPath(QString()).has_value());
        QVERIFY(!adapter.mapDataCenterUriToPath(QStringLiteral("   ")).has_value());
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("datacenter://ae/jobs/2026"))
                     .has_value());
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("datacenter://ae/jobs/2026"), true)
                     .has_value());
    }

    // -----------------------------------------------------------------------
    // R7 — round-trip com normalização de path/URI e extensão por fallback
    // -----------------------------------------------------------------------
    void mapeamentoRoundTripComNormalizacao_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        // Path com barras invertidas e barra final; URI com espaços e barras finais.
        QVERIFY(adapter.setUriMapping(QStringLiteral("C:\\Jobs\\2026\\"),
                                      QStringLiteral("  datacenter://ae/jobs/2026///  ")));

        const auto exactRoot = adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/2026"));
        QVERIFY(exactRoot.has_value());
        QCOMPARE(*exactRoot, QStringLiteral("datacenter://ae/jobs/2026"));

        const auto fileUri =
            adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/2026/Sub Dir/A.PDF"));
        QVERIFY(fileUri.has_value());
        QCOMPARE(*fileUri, QStringLiteral("datacenter://ae/jobs/2026/Sub Dir/A.PDF"));

        const auto exactPath =
            adapter.mapDataCenterUriToPath(QStringLiteral("datacenter://ae/jobs/2026"));
        QVERIFY(exactPath.has_value());
        QCOMPARE(*exactPath, QStringLiteral("C:/Jobs/2026"));

        // Barra final na URI é normalizada antes da comparação exata.
        const auto exactPathSlash =
            adapter.mapDataCenterUriToPath(QStringLiteral("datacenter://ae/jobs/2026/"));
        QVERIFY(exactPathSlash.has_value());
        QCOMPARE(*exactPathSlash, QStringLiteral("C:/Jobs/2026"));

        // Subcaminho só resolve quando fallback=true (prefixo registrado estendido).
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("datacenter://ae/jobs/2026/Sub Dir/A.PDF"))
                     .has_value());
        const auto withFallback = adapter.mapDataCenterUriToPath(
            QStringLiteral("datacenter://ae/jobs/2026/Sub Dir/A.PDF"), true);
        QVERIFY(withFallback.has_value());
        QCOMPARE(*withFallback, QStringLiteral("C:/Jobs/2026/Sub Dir/A.PDF"));

        // Fora do prefixo registrado: nullopt mesmo com fallback.
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("datacenter://ae/jobs/2027/a.pdf"), true)
                     .has_value());

        // O root só casa como pasta: "2026x" e "202" não são subcaminhos de "2026".
        QVERIFY(!adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/2026x/a.pdf")).has_value());
        QVERIFY(!adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/202/a.pdf")).has_value());
    }

    // -----------------------------------------------------------------------
    // R7 — sensibilidade a caixa observada (path ignore-case, URI case-sensitive)
    // -----------------------------------------------------------------------
    void mapeamentoSensibilidadeACaixaObservada_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(adapter.setUriMapping(QStringLiteral("C:/Jobs/2026"),
                                      QStringLiteral("datacenter://ae/jobs/2026")));

        // automation_engine.cpp:123,126 — prefixo do path comparado sem caixa.
        const auto upperRoot = adapter.mapPathToDataCenterUri(QStringLiteral("C:/JOBS/2026"));
        QVERIFY(upperRoot.has_value());
        QCOMPARE(*upperRoot, QStringLiteral("datacenter://ae/jobs/2026"));

        const auto upperPath =
            adapter.mapPathToDataCenterUri(QStringLiteral("c:/JOBS/2026/Sub Dir/A.PDF"));
        QVERIFY(upperPath.has_value());
        // O resto do caminho preserva a caixa da entrada.
        QCOMPARE(*upperPath, QStringLiteral("datacenter://ae/jobs/2026/Sub Dir/A.PDF"));

        // automation_engine.cpp:142,153 — URI comparada com caixa (assimetria não
        // especificada em R7; registrada como divergência 4 no laudo de auditoria).
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("DataCenter://AE/jobs/2026"))
                     .has_value());
        QVERIFY(!adapter.mapDataCenterUriToPath(
                             QStringLiteral("datacenter://AE/jobs/2026/a.pdf"), true)
                     .has_value());
    }

    // -----------------------------------------------------------------------
    // R7 / E5 — setUriMapping rejeita vazio, atualiza o mesmo root e clear limpa
    // -----------------------------------------------------------------------
    void setUriMappingRejeitaVazioAtualizaRootEClear_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(!adapter.setUriMapping(QString(), QStringLiteral("datacenter://ae/x")));
        QVERIFY(!adapter.setUriMapping(QStringLiteral("C:/Jobs"), QString()));
        QVERIFY(!adapter.setUriMapping(QStringLiteral("   "), QStringLiteral("  ")));
        QVERIFY(!adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/a.pdf")).has_value());

        QVERIFY(adapter.setUriMapping(QStringLiteral("C:/Jobs/2026"),
                                      QStringLiteral("datacenter://ae/jobs/old")));
        // Mesmo root em outra caixa: substitui a URI em vez de criar 2º mapeamento.
        QVERIFY(adapter.setUriMapping(QStringLiteral("c:/jobs/2026"),
                                      QStringLiteral("datacenter://ae/jobs/new")));

        const auto updated = adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/2026/a.pdf"));
        QVERIFY(updated.has_value());
        QCOMPARE(*updated, QStringLiteral("datacenter://ae/jobs/new/a.pdf"));

        QVERIFY(!adapter.mapDataCenterUriToPath(QStringLiteral("datacenter://ae/jobs/old"))
                     .has_value());
        const auto newRoot =
            adapter.mapDataCenterUriToPath(QStringLiteral("datacenter://ae/jobs/new"));
        QVERIFY(newRoot.has_value());
        // O root local mantém a grafia do primeiro registro.
        QCOMPARE(*newRoot, QStringLiteral("C:/Jobs/2026"));

        adapter.clearUriMappings();
        QVERIFY(!adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/2026/a.pdf")).has_value());
        QVERIFY(!adapter.mapDataCenterUriToPath(QStringLiteral("datacenter://ae/jobs/new"), true)
                     .has_value());

        // O cache local de FolderMapping não é limpo por connect()/disconnect().
        QVERIFY(adapter.setUriMapping(QStringLiteral("C:/Jobs/2026"),
                                      QStringLiteral("datacenter://ae/jobs/2026")));
        ParamsConnect params;
        params.serverUri = QStringLiteral("datacenter://ae.local");
        adapter.connect(params);
        adapter.disconnect();
        const auto afterCycle =
            adapter.mapPathToDataCenterUri(QStringLiteral("C:/Jobs/2026/a.pdf"));
        QVERIFY(afterCycle.has_value());
        QCOMPARE(*afterCycle, QStringLiteral("datacenter://ae/jobs/2026/a.pdf"));
    }

    // -----------------------------------------------------------------------
    // R11/R12 / E3 — estado de recurso/link e curvas/formas sem servidor
    // -----------------------------------------------------------------------
    void recursosLinksECalibracaoIndisponiveis_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const QString path = QStringLiteral("C:/Jobs/2026/a.pdf");

        QVERIFY(!adapter.isResourceUpToDate(path).has_value());
        QVERIFY(!adapter.isResourceUpToDate(QString()).has_value());
        QVERIFY(!adapter.isResourceUpToDate(QStringLiteral("   ")).has_value());

        QVERIFY(!adapter.isLinkUpToDate(path).has_value());
        QVERIFY(!adapter.isLinkUpToDate(QString()).has_value());
        QVERIFY(!adapter.isLinkUpToDate(QStringLiteral("   ")).has_value());

        // Um mapeamento URI local não prova frescor do recurso.
        QVERIFY(adapter.setUriMapping(QStringLiteral("C:/Jobs/2026"),
                                      QStringLiteral("datacenter://ae/jobs/2026")));
        QVERIFY(!adapter.isResourceUpToDate(path).has_value());

        QCOMPARE(static_cast<int>(adapter.getDotGainCurves().size()), 0);
        QCOMPARE(static_cast<int>(adapter.getDotShapes().size()), 0);
    }

    // -----------------------------------------------------------------------
    // R4/R9 — metadados de servidor nunca são inventados offline
    // -----------------------------------------------------------------------
    void metadadosDeServidorIndisponiveis_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const QString path = QStringLiteral("C:/Jobs/2026/a.pdf");
        QVERIFY(!adapter.getMyWorkspaceSettings().has_value());
        QVERIFY(!adapter.getJobInfo(path).has_value());
        QVERIFY(!adapter.getJobInfo(QString()).has_value());
        QVERIFY(!adapter.getProductInfo(path).has_value());
        QVERIFY(!adapter.getJobBarcodeProperties(path).has_value());
        QVERIFY(!adapter.getJobBarcodeProperties(QString()).has_value());

        // Nem com mapeamento registrado o adapter fabrica JobInfo/ProductInfo.
        QVERIFY(adapter.setUriMapping(QStringLiteral("C:/Jobs/2026"),
                                      QStringLiteral("datacenter://ae/jobs/2026")));
        QVERIFY(!adapter.getJobInfo(path).has_value());
        QVERIFY(!adapter.getProductInfo(path).has_value());
        QVERIFY(!adapter.getJobBarcodeProperties(path).has_value());
        QVERIFY(!adapter.getMyWorkspaceSettings().has_value());
    }

    // -----------------------------------------------------------------------
    // R8 / E7 — workflows vazios antes e depois de registrar a categoria
    // -----------------------------------------------------------------------
    void workflowsVaziosSemServidor_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(adapter.getWorkflows().empty());
        QVERIFY(adapter.getWorkflowParameters(QStringLiteral("qualquer")).empty());

        QVERIFY(adapter.registerWorkflowCategory());

        QVERIFY(adapter.getWorkflows().empty());
        QVERIFY(adapter.getWorkflowParameters(QStringLiteral("qualquer")).empty());
        QVERIFY(adapter.getWorkflowParameters(QString()).empty());
        QVERIFY(!adapter.loadWorkflowVariables(QStringLiteral("qualquer")));
        QVERIFY(!adapter.loadWorkflowVariables(QString()));

        // refreshSmartNames() offline é no-op e não pode fabricar workflows.
        adapter.refreshSmartNames();
        QVERIFY(adapter.getWorkflows().empty());
    }

    // -----------------------------------------------------------------------
    // R10 / CAP-20261126-01 — os 9 métodos padrão, na ordem observada
    // -----------------------------------------------------------------------
    void metodosDeImpressaoPadraoNaOrdemObservada_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const std::vector<PrintingMethod> methods = adapter.getPrintingMethods();
        const std::vector<QString>& expected = standardMethodNames();
        QCOMPARE(static_cast<int>(methods.size()), static_cast<int>(expected.size()));

        for (std::size_t i = 0; i < expected.size(); ++i) {
            QCOMPARE(methods[i].name, expected[i]);
            QVERIFY2(!methods[i].custom, qPrintable(expected[i]));
        }
        QVERIFY(allMethodsAreStandard(methods));
    }

    // -----------------------------------------------------------------------
    // R10 / E4 — duplicata de nome é rejeitada; comparação é case-sensitive
    // -----------------------------------------------------------------------
    void addPrintingMethodRejeitaDuplicataCaseSensitive_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("Offset")));      // E4
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("ElectroInk")));  // E4
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("  Offset  ")));  // E4 após trim
        QVERIFY(!adapter.addPrintingMethod(QString()));
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("   ")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 9);

        // automation_engine.cpp:284 compara com Qt::CaseSensitive: "offset" é aceito
        // como método customizado, distinto de "Offset".
        QVERIFY(adapter.addPrintingMethod(QStringLiteral("offset")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 10);
        QCOMPARE(adapter.getPrintingMethods().back().name, QStringLiteral("offset"));
        QVERIFY(adapter.getPrintingMethods().back().custom);
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("offset")));

        // Nome customizado é armazenado com trim aplicado.
        QVERIFY(adapter.addPrintingMethod(QStringLiteral("  Custom Flexo  ")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 11);
        QCOMPARE(adapter.getPrintingMethods().back().name, QStringLiteral("Custom Flexo"));
        QVERIFY(adapter.getPrintingMethods().back().custom);
        QVERIFY(!adapter.addPrintingMethod(QStringLiteral("Custom Flexo")));
    }

    // -----------------------------------------------------------------------
    // R10 — apenas métodos customizados podem ser removidos
    // -----------------------------------------------------------------------
    void removePrintingMethodSomenteCustom_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(!adapter.removePrintingMethod(QStringLiteral("Offset")));
        QVERIFY(!adapter.removePrintingMethod(QString()));
        QVERIFY(!adapter.removePrintingMethod(QStringLiteral("   ")));
        QVERIFY(!adapter.removePrintingMethod(QStringLiteral("NaoExiste")));
        QVERIFY(!adapter.removePrintingMethod(QStringLiteral("offset")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 9);

        QVERIFY(adapter.addPrintingMethod(QStringLiteral("CustomMethod")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 10);

        // O nome é trimado antes da busca.
        QVERIFY(adapter.removePrintingMethod(QStringLiteral("  CustomMethod  ")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 9);
        QVERIFY(!adapter.removePrintingMethod(QStringLiteral("CustomMethod")));
        QVERIFY(allMethodsAreStandard(adapter.getPrintingMethods()));
    }

    // -----------------------------------------------------------------------
    // R10 — refreshPrintingMethods() restaura o catálogo offline de 9 padrões
    // -----------------------------------------------------------------------
    void refreshPrintingMethodsRestauraNovePadroes_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(adapter.addPrintingMethod(QStringLiteral("CustomA")));
        QVERIFY(adapter.addPrintingMethod(QStringLiteral("CustomB")));
        QCOMPARE(static_cast<int>(adapter.getPrintingMethods().size()), 11);

        adapter.refreshPrintingMethods();

        const std::vector<PrintingMethod> methods = adapter.getPrintingMethods();
        const std::vector<QString>& expected = standardMethodNames();
        QCOMPARE(static_cast<int>(methods.size()), 9);
        for (std::size_t i = 0; i < expected.size(); ++i) {
            QCOMPARE(methods[i].name, expected[i]);
            QVERIFY(!methods[i].custom);
        }
    }

    // -----------------------------------------------------------------------
    // R8 — setJobId()/setTaskId() rejeitam vazio (estado sem acessor público)
    // -----------------------------------------------------------------------
    void setJobIdETaskIdRejeitamVazio_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        QVERIFY(!adapter.setJobId(QString()));
        QVERIFY(!adapter.setJobId(QStringLiteral("   ")));
        QVERIFY(adapter.setJobId(QStringLiteral("  JOB-42  ")));
        QVERIFY(adapter.setJobId(QStringLiteral("JOB-43"))); // sobrescreve

        QVERIFY(!adapter.setTaskId(QString()));
        QVERIFY(!adapter.setTaskId(QStringLiteral(" \t\n ")));
        QVERIFY(adapter.setTaskId(QStringLiteral(" TASK-7 ")));

        // disconnect() limpa job/task, mas o contrato de aceitação continua válido.
        adapter.disconnect();
        QVERIFY(adapter.setJobId(QStringLiteral("JOB-1")));
        QVERIFY(adapter.setTaskId(QStringLiteral("TASK-1")));
    }

    // -----------------------------------------------------------------------
    // R8 — getSmartNames() sem filtro devolve as 5 categorias conhecidas
    // -----------------------------------------------------------------------
    void getSmartNamesConjuntoPadrao_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const std::vector<SmartNameValue> all =
            adapter.getSmartNames(std::vector<QString>{});
        QCOMPARE(static_cast<int>(all.size()), 5);

        const std::vector<QString> expectedNames = {
            QStringLiteral("Job_Name"),
            QStringLiteral("Product_Name"),
            QStringLiteral("Product_Part_Name"),
            QStringLiteral("Workflow_Name"),
            QStringLiteral("Barcode_Type"),
        };
        const std::vector<SmartNameCategory> expectedCategories = {
            SmartNameCategory::Job,
            SmartNameCategory::Product,
            SmartNameCategory::ProductPart,
            SmartNameCategory::Workflow,
            SmartNameCategory::Barcode,
        };

        for (std::size_t i = 0; i < expectedNames.size(); ++i) {
            QCOMPARE(all[i].name, expectedNames[i]);
            QVERIFY(all[i].category == expectedCategories[i]);
            // Sem servidor o valor resolvido é vazio — nada é inventado.
            QVERIFY(all[i].value.isEmpty());
        }
    }

    // -----------------------------------------------------------------------
    // R8 — getSmartNames() filtra por categoria (caixa e alias tolerados)
    // -----------------------------------------------------------------------
    void getSmartNamesFiltraPorCategoria_F011() {
        Document doc;
        AutomationEngineAdapter adapter(doc);

        const std::vector<SmartNameValue> job =
            adapter.getSmartNames({QStringLiteral("Job")});
        QCOMPARE(static_cast<int>(job.size()), 1);
        QCOMPARE(job[0].name, QStringLiteral("Job_Name"));
        QVERIFY(job[0].category == SmartNameCategory::Job);

        const std::vector<SmartNameValue> productPart =
            adapter.getSmartNames({QStringLiteral("ProductPart")});
        QCOMPARE(static_cast<int>(productPart.size()), 1);
        QCOMPARE(productPart[0].name, QStringLiteral("Product_Part_Name"));

        // Alias "Product Part" e caixa/trim são aceitos (categoryFromString).
        const std::vector<SmartNameValue> alias =
            adapter.getSmartNames({QStringLiteral("Product Part")});
        QCOMPARE(static_cast<int>(alias.size()), 1);
        QCOMPARE(alias[0].name, QStringLiteral("Product_Part_Name"));

        const std::vector<SmartNameValue> lower =
            adapter.getSmartNames({QStringLiteral("  productpart  ")});
        QCOMPARE(static_cast<int>(lower.size()), 1);
        QCOMPARE(lower[0].name, QStringLiteral("Product_Part_Name"));

        // A ordem do resultado segue a ordem pedida, não a do catálogo.
        const std::vector<SmartNameValue> workflowThenBarcode =
            adapter.getSmartNames({QStringLiteral("Workflow"), QStringLiteral("Barcode")});
        QCOMPARE(static_cast<int>(workflowThenBarcode.size()), 2);
        QCOMPARE(workflowThenBarcode[0].name, QStringLiteral("Workflow_Name"));
        QCOMPARE(workflowThenBarcode[1].name, QStringLiteral("Barcode_Type"));

        const std::vector<SmartNameValue> barcodeThenWorkflow =
            adapter.getSmartNames({QStringLiteral("Barcode"), QStringLiteral("Workflow")});
        QCOMPARE(static_cast<int>(barcodeThenWorkflow.size()), 2);
        QCOMPARE(barcodeThenWorkflow[0].name, QStringLiteral("Barcode_Type"));
        QCOMPARE(barcodeThenWorkflow[1].name, QStringLiteral("Workflow_Name"));

        // Categoria repetida repete a entrada.
        const std::vector<SmartNameValue> duplicated =
            adapter.getSmartNames({QStringLiteral("Job"), QStringLiteral("Job")});
        QCOMPARE(static_cast<int>(duplicated.size()), 2);
        QCOMPARE(duplicated[0].name, QStringLiteral("Job_Name"));
        QCOMPARE(duplicated[1].name, QStringLiteral("Job_Name"));

        // Categoria desconhecida, vazia ou só espaços é ignorada.
        QVERIFY(adapter.getSmartNames({QStringLiteral("Desconhecida")}).empty());
        QVERIFY(adapter.getSmartNames({QString(), QStringLiteral("   ")}).empty());
    }
};

QTEST_APPLESS_MAIN(TestAutomationEngineAdapter)
#include "test_automation_engine.moc"
