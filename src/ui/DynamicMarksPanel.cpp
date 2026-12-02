#include "DynamicMarksPanel.h"

#include "../../prepress/cut_mark.h"
#include "../../prepress/bearer_bar.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QFrame>

namespace ArtPlus {

DynamicMarksPanel::DynamicMarksPanel(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("DynamicMarksPanel"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // ── Header ──────────────────────────────────────────────────────────────
    auto* header = new QWidget(this);
    header->setObjectName(QStringLiteral("PanelHeader"));
    auto* headerLayout = new QHBoxLayout(header);
    headerLayout->setContentsMargins(8, 8, 8, 8);
    headerLayout->setSpacing(8);

    auto* title = new QLabel(tr("Dynamic Marks"), header);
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
    m_list = new QListWidget(this);
    m_list->setObjectName(QStringLiteral("DynamicMarksList"));
    m_list->setAlternatingRowColors(true);
    m_list->setSelectionMode(QAbstractItemView::SingleSelection);
    m_list->setUniformItemSizes(true);
    m_list->setToolTip(tr("Cut Marks and Bearer Bars currently in the document"));
    layout->addWidget(m_list);

    m_emptyText = tr("No dynamic marks");
    connect(m_list, &QListWidget::itemSelectionChanged, this, &DynamicMarksPanel::markSelectionChanged);
    clearMarks();
}

void DynamicMarksPanel::refresh(const CutMarkManager& cutMgr, const BearerBarManager& bearerMgr) {
    const ObjectId prevId = currentMark() ? currentMark()->objectId : 0;
    const QString prevKind = currentMark() ? currentMark()->kind : QString();

    m_list->clear();
    const auto& cuts = cutMgr.cutMarks();
    for (const CutMark& m : cuts) {
        if (m.objectId() == 0) continue;
        auto* item = new QListWidgetItem(m.displayName(), m_list);
        item->setData(Qt::UserRole, static_cast<quint32>(m.objectId()));
        item->setData(Qt::UserRole + 1, QStringLiteral("cut"));
    }
    const auto& bars = bearerMgr.bearerBars();
    for (const BearerBar& b : bars) {
        if (b.objectId() == 0) continue;
        auto* item = new QListWidgetItem(b.displayName(), m_list);
        item->setData(Qt::UserRole, static_cast<quint32>(b.objectId()));
        item->setData(Qt::UserRole + 1, QStringLiteral("bearer"));
    }

    if (m_list->count() == 0) {
        auto* placeholder = new QListWidgetItem(m_emptyText, m_list);
        placeholder->setFlags(Qt::NoItemFlags);
        placeholder->setForeground(Qt::gray);
        placeholder->setTextAlignment(Qt::AlignCenter);
        return;
    }

    // Restore selection if possible
    if (prevId != 0) {
        for (int i = 0; i < m_list->count(); ++i) {
            auto* it = m_list->item(i);
            if (it->data(Qt::UserRole).toUInt() == prevId && it->data(Qt::UserRole + 1).toString() == prevKind) {
                m_list->setCurrentItem(it);
                break;
            }
        }
    }
}

void DynamicMarksPanel::clearMarks() {
    m_list->clear();
    auto* placeholder = new QListWidgetItem(m_emptyText, m_list);
    placeholder->setFlags(Qt::NoItemFlags);
    placeholder->setForeground(Qt::gray);
    placeholder->setTextAlignment(Qt::AlignCenter);
}

std::optional<DynamicMarkRef> DynamicMarksPanel::currentMark() const {
    auto* item = m_list->currentItem();
    if (!item) return std::nullopt;
    if (!(item->flags() & Qt::ItemIsSelectable)) return std::nullopt;
    DynamicMarkRef ref;
    ref.kind = item->data(Qt::UserRole + 1).toString();
    ref.objectId = static_cast<ObjectId>(item->data(Qt::UserRole).toUInt());
    if (ref.objectId == 0 || ref.kind.isEmpty()) return std::nullopt;
    return ref;
}

void DynamicMarksPanel::setEmptyStateText(const QString& text) {
    m_emptyText = text;
}

} // namespace ArtPlus