#pragma once

// F-011 — Automation Engine / DataCenter integration adapter (ADR-017).
// DocumentAutomationEngine.dll v24.03.10017, 24 GHIDRA IDs + CAP-20261126-01.
//
// v1 scope: disconnected adapter. No network communication with a real
// Automation Engine server is implemented (TODO(F-011)). Operations that need
// a live server return nullopt / empty vectors instead of pretending success.
// The 9 standard printing methods and the local URI<->path mapping table work
// offline, as observed in the reference UI.

#include "../document/document_model.h"

#include <QString>

#include <functional>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace ArtPlus {

// SyncResources direction (F-011 R6 / GHIDRA-DocumentAutomationEngine-0x180065b30).
enum class SyncDirection { Upload, Download };

// Smart Name categories exposed by RTTI and F-011 R8.
enum class SmartNameCategory { Job, Product, ProductPart, Workflow, Barcode };

// ServerVersion major/minor pair (F-011 R5).
struct ServerVersion {
    int major = 0;
    int minor = 0;
};

// F-011 R3 / 0x180014400. Empty when no server connection is active.
struct AuthenticationMethodProperties {
    QString name;
    bool available = false;
};

// F-011 R1 / 0x180014310. connected=false is the observed default state.
struct ConnectionProperties {
    bool connected = false;
    QString serverName;
    std::optional<ServerVersion> version;
    std::vector<AuthenticationMethodProperties> authMethods;
};

struct ParamsConnect {
    QString serverUri;
    QString username;
    QString password;
    bool useTunneling = false;
};

struct SyncResourcesParams {
    QString pathOrUri;
    SyncDirection direction = SyncDirection::Download;
};

// F-011 R10 / CAP-20261126-01. custom=false marks the 9 standard methods.
struct PrintingMethod {
    QString name;
    bool custom = false;

    bool operator==(const PrintingMethod& other) const {
        return name == other.name && custom == other.custom;
    }
    bool operator!=(const PrintingMethod& other) const { return !(*this == other); }
};

// F-011 R8. value is empty until a server supplies the resolved Smart Name.
struct SmartNameValue {
    QString name;
    QString value;
    SmartNameCategory category = SmartNameCategory::Job;
};

// F-011 R11 / 0x180065be0. angle is expressed in degrees.
struct DotShape {
    QString name;
    double angle = 0.0;
    int shapeType = 0;
};

// Server-backed metadata; nullopt in the disconnected v1 adapter.
struct JobInfo {
    QString id;
    QString name;
};

struct ProductInfo {
    QString id;
    QString name;
};

struct BarcodeProperties {
    QString type;
    QString value;
};

class AutomationEngineAdapter {
public:
    using ConnectionLostCallback = std::function<void()>;

    // Document is not owned and must outlive this adapter.
    explicit AutomationEngineAdapter(Document& document);

    // --- Connection / authentication (F-011 R1-R5, R14) ---
    ConnectionProperties connect(const ParamsConnect& params);
    void disconnect();
    const ConnectionProperties& connectionProperties() const { return m_properties; }
    std::vector<AuthenticationMethodProperties> getAuthenticationMethods();
    std::optional<ServerVersion> getServerVersion() const;
    void setCallbackOnConnectionLost(ConnectionLostCallback cb);

    // --- Resource sync and URI mapping (F-011 R6, R7, R13, R15) ---
    std::optional<bool> syncResources(const SyncResourcesParams& params);
    bool syncUriFromServer(const QString& uri);
    std::optional<QString> mapPathToDataCenterUri(const QString& localPath) const;
    std::optional<QString> mapDataCenterUriToPath(const QString& uri, bool fallback = false) const;

    // Local cache of FolderMapping::ToURI / ToPath; starts empty (F-011 E5).
    bool setUriMapping(const QString& localPath, const QString& dataCenterUri);
    void clearUriMappings();
    std::optional<QString> AESyncDirectory() const;

    // --- Smart Names / workflow (F-011 R8) ---
    // Empty categories means "all five known categories".
    std::vector<SmartNameValue> getSmartNames(const std::vector<QString>& categories) const;
    bool registerWorkflowCategory();
    std::vector<QString> getWorkflows() const;
    std::vector<QString> getWorkflowParameters(const QString& workflowName) const;
    bool loadWorkflowVariables(const QString& workflowName);
    void refreshSmartNames();
    bool setJobId(const QString& jobId);
    bool setTaskId(const QString& taskId);

    // --- Printing methods (F-011 R10 / CAP-20261126-01) ---
    std::vector<PrintingMethod> getPrintingMethods() const;
    bool addPrintingMethod(const QString& name);
    bool removePrintingMethod(const QString& name);
    void refreshPrintingMethods();

    // --- Dot gain / shapes and resource state (F-011 R11, R12) ---
    std::vector<std::string> getDotGainCurves() const;
    std::vector<DotShape> getDotShapes() const;
    std::optional<bool> isResourceUpToDate(const QString& resourcePath) const;
    std::optional<bool> isLinkUpToDate(const QString& linkPath) const;

    // --- Workspace and job metadata (F-011 R4, R9) ---
    std::optional<std::pair<QString, QString>> getMyWorkspaceSettings() const;
    std::optional<JobInfo> getJobInfo(const QString& path) const;
    std::optional<ProductInfo> getProductInfo(const QString& path) const;
    std::optional<BarcodeProperties> getJobBarcodeProperties(const QString& path) const;

private:
    struct UriMapping {
        QString localRoot;
        QString uriPrefix;
    };

    static std::vector<PrintingMethod> standardPrintingMethods();
    static SmartNameCategory categoryFromString(const QString& text, bool* ok);
    static std::vector<SmartNameValue> knownSmartNames();
    static QString normalizeLocalPath(const QString& path);
    static QString normalizeUri(const QString& uri);

    Document* m_document = nullptr;
    ConnectionProperties m_properties;
    ParamsConnect m_params;
    std::vector<PrintingMethod> m_printingMethods;
    std::vector<UriMapping> m_uriMappings;
    ConnectionLostCallback m_connectionLostCallback;
    bool m_workflowCategoryRegistered = false;
    QString m_jobId;
    QString m_taskId;
};

} // namespace ArtPlus
