#include "LayersPanel.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QApplication>
#include <QToolButton>
#include <QIcon>

namespace ArtPlus {

LayersPanel::LayersPanel(QWidget* parent)
    : QWidget(parent)
    , m_doc(nullptr)
{
    setObjectName(QStringLiteral("LayersPanel"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // ── Header ──────────────────────────────────────────────────────────────
    auto* header = new QWidget(this);
    header->setObjectName(QStringLiteral("PanelHeader"));
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(8, 8, 8, 8);
    headerLayout->setSpacing(8);

    auto* title = new QLabel(tr("Layers"), header);
    title->setObjectName(QStringLiteral("PanelTitle"));
    QFont titleFont = title->font();
    titleFont.setBold(true);
    titleFont.setPointSize(10);
    title->setFont(titleFont);
    headerLayout->addWidget(title);

    headerLayout->addStretch();

    // Future: Add layer button
    // auto* addLayerBtn = new QToolButton(header);
    // addLayerBtn->setText(tr("+"));
    // addLayerBtn->setToolTip(tr("Add new layer"));
    // headerLayout->addWidget(addLayerBtn);

    layout->addWidget(header);

    // ── Separator ───────────────────────────────────────────────────────────
    auto* separator = new QFrame(this);
    separator->setObjectName(QStringLiteral("PanelSeparator"));
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    layout->addWidget(separator);

    // ── Content ─────────────────────────────────────────────────────────────
    m_list = new QListWidget(this);
    m_list->setObjectName(QStringLiteral("LayersList"));
    m_list->setAlternatingRowColors(true);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    m_list->setUniformItemSizes(true);
    layout->addWidget(m_list);

    m_model = new QStandardItemModel(this);
    m_model->setColumnCount(3);
    m_model->setHorizontalHeaderLabels({tr("Name"), tr("Visible"), tr("Locked")});

    m_emptyText = tr("No layers");

    // Connect item changes for inline editing of visibility/lock
    connect(m_list, &QListWidget::itemChanged, this, &LayersPanel::onItemChanged);
}

void LayersPanel::setDocument(Document* doc) {
    // Disconnect from previous document (no Qt signals on Document, but good practice)
    if (m_doc) {
        disconnectSignals();
    }

    m_doc = doc; // non-owning, must outlive this panel

    connectSignals();
    updateFromDocument();
}

void LayersPanel::clearLayers() {
    m_list->clear();
    m_model->clear();
    m_doc = nullptr;
    auto* placeholder = new QListWidgetItem(m_emptyText, m_list);
    placeholder->setFlags(Qt::NoItemFlags);
    placeholder->setForeground(Qt::gray);
    placeholder->setTextAlignment(Qt::AlignCenter);
}

void LayersPanel::updateFromDocument() {
    if (!m_doc) {
        clearLayers();
        return;
    }

    m_list->clear();
    m_model->clear();

    const auto& layerOrder = m_doc->layerOrder();
    m_model->setColumnCount(3);
    m_model->setHorizontalHeaderLabels({tr("Name"), tr("Visible"), tr("Locked")});

    bool hasLayers = false;
    for (LayerId lid : layerOrder) {
        auto layer = m_doc->layer(lid);
        if (!layer) continue;
        hasLayers = true;

        const QString label = layer->name() + (layer->visible() ? QString() : tr(" (hidden)"));
        auto* item = new QListWidgetItem(label, m_list);
        item->setData(Qt::UserRole, static_cast<quint32>(lid));
        item->setData(Qt::UserRole + 1, layer->visible());
        item->setData(Qt::UserRole + 2, layer->locked());
        item->setFlags(item->flags() | Qt::ItemIsUserCheckable);
        item->setCheckState(layer->visible() ? Qt::Checked : Qt::Unchecked);

        // Mirror into model for future model/view consumers
        auto* nameItem = new QStandardItem(layer->name());
        nameItem->setData(static_cast<quint32>(lid), Qt::UserRole);
        nameItem->setEditable(false);
        auto* visItem = new QStandardItem(layer->visible() ? tr("Yes") : tr("No"));
        visItem->setEditable(false);
        auto* lockItem = new QStandardItem(layer->locked() ? tr("Yes") : tr("No"));
        lockItem->setEditable(false);
        m_model->appendRow({nameItem, visItem, lockItem});
    }

    if (!hasLayers || layerOrder.empty()) {
        auto* placeholder = new QListWidgetItem(m_emptyText, m_list);
        placeholder->setFlags(Qt::NoItemFlags);
        placeholder->setForeground(Qt::gray);
        placeholder->setTextAlignment(Qt::AlignCenter);
    }
}

void LayersPanel::connectSignals() {
    // Document doesn't have Qt signals for layer changes.
    // The main window calls setDocument/updateFromDocument when needed.
    Q_UNUSED(m_doc);
}

void LayersPanel::disconnectSignals() {
    Q_UNUSED(m_doc);
}

void LayersPanel::onItemChanged(QListWidgetItem* item) {
    if (!m_doc || !item) return;

    LayerId lid = static_cast<LayerId>(item->data(Qt::UserRole).toUInt());
    auto layer = m_doc->layer(lid);
    if (!layer) return;

    // Check if visibility checkbox changed
    Qt::CheckState checkState = item->checkState();
    bool newVisible = (checkState == Qt::Checked);
    bool oldVisible = item->data(Qt::UserRole + 1).toBool();

    if (newVisible != oldVisible) {
        item->setData(Qt::UserRole + 1, newVisible);
        // Update label
        QString baseName = layer->name();
        item->setText(baseName + (newVisible ? QString() : tr(" (hidden)")));
        emit layerVisibilityToggled(lid, newVisible);
    }

    // Lock state could be added via context menu or double-click
    bool newLocked = item->data(Qt::UserRole + 2).toBool();
    bool oldLocked = layer->locked();
    if (newLocked != oldLocked) {
        emit layerLockToggled(lid, newLocked);
    }
}

void LayersPanel::setEmptyStateText(const QString& text) {
    m_emptyText = text;
}

} // namespace ArtPlus