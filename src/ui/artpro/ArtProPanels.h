#pragma once

#include "../../document/document_model.h"
#include "../../prepress/cut_mark.h"
#include "../../prepress/bearer_bar.h"

#include <QColor>
#include <QFrame>
#include <QHash>
#include <QStringList>
#include <QWidget>
#include <QVector>

class QLabel;
class QLineEdit;
class QTableWidget;
class QTreeWidget;
class QToolButton;
class QVBoxLayout;
class QHBoxLayout;
class QComboBox;
class QDoubleSpinBox;

namespace ArtPlus {

// Gray title bar used by every ArtPro+ panel.
class SectionHeader : public QWidget {
    Q_OBJECT
public:
    explicit SectionHeader(const QString& title, QWidget* parent = nullptr);
    void setTitle(const QString& title);
    void setCollapsed(bool collapsed);
    bool isCollapsed() const { return m_collapsed; }
    void addHeaderButton(QToolButton* button);
    void addHeaderIcon(const QPixmap& pixmap);

signals:
    void toggled(bool collapsed);

private:
    QLabel* m_title = nullptr;
    QToolButton* m_arrow = nullptr;
    QHBoxLayout* m_layout = nullptr;
    bool m_collapsed = false;
};

// Header + body section (right sidebar) or full side panel.
class CollapsibleSection : public QWidget {
    Q_OBJECT
public:
    explicit CollapsibleSection(const QString& title, QWidget* parent = nullptr);
    QWidget* body() const { return m_body; }
    SectionHeader* header() const { return m_header; }
    void setBodyLayout(QLayout* layout);
    void setCollapsed(bool collapsed);

private:
    SectionHeader* m_header = nullptr;
    QWidget* m_body = nullptr;
    QVBoxLayout* m_outer = nullptr;
};

// Document section: Crosshair / Page Boxes overlay toggles.
class DocumentSection : public CollapsibleSection {
    Q_OBJECT
public:
    explicit DocumentSection(QWidget* parent = nullptr);
    void setCrosshairChecked(bool on);
    void setPageBoxesChecked(bool on);

signals:
    void crosshairToggled(bool on);
    void pageBoxesToggled(bool on);

private:
    QToolButton* m_crosshair = nullptr;
    QToolButton* m_pageBoxes = nullptr;
};

// Layers section: visibility / lock / name / type / printable, with bottom bar.
class LayersSection : public CollapsibleSection {
    Q_OBJECT
public:
    explicit LayersSection(QWidget* parent = nullptr);
    void setDocument(Document* doc);
    LayerId selectedLayer() const;
    void selectLayer(LayerId id);

signals:
    void layerVisibilityToggled(LayerId id, bool visible);
    void layerLockToggled(LayerId id, bool locked);
    void layerPrintableToggled(LayerId id, bool printable);
    void layerRenamed(LayerId id, const QString& name);
    void layerActivated(LayerId id);
    void addLayerRequested();
    void removeLayerRequested(LayerId id);

private:
    void rebuild();
    Document* m_doc = nullptr;
    QTableWidget* m_table = nullptr;
    QToolButton* m_deleteButton = nullptr;
    QVector<LayerId> m_ids;
    bool m_updating = false;
};

struct MarkEntry {
    ObjectId id = 0;
    QString kind;      // "cut" | "bearer"
    QString name;
    QString typeLabel;
};

// Marks section: dynamic mark list and its toolbar.
class MarksSection : public CollapsibleSection {
    Q_OBJECT
public:
    explicit MarksSection(QWidget* parent = nullptr);
    void refresh(const CutMarkManager& cuts, const BearerBarManager& bars);
    MarkEntry selectedMark() const;
    void selectMark(ObjectId id, const QString& kind);
    void clearSelection();

signals:
    void markSelected(ObjectId id, const QString& kind);
    void addCutMarkRequested();
    void addBearerBarRequested();
    void addDimensionsMarkRequested();
    void refreshRequested();

private:
    void rebuildAddMenu();
    QTableWidget* m_table = nullptr;
    QToolButton* m_addButton = nullptr;
    QVector<MarkEntry> m_entries;
    bool m_updating = false;
};

struct SeparationRow {
    QString key;
    QString name;
    QColor swatch;
    int index = 0;
    bool visible = true;
};

// Separations section: document profile + ink list.
class SeparationsSection : public CollapsibleSection {
    Q_OBJECT
public:
    explicit SeparationsSection(QWidget* parent = nullptr);
    void setProfile(const QString& profileName);
    void setSeparations(const QVector<SeparationRow>& rows);

signals:
    void separationVisibilityToggled(const QString& key, bool visible);

private:
    void rebuild();
    QLabel* m_profileLink = nullptr;
    QTableWidget* m_table = nullptr;
    QVector<SeparationRow> m_rows;
    bool m_updating = false;
};

// Quality Control section.
class QualityControlSection : public CollapsibleSection {
    Q_OBJECT
public:
    explicit QualityControlSection(QWidget* parent = nullptr);
    void setTotalAreaCoverage(int percent);

private:
    QLineEdit* m_limit = nullptr;
};

struct LayerColorRow {
    QString name;
    QColor swatch;
    int c = 0, m = 0, y = 0, k = 0;
    bool spot = false;
};

// Object Browser: object tree for the current document.
class ObjectBrowserSection : public CollapsibleSection {
    Q_OBJECT
public:
    explicit ObjectBrowserSection(ObjectType filterType = ObjectType::Path,
                                  bool showAll = true,
                                  QWidget* parent = nullptr);
    void setDocument(Document* doc);
    void setSelectedObjects(const std::vector<ObjectId>& ids);
    void setEmptyMessage(const QString& message);

signals:
    void objectSelected(ObjectId id, bool additive);

private:
    Document* m_doc = nullptr;
    ObjectType m_filter;
    bool m_showAll = true;
    QString m_emptyMessage;
    QTreeWidget* m_tree = nullptr;
    bool m_updating = false;
};

// Colors panel: document inks with CMYK components.
class ColorsSection : public CollapsibleSection {
    Q_OBJECT
public:
    explicit ColorsSection(QWidget* parent = nullptr);
    void setColors(const QVector<LayerColorRow>& rows);

private:
    QTableWidget* m_table = nullptr;
};

// Simple side panel with a header and a centered empty-state message.
class EmptySideSection : public CollapsibleSection {
public:
    EmptySideSection(const QString& title, const QString& message,
                     QWidget* parent = nullptr);
};

// Floating inspector for dynamic marks, matching the v24 Cut Mark inspector
// (Attach to + offset) captured with Ctrl+I.
class MarkInspector : public QFrame {
    Q_OBJECT
public:
    explicit MarkInspector(QWidget* parent = nullptr);
    void showCutMark(CutMarkManager& manager, ObjectId id);
    void showBearerBar(BearerBarManager& manager, ObjectId id);
    bool hasMark() const { return m_id != 0; }
    void clearMark();

signals:
    void paramsApplied();

private:
    void reload();
    void apply();

