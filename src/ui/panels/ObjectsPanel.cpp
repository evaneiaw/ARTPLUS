#include "ObjectsPanel.h"

#include <QVBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QFrame>

namespace ArtPlus {

ObjectsPanel::ObjectsPanel(QWidget* parent)
    : QWidget(parent)
    , m_model(new QStandardItemModel(this))
{
    setObjectName(QStringLiteral("ObjectsPanel"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // ── Header ──────────────────────────────────────────────────────────────
    auto* header = new QWidget(this);
    header->setObjectName(QStringLiteral("PanelHeader"));
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(8, 8, 8, 8);
    headerLayout->setSpacing(8);

    auto* title = new QLabel(tr("Objects"), header);
    title->setObjectName(QStringLiteral("PanelTitle"));
    QFont titleFont = title->font();
    titleFont.setBold(true);
    titleFont.setPointSize(10);
    title->setFont(titleFont);
    headerLayout->addWidget(title);

    headerLayout->addStretch();
    layout->addWidget(header);

    // ── Separator ───────────────────────────────────────────────────────────
    auto* separator = new QFrame(this);
    separator->setObjectName(QStringLiteral("PanelSeparator"));
    separator->setFrameShape(QFrame::HLine);
    separator->setFrameShadow(QFrame::Sunken);
    layout->addWidget(separator);

    // ── Content ─────────────────────────────────────────────────────────────
    m_tree = new QTreeWidget(this);
    m_tree->setObjectName(QStringLiteral("ObjectsTree"));
    m_tree->setHeaderLabels({tr("Name"), tr("Type")});
    m_tree->setAlternatingRowColors(true);
    m_tree->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tree->setRootIsDecorated(true);
    m_tree->setUniformRowHeights(true);
    m_tree->header()->setStretchLastSection(true);
    layout->addWidget(m_tree);

    m_model->setColumnCount(2);
    m_model->setHorizontalHeaderLabels({tr("Name"), tr("Type")});

    m_emptyText = tr("No objects selected");
    clearObjects();
}

QString ObjectsPanel::typeName(ObjectType type) {
    switch (type) {
        case ObjectType::Path: return tr("Path");
        case ObjectType::Text: return tr("Text");
        case ObjectType::Image: return tr("Image");
        case ObjectType::Group: return tr("Group");
        case ObjectType::ClippingMask: return tr("ClippingMask");
        case ObjectType::OpacityMask: return tr("OpacityMask");
    }
    return tr("Other");
}

void ObjectsPanel::setSelectedObjects(const std::vector<ObjectId>& ids, const Document& doc) {
    m_tree->clear();
    m_model->removeRows(0, m_model->rowCount());
    m_model->setHorizontalHeaderLabels({tr("Name"), tr("Type")});

    for (ObjectId id : ids) {
        auto obj = doc.object(id);
        if (!obj) continue;
        const QString name = obj->name().isEmpty() ? tr("Object %1").arg(id) : obj->name();
        const QString type = typeName(obj->type());

        auto* item = new QTreeWidgetItem(m_tree, {name, type});
        item->setData(0, Qt::UserRole, static_cast<quint32>(id));
        m_tree->addTopLevelItem(item);

        auto* nameItem = new QStandardItem(name);
        nameItem->setData(static_cast<quint32>(id), Qt::UserRole);
        nameItem->setEditable(false);
        auto* typeItem = new QStandardItem(type);
        typeItem->setEditable(false);
        m_model->appendRow({nameItem, typeItem});
    }

    if (m_tree->topLevelItemCount() == 0) {
        auto* item = new QTreeWidgetItem(m_tree, {m_emptyText, QString()});
        item->setFlags(Qt::NoItemFlags);
        item->setForeground(0, Qt::gray);
        item->setTextAlignment(0, Qt::AlignCenter);
        m_tree->addTopLevelItem(item);
    }
}

void ObjectsPanel::clearObjects() {
    setSelectedObjects({}, Document{});
}

void ObjectsPanel::setEmptyStateText(const QString& text) {
    m_emptyText = text;
}

} // namespace ArtPlus