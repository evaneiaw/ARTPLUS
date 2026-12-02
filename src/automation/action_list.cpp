#include "action_list.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QDateTime>
#include <QFile>
#include <QDir>

namespace ArtPlus {

struct ActionListEngine::Private {
    bool recording = false;
    ActionList recordedList;
    QMap<QString, QVariant> variables;
    UndoStack* undoStack = nullptr;
    std::function<void(int, const QString&)> progressCallback;
};

ActionListEngine::ActionListEngine() {
    d = std::make_unique<Private>();
}

ActionListEngine::~ActionListEngine() = default;

void ActionListEngine::startRecording(const QString& name) {
    d->recording = true;
    d->recordedList.name = name;
    d->recordedList.description = "";
    d->recordedList.author = "User";
    d->recordedList.created = QDateTime::currentDateTime();
    d->recordedList.modified = QDateTime::currentDateTime();
    d->recordedList.version = "1.0";
    d->recordedList.actions.clear();
    d->recordedList.tags.clear();
}

void ActionListEngine::stopRecording() {
    d->recording = false;
    d->recordedList.modified = QDateTime::currentDateTime();
}

bool ActionListEngine::isRecording() const {
    return d->recording;
}

QString ActionListEngine::recordingName() const {
    return d->recordedList.name;
}

ActionListEngine::ActionList ActionListEngine::recordedList() const {
    return d->recordedList;
}

ActionListEngine::Result ActionListEngine::play(const ActionList& list, ExecutionContext& context) {
    Q_UNUSED(list);
    Q_UNUSED(context);
    Result result;
    result.success = false;
    // F-015 §8: playback is a v1 gap and must say so, not return silently.
    // TODO(F-015): execute the actions through playAction() once implemented.
    result.error = QStringLiteral(
        "Action list playback is not implemented in v1; no action was executed "
        "(Automation Engine not connected)");
    return result;
}

ActionListEngine::Result ActionListEngine::playAction(const Action& action, ExecutionContext& context) {
    Q_UNUSED(context);
    Result result;
    result.success = false;
    switch (action.type) {
    case ActionType::AutomationConnect:
    case ActionType::AutomationSync:
    case ActionType::AutomationWorkflow:
        // F-015 R2/R3: there is no Automation Engine connection in v1, so these
        // intents can never be executed. Reporting success would be a lie.
        result.error = QStringLiteral(
            "Automation Engine not connected: '%1' action was not executed")
                           .arg(action.name.isEmpty()
                                    ? QStringLiteral("Automation")
                                    : action.name);
        break;
    default:
        result.error = QStringLiteral(
            "Action '%1' is not implemented in v1; nothing was executed")
                           .arg(action.name.isEmpty()
                                    ? QStringLiteral("unnamed")
                                    : action.name);
        break;
    }
    return result;
}

void ActionListEngine::saveList(const ActionList& list, const QString& path) {
    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(list.toJson().toJson(QJsonDocument::Indented));
        file.close();
    }
}

ActionListEngine::ActionList ActionListEngine::loadList(const QString& path) {
    ActionList list;
    QFile file(path);
    if (file.open(QIODevice::ReadOnly)) {
        QByteArray data = file.readAll();
        file.close();
        list = ActionList::fromJson(QJsonDocument::fromJson(data));
    }
    return list;
}

bool ActionListEngine::deleteList(const QString& path) {
    return QFile::remove(path);
}

QStringList ActionListEngine::listFiles() const {
    QDir dir("action_lists");
    return dir.entryList(QStringList() << "*.json", QDir::Files);
}

void ActionListEngine::setVariable(const QString& name, const QVariant& value) {
    d->variables[name] = value;
}

QVariant ActionListEngine::getVariable(const QString& name) const {
    return d->variables.value(name);
}

void ActionListEngine::clearVariables() {
    d->variables.clear();
}

QStringList ActionListEngine::availableActions() {
    return {
        "NewDocument", "OpenDocument", "SaveDocument", "ExportPDF",
        "SelectAll", "DeselectAll", "SelectByColor", "SelectByLayer", "SelectByType", "InvertSelection",
        "Move", "Scale", "Rotate", "Skew", "FlipHorizontal", "FlipVertical",
        "Delete", "Duplicate", "Copy", "Paste", "Group", "Ungroup",
        "StepRepeat", "Imposition", "Marks", "CutCreaseLines", "Trapping",
        "ConvertColor", "ApplyProfile", "Simulate",
        "Zoom", "Pan", "FitPage", "NextPage", "PrevPage",
        "Wait", "Message", "Condition", "Loop", "CallActionList",
        // F-015 R1 — Automation Engine intents. v1 is disconnected: creating or
        // serializing these actions never opens a connection (see §8 da spec).
        "AutomationConnect", "AutomationSync", "AutomationWorkflow",
        "Import", "Export", "Print",
        "If", "Else", "EndIf", "ForEach", "Break", "Continue",
        "SetVariable", "GetVariable", "IncrementVariable", "DecrementVariable",
        "ReadFile", "WriteFile", "DeleteFile", "ListFiles"
    };
}

