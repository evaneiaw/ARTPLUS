#pragma once

#include <QWidget>
#include <QListWidget>
#include <QStandardItemModel>

#include <memory>
#include <vector>

#include "../../document/document_model.h"

namespace ArtPlus {

class LayersPanel : public QWidget {
    Q_OBJECT
public:
    explicit LayersPanel(QWidget* parent = nullptr);

    // Set the document to display layers from. The panel does NOT take ownership.
    void setDocument(Document* doc);
    void clearLayers();

    // Access for tests / advanced integration
    QListWidget* listWidget() const { return m_list; }
    QStandardItemModel* model() const { return m_model; }

    void setEmptyStateText(const QString& text);

signals:
    void layerActivated(LayerId layerId);
    void layerVisibilityToggled(LayerId layerId, bool visible);
    void layerLockToggled(LayerId layerId, bool locked);
    void layerRenamed(LayerId layerId, const QString& name);

private:
    QListWidget* m_list = nullptr;
    QStandardItemModel* m_model = nullptr;
    QString m_emptyText;
    Document* m_doc = nullptr; // non-owning pointer

    void updateFromDocument();
    void connectSignals();
    void disconnectSignals();

private slots:
    void onItemChanged(QListWidgetItem* item);
};

} // namespace ArtPlus