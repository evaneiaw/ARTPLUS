#pragma once

// F-018 — Variáveis (backend).
// ADR-018-variables.md (D1–D7). Implementação backend-only das 27 funções
// exportadas por VariablesViewLayer.dll (v24.03.10017). Sem QWidget/QDialog/QMenu/QAction
// e sem integração em main_window (EXISTENCE-FIRST: CAP-20261129-01 negativo).
//
// Evidência: rag/evidence/F-018/ (27 GHIDRA-* + CAP-20261129-01).

#include "../document/document_model.h"
#include "../document/undo.h"

#include <QJsonArray>
#include <QJsonObject>
#include <QLineF>
#include <QMap>
#include <QRectF>
#include <QString>
#include <QVector>
#include <optional>
#include <memory>
#include <vector>

// Forward declarations (sem dependência de QtWidgets neste módulo).
class QWidget;

namespace ArtPlus {

// ---------------------------------------------------------------------------
// GvVariant — valor genérico de variável (double / int / QString).
// ADR-018 D2: "tipo simples contendo double, int, QString".
// ---------------------------------------------------------------------------
struct GvVariant {
    enum Type { Empty, Double, Int, String } type = Empty;
    double d = 0.0;
    int    i = 0;
    QString s;

    GvVariant() = default;
    explicit GvVariant(double v) : type(Double), d(v) {}
    explicit GvVariant(int v)    : type(Int),    i(v) {}
    explicit GvVariant(const QString& v) : type(String), s(v) {}

    bool isEmpty() const { return type == Empty; }
    bool operator==(const GvVariant& o) const {
        if (type != o.type) return false;
        switch (type) {
            case Double: return qFuzzyCompare(d + 1.0, o.d + 1.0);
            case Int:    return i == o.i;
            case String: return s == o.s;
            default:     return true;
        }
    }
    bool operator!=(const GvVariant& o) const { return !(*this == o); }
};

// ---------------------------------------------------------------------------
// VariablesParams — parâmetros unificados do subsistema (ADR-018 D2).
// ---------------------------------------------------------------------------
struct VariablesParams {
    bool          enabled         = false;     // VariablesAreEnabled
    QString       name            = "";        // GetVariableName / SetVariableName
    QString       expression      = "";        // GetExpressionFromVariableName
    GvVariant     value           = GvVariant(); // GetValue / SetValue
    QString       formatted       = "";        // FormatForDisplay
    bool          showNames       = false;     // SetShowVariableNames
    bool          saveImpossible  = false;     // UpdateGraphIncludingSaveImpossible

    // Geometria/gráfico
    bool          graphUpdated    = false;     // UpdateGraph
    QVector<QLineF> graphSegments;             // retorno implícito de UpdateGraph

    // Controles de interface (mapping Gvv*)
    bool          isCheckbox      = false;     // GvvCheckBoxWithVariable
    bool          isMultiline     = false;     // GvvMultilinedCheckBoxWithVariable
    bool          isLineEdit      = false;     // GvvLineEditWithVariable
    bool          isVariableChooser= false;    // GvvVariableChooser
    bool          isResultPane    = false;     // GvvVariableResultPane
    bool          isValuePane     = false;     // GvvVariableValuePane
    bool          isPlugin        = false;     // GvvVariablePlugin

    // Referência (inferência ADR-018: PageBox=3 = TrimBox)
    PageBoxType   referenceBox    = PageBoxType::TrimBox;

    // Ações
    void (*onClicked)(const QString&) = nullptr; // ChangeVariableClicked
    void (*onSelection)() = nullptr;             // ShowVariableSelectionWindow

    bool operator==(const VariablesParams& o) const {
        return enabled == o.enabled &&
               name == o.name &&
               expression == o.expression &&
               value == o.value &&
               formatted == o.formatted &&
               showNames == o.showNames &&
               saveImpossible == o.saveImpossible &&
               graphUpdated == o.graphUpdated &&
               graphSegments == o.graphSegments &&
               isCheckbox == o.isCheckbox &&
               isMultiline == o.isMultiline &&
               isLineEdit == o.isLineEdit &&
               isVariableChooser == o.isVariableChooser &&
               isResultPane == o.isResultPane &&
               isValuePane == o.isValuePane &&
               isPlugin == o.isPlugin &&
               referenceBox == o.referenceBox;
    }
    bool operator!=(const VariablesParams& o) const { return !(*this == o); }
};

class VariablesManager;

// ---------------------------------------------------------------------------
// Variable — representação de uma variável individual.
// ---------------------------------------------------------------------------
class Variable {
public:
    Variable();
    explicit Variable(const QString& name, const GvVariant& value);
    Variable(const QString& name, const GvVariant& value, int displayIndex);

    QString  name() const;
    GvVariant value() const;
    bool     enabled() const;
    void     setName(const QString& n);
    void     setValue(const GvVariant& v);
    void     setEnabled(bool e);

    QString  displayName() const; // "Var N"
    int      displayIndex() const;

private:
    friend class VariablesManager;

