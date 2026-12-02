#pragma once

#include <QWidget>
#include <QTreeWidget>
#include <QStandardItemModel>
#include <vector>

#include "../../document/document_model.h"

namespace ArtPlus {

class ObjectsPanel : public QWidget {
    Q_OBJECT
public:
    explicit ObjectsPanel(QWidget* parent = nullptr);

    void setSelectedObjects(const std::vector<ObjectId>& ids, const Document& doc);
    void clearObjects();

    QTreeWidget* treeWidget() const { return m_tree; }
    QStandardItemModel* model() const { return m_model; }

    void setEmptyStateText(const QString& text);

signals:
    void objectActivated(ObjectId objectId);

private:
    QTreeWidget* m_tree = nullptr;
    QStandardItemModel* m_model = nullptr;
    QString m_emptyText;
    static QString typeName(ObjectType type);
};

} // namespace ArtPlus