    CutMarkManager* m_cuts = nullptr;
    BearerBarManager* m_bars = nullptr;
    ObjectId m_id = 0;
    bool m_updating = false;
    QComboBox* m_reference = nullptr;
    QDoubleSpinBox* m_offset = nullptr;
};

// Left dock container: one active side panel at a time, with gray header.
class SideDock : public QWidget {
    Q_OBJECT
public:
    explicit SideDock(QWidget* parent = nullptr);
    void addPanel(const QString& key, const QString& title, QWidget* panel,
                  const QStringList& headerIcons = QStringList());
    void showPanel(const QString& key);
    void hidePanels();
    QString activeKey() const { return m_activeKey; }
    QWidget* panel(const QString& key) const;

private:
    void refreshHeaderButtons();

    QVBoxLayout* m_layout = nullptr;
    QWidget* m_headerHost = nullptr;
    QHBoxLayout* m_headerLayout = nullptr;
    QLabel* m_headerTitle = nullptr;
    QWidget* m_contentHost = nullptr;
    QVBoxLayout* m_contentLayout = nullptr;
    QHash<QString, QWidget*> m_panels;
    QHash<QString, QString> m_titles;
    QHash<QString, QStringList> m_icons;
    QVector<QToolButton*> m_headerButtons;
    QString m_activeKey;
};

} // namespace ArtPlus
