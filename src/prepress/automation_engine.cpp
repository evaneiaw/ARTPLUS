#include "automation_engine.h"

#include <QDebug>
#include <QDir>

#include <algorithm>

namespace ArtPlus {

namespace {

// The nine values exactly as observed in CAP-20261126-01 (Printing Methods tab).
const std::vector<PrintingMethod>& observedStandardPrintingMethods() {
    static const std::vector<PrintingMethod> methods = {
        PrintingMethod{QStringLiteral("Offset"), false},
        PrintingMethod{QStringLiteral("Gravure"), false},
        PrintingMethod{QStringLiteral("Flexo"), false},
        PrintingMethod{QStringLiteral("Letterpress"), false},
        PrintingMethod{QStringLiteral("ScreenPrinting"), false},
        PrintingMethod{QStringLiteral("InkJet"), false},
        PrintingMethod{QStringLiteral("Toner"), false},
        PrintingMethod{QStringLiteral("Thermal"), false},
        PrintingMethod{QStringLiteral("ElectroInk"), false},
    };
    return methods;
}

} // namespace

AutomationEngineAdapter::AutomationEngineAdapter(Document& document)
    : m_document(&document) {
    m_properties.serverName = QStringLiteral("No Connection");
    m_printingMethods = standardPrintingMethods();
}

// ---------------------------------------------------------------------------
// Connection / authentication (F-011 R1-R5, R14)
// ---------------------------------------------------------------------------

ConnectionProperties AutomationEngineAdapter::connect(const ParamsConnect& params) {
    m_params = params;
    m_properties = ConnectionProperties{};
    m_properties.serverName = params.serverUri.trimmed().isEmpty()
                                  ? QStringLiteral("No Connection")
                                  : params.serverUri.trimmed();

    // TODO(F-011): Connect(basic_string*, ProxyProvider*) at 0x180014310 talks to
    // a real AE server through aesynclib/BGMWare. v1 has no server and must not
    // report a successful connection.
    if (!params.serverUri.trimmed().isEmpty()) {
        qWarning("F-011: Automation Engine server connection is not implemented; "
                 "staying disconnected.");
    }
    return m_properties;
}

void AutomationEngineAdapter::disconnect() {
    const bool wasConnected = m_properties.connected;
    m_properties = ConnectionProperties{};
    m_properties.serverName = QStringLiteral("No Connection");
    m_params = ParamsConnect{};
    m_jobId.clear();
    m_taskId.clear();

    // 0x1800143f0 resets BGM_TAuthenticator. The callback registration itself
    // survives; it is only fired for a connection that was really established.
    if (wasConnected && m_connectionLostCallback) {
        m_connectionLostCallback();
    }
}

std::vector<AuthenticationMethodProperties>
AutomationEngineAdapter::getAuthenticationMethods() {
    // TODO(F-011): 0x180014400 needs a live server/ConnectionType. With no
    // connection the reference UI shows no login fields, so the list is empty.
    return m_properties.authMethods;
}

std::optional<ServerVersion> AutomationEngineAdapter::getServerVersion() const {
    // TODO(F-011): 0x180014460 supplies major/minor only after a real connect.
    return m_properties.version;
}

void AutomationEngineAdapter::setCallbackOnConnectionLost(ConnectionLostCallback cb) {
    // 0x1800144a0 registers this callback with the AE connection proxy.
    m_connectionLostCallback = std::move(cb);
}

// ---------------------------------------------------------------------------
// Resource sync and URI mapping (F-011 R6, R7, R13, R15)
// ---------------------------------------------------------------------------

std::optional<bool> AutomationEngineAdapter::syncResources(const SyncResourcesParams& params) {
    // F-011 E2: no active AE server => no sync result. The document reference is
    // kept for the F-011 precondition (document/payload must exist).
    if (m_document == nullptr || params.pathOrUri.trimmed().isEmpty()) {
        return std::nullopt;
    }
    // TODO(F-011): SyncResources() at 0x180065b30 requires a live server and the
    // direction enum (Upload/Download); v1 cannot perform the transfer.
    return std::nullopt;
}

bool AutomationEngineAdapter::syncUriFromServer(const QString& uri) {
    if (uri.trimmed().isEmpty()) {
        return false;
    }
    // TODO(F-011): SyncURIFromServer() at 0x180054de0 queries the server.
    return false;
}

std::optional<QString>
AutomationEngineAdapter::mapPathToDataCenterUri(const QString& localPath) const {
    const QString path = normalizeLocalPath(localPath);
    if (path.isEmpty()) {
        return std::nullopt;
    }

    // Local FolderMapping cache mirrors ExtraBoostFilesystem::FolderMapping::ToURI
    // (0x1800546f0). Without a registered mapping the answer is nullopt (F-011 E5).
    for (const UriMapping& mapping : m_uriMappings) {
        const QString rootWithSlash = mapping.localRoot + QLatin1Char('/');
        if (path.compare(mapping.localRoot, Qt::CaseInsensitive) == 0) {
            return mapping.uriPrefix;
        }
        if (path.startsWith(rootWithSlash, Qt::CaseInsensitive)) {
            return mapping.uriPrefix + QLatin1Char('/') + path.mid(rootWithSlash.size());
        }
    }
    return std::nullopt;
}

std::optional<QString>
AutomationEngineAdapter::mapDataCenterUriToPath(const QString& uri, bool fallback) const {
    const QString normalizedUri = normalizeUri(uri);
    if (normalizedUri.isEmpty()) {
        return std::nullopt;
    }

    // Exact reverse map first (0x1800542b0).
    for (const UriMapping& mapping : m_uriMappings) {
        if (normalizedUri.compare(mapping.uriPrefix, Qt::CaseSensitive) == 0) {
            return mapping.localRoot;
        }
    }

    // `fallback` extends a registered folder prefix to paths below that folder.
    if (!fallback) {
        return std::nullopt;
    }
    for (const UriMapping& mapping : m_uriMappings) {
        const QString prefixWithSlash = mapping.uriPrefix + QLatin1Char('/');
        if (normalizedUri.startsWith(prefixWithSlash, Qt::CaseSensitive)) {
            return normalizeLocalPath(mapping.localRoot + QLatin1Char('/') +
                                      normalizedUri.mid(prefixWithSlash.size()));
        }
    }
    return std::nullopt;
}

bool AutomationEngineAdapter::setUriMapping(const QString& localPath,
                                            const QString& dataCenterUri) {
    const QString path = normalizeLocalPath(localPath);
    const QString uri = normalizeUri(dataCenterUri);
    if (path.isEmpty() || uri.isEmpty()) {
        return false;
    }
    for (UriMapping& mapping : m_uriMappings) {
        if (mapping.localRoot.compare(path, Qt::CaseInsensitive) == 0) {
            mapping.uriPrefix = uri;
            return true;
        }
    }
    m_uriMappings.push_back(UriMapping{path, uri});
    return true;
}

void AutomationEngineAdapter::clearUriMappings() {
    m_uriMappings.clear();
}

std::optional<QString> AutomationEngineAdapter::AESyncDirectory() const {
    // TODO(F-011): 0x180053f00 reads the AE sync directory guarded by a mutex.
    // No server => no directory to report (F-011 E2).
    return std::nullopt;
}

// ---------------------------------------------------------------------------
// Smart Names / workflow (F-011 R8)
// ---------------------------------------------------------------------------

std::vector<SmartNameValue>
AutomationEngineAdapter::getSmartNames(const std::vector<QString>& categories) const {
    const std::vector<SmartNameValue> known = knownSmartNames();

    std::vector<SmartNameCategory> wanted;
    if (categories.empty()) {
        wanted = {SmartNameCategory::Job, SmartNameCategory::Product,
                  SmartNameCategory::ProductPart, SmartNameCategory::Workflow,
                  SmartNameCategory::Barcode};
    } else {
        wanted.reserve(categories.size());
        for (const QString& text : categories) {
            bool ok = false;
            const SmartNameCategory category = categoryFromString(text, &ok);
            if (ok) {
                wanted.push_back(category);
            }
        }
    }

    std::vector<SmartNameValue> result;
    for (SmartNameCategory category : wanted) {
        for (const SmartNameValue& value : known) {
            if (value.category == category) {
                result.push_back(value);
            }
        }
    }
    return result;
}

bool AutomationEngineAdapter::registerWorkflowCategory() {
    // 0x18000bbb0 registers the category with VariableEngine::CCategoryPool.
    // v1 only records the local registration; values still need the server.
    m_workflowCategoryRegistered = true;
    return true;
}

std::vector<QString> AutomationEngineAdapter::getWorkflows() const {
    (void)m_workflowCategoryRegistered;
    // TODO(F-011): GetWorkflows() at 0x180066700 reads server workflows.
    return {};
}

std::vector<QString>
AutomationEngineAdapter::getWorkflowParameters(const QString& workflowName) const {
    (void)workflowName;
    // TODO(F-011): 0x1800666a0 requires a connected AE server.
    return {};
}

bool AutomationEngineAdapter::loadWorkflowVariables(const QString& workflowName) {
    (void)workflowName;
    // TODO(F-011): 0x180065c50 loads variables from the AE server.
    return false;
}

void AutomationEngineAdapter::refreshSmartNames() {
    // TODO(F-011): 0x180065ce0 refreshes Smart Names from the live server.
}

bool AutomationEngineAdapter::setJobId(const QString& jobId) {
    if (jobId.trimmed().isEmpty()) {
        return false;
    }
    m_jobId = jobId.trimmed();
    return true;
}

bool AutomationEngineAdapter::setTaskId(const QString& taskId) {
    if (taskId.trimmed().isEmpty()) {
        return false;
    }
    m_taskId = taskId.trimmed();
    return true;
}

// ---------------------------------------------------------------------------
// Printing methods (F-011 R10 / CAP-20261126-01)
// ---------------------------------------------------------------------------

std::vector<PrintingMethod> AutomationEngineAdapter::getPrintingMethods() const {
    return m_printingMethods;
}

bool AutomationEngineAdapter::addPrintingMethod(const QString& name) {
    const QString methodName = name.trimmed();
    if (methodName.isEmpty()) {
        return false;
    }
    // F-011 E4: duplicate names are rejected.
    for (const PrintingMethod& method : m_printingMethods) {
        if (method.name.compare(methodName, Qt::CaseSensitive) == 0) {
            return false;
        }
    }
    m_printingMethods.push_back(PrintingMethod{methodName, true});
    return true;
}

bool AutomationEngineAdapter::removePrintingMethod(const QString& name) {
    const QString methodName = name.trimmed();
    if (methodName.isEmpty()) {
        return false;
    }
    // The nine observed standard methods are fixed in the disconnected UI;
    // only custom (server-backed) entries can be removed locally.
    auto it = std::find_if(m_printingMethods.begin(), m_printingMethods.end(),
                           [&methodName](const PrintingMethod& method) {
                               return method.custom &&
                                      method.name.compare(methodName, Qt::CaseSensitive) == 0;
                           });
    if (it == m_printingMethods.end()) {
        return false;
    }
    m_printingMethods.erase(it);
    return true;
}

void AutomationEngineAdapter::refreshPrintingMethods() {
    // TODO(F-011): 0x180061920 refreshes from the AE server when connected.
    // Offline the only known catalog is the nine standard methods.
    m_printingMethods = standardPrintingMethods();
}

// ---------------------------------------------------------------------------
// Dot gain / shapes and resource state (F-011 R11, R12)
// ---------------------------------------------------------------------------

std::vector<std::string> AutomationEngineAdapter::getDotGainCurves() const {
    // TODO(F-011): 0x180065b90 returns server calibration curves.
    return {};
}

std::vector<DotShape> AutomationEngineAdapter::getDotShapes() const {
    // TODO(F-011): 0x180065be0 returns server calibration shapes.
    return {};
}

std::optional<bool> AutomationEngineAdapter::isResourceUpToDate(
    const QString& resourcePath) const {
    if (m_document == nullptr || resourcePath.trimmed().isEmpty()) {
        return std::nullopt;
    }
    // TODO(F-011): 0x180065a40 compares the resource with the server copy.
    // A local URI mapping alone cannot prove freshness.
    return std::nullopt;
}

std::optional<bool> AutomationEngineAdapter::isLinkUpToDate(const QString& linkPath) const {
    if (linkPath.trimmed().isEmpty()) {
        return std::nullopt;
    }
    // TODO(F-011): link state is also server-backed; no AE connection in v1.
    return std::nullopt;
}

// ---------------------------------------------------------------------------
// Workspace and job metadata (F-011 R4, R9)
// ---------------------------------------------------------------------------

std::optional<std::pair<QString, QString>>
AutomationEngineAdapter::getMyWorkspaceSettings() const {
    // TODO(F-011): 0x180014420 returns (uri, name) only for a signed-in user.
    // CAP-20261126-01 shows "Not Signed In".
    return std::nullopt;
}

std::optional<JobInfo> AutomationEngineAdapter::getJobInfo(const QString& path) const {
    (void)path;
    // TODO(F-011): server-backed job override (E9, no captured UI).
    return std::nullopt;
}

std::optional<ProductInfo> AutomationEngineAdapter::getProductInfo(const QString& path) const {
    (void)path;
    // TODO(F-011): server-backed product override (E9, no captured UI).
    return std::nullopt;
}

std::optional<BarcodeProperties>
AutomationEngineAdapter::getJobBarcodeProperties(const QString& path) const {
    (void)path;
    // TODO(F-011): 0x180012c80 needs an AE job context.
    return std::nullopt;
}

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

std::vector<PrintingMethod> AutomationEngineAdapter::standardPrintingMethods() {
    return observedStandardPrintingMethods();
}

SmartNameCategory AutomationEngineAdapter::categoryFromString(const QString& text,
                                                              bool* ok) {
    const QString value = text.trimmed();
    if (ok != nullptr) {
        *ok = true;
    }
    if (value.compare(QStringLiteral("Job"), Qt::CaseInsensitive) == 0) {
        return SmartNameCategory::Job;
    }
    if (value.compare(QStringLiteral("Product"), Qt::CaseInsensitive) == 0) {
        return SmartNameCategory::Product;
    }
    if (value.compare(QStringLiteral("ProductPart"), Qt::CaseInsensitive) == 0 ||
        value.compare(QStringLiteral("Product Part"), Qt::CaseInsensitive) == 0) {
        return SmartNameCategory::ProductPart;
    }
    if (value.compare(QStringLiteral("Workflow"), Qt::CaseInsensitive) == 0) {
        return SmartNameCategory::Workflow;
    }
    if (value.compare(QStringLiteral("Barcode"), Qt::CaseInsensitive) == 0) {
        return SmartNameCategory::Barcode;
    }
    if (ok != nullptr) {
        *ok = false;
    }
    return SmartNameCategory::Job;
}

std::vector<SmartNameValue> AutomationEngineAdapter::knownSmartNames() {
    // Names explicitly cited by F-011 R8 / spec §8 item 5. Values are empty
    // until a real server supplies them (TODO(F-011)).
    return {
        SmartNameValue{QStringLiteral("Job_Name"), QString(), SmartNameCategory::Job},
        SmartNameValue{QStringLiteral("Product_Name"), QString(), SmartNameCategory::Product},
        SmartNameValue{QStringLiteral("Product_Part_Name"), QString(),
                       SmartNameCategory::ProductPart},
        SmartNameValue{QStringLiteral("Workflow_Name"), QString(), SmartNameCategory::Workflow},
        SmartNameValue{QStringLiteral("Barcode_Type"), QString(), SmartNameCategory::Barcode},
    };
}

QString AutomationEngineAdapter::normalizeLocalPath(const QString& path) {
    QString normalized = QDir::cleanPath(path.trimmed());
    normalized.replace('\\', '/');
    while (normalized.length() > 1 && normalized.endsWith('/')) {
        normalized.chop(1);
    }
    return normalized;
}

QString AutomationEngineAdapter::normalizeUri(const QString& uri) {
    QString normalized = uri.trimmed();
    while (normalized.length() > 1 && normalized.endsWith('/')) {
        normalized.chop(1);
    }
    return normalized;
}

} // namespace ArtPlus
