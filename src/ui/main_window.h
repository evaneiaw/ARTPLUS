#pragma once

#include "../document/document_model.h"
#include "../document/undo.h"
// F-005 R3 / ADR-014: instância única do dispatcher de abertura (MIME → handler).
#include "../document/file_dispatcher.h"
#include "../prepress/cut_mark.h"
#include "../prepress/bearer_bar.h"
#include "../prepress/barcode.h"
// F-020 / ADR-020 D2: dono das cotas do documento aberto.
#include "../prepress/dimensions.h"
// F-023 / ADR-023 D7: dono da arte colocada do documento aberto.
#include "../prepress/placed_art.h"
#include "../prepress/trapping_flag.h"
#include "panels/LayersPanel.h"
#include "panels/ObjectsPanel.h"
#include "panels/DynamicMarksPanel.h"
#include "panels/InspectorPanel.h"
#include "artpro/ArtProPanels.h"
#include "dialogs/ArtProDialogs.h"

#include <QMainWindow>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QToolBar>
#include <QStatusBar>
#include <QListWidget>
#include <QDockWidget>
#include <QTreeWidget>
#include <QMenuBar>
#include <QComboBox>
#include <QCheckBox>
#include <QTabBar>
#include <QSet>
#include <QHash>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QInputDialog>
#include <QFileDialog>
#include <QLineEdit>
#include <QListWidgetItem>
#include <QFormLayout>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QColorDialog>
#include <QLabel>
#include <memory>
#include <vector>
#include <unordered_map>
#include <functional>

namespace ArtPlus {

// ---------------------------------------------------------------- scene
class ArtPlusScene : public QGraphicsScene {
    Q_OBJECT
public:
    explicit ArtPlusScene(QObject* parent = nullptr) : QGraphicsScene(parent) {}
    void setDocument(Document* doc);
    Document* document() const { return m_doc; }
    void setUndoStack(UndoStack* stack) { m_undoStack = stack; }
    void refresh();
    bool hasItems() const { return !QGraphicsScene::items().isEmpty(); }
    void setCurrentPage(PageId id);
    PageId currentPage() const { return m_currentPage; }
    void setHiddenSeparations(const QSet<QString>& keys) { m_hiddenSeparations = keys; refresh(); }
    void setCutMarkPathIds(const QSet<ObjectId>& ids) { m_cutMarkPathIds = ids; }
    void setSelectionColor(const QColor& color);

    // Selection helpers
    std::vector<ObjectId> selectedObjectIds() const;
    void setSelectionIds(const std::vector<ObjectId>& ids);
    void deleteSelected();

signals:
    void selectionChangedObjects(const std::vector<ObjectId>& ids);
    void documentModified();

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseMoveEvent(QGraphicsSceneMouseEvent* event) override;
    void mouseReleaseEvent(QGraphicsSceneMouseEvent* event) override;

private:
    Document* m_doc = nullptr;
    PageId m_currentPage = 0;
    UndoStack* m_undoStack = nullptr;
    bool m_dragging = false;
    QPointF m_dragStart;
    bool m_rubberBand = false;
    QRectF m_rubberBandRect;
    bool m_additive = false;
    std::unordered_map<ObjectId, QTransform> m_dragStartTransforms;
    QSet<QString> m_hiddenSeparations;
    QSet<ObjectId> m_cutMarkPathIds;

    std::vector<ObjectId> hitTest(const QPointF& scenePos) const;
    void selectIds(const std::vector<ObjectId>& ids, bool additive);
};

// ---------------------------------------------------------------- view
class ArtPlusView : public QGraphicsView {
    Q_OBJECT
public:
    explicit ArtPlusView(QGraphicsScene* scene, QWidget* parent = nullptr);
    void setTool(int tool); // 0 = select, 1 = hand, 2 = zoom
    int tool() const { return m_tool; }

