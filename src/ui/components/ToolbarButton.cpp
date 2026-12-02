#include "ToolbarButton.h"

#include <QHBoxLayout>
#include <QIcon>
#include <QToolButton>

namespace ArtPlus {

ToolbarButton::ToolbarButton(QWidget* parent)
    : QPushButton(parent)
    , m_actionText{}
    , m_tooltip{}
    , m_action(nullptr)
{
    setFocusPolicy(Qt::NoFocus);
    applyDesignSystem();
}

ToolbarButton::ToolbarButton(const QString& text, QWidget* parent)
    : QPushButton(text, parent)
    , m_actionText{text}
    , m_tooltip{}
    , m_action(nullptr)
{
    setFocusPolicy(Qt::NoFocus);
    setActionText(text);
    applyDesignSystem();
}

void ToolbarButton::setActionText(const QString& text) {
    if (m_actionText == text) return;
    m_actionText = text;
    QPushButton::setText(text);
    emit actionTextChanged(text);
}

void ToolbarButton::setTooltip(const QString& tooltip) {
    if (m_tooltip == tooltip) return;
    m_tooltip = tooltip;
    QToolButton* tb = qobject_cast<QToolButton*>(parentWidget());
    if (tb) tb->setToolTip(tooltip);
    else setToolTip(tooltip);
    emit tooltipChanged(tooltip);
}

void ToolbarButton::setAction(QAction* action) {
    if (m_action == action) return;
    // Disconnect previous action signals
    if (m_action) {
        disconnect(m_action, &QAction::triggered, this, &ToolbarButton::onActionTriggered);
        disconnect(m_action, &QAction::changed, this, &ToolbarButton::onActionChanged);
    }
    m_action = action;
    // Connect new action signals
    if (m_action) {
        connect(m_action, &QAction::triggered, this, &ToolbarButton::onActionTriggered);
        connect(m_action, &QAction::changed, this, &ToolbarButton::onActionChanged);
    }
    updateFromAction();
}

QSize ToolbarButton::sizeHint() const {
    return QSize(32, 24);
}

QSize ToolbarButton::minimumSizeHint() const {
    return QSize(24, 24);
}

void ToolbarButton::applyDesignSystem() {
    // Estilos aplicados via QSS centralizado (src/ui/styles/styles.qss, selector "ToolbarButton").
    // Não usar setStyleSheet aqui para evitar duplicidade com o QSS global.
}

void ToolbarButton::updateFromAction() {
    if (m_action) {
        setActionText(m_action->text());
        setTooltip(m_action->toolTip());
        setChecked(m_action->isChecked());
        // Block signals during initial setup to avoid false triggers
        setAutoRepeat(false);
    }
}

void ToolbarButton::onActionTriggered() {
    Q_EMIT triggered();
}

void ToolbarButton::onActionChanged() {
    updateFromAction();
}

} // namespace ArtPlus