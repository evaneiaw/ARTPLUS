#include "variables.h"
#include <QSet>

namespace ArtPlus {

// ---------------------------------------------------------------------------
// Static data members of VariablesPlugin (out-of-class definitions).
// ---------------------------------------------------------------------------
bool VariablesPlugin::s_enabled = false;
bool VariablesPlugin::s_showNames = false;
bool VariablesPlugin::s_hasError = false;
QMap<QString, QString> VariablesPlugin::s_varNames;
QMap<QString, GvVariant> VariablesPlugin::s_varValues;
QMap<QString, bool> VariablesPlugin::s_varEnabled;

// ---------------------------------------------------------------------------
// Variable
// ---------------------------------------------------------------------------
Variable::Variable() : m_name(QString()), m_value(), m_displayIndex(0) {}
Variable::Variable(const QString& name, const GvVariant& value)
    : m_name(name), m_value(value), m_displayIndex(0) {}
Variable::Variable(const QString& name, const GvVariant& value, int displayIndex)
    : m_name(name), m_value(value), m_displayIndex(displayIndex) {}

QString   Variable::name() const { return m_name; }
GvVariant Variable::value() const { return m_value; }
bool      Variable::enabled() const { return m_enabled; }
void      Variable::setName(const QString& n) { m_name = n; }
void      Variable::setValue(const GvVariant& v) { m_value = v; }
void      Variable::setEnabled(bool e) { m_enabled = e; }
QString   Variable::displayName() const { return QStringLiteral("Var %1").arg(m_displayIndex); }
int       Variable::displayIndex() const { return m_displayIndex; }

// ---------------------------------------------------------------------------
// VariablesPlugin
// ---------------------------------------------------------------------------
VariablesPlugin::VariablesPlugin() : m_params() {}
VariablesPlugin::VariablesPlugin(const VariablesParams& params) : m_params(params) {}

const VariablesParams& VariablesPlugin::params() const { return m_params; }
void VariablesPlugin::setParams(const VariablesParams& params) { m_params = params; }

void VariablesPlugin::GetExpressionFromVariableName(const QString& varName, int mode) {
    // TODO(F-018): sem semântica de expressão provada no binário v24.
    (void)varName;
    (void)mode;
}

bool VariablesPlugin::ParseExpression(const QString& expr, int& outFlags) {
    // TODO(F-018): parser de expressão booleana ainda não medido no binário.
    outFlags = 0;
    if (expr.isEmpty()) { outFlags = 0; return false; }
    // Validação mínima: aceita literais, &&, ||, !, parênteses.
    QString e = expr.trimmed();
    if (e.isEmpty()) { outFlags = 0; return false; }
    // Tokens simples: números, bool, operadores, parênteses
    QSet<QChar> validOps {QLatin1Char('&'), QLatin1Char('|'), QLatin1Char('!'),
                          QLatin1Char('('), QLatin1Char(')'), QLatin1Char(' '),
                          QLatin1Char('\t'), QLatin1Char('\n')};
    bool ok = true;
    int paren = 0;
    for (const QChar& ch : e) {
        if (ch.isLetterOrNumber() || ch.isSpace() || validOps.contains(ch)) {
            if (ch == QLatin1Char('(')) paren++;
            else if (ch == QLatin1Char(')')) { if (paren > 0) paren--; else ok = false; }
        } else { ok = false; break; }
    }
    if (paren != 0) ok = false;
    if (ok) outFlags = 1;
    return ok;
}

bool VariablesPlugin::UpdateGraph(const QRectF& referenceBox) {
    // TODO(F-018): geometria exata do gráfico não foi medida (arquitetura §9).
    // Laudo docs/audit/F-018-audit-20261201-r1.md §Divergências 7: antes devolvia `true`
    // sem produzir gráfico/segmento algum — sucesso falso. Enquanto não houver efeito
    // gráfico, a resposta honesta é `false` (ADR-018 D3 só autoriza `true` com gráfico atualizado).
    (void)referenceBox;
    return false;
}

void VariablesPlugin::UpdateGraphIncludingSaveImpossible(const QRectF& referenceBox) {
    // TODO(F-018): geometria exata do gráfico não foi medida (arquitetura §9).
    (void)referenceBox;
    if (VariablesAreEnabled()) { /* gráfico é atualizado mesmo com save impossível */ }
}

QString VariablesPlugin::GetVariableName(const QString& varName) {
    return s_varNames.value(varName, QString());
}

void VariablesPlugin::SetVariableName(const QString& varName, const QString& newName) {
    if (varName.isEmpty()) return;
    s_varNames.insert(varName, newName);
}

bool VariablesPlugin::VariablesAreEnabled() { return s_enabled; }

QString VariablesPlugin::FormatForDisplay(const GvVariant& value) {
    switch (value.type) {
        case GvVariant::Double: {
            QString out = QString::number(value.d, 'f', 2);
            return out.replace(QLatin1Char('.'), QLatin1Char(','));
        }
        case GvVariant::Int: return QString::number(value.i);
        case GvVariant::String: return value.s;
        default: return QString();
    }
}

GvVariant VariablesPlugin::GetValue(const QString& varName) {
    if (varName.isEmpty()) return GvVariant();
    return s_varValues.value(varName, GvVariant());
}

void VariablesPlugin::SetValue(const QString& varName, const GvVariant& val) {
    if (varName.isEmpty()) return;
    s_varValues.insert(varName, val);
}

void VariablesPlugin::UpdateErrorState() {
    // TODO(F-018): sem definição de erro observável no backend v1.
    s_hasError = false;
}

void VariablesPlugin::CleanupErrors() { s_hasError = false; }

QString VariablesPlugin::GvvLineEditWithVariable(const QString& varName, int mode) {
    // TODO(F-018): backend-only; criação de QLineEdit exige UI futura (F-018a).
    (void)varName;
    (void)mode;
    return QString();
}

QString VariablesPlugin::GvvMultilinedCheckBoxWithVariable(const QString& varName, int mode) {
    // TODO(F-018): backend-only; criação de checkbox multilinha exige UI futura (F-018a).
    (void)varName;
    (void)mode;
    return QString();
}

bool VariablesPlugin::GvvCheckBoxWithVariable(const QString& varName, int mode) {
    // TODO(F-018): backend-only; criação de checkbox exige UI futura (F-018a).
    (void)varName;
    (void)mode;
    return false;
}

QString VariablesPlugin::GvvVariableChooser(const QString& varName, int mode) {
    // TODO(F-018): backend-only; criação de QComboBox exige UI futura (F-018a).
    (void)varName;
    (void)mode;
    return QString();
}

void VariablesPlugin::ShowVariableSelectionWindow(const QString& filter, int mode) {
    // TODO(F-018): backend-only; janela de seleção exige UI futura (F-018a).
    (void)filter;
    (void)mode;
}

void VariablesPlugin::GvvVariablePlugin(int mode) {
    // Inicialização efetiva do subsistema.
    (void)mode;
    Initialize();
}

QString VariablesPlugin::GvvVariableResultPane(const QString& varName, int mode) {
    // TODO(F-018): backend-only; painel de resultado exige UI futura (F-018a).
    (void)varName;
    (void)mode;
    return QString();
}

QString VariablesPlugin::GvvVariableValuePane(const QString& varName, int mode) {
    // TODO(F-018): backend-only; painel de valor exige UI futura (F-018a).
    (void)varName;
    (void)mode;
    return QString();
}

bool VariablesPlugin::GvvVariablesEnablerClient(const QString& varName, int mode) {
    // TODO(F-018): enable/disable por cliente ainda não modelado.
    (void)mode;
    return s_varEnabled.value(varName, true);
}

bool VariablesPlugin::GvvVariablesEnabler(int mode) { return s_enabled; }

void VariablesPlugin::Finalize() { s_enabled = false; }

void VariablesPlugin::Initialize() { s_enabled = true; }

void VariablesPlugin::SetShowVariableNames(bool show) { s_showNames = show; }

void VariablesPlugin::Register() { s_enabled = true; }

void VariablesPlugin::ChangeVariableClicked(const QString& varName) {
    // TODO(F-018): callback de clique via UI; backend apenas registra o gatilho.
    (void)varName;
}

// ---------------------------------------------------------------------------
// Controles de interface (mapping Gvv*) — backend puro, sem QWidget.
// ---------------------------------------------------------------------------
QString VariableChooser::selectVariable(const QString& filter, QWidget*) {
    // TODO(F-018): backend-only; criação de QComboBox exige UI futura (F-018a).
    (void)filter;
    return QString();
}

QString VariableLineEdit::editVariable(const QString& varName, QWidget*) {
    // TODO(F-018): backend-only; criação de QLineEdit exige UI futura (F-018a).
    (void)varName;
    return QString();
}

bool VariableCheckBox::checkVariable(const QString& varName, int /*mode*/) {
    // TODO(F-018): backend-only; criação de checkbox exige UI futura (F-018a).
    (void)varName;
    return false;
}

bool VariableMultilineCheckBox::checkVariable(const QString& varName, int /*mode*/) {
    // TODO(F-018): backend-only; criação de checkbox multilinha exige UI futura (F-018a).
    (void)varName;
    return false;
}

QString VariableValuePane::valuePane(const QString& varName, int /*mode*/) {
    // TODO(F-018): backend-only; criação de painel de valor exige UI futura (F-018a).
    (void)varName;
    return QString();
}

QString VariableResultPane::resultPane(const QString& varName, int /*mode*/) {
    // TODO(F-018): backend-only; criação de painel de resultado exige UI futura (F-018a).
    (void)varName;
    return QString();
}

// ---------------------------------------------------------------------------
// VariablesManager / VariablesEnabler
// ---------------------------------------------------------------------------
VariablesManager::VariablesManager(Document& document) : m_document(&document) {}

void VariablesManager::setUndoStack(UndoStack* stack) { m_undoStack = stack; }

bool VariablesManager::addVariable(PageId /*page*/) {
    // TODO(F-018): criação de grupo/variável no documento ainda não modelada.
    Variable v;
    v.setEnabled(true);
    m_variables.append(v);
    Variable& last = m_variables.last();
    last.m_displayIndex = m_nextDisplayIndex++;
    return true;
}

Variable* VariablesManager::find(const QString& name) {
    for (auto& v : m_variables) {
        if (v.name() == name) return &v;
    }
    return nullptr;
}

const Variable* VariablesManager::find(const QString& name) const {
    for (const auto& v : m_variables) {
        if (v.name() == name) return &v;
    }
    return nullptr;
}

const QVector<Variable>& VariablesManager::variables() const { return m_variables; }

bool VariablesManager::setParams(ObjectId groupId, const VariablesParams& params) {
    // TODO(F-018): associação groupId ↔ variável e undo ainda pendentes.
    if (groupId == 0) return false;
    m_paramsByGroup.insert(groupId, params);
    return true;
}

bool VariablesManager::loadFromMetadata() {
    // TODO(F-018): leitura de metadata.DocumentMarks.variables pendente (ADR-018 D4).
    // Laudo docs/audit/F-018-audit-20261201-r1.md §Divergências 8: antes limpava a lista e
    // devolvia `true` sem ler nada — sucesso falso. Nada é alterado até a leitura existir.
    return false;
}

bool VariablesManager::saveToMetadata() const {
    // TODO(F-018): escrita de metadata.DocumentMarks.variables pendente (ADR-018 D4).
    // Laudo docs/audit/F-018-audit-20261201-r1.md §Divergências 8: antes devolvia `true` sem
    // gravar nada — sucesso falso. Não há escrita em m_document até a persistência existir.
    return false;
}

QJsonObject VariablesManager::toMetadata() const {
    // TODO(F-018): serialização de metadata.DocumentMarks.variables pendente.
    QJsonObject root;
    QJsonObject marks;
    QJsonArray arr;
    for (const auto& v : m_variables) {
        QJsonObject entry;
        entry["name"] = v.name();
        entry["enabled"] = v.enabled();
        arr.append(entry);
    }
    marks["version"] = 1;
    marks["variables"] = arr;
    root["DocumentMarks"] = marks;
    return root;
}

// ---------------------------------------------------------------------------
// GvVariant out-of-class operators (optional; defined inside struct).
// ---------------------------------------------------------------------------

} // namespace ArtPlus