    QString   m_name;
    GvVariant m_value;
    // ADR-018 D6 (:232): default `false`. `VariablesManager::addVariable` é quem habilita
    // explicitamente (ADR-018 D7 item 1). Laudo docs/audit/F-018-audit-20261201-r1.md
    // §Divergências 10: este campo declarava `true` e divergia do contrato aprovado.
    bool      m_enabled = false;
    int       m_displayIndex = 0;
};

// ---------------------------------------------------------------------------
// VariablesPlugin — ponto de entrada do subsistema (mapping para as 27 funções).
// ---------------------------------------------------------------------------
class VariablesPlugin {
public:
    VariablesPlugin();
    explicit VariablesPlugin(const VariablesParams& params);

    const VariablesParams& params() const;
    void setParams(const VariablesParams& params); // só grava; não regenera

    // Funções estáticas de backend (mapping para as 27 funções Ghidra).
    static void   GetExpressionFromVariableName(const QString& varName, int mode);
    static bool   ParseExpression(const QString& expr, int& outFlags);
    static bool   UpdateGraph(const QRectF& referenceBox);
    static void   UpdateGraphIncludingSaveImpossible(const QRectF& referenceBox);
    static QString GetVariableName(const QString& varName);
    static void   SetVariableName(const QString& varName, const QString& newName);
    static bool   VariablesAreEnabled();
    static QString FormatForDisplay(const GvVariant& value);
    static GvVariant GetValue(const QString& varName);
    static void   SetValue(const QString& varName, const GvVariant& val);
    static void   UpdateErrorState();
    static void   CleanupErrors();

    static QString GvvLineEditWithVariable(const QString& varName, int mode);
    static QString GvvMultilinedCheckBoxWithVariable(const QString& varName, int mode);
    static bool   GvvCheckBoxWithVariable(const QString& varName, int mode);
    static QString GvvVariableChooser(const QString& varName, int mode);
    static void   ShowVariableSelectionWindow(const QString& filter, int mode);
    static void   GvvVariablePlugin(int mode);
    static QString GvvVariableResultPane(const QString& varName, int mode);
    static QString GvvVariableValuePane(const QString& varName, int mode);
    static bool   GvvVariablesEnablerClient(const QString& varName, int mode);
    static bool   GvvVariablesEnabler(int mode);
    static void   Finalize();
    static void   Initialize();
    static void   SetShowVariableNames(bool show);
    static void   Register();
    static void   ChangeVariableClicked(const QString& varName);

private:
    VariablesParams m_params;

    // Estado estático do subsistema (sem Document no backend v1).
    static bool s_enabled;
    static bool s_showNames;
    static bool s_hasError;
    static QMap<QString, QString>  s_varNames;
    static QMap<QString, GvVariant> s_varValues;
    static QMap<QString, bool>     s_varEnabled;
};

// ---------------------------------------------------------------------------
// Controles de interface (mapping Gvv*) — backend puro, sem QWidget.
// ---------------------------------------------------------------------------
class VariableChooser {
public:
    static QString selectVariable(const QString& filter, QWidget* parent = nullptr);
};

class VariableLineEdit {
public:
    static QString editVariable(const QString& varName, QWidget* parent = nullptr);
};

class VariableCheckBox {
public:
    static bool checkVariable(const QString& varName, int mode = 0);
};

class VariableMultilineCheckBox {
public:
    static bool checkVariable(const QString& varName, int mode = 0);
};

class VariableValuePane {
public:
    static QString valuePane(const QString& varName, int mode = 0);
};

class VariableResultPane {
public:
    static QString resultPane(const QString& varName, int mode = 0);
};

// ---------------------------------------------------------------------------
// VariablesManager / VariablesEnabler — dono da lista de variáveis de um Document.
// ---------------------------------------------------------------------------
class VariablesManager {
public:
    explicit VariablesManager(Document& document);
    void setUndoStack(UndoStack* stack);

    bool addVariable(PageId page);           // defaults TrimBox / enabled
    Variable*  find(const QString& name);
    const Variable* find(const QString& name) const;
    const QVector<Variable>& variables() const;

    bool setParams(ObjectId groupId, const VariablesParams& params); // UMA ação de undo
    bool loadFromMetadata();
    bool saveToMetadata() const;
    QJsonObject toMetadata() const;

private:
    Document*           m_document = nullptr;
    UndoStack*          m_undoStack = nullptr;
    QVector<Variable>   m_variables;
    int                 m_nextDisplayIndex = 1;
    QMap<ObjectId, VariablesParams> m_paramsByGroup;
};

using VariablesEnabler = VariablesManager;

class VariablesEnablerClient {
public:
    static bool setEnabled(const QString& varName, bool enabled);
};

// Função livre (mapping 0x18000d1a0) — delega para VariablesPlugin.
inline void ChangeVariableClicked(const QString& varName) {
    VariablesPlugin::ChangeVariableClicked(varName);
}

} // namespace ArtPlus