ActionListEngine::Action ActionListEngine::createAction(ActionType type, const QJsonObject& params) {
    Action action;
    action.type = type;
    action.parameters = params;
    // F-015 §5.1: Automation Engine intents carry their fields as parameters
    // (ADR-017 D1 keeps a single free-form parameters object). Only the declared
    // defaults are filled; no connection is attempted (v1 is disconnected).
    switch (type) {
    case ActionType::AutomationConnect:
        if (!action.parameters.contains("automationHost"))
            action.parameters["automationHost"] = QString();
        break;
    case ActionType::AutomationSync:
        if (!action.parameters.contains("syncResources"))
            action.parameters["syncResources"] = false;
        break;
    case ActionType::AutomationWorkflow:
        if (!action.parameters.contains("workflowName"))
            action.parameters["workflowName"] = QString();
        if (!action.parameters.contains("automationHost"))
            action.parameters["automationHost"] = QString();
        break;
    default:
        break;
    }
    return action;
}

ActionListEngine::ValidationResult ActionListEngine::validate(const ActionList& list) const {
    ValidationResult result;
    result.valid = true;
    return result;
}

ActionListEngine::BatchResult ActionListEngine::batchProcess(const ActionList& list, const QStringList& files, ExecutionContext& context) {
    BatchResult result;
    result.total = files.size();
    for (const QString& file : files) {
        // Process each file
    }
    return result;
}

void ActionListEngine::setUndoStack(UndoStack* stack) {
    d->undoStack = stack;
}

void ActionListEngine::setProgressCallback(std::function<void(int, const QString&)> callback) {
    d->progressCallback = callback;
}

QJsonObject ActionListEngine::Action::toJson() const {
    QJsonObject obj;
    obj["type"] = static_cast<int>(type);
    obj["name"] = name;
    obj["description"] = description;
    obj["parameters"] = parameters;
    obj["enabled"] = enabled;
    obj["continueOnError"] = continueOnError;
    obj["repeatCount"] = repeatCount;
    obj["delayMs"] = delayMs;
    return obj;
}

ActionListEngine::Action ActionListEngine::Action::fromJson(const QJsonObject& obj) {
    Action action;
    action.type = static_cast<ActionType>(obj["type"].toInt());
    action.name = obj["name"].toString();
    action.description = obj["description"].toString();
    action.parameters = obj["parameters"].toObject();
    action.enabled = obj["enabled"].toBool();
    action.continueOnError = obj["continueOnError"].toBool();
    action.repeatCount = obj["repeatCount"].toInt();
    action.delayMs = obj["delayMs"].toInt();
    return action;
}

QJsonDocument ActionListEngine::ActionList::toJson() const {
    QJsonObject obj;
    obj["name"] = name;
    obj["description"] = description;
    obj["author"] = author;
    obj["created"] = created.toString(Qt::ISODate);
    obj["modified"] = modified.toString(Qt::ISODate);
    obj["version"] = version;
    
    QJsonArray actionsArray;
    for (const Action& action : actions) {
        actionsArray.append(action.toJson());
    }
    obj["actions"] = actionsArray;
    
    QJsonArray tagsArray;
    for (const QString& tag : tags) {
        tagsArray.append(tag);
    }
    obj["tags"] = tagsArray;
    
    return QJsonDocument(obj);
}

ActionListEngine::ActionList ActionListEngine::ActionList::fromJson(const QJsonDocument& doc) {
    ActionList list;
    if (doc.isNull()) return list;
    
    QJsonObject obj = doc.object();
    list.name = obj["name"].toString();
    list.description = obj["description"].toString();
    list.author = obj["author"].toString();
    list.created = QDateTime::fromString(obj["created"].toString(), Qt::ISODate);
    list.modified = QDateTime::fromString(obj["modified"].toString(), Qt::ISODate);
    list.version = obj["version"].toString();
    
    QJsonArray actionsArray = obj["actions"].toArray();
    for (const QJsonValue& actionVal : actionsArray) {
        list.actions.append(Action::fromJson(actionVal.toObject()));
    }
    
    QJsonArray tagsArray = obj["tags"].toArray();
    for (const QJsonValue& tagVal : tagsArray) {
        list.tags.append(tagVal.toString());
    }
    
    return list;
}

bool ActionListEngine::ActionList::isValid() const {
    return !name.isEmpty() && !actions.isEmpty();
}

QString ActionListEngine::ActionList::validationError() const {
    if (name.isEmpty()) return "Name is empty";
    if (actions.isEmpty()) return "No actions defined";
    return QString();
}