    // ArtPro+ canvas overlays (media box chip, page box guides, crosshair).
    void setPageOverlay(const QRectF& mediaBox, const QRectF& activeBox, const QString& activeBoxName);
    void setCrosshairVisible(bool on);
    void setPageBoxesVisible(bool on);
    void setMediaBoxChip(const QString& text);

signals:
    void zoomChanged(double factor);
    void deleteRequested();

protected:
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void wheelEvent(QWheelEvent* event) override;
    void drawForeground(QPainter* painter, const QRectF& rect) override;

private:
    int m_tool = 0;
    bool m_panning = false;
    QPoint m_panStart;
    QPoint m_panStartScroll;
    QRectF m_pageMediaBox;
    QRectF m_pageActiveBox;
    QString m_pageBoxName;
    QString m_mediaChipText;
    bool m_crosshair = false;
    bool m_pageBoxes = true;
    void zoomAt(const QPoint& pos, double factor);
};

// ------------------------------------------------------------ main window

// Action structures for Module 17/18
struct Action {
    enum class Type {
        StepRepeat,
        Imposition,
        Marks,
        CutCreaseLines,
        Unknown
    } type;

    // Step & Repeat parameters
    int copiesX = 1;
    int copiesY = 1;
    qreal spacingX = 0.0;
    qreal spacingY = 0.0;
    qreal angle = 0.0;

    // Imposition parameters
    int impositionType = 0; // 0=None, 1=Half, 2=Quarter

    // Marks parameters
    int marksType = 0; // 0=None, 1=Crop, 2=Registration, 3=Crease

    // Cut/Crease Lines parameters
    int cutType = 0; // 0=None, 1=Cut, 2=Crease, 3=Art/Knife Separation

    // Data for serialization
    QString description;

    QJsonDocument toJson() const;
    static Action fromJson(const QJsonDocument& doc);
};

struct ActionList {
    QString name;
    QDateTime timestamp;
    QVector<Action> actions;

    QJsonDocument toJson() const;
    static ActionList fromJson(const QJsonDocument& doc);
};

class ArtPlusMainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit ArtPlusMainWindow(QWidget* parent = nullptr);
    ~ArtPlusMainWindow() override = default;
    // Opens `path` into the current document. On failure returns false, fills `errorOut`
    // (when provided) with the available reason, and leaves the previous document intact.
    bool openPdfPath(const QString& path, QString* errorOut = nullptr);
    void viewPage(int index); // 0-based; triggers onPageChanged via the combo

private slots:
    // File operations
    void openPdf();
    void openArtPlus();
    void saveArtPlus();
    void saveArtPlusAs();
    void exportPdf();
    void newDocument();
    void closeDocument();

    // View operations
    void zoomIn();
    void zoomOut();
    void zoomFit();
    // F-005 R9 / CAP-20261121-01 passo 12: abre/fecha painel → recalcula zoom e título.
    void relayoutViewport();

    // Tool selection
    void selectTool();
    void handTool();
    void zoomTool();

    // Selection operations
    void selectAll();
    void deselectAll();
    void selectInverse();
    void selectNextObject();
    void selectPreviousObject();
    void deleteSelected();

    // Undo/Redo
    void undoAction();
    void redoAction();

    // Production operations (Module 14-16)
    void stepRepeat();
    void imposition();
    void marks();
    void cutLines();
    void notImplemented();
    // F-001: `Marks > Add Cut Mark` — cria a marca dinâmica sem diálogo modal.
    void addCutMark();
    // F-003: `Marks > Add Bearer Bar Mark` — cria a marca dinâmica sem diálogo modal.
    void addBearerBar();
    // F-019 / ADR-019 D7: `Prepress > Add Barcode` e botão `Barcode` da toolbar.
    void addBarcode();
    // F-020 / ADR-020 D7: `Prepress > Add Dimensions` (Ctrl+Shift+L).
    void addDimensions();
    // F-020 / ADR-020 D7: `Marks > + > Add Dimensions Mark`.
    void addDimensionsMark();
    // F-023 / ADR-023 D7: `File > Place File...` — coloca uma página de PDF
    // como arte colocada (lógica; sem diálogo novo).
    void placeFile();
    // F-010: checkbox "Trapping" da toolbar / `Prepress > Trapping...` — alterna a flag do documento.
    void toggleTrapping();
    // F-014 R1g: reflete TrappingManager::trappingStateChanged nos controles existentes.
    void onTrappingStateChanged(bool trapped);
    // F-004: `Marks > Selection Mark` / Ctrl+Shift+S — ativa seleção com handles no objeto corrente.
    // F-004 foi removido do código (F-004 fora do escopo v24)

    // Action Lists (Module 17)
    void actionLists();
    void executeAction(const Action& action);
    void batchProcessing();

    // Scripts & Extensibility (Module 18)
    void presets();
    void scripting();

    // Reports, Performance, Recovery (Module 19/20)
    void reports();
    void performance();
    void recovery();

