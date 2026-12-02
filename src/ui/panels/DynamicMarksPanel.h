#pragma once

#include <QWidget>
#include <QListWidget>
#include <optional>

#include "../../document/document_model.h"

namespace ArtPlus {

class CutMarkManager;
class BearerBarManager;

struct DynamicMarkRef {
    QString kind; // "cut" | "bearer"
    ObjectId objectId = 0;
};

class DynamicMarksPanel : public QWidget {
    Q_OBJECT
public:
    explicit DynamicMarksPanel(QWidget* parent = nullptr);

    void refresh(const CutMarkManager& cutMgr, const BearerBarManager& bearerMgr);
    void clearMarks();

    std::optional<DynamicMarkRef> currentMark() const;
    QListWidget* listWidget() const { return m_list; }

    void setEmptyStateText(const QString& text);

signals:
    void markSelectionChanged();

private:
    QListWidget* m_list = nullptr;
    QString m_emptyText;
};

} // namespace ArtPlus
