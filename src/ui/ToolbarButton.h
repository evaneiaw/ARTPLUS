#pragma once

#include <QPushButton>
#include <QAction>
#include <QString>
#include <QSize>

namespace ArtPlus {

/**
 * @brief Reusable toolbar button following the ArtPlus Design System.
 *
 * Wraps a QAction into a QPushButton with consistent styling, tooltip,
 * and signal/slot contracts. Designed for use in QToolBar or as a standalone
 * button in panels and dialogs.
 *
 * Design System (ui-workshop/DESIGN_SYSTEM.md):
 * - Normal: background #1976D2, text #FFFFFF
 * - Hover: background #1565C0
 * - Pressed: background #0D47A1
 * - Disabled: background #EEEEEE, text #757575
 * - Radius: 3pt, border 1px solid (focus)
 *
 * Signals:
 * - triggered()  — emitted when the button is activated
 *
 * Integration Contract:
 * - Connect to QAction::triggered to delegate to application logic.
 * - Do NOT embed business logic here; this is purely presentational.
 */
class ToolbarButton : public QPushButton {
    Q_OBJECT
    Q_PROPERTY(QString actionText READ actionText WRITE setActionText NOTIFY actionTextChanged)
    Q_PROPERTY(QString tooltip READ tooltip WRITE setTooltip NOTIFY tooltipChanged)
    Q_PROPERTY(bool checked READ isChecked WRITE setChecked NOTIFY checkedChanged)

public:
    explicit ToolbarButton(QWidget* parent = nullptr);
    explicit ToolbarButton(const QString& text, QWidget* parent = nullptr);
    ~ToolbarButton() override = default;

    // --- Properties ---
    QString actionText() const { return m_actionText; }
    void setActionText(const QString& text);

    QString tooltip() const { return m_tooltip; }
    void setTooltip(const QString& tooltip);

    // --- Link to a QAction (optional) ---
    void setAction(QAction* action);
    QAction* action() const { return m_action; }

    // --- Size hint following Design System ---
    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

signals:
    void triggered();                    // emitted when button is activated
    void actionTextChanged(const QString& text);
    void tooltipChanged(const QString& tooltip);
    void checkedChanged(bool checked);

public slots:
    void onActionTriggered();
    void onActionChanged();

private:
    void applyDesignSystem();
    void updateFromAction();

    QString m_actionText;
    QString m_tooltip;
    QAction* m_action = nullptr;
};

} // namespace ArtPlus