    // Document state
    void onSelectionChanged(const std::vector<ObjectId>& ids);
    void updateModifiedIndicator();
    void onPageChanged(int index);

    // Inspector panel edits (dynamic marks F-001/F-003)
    void onInspectorPropertyChanged(const QString& propertyName, const QString& value);

    // Layer panel handlers
    void onLayerVisibilityToggled(LayerId layerId, bool visible);
    void onLayerLockToggled(LayerId layerId, bool locked);
    void onLayerPrintableToggled(LayerId layerId, bool printable);
    void onLayerRenamed(LayerId layerId, const QString& name);
    void onAddLayerRequested();
    void onRemoveLayerRequested(LayerId layerId);

    // ArtPro+ panel handlers
    void onMarkSelected(ObjectId id, const QString& kind);
    void onSeparationVisibilityToggled(const QString& key, bool visible);
    void onCrosshairToggled(bool on);
    void onPageBoxesToggled(bool on);
    void onObjectBrowserSelected(ObjectId id, bool additive);
    void onBoxComboChanged(int index);
    void onZoomComboChanged();
    void onViewTabsChanged(int index);
    void closeMarkTab(int index);

    // Dialog / document commands
    void openOptions();
    void openPageBoxesSetup();
    void openDocumentSetup();
    void printDocument();
    void showAbout();
    void showMarkInspector();
    void applyUiSettings();

    // Toolbar contextual state
    void updateToolbarContext();

private:
    // ── UI Skeleton helpers ──────────────────────────────────────────────
    void refreshDynamicMarksDock();    // repopula lista de marcas dinâmicas
    void refreshInspector();           // sincroniza Inspector com documento
    void setupArtProToolbar();
    void refreshArtProPanels();
    void refreshSeparationsAndColors();
    void refreshLeftPanels();
    void updatePageOverlay();
    void updateCutMarkVisuals();
    void updateArtProTitle();
    void syncZoomUi();
    void addMarkTab(const MarkEntry& entry);
    void removeMarkTab(ObjectId id, const QString& kind);
    QString separationKey(const Color& color) const;
    QAction* addDisabledAction(QMenu* menu, const QString& text,
                               const QKeySequence& shortcut = QKeySequence());
    QAction* addMenuAction(QMenu* menu, const QString& text, const QString& objectName,
                           const QKeySequence& shortcut, bool enabled,
                           const std::function<void()>& handler);

    // F-005 R9: a UI reescrita usa painéis (não QDockWidget); a troca de
    // visibilidade da área lateral é observada aqui, equivalente a
    // `QDockWidget::visibilityChanged`/`topLevelChanged` na versão anterior.
    bool eventFilter(QObject* watched, QEvent* event) override;

private:
    ArtPlusScene* m_scene = nullptr;
    ArtPlusView* m_view = nullptr;
    Document m_document;
    QString m_originalPdfPath;
    // F-005 R2/R3: o dispatcher pertence à janela; handlers registrados uma vez
    // na inicialização (nunca dentro de openPdfPath).
    FileDispatcher m_dispatcher;
    QStatusBar* m_statusBar = nullptr;
    UndoStack m_history;
    // F-001 / ADR-001 D6: dono das Cut Marks dinâmicas do documento aberto.
    CutMarkManager m_cutMarkManager{m_document};
    // F-003 / ADR-002 D5: dono das Bearer Bars dinâmicas do documento aberto.
    BearerBarManager m_bearerBarManager{m_document};
    // F-019 / ADR-019 D8: dono dos barcodes do documento aberto.
    BarcodeManager m_barcodeManager{m_document};
    // F-020 / ADR-020 D7: dono das cotas do documento aberto.
    DimensionManager m_dimensionManager{m_document};
    // F-023 / ADR-023 D7: dono da arte colocada do documento aberto.
    PlacedArtManager m_placedArtManager{m_document};
    // F-010 / ADR-015 D3: dono do flag de trapping do documento aberto.
    TrappingManager m_trappingManager{m_document};

    // ── UI Skeleton members ──────────────────────────────────────────────
    // Panel components (ownership: MainWindow creates, panels are children)
    LayersPanel* m_layersPanel = nullptr;
    ObjectsPanel* m_objectsPanel = nullptr;
    DynamicMarksPanel* m_dynamicMarksPanel = nullptr;
    InspectorPanel* m_inspectorPanel = nullptr;

    // Dock wrappers (keep existing pointers for dock management, panels are children)
    QDockWidget* m_layersDock = nullptr;
    QDockWidget* m_objectsDock = nullptr;
    QDockWidget* m_dynamicMarksDock = nullptr;
    QDockWidget* m_inspectorDock = nullptr;

    // Toolbar placeholders (futuras marcas visuais)
    QAction* m_regMarkAct   = nullptr;
    QAction* m_colorBarAct  = nullptr;
    // F-010: ações existentes do controle "Trapping" (toolbar e menu Prepress).
    QAction* m_trappingToolbarAct = nullptr;
    QAction* m_trappingMenuAct    = nullptr;
    QAction* m_gradStripAct = nullptr;
    QAction* m_undoAct = nullptr;
    QAction* m_redoAct = nullptr;
    QAction* m_selectAllAct = nullptr;
    QAction* m_deselectAllAct = nullptr;
    QAction* m_deleteAct = nullptr;
    QAction* m_stepRepeatAct = nullptr;
    QAction* m_impositionAct = nullptr;
    QAction* m_selectAct     = nullptr;
    QAction* m_handToolAct   = nullptr;
    QAction* m_zoomToolAct   = nullptr;
    QComboBox* m_pageCombo = nullptr;
    std::vector<PageId> m_pageIds;

    // ── ArtPro+ v24 chrome ───────────────────────────────────────────────
    QToolBar* m_artproToolbar = nullptr;
    SideDock* m_sideDock = nullptr;
    QWidget* m_rightSidebar = nullptr;
    QWidget* m_canvasColumn = nullptr;
    QWidget* m_tabStrip = nullptr;
    QTabBar* m_viewTabs = nullptr;
    QWidget* m_contextBar = nullptr;
    QComboBox* m_viewModeCombo = nullptr;
    QComboBox* m_zoomCombo = nullptr;
    QComboBox* m_registrationCombo = nullptr;
    QComboBox* m_boxCombo = nullptr;
    QCheckBox* m_expandCheck = nullptr;
    QComboBox* m_tagsCombo = nullptr;
    QComboBox* m_previewCombo = nullptr;

    DocumentSection* m_documentSection = nullptr;
    LayersSection* m_layersSection = nullptr;
    MarksSection* m_marksSection = nullptr;
    SeparationsSection* m_separationsSection = nullptr;
    QualityControlSection* m_qualitySection = nullptr;
    ObjectBrowserSection* m_objectBrowserSection = nullptr;
    ColorsSection* m_colorsSection = nullptr;
    ObjectBrowserSection* m_imagesSection = nullptr;
    EmptySideSection* m_placedArtSection = nullptr;
    EmptySideSection* m_messagesSection = nullptr;
    EmptySideSection* m_actionListsSection = nullptr;
    EmptySideSection* m_shareSection = nullptr;

    QHash<QString, QAction*> m_sidePanelToggles;
    QSet<QString> m_hiddenSeparations;
    QVector<MarkEntry> m_openMarkTabs;
    QVector<QAction*> m_documentActions;
    QVector<QAction*> m_selectionActions;
    QMenu* m_recentMenu = nullptr;
    QMenu* m_windowMenu = nullptr;
    QMenu* m_fileMenu = nullptr;
    QMenu* m_editMenu = nullptr;
    QAction* m_hidePageBoxesAct = nullptr;
    QAction* m_hideCrosshairAct = nullptr;
    QAction* m_outlineAct = nullptr;
    MarkInspector* m_markInspector = nullptr;
    QAction* m_openInspectorAct = nullptr;

    // Action Lists recording state
    QVector<Action> m_recordedActions;

    // ── Member object names (for QSS targeting) ──────────────────────────
    QString m_windowTitle;
    QString m_toolbarName;
    QString m_layersDockTitle;
    QString m_objectsDockTitle;
    QString m_dynamicMarksDockTitle;
    QString m_inspectorDockTitle;
    QString m_statusBarInfo;

    // Status bar permanent widgets
    QLabel* m_statusPageInfo = nullptr;
    QLabel* m_statusZoomInfo = nullptr;
    QLabel* m_statusSelectionInfo = nullptr;
    QLabel* m_statusModifiedInfo = nullptr;

    void setupUi();
    void setupMenusAndToolbars();
    void updatePageCombo();
    void rebuildScene();
    void updateDocumentInfo();
    void updateStatusBar();
};

} // namespace ArtPlus