namespace ActionImpl {
    // F-015 §8 — no handler may report success without performing its effect.
    // v1 has no playback dispatcher, so every handler below is honest about the
    // gap: success=false plus a reason. TODO(F-015): implement the effect and
    // dispatch it from ActionListEngine::playAction().
    namespace {
        ActionListEngine::Result notImplemented(const char* actionName) {
            ActionListEngine::Result result;
            result.success = false;
            result.error = QStringLiteral("%1: not implemented in v1; nothing was executed")
                               .arg(QLatin1String(actionName));
            return result;
        }
    }

    ActionListEngine::Result actionNewDocument(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("NewDocument");
    }

    ActionListEngine::Result actionOpenDocument(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("OpenDocument");
    }

    ActionListEngine::Result actionSaveDocument(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("SaveDocument");
    }

    ActionListEngine::Result actionExportPDF(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("ExportPDF");
    }

    ActionListEngine::Result actionSelectAll(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("SelectAll");
    }

    ActionListEngine::Result actionDeselectAll(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("DeselectAll");
    }

    ActionListEngine::Result actionSelectByColor(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("SelectByColor");
    }

    ActionListEngine::Result actionSelectByLayer(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("SelectByLayer");
    }

    ActionListEngine::Result actionSelectByType(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("SelectByType");
    }

    ActionListEngine::Result actionInvertSelection(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("InvertSelection");
    }

    ActionListEngine::Result actionMove(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Move");
    }

    ActionListEngine::Result actionScale(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Scale");
    }

    ActionListEngine::Result actionRotate(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Rotate");
    }

    ActionListEngine::Result actionSkew(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Skew");
    }

    ActionListEngine::Result actionFlipHorizontal(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("FlipHorizontal");
    }

    ActionListEngine::Result actionFlipVertical(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("FlipVertical");
    }

    ActionListEngine::Result actionDelete(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Delete");
    }

    ActionListEngine::Result actionDuplicate(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Duplicate");
    }

    ActionListEngine::Result actionCopy(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Copy");
    }

    ActionListEngine::Result actionPaste(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Paste");
    }

    ActionListEngine::Result actionGroup(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Group");
    }

    ActionListEngine::Result actionUngroup(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Ungroup");
    }

    ActionListEngine::Result actionStepRepeat(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("StepRepeat");
    }

    ActionListEngine::Result actionImposition(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Imposition");
    }

    ActionListEngine::Result actionMarks(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Marks");
    }

    ActionListEngine::Result actionCutCreaseLines(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("CutCreaseLines");
    }

    ActionListEngine::Result actionTrapping(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Trapping");
    }

    ActionListEngine::Result actionConvertColor(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("ConvertColor");
    }

    ActionListEngine::Result actionApplyProfile(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("ApplyProfile");
    }

    ActionListEngine::Result actionSimulate(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Simulate");
    }

    ActionListEngine::Result actionZoom(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Zoom");
    }

    ActionListEngine::Result actionPan(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Pan");
    }

    ActionListEngine::Result actionFitPage(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("FitPage");
    }

    ActionListEngine::Result actionNextPage(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("NextPage");
    }

    ActionListEngine::Result actionPrevPage(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("PrevPage");
    }

    ActionListEngine::Result actionWait(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Wait");
    }

    ActionListEngine::Result actionMessage(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Message");
    }

    ActionListEngine::Result actionCondition(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Condition");
    }

    ActionListEngine::Result actionLoop(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Loop");
    }

    ActionListEngine::Result actionCallActionList(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("CallActionList");
    }

    ActionListEngine::Result actionImport(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Import");
    }

    ActionListEngine::Result actionExport(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Export");
    }

    ActionListEngine::Result actionPrint(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Print");
    }

    ActionListEngine::Result actionIf(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("If");
    }

    ActionListEngine::Result actionElse(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Else");
    }

    ActionListEngine::Result actionEndIf(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("EndIf");
    }

    ActionListEngine::Result actionForEach(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("ForEach");
    }

    ActionListEngine::Result actionBreak(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Break");
    }

    ActionListEngine::Result actionContinue(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("Continue");
    }

    ActionListEngine::Result actionSetVariable(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("SetVariable");
    }

    ActionListEngine::Result actionGetVariable(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("GetVariable");
    }

    ActionListEngine::Result actionIncrementVariable(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("IncrementVariable");
    }

    ActionListEngine::Result actionDecrementVariable(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("DecrementVariable");
    }

    ActionListEngine::Result actionReadFile(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("ReadFile");
    }

    ActionListEngine::Result actionWriteFile(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("WriteFile");
    }

    ActionListEngine::Result actionDeleteFile(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("DeleteFile");
    }

    ActionListEngine::Result actionListFiles(ActionListEngine::ExecutionContext& ctx, const QJsonObject& params) {
        Q_UNUSED(ctx);
        Q_UNUSED(params);
        return notImplemented("ListFiles");
    }
}

} // namespace ArtPlus