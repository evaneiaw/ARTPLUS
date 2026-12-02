#include "ArtProPanels.h"
#include "ArtProIcons.h"

#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QMenu>
#include <QToolButton>
#include <QTableWidget>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSignalBlocker>
#include <QAbstractItemView>
#include <QApplication>
#include <QFont>
#include <QLocale>
#include <QPainter>
#include <QStyle>
#include <algorithm>

namespace ArtPlus {

namespace {

QToolButton* makeFlatButton(const QString& iconName, const QString& tooltip,
                            QWidget* parent, const QSize& size = QSize(22, 22)) {    auto* b = new QToolButton(parent);
    b->setObjectName("PanelToolButton");
    b->setIcon(ArtProIcons::icon(iconName));
    b->setIconSize(QSize(16, 16));
    b->setFixedSize(size);
    b->setAutoRaise(true);
    b->setFocusPolicy(Qt::NoFocus);
    b->setToolTip(tooltip);
    return b;
}

QTableWidget* makeTable(const QStringList& headers, QWidget* parent) {
    auto* table = new QTableWidget(0, headers.size(), parent);
    table->setObjectName("PanelTable");
    table->setHorizontalHeaderLabels(headers);
    table->verticalHeader()->setVisible(false);
    table->verticalHeader()->setDefaultSectionSize(21);
    table->horizontalHeader()->setFixedHeight(23);
    table->horizontalHeader()->setStretchLastSection(false);
    table->horizontalHeader()->setHighlightSections(false);
    table->horizontalHeader()->setMinimumSectionSize(16);
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->verticalHeader()->setMinimumSectionSize(16);
    table->verticalHeader()->setSectionResizeMode(QHeaderView::Fixed);
    table->setShowGrid(false);
    table->setAlternatingRowColors(false);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setSelectionMode(QAbstractItemView::SingleSelection);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setFocusPolicy(Qt::NoFocus);
    table->setFrameShape(QFrame::NoFrame);
    table->setWordWrap(false);
    table->setIconSize(QSize(16, 16));
    return table;
}

QTableWidgetItem* centeredItem() {
    auto* item = new QTableWidgetItem();
    item->setTextAlignment(Qt::AlignCenter);
    return item;
}

} // namespace

// ------------------------------------------------------------- SectionHeader
SectionHeader::SectionHeader(const QString& title, QWidget* parent)
    : QWidget(parent) {
    setObjectName("SectionHeader");
    setAttribute(Qt::WA_StyledBackground, true);
    setAutoFillBackground(true);
    setFixedHeight(26);
    setCursor(Qt::PointingHandCursor);
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(4, 0, 4, 0);
    m_layout->setSpacing(2);

    m_arrow = new QToolButton(this);
    m_arrow->setObjectName("SectionArrow");
    m_arrow->setIcon(ArtProIcons::icon("arrowDown"));
    m_arrow->setIconSize(QSize(14, 14));
    m_arrow->setAutoRaise(true);
    m_arrow->setFixedSize(16, 20);
    m_arrow->setFocusPolicy(Qt::NoFocus);
    m_layout->addWidget(m_arrow, 0, Qt::AlignVCenter);

    m_title = new QLabel(title, this);
    m_title->setObjectName("SectionTitle");
    m_layout->addWidget(m_title, 0, Qt::AlignVCenter);
    m_layout->addStretch(1);

    connect(m_arrow, &QToolButton::clicked, this, [this]() {
        setCollapsed(!m_collapsed);
        emit toggled(m_collapsed);
    });
}

void SectionHeader::setTitle(const QString& title) {
    m_title->setText(title);
}

void SectionHeader::setCollapsed(bool collapsed) {
    m_collapsed = collapsed;
    m_arrow->setIcon(ArtProIcons::icon(collapsed ? "arrowRight" : "arrowDown"));
}

void SectionHeader::addHeaderButton(QToolButton* button) {
    m_layout->insertWidget(m_layout->count() - 1, button, 0, Qt::AlignVCenter);
}

void SectionHeader::addHeaderIcon(const QPixmap& pixmap) {
    auto* icon = new QLabel(this);
    icon->setObjectName("HeaderIcon");
    icon->setPixmap(pixmap);
    icon->setFixedSize(18, 18);
    icon->setAlignment(Qt::AlignCenter);
    m_layout->insertWidget(m_layout->count() - 1, icon, 0, Qt::AlignVCenter);
}

// ----------------------------------------------------------- CollapsibleSection
CollapsibleSection::CollapsibleSection(const QString& title, QWidget* parent)
    : QWidget(parent) {
    setObjectName("CollapsibleSection");
    m_outer = new QVBoxLayout(this);
    m_outer->setContentsMargins(0, 0, 0, 0);
    m_outer->setSpacing(0);

    m_header = new SectionHeader(title, this);
    m_outer->addWidget(m_header);

    m_body = new QWidget(this);
    m_body->setObjectName("SectionBody");
    m_outer->addWidget(m_body);
    m_body->setLayout(new QVBoxLayout());
    m_body->layout()->setContentsMargins(0, 0, 0, 0);
    m_body->layout()->setSpacing(0);

    connect(m_header, &SectionHeader::toggled, this, [this](bool collapsed) {
        m_body->setVisible(!collapsed);
    });
}

void CollapsibleSection::setBodyLayout(QLayout* layout) {
    if (m_body->layout()) {
        delete m_body->layout();
    }
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    m_body->setLayout(layout);
}

void CollapsibleSection::setCollapsed(bool collapsed) {
    m_header->setCollapsed(collapsed);
    m_body->setVisible(!collapsed);
}

// ------------------------------------------------------------- DocumentSection
DocumentSection::DocumentSection(QWidget* parent)
    : CollapsibleSection(QStringLiteral("Document"), parent) {
    auto* host = new QWidget(body());
    host->setObjectName("DocumentRows");
    auto* layout = new QVBoxLayout(host);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    auto makeRow = [&](const QString& label, bool checked) {
        auto* row = new QWidget(host);
        row->setObjectName("PanelRow");
        row->setFixedHeight(21);
        auto* h = new QHBoxLayout(row);
        h->setContentsMargins(0, 0, 6, 0);
        h->setSpacing(4);
        auto* eye = new QToolButton(row);
        eye->setObjectName("EyeButton");
        eye->setCheckable(true);
        eye->setChecked(checked);
        eye->setIcon(ArtProIcons::eye(checked));
        eye->setIconSize(QSize(16, 16));
        eye->setFixedSize(23, 21);
        eye->setAutoRaise(true);
        eye->setFocusPolicy(Qt::NoFocus);
        h->addWidget(eye);
        auto* text = new QLabel(label, row);
        text->setObjectName("PanelRowLabel");
        h->addWidget(text);
        h->addStretch(1);
        layout->addWidget(row);
        return eye;
    };

    m_crosshair = makeRow(QStringLiteral("Crosshair"), false);
    m_pageBoxes = makeRow(QStringLiteral("Page Boxes"), true);

    connect(m_crosshair, &QToolButton::toggled, this, [this](bool on) {
        m_crosshair->setIcon(ArtProIcons::eye(on));
        emit crosshairToggled(on);
    });
    connect(m_pageBoxes, &QToolButton::toggled, this, [this](bool on) {
        m_pageBoxes->setIcon(ArtProIcons::eye(on));
        emit pageBoxesToggled(on);
    });

    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

void DocumentSection::setCrosshairChecked(bool on) {
    QSignalBlocker b(m_crosshair);
    m_crosshair->setChecked(on);
    m_crosshair->setIcon(ArtProIcons::eye(on));
}

void DocumentSection::setPageBoxesChecked(bool on) {
    QSignalBlocker b(m_pageBoxes);
    m_pageBoxes->setChecked(on);
    m_pageBoxes->setIcon(ArtProIcons::eye(on));
}

// ---------------------------------------------------------------- LayersSection
LayersSection::LayersSection(QWidget* parent)
    : CollapsibleSection(QStringLiteral("Layers"), parent) {
    header()->addHeaderIcon(ArtProIcons::icon(QStringLiteral("layerStack")).pixmap(14, 14));
    header()->addHeaderIcon(ArtProIcons::icon(QStringLiteral("gear")).pixmap(13, 13));

    auto* host = new QWidget(body());
    host->setObjectName("LayersHost");
    auto* v = new QVBoxLayout(host);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);

    m_table = makeTable({"", "", "", "Name", "Type", ""}, host);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 23);
    m_table->setColumnWidth(1, 23);
    m_table->setColumnWidth(2, 22);
    m_table->setColumnWidth(4, 35);
    m_table->setColumnWidth(5, 22);
    v->addWidget(m_table);

    auto* bar = new QWidget(host);
    bar->setObjectName("PanelBottomBar");
    bar->setFixedHeight(23);
    auto* hb = new QHBoxLayout(bar);
    hb->setContentsMargins(0, 0, 2, 0);
    hb->setSpacing(0);
    hb->addStretch(1);

    auto* add = makeFlatButton("plus", QObject::tr("New layer"), bar);
    auto* del = makeFlatButton("minus", QObject::tr("Delete layer"), bar);
    m_deleteButton = del;
    auto* reorder = makeFlatButton("reorder", QObject::tr("Reorder layers"), bar);
    auto* gear = makeFlatButton("gear", QObject::tr("Layer options"), bar);
    del->setEnabled(false);
    reorder->setEnabled(false);
    gear->setEnabled(false);
    del->setToolTip(QObject::tr("Delete layer — requires layer command contract (C-02)"));
    reorder->setToolTip(QObject::tr("Reorder layers — requires layer command contract (C-02)"));
    gear->setToolTip(QObject::tr("Layer options — requires layer command contract (C-02)"));
    hb->addWidget(add);
    hb->addWidget(del);
    hb->addWidget(reorder);
    hb->addWidget(gear);
    v->addWidget(bar);

    connect(add, &QToolButton::clicked, this, &LayersSection::addLayerRequested);
    connect(del, &QToolButton::clicked, this, [this]() {
        if (auto id = selectedLayer()) emit removeLayerRequested(id);
    });

    connect(m_table, &QTableWidget::cellClicked, this, [this](int row, int col) {
        if (m_updating || row < 0 || row >= m_ids.size()) return;
        if (!m_doc) return;
        const LayerId id = m_ids[row];
        auto layer = m_doc->layer(id);
        if (!layer) return;
        if (col == 0) {
            layer->setVisible(!layer->visible());
            emit layerVisibilityToggled(id, layer->visible());
            rebuild();
        } else if (col == 1) {
            layer->setLocked(!layer->locked());
            emit layerLockToggled(id, layer->locked());
            rebuild();
        } else if (col == 5) {
            layer->setPrintable(!layer->printable());
            emit layerPrintableToggled(id, layer->printable());
            rebuild();
        } else {
            emit layerActivated(id);
        }
    });

    connect(m_table, &QTableWidget::itemChanged, this, [this](QTableWidgetItem* item) {
        if (m_updating || !item || item->column() != 3) return;
        if (!m_doc) return;
        const int row = item->row();
        if (row < 0 || row >= m_ids.size()) return;
        auto layer = m_doc->layer(m_ids[row]);
        if (!layer) return;
        const QString name = item->text().trimmed();
        if (name.isEmpty() || name == layer->name()) return;
        layer->setName(name);
        emit layerRenamed(m_ids[row], name);
    });

    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

void LayersSection::setDocument(Document* doc) {
    m_doc = doc;
    rebuild();
}

void LayersSection::rebuild() {
    if (!m_table) return;
    m_updating = true;
    m_table->clearContents();
    m_table->setRowCount(0);
    m_ids.clear();
    if (!m_doc) {
        m_updating = false;
        return;
    }
    const auto& order = m_doc->layerOrder();
    m_table->setRowCount(static_cast<int>(order.size()));
    m_table->setFixedHeight(m_table->horizontalHeader()->sizeHint().height()
                            + static_cast<int>(order.size()) * 21 + 6);
    if (m_deleteButton) m_deleteButton->setEnabled(order.size() > 1);
    for (int row = 0; row < static_cast<int>(order.size()); ++row) {
        const LayerId id = order[static_cast<size_t>(row)];
        m_ids.push_back(id);
        auto layer = m_doc->layer(id);
        if (!layer) continue;
        m_table->setRowHeight(row, 21);

        auto* eye = centeredItem();
        eye->setIcon(ArtProIcons::eye(layer->visible()));
        eye->setToolTip(QObject::tr("Toggle layer visibility"));
        m_table->setItem(row, 0, eye);

        auto* lock = centeredItem();
        lock->setIcon(ArtProIcons::lock(layer->locked()));
        lock->setToolTip(QObject::tr("Toggle layer lock"));
        m_table->setItem(row, 1, lock);

        auto* stack = centeredItem();
        stack->setIcon(ArtProIcons::icon("layerStack"));
        m_table->setItem(row, 2, stack);

        auto* name = new QTableWidgetItem(layer->name());
        name->setFlags(name->flags() | Qt::ItemIsEditable);
        if (!layer->locked() && order.size() > 1 && row == 0) {
            name->setToolTip(QObject::tr("Double-click to rename"));
        }
        m_table->setItem(row, 3, name);

        m_table->setItem(row, 4, new QTableWidgetItem(QString()));

        auto* print = centeredItem();
        print->setIcon(layer->printable() ? ArtProIcons::icon("checkboxOn")
                                          : ArtProIcons::icon("checkboxOff"));
        print->setToolTip(QObject::tr("Toggle printable"));
        m_table->setItem(row, 5, print);
    }
    m_updating = false;
}

LayerId LayersSection::selectedLayer() const {
    if (!m_table) return 0;
    const int row = m_table->currentRow();
    if (row < 0 || row >= m_ids.size()) return 0;
    return m_ids[row];
}

void LayersSection::selectLayer(LayerId id) {
    const int row = m_ids.indexOf(id);
    if (row >= 0 && m_table) m_table->selectRow(row);
}

// ----------------------------------------------------------------- MarksSection
MarksSection::MarksSection(QWidget* parent)
    : CollapsibleSection(QStringLiteral("Marks"), parent) {
    auto* host = new QWidget(body());
    host->setObjectName("MarksHost");
    auto* v = new QVBoxLayout(host);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);

    m_table = makeTable({"", "Name", "Type", ""}, host);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 22);
    m_table->setColumnWidth(2, 46);
    m_table->setColumnWidth(3, 22);
    v->addWidget(m_table);

    auto* bar = new QWidget(host);
    bar->setObjectName("PanelBottomBar");
    bar->setFixedHeight(23);
    auto* hb = new QHBoxLayout(bar);
    hb->setContentsMargins(0, 0, 2, 0);
    hb->setSpacing(0);

    auto* open = makeFlatButton("folderOpen", QObject::tr("Load mark set"), bar);
    auto* save = makeFlatButton("save", QObject::tr("Save mark set"), bar);
    auto* refresh = makeFlatButton("refresh", QObject::tr("Refresh marks"), bar);
    open->setEnabled(false);
    save->setEnabled(false);
    open->setToolTip(QObject::tr("Mark set load — requires markset contract"));
    save->setToolTip(QObject::tr("Mark set save — requires markset contract"));
    hb->addWidget(open);
    hb->addWidget(save);
    hb->addWidget(refresh);
    hb->addStretch(1);

    auto* registration = makeFlatButton("registration", QObject::tr("Registration mark"), bar);
    registration->setEnabled(false);
    registration->setToolTip(QObject::tr("Registration mark — no v24 evidence registered"));

    m_addButton = new QToolButton(bar);
    m_addButton->setObjectName("PanelToolButton");
    m_addButton->setIcon(ArtProIcons::icon("plus"));
    m_addButton->setIconSize(QSize(16, 16));
    m_addButton->setFixedSize(30, 22);
    m_addButton->setAutoRaise(true);
    m_addButton->setPopupMode(QToolButton::InstantPopup);
    m_addButton->setToolTip(QObject::tr("Add dynamic mark"));
    m_addButton->setMenu(new QMenu(m_addButton));

    auto* del = makeFlatButton("minus", QObject::tr("Delete mark"), bar);
    del->setEnabled(false);
    del->setToolTip(QObject::tr("Delete mark — requires mark removal contract"));
    auto* gear = makeFlatButton("gear", QObject::tr("Mark options"), bar);
    gear->setEnabled(false);

    hb->addWidget(registration);
    hb->addWidget(m_addButton);
    hb->addWidget(del);
    hb->addWidget(gear);

    v->addWidget(bar);

    rebuildAddMenu();

    connect(refresh, &QToolButton::clicked, this, &MarksSection::refreshRequested);
    connect(m_table, &QTableWidget::cellClicked, this, [this](int row, int) {
        if (m_updating || row < 0 || row >= m_entries.size()) return;
        emit markSelected(m_entries[row].id, m_entries[row].kind);
    });
    connect(m_table, &QTableWidget::cellDoubleClicked, this, [this](int row, int) {
        if (m_updating || row < 0 || row >= m_entries.size()) return;
        emit markSelected(m_entries[row].id, m_entries[row].kind);
    });

    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

void MarksSection::rebuildAddMenu() {
    QMenu* menu = m_addButton->menu();
    menu->clear();
    auto add = [&](const QString& text, const QString& iconName, bool enabled) -> QAction* {
        QAction* a = menu->addAction(ArtProIcons::icon(iconName), text);
        a->setEnabled(enabled);
        return a;
    };
    add(QObject::tr("Add Repeat for Grid Mark"), "repeatGrid", false)
        ->setToolTip(QObject::tr("Requires grid mark contract"));
    QAction* cut = add(QObject::tr("Add Cut Mark"), "cutMark", true);
    QAction* bearer = add(QObject::tr("Add Bearer Bar Mark"), "bearerBar", true);
    // F-020 / ADR-020 D7: liga o controle existente ao backend de cotas.
    QAction* dimensions = add(QObject::tr("Add Dimensions Mark"), "dimensions", true);
    add(QObject::tr("Add External File Mark"), "file", false);
    add(QObject::tr("Add Position Mark"), "position", false);
    add(QObject::tr("Add Input File Mark"), "inputFile", false);
    connect(cut, &QAction::triggered, this, &MarksSection::addCutMarkRequested);
    connect(bearer, &QAction::triggered, this, &MarksSection::addBearerBarRequested);
    connect(dimensions, &QAction::triggered, this, &MarksSection::addDimensionsMarkRequested);
}

void MarksSection::refresh(const CutMarkManager& cuts, const BearerBarManager& bars) {
    m_updating = true;
    m_entries.clear();
    for (const auto& c : cuts.cutMarks()) {
        MarkEntry e;
        e.id = c.objectId();
        e.kind = QStringLiteral("cut");
        e.name = c.displayName();
        e.typeLabel = QObject::tr("Cut Mark");
        m_entries.push_back(e);
    }
    for (const auto& b : bars.bearerBars()) {
        MarkEntry e;
        e.id = b.objectId();
        e.kind = QStringLiteral("bearer");
        e.name = b.displayName();
        e.typeLabel = QObject::tr("Bearer Bar");
        m_entries.push_back(e);
    }

    m_table->clearContents();
    m_table->setRowCount(m_entries.size());
    m_table->setFixedHeight(m_table->horizontalHeader()->sizeHint().height()
                            + m_entries.size() * 21 + 6);
    m_table->setVisible(!m_entries.isEmpty());
    for (int row = 0; row < m_entries.size(); ++row) {
        const MarkEntry& e = m_entries[row];
        m_table->setRowHeight(row, 21);
        auto* icon = centeredItem();
        icon->setIcon(ArtProIcons::icon(e.kind == "cut" ? "cutMark" : "bearerBar"));
        m_table->setItem(row, 0, icon);
        auto* name = new QTableWidgetItem(e.name);
        m_table->setItem(row, 1, name);
        auto* type = new QTableWidgetItem(e.typeLabel);
        m_table->setItem(row, 2, type);
        auto* lock = centeredItem();
        lock->setIcon(ArtProIcons::icon("lockOpen"));
        m_table->setItem(row, 3, lock);
    }
    m_updating = false;
}

MarkEntry MarksSection::selectedMark() const {
    MarkEntry empty;
    if (!m_table) return empty;
    const int row = m_table->currentRow();
    if (row < 0 || row >= m_entries.size()) return empty;
    return m_entries[row];
}

void MarksSection::selectMark(ObjectId id, const QString& kind) {
    for (int i = 0; i < m_entries.size(); ++i) {
        if (m_entries[i].id == id && m_entries[i].kind == kind) {
            m_table->selectRow(i);
            return;
        }
    }
}

void MarksSection::clearSelection() {
    if (m_table) m_table->clearSelection();
}

// -------------------------------------------------------------- SeparationsSection
SeparationsSection::SeparationsSection(QWidget* parent)
    : CollapsibleSection(QStringLiteral("Separations"), parent) {
    auto* host = new QWidget(body());
    host->setObjectName("SeparationsHost");
    auto* v = new QVBoxLayout(host);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);

    auto* profileRow = new QWidget(host);
    profileRow->setObjectName("ProfileRow");
    profileRow->setFixedHeight(22);
    auto* ph = new QHBoxLayout(profileRow);
    ph->setContentsMargins(3, 0, 4, 0);
    ph->setSpacing(3);
    auto* label = new QLabel(QObject::tr("Document Profile:"), profileRow);
    label->setObjectName("ProfileLabel");
    m_profileLink = new QLabel(profileRow);
    m_profileLink->setObjectName("ProfileLink");
    m_profileLink->setTextInteractionFlags(Qt::NoTextInteraction);
    m_profileLink->setToolTip(QObject::tr("Document ICC profile (read-only in this build)"));
    ph->addWidget(label);
    ph->addWidget(m_profileLink, 1);
    v->addWidget(profileRow);

    m_table = makeTable({"", "Name", "#", "Setup"}, host);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    m_table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 23);
    m_table->setColumnWidth(2, 20);
    m_table->setColumnWidth(3, 29);
    v->addWidget(m_table);

    auto* bar = new QWidget(host);
    bar->setObjectName("PanelBottomBar");
    bar->setFixedHeight(23);
    auto* hb = new QHBoxLayout(bar);
    hb->setContentsMargins(2, 0, 2, 0);
    hb->setSpacing(0);
    auto* lock = makeFlatButton("lockClosed", QObject::tr("Lock separations"), bar);
    lock->setEnabled(false);
    hb->addWidget(lock);
    hb->addStretch(1);
    auto* collapse = makeFlatButton("arrowRight", QObject::tr("Collapse separations"), bar);
    collapse->setEnabled(false);
    auto* add = makeFlatButton("plus", QObject::tr("New separation"), bar);
    add->setEnabled(false);
    auto* del = makeFlatButton("minus", QObject::tr("Delete separation"), bar);
    del->setEnabled(false);
    auto* gear = makeFlatButton("gear", QObject::tr("Separation options"), bar);
    gear->setEnabled(false);
    hb->addWidget(collapse);
    hb->addWidget(add);
    hb->addWidget(del);
    hb->addWidget(gear);
    v->addWidget(bar);

    connect(m_table, &QTableWidget::cellClicked, this, [this](int row, int col) {
        if (m_updating || col != 0 || row < 0 || row >= m_rows.size()) return;
        SeparationRow& r = m_rows[row];
        r.visible = !r.visible;
        rebuild();
        emit separationVisibilityToggled(r.key, r.visible);
    });

    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

void SeparationsSection::setProfile(const QString& profileName) {
    m_profileLink->setText(profileName.isEmpty() ? QObject::tr("(none)") : profileName);
}

void SeparationsSection::setSeparations(const QVector<SeparationRow>& rows) {
    m_rows = rows;
    rebuild();
}

void SeparationsSection::rebuild() {
    m_updating = true;
    m_table->clearContents();
    m_table->setRowCount(m_rows.size());
    m_table->setFixedHeight(m_table->horizontalHeader()->sizeHint().height()
                            + m_rows.size() * 20 + 8);
    m_table->setVisible(!m_rows.isEmpty());
    for (int row = 0; row < m_rows.size(); ++row) {
        const SeparationRow& r = m_rows[row];
        m_table->setRowHeight(row, 20);
        auto* eye = centeredItem();
        eye->setIcon(ArtProIcons::eye(r.visible));
        eye->setToolTip(QObject::tr("Toggle separation preview"));
        m_table->setItem(row, 0, eye);

        QPixmap sw(20, 18);
        sw.fill(Qt::transparent);
        {
            QPainter p(&sw);
            p.setRenderHint(QPainter::Antialiasing, true);
            p.setPen(QPen(QColor(60, 60, 60), 1));
            p.setBrush(r.swatch);
            p.drawRect(QRectF(0.5, 0.5, 19, 17));
        }
        auto* name = new QTableWidgetItem(QIcon(sw), r.name);
        m_table->setItem(row, 1, name);

        auto* idx = new QTableWidgetItem(QString::number(r.index));
        idx->setTextAlignment(Qt::AlignCenter);
        m_table->setItem(row, 2, idx);

        auto* setup = centeredItem();
        setup->setIcon(QIcon(ArtProIcons::setupBox(false)));
        setup->setToolTip(QObject::tr("Separation setup — requires document setup contract"));
        m_table->setItem(row, 3, setup);
    }
    m_updating = false;
}

// ------------------------------------------------------------- QualityControlSection
QualityControlSection::QualityControlSection(QWidget* parent)
    : CollapsibleSection(QStringLiteral("Quality Control"), parent) {
    auto* host = new QWidget(body());
    host->setObjectName("QualityHost");
    auto* v = new QVBoxLayout(host);
    v->setContentsMargins(3, 2, 3, 4);
    v->setSpacing(2);

    auto* combo = new QComboBox(host);
    combo->setObjectName("QCCombo");
    combo->addItem(QObject::tr("Total Area Coverage"));
    combo->setFixedHeight(21);
    combo->setEnabled(true);
    combo->setToolTip(QObject::tr("Total Area Coverage — computed from the document"));
    v->addWidget(combo);

    auto* limitRow = new QWidget(host);
    auto* lh = new QHBoxLayout(limitRow);
    lh->setContentsMargins(22, 0, 4, 0);
    lh->setSpacing(4);
    auto* label = new QLabel(QObject::tr("Limit:"), limitRow);
    label->setObjectName("QCLabel");
    m_limit = new QLineEdit(limitRow);
    m_limit->setObjectName("QCLimit");
    m_limit->setFixedHeight(20);
    m_limit->setFixedWidth(46);
    m_limit->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    m_limit->setReadOnly(true);
    m_limit->setToolTip(QObject::tr("Maximum total area coverage computed from the document"));
    lh->addWidget(label);
    lh->addWidget(m_limit);
    lh->addStretch(1);
    v->addWidget(limitRow);

    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

void QualityControlSection::setTotalAreaCoverage(int percent) {
    m_limit->setText(QString::number(percent) + "%");
}

// ------------------------------------------------------------- ObjectBrowserSection
ObjectBrowserSection::ObjectBrowserSection(ObjectType filterType, bool showAll,
                                           QWidget* parent)
    : CollapsibleSection(QStringLiteral("Object Browser"), parent),
      m_filter(filterType), m_showAll(showAll) {
    auto* host = new QWidget(body());
    host->setObjectName("ObjectBrowserHost");
    auto* v = new QVBoxLayout(host);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);
    m_tree = new QTreeWidget(host);
    m_tree->setObjectName("ObjectTree");
    m_tree->setColumnCount(2);
    m_tree->setHeaderHidden(true);
    m_tree->setRootIsDecorated(true);
    m_tree->setIndentation(14);
    m_tree->setFrameShape(QFrame::NoFrame);
    m_tree->setSelectionMode(QAbstractItemView::ExtendedSelection);
    m_tree->setFocusPolicy(Qt::NoFocus);
    m_tree->setIconSize(QSize(16, 16));
    v->addWidget(m_tree);

    connect(m_tree, &QTreeWidget::itemClicked, this, [this](QTreeWidgetItem* item, int) {
        if (m_updating || !item) return;
        bool ok = false;
        const quint32 id = item->data(0, Qt::UserRole).toUInt(&ok);
        if (ok && id != 0) {
            const bool additive = QApplication::keyboardModifiers() & (Qt::ShiftModifier | Qt::ControlModifier);
            emit objectSelected(id, additive);
        }
    });

    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

void ObjectBrowserSection::setDocument(Document* doc) {
    m_doc = doc;
    m_updating = true;
    m_tree->clear();
    if (!m_doc) {
        auto* placeholder = new QTreeWidgetItem(m_tree);
        placeholder->setText(0, m_emptyMessage.isEmpty() ? QObject::tr("No document") : m_emptyMessage);
        placeholder->setFlags(Qt::NoItemFlags);
        m_updating = false;
        return;
    }
    int count = 0;
    QHash<LayerId, QTreeWidgetItem*> layerItems;
    for (LayerId lid : m_doc->layerOrder()) {
        auto layer = m_doc->layer(lid);
        if (!layer) continue;
        auto* layerItem = new QTreeWidgetItem(m_tree);
        layerItem->setText(0, layer->name());
        layerItem->setIcon(0, ArtProIcons::icon("layerStack"));
        layerItem->setData(0, Qt::UserRole, 0);
        QFont lf = layerItem->font(0);
        lf.setBold(true);
        layerItem->setFont(0, lf);
        layerItems.insert(lid, layerItem);
    }
    QTreeWidgetItem* fallbackLayer = m_tree->topLevelItemCount() > 0
                                         ? m_tree->topLevelItem(0) : nullptr;
    for (const auto& [oid, obj] : m_doc->objects()) {
        if (!obj) continue;
        if (!m_showAll && obj->type() != m_filter) continue;
        QTreeWidgetItem* parent = layerItems.value(obj->layerId(), fallbackLayer);
        if (!parent) continue;
        QString name = obj->name();
        if (name.isEmpty()) {
            switch (obj->type()) {
                case ObjectType::Path: name = QObject::tr("Path"); break;
                case ObjectType::Text: name = QObject::tr("Text"); break;
                case ObjectType::Image: name = QObject::tr("Image"); break;
                case ObjectType::Group: name = QObject::tr("Group"); break;
                case ObjectType::ClippingMask: name = QObject::tr("Clipping Mask"); break;
                case ObjectType::OpacityMask: name = QObject::tr("Opacity Mask"); break;
            }
        }
        auto* item = new QTreeWidgetItem(parent);
        item->setText(0, name);
        item->setText(1, obj->type() == ObjectType::Image ? QObject::tr("Image") : QString());
        item->setData(0, Qt::UserRole, oid);
        switch (obj->type()) {
            case ObjectType::Image: item->setIcon(0, ArtProIcons::icon("images")); break;
            case ObjectType::Text: item->setIcon(0, ArtProIcons::icon("file")); break;
            default: item->setIcon(0, ArtProIcons::icon("selectTool")); break;
        }
        ++count;
    }
    // Drop empty layer nodes (but keep at least the tree root when there is art).
    for (int i = m_tree->topLevelItemCount() - 1; i >= 0; --i) {
        QTreeWidgetItem* item = m_tree->topLevelItem(i);
        if (item->childCount() == 0 && count > 0) {
            delete m_tree->takeTopLevelItem(i);
        }
    }
    if (count == 0) {
        auto* placeholder = new QTreeWidgetItem(m_tree);
        placeholder->setText(0, m_emptyMessage.isEmpty() ? QObject::tr("No objects") : m_emptyMessage);
        placeholder->setFlags(Qt::NoItemFlags);
    } else {
        m_tree->expandAll();
    }
    m_updating = false;
}

void ObjectBrowserSection::setSelectedObjects(const std::vector<ObjectId>& ids) {
    m_updating = true;
    for (int i = 0; i < m_tree->topLevelItemCount(); ++i) {
        QTreeWidgetItem* layerItem = m_tree->topLevelItem(i);
        for (int j = 0; j < layerItem->childCount(); ++j) {
            QTreeWidgetItem* item = layerItem->child(j);
            const quint32 id = item->data(0, Qt::UserRole).toUInt();
            item->setSelected(std::find(ids.begin(), ids.end(), id) != ids.end());
        }
    }
    m_updating = false;
}

void ObjectBrowserSection::setEmptyMessage(const QString& message) {
    m_emptyMessage = message;
}

// ---------------------------------------------------------------- ColorsSection
ColorsSection::ColorsSection(QWidget* parent)
    : CollapsibleSection(QStringLiteral("Colors"), parent) {
    auto* host = new QWidget(body());
    host->setObjectName("ColorsHost");
    auto* v = new QVBoxLayout(host);
    v->setContentsMargins(0, 0, 0, 0);
    v->setSpacing(0);
    m_table = makeTable({"", "", "C", "M", "Y", "K"}, host);
    m_table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    m_table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    for (int i = 2; i < 6; ++i)
        m_table->horizontalHeader()->setSectionResizeMode(i, QHeaderView::Fixed);
    m_table->setColumnWidth(0, 30);
    m_table->setColumnWidth(1, 22);
    for (int i = 2; i < 6; ++i) m_table->setColumnWidth(i, 24);
    m_table->horizontalHeaderItem(2)->setTextAlignment(Qt::AlignCenter);
    v->addWidget(m_table);
    v->addStretch(1);

    auto* bar = new QWidget(host);
    bar->setObjectName("PanelBottomBar");
    bar->setFixedHeight(23);
    auto* hb = new QHBoxLayout(bar);
    hb->setContentsMargins(2, 0, 2, 0);
    hb->setSpacing(0);
    hb->addStretch(1);
    auto* filter = makeFlatButton("checkboxOff", QObject::tr("Color filter"), bar);
    filter->setEnabled(false);
    auto* edit = makeFlatButton("gear", QObject::tr("Color options"), bar);
    edit->setEnabled(false);
    hb->addWidget(filter);
    hb->addWidget(edit);
    v->addWidget(bar);

    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

void ColorsSection::setColors(const QVector<LayerColorRow>& rows) {
    m_table->clearContents();
    m_table->setRowCount(rows.size());
    m_table->setFixedHeight(m_table->horizontalHeader()->sizeHint().height()
                            + rows.size() * 26 + 6);
    for (int row = 0; row < rows.size(); ++row) {
        const LayerColorRow& r = rows[row];
        m_table->setRowHeight(row, 26);
        QPixmap sw(24, 24);
        sw.fill(Qt::transparent);
        {
            QPainter p(&sw);
            p.setRenderHint(QPainter::Antialiasing, true);
            p.setPen(QPen(QColor(50, 50, 50), 1));
            p.setBrush(r.swatch);
            p.drawRect(QRectF(1.5, 1.5, 21, 21));
        }
        auto* swatch = centeredItem();
        swatch->setIcon(QIcon(sw));
        m_table->setItem(row, 0, swatch);
        auto* index = new QTableWidgetItem(QString::number(row + 1));
        index->setTextAlignment(Qt::AlignCenter);
        m_table->setItem(row, 1, index);
        auto* c = new QTableWidgetItem(r.spot ? QString() : QString::number(r.c));
        auto* m = new QTableWidgetItem(r.spot ? QString() : QString::number(r.m));
        auto* y = new QTableWidgetItem(r.spot ? QString() : QString::number(r.y));
        auto* k = new QTableWidgetItem(r.spot ? QString() : QString::number(r.k));
        for (auto* it : {c, m, y, k}) {
            it->setTextAlignment(Qt::AlignCenter);
            it->setToolTip(r.name);
        }
        c->setForeground(QColor(0, 120, 170));
        m->setForeground(QColor(180, 0, 100));
        y->setForeground(QColor(150, 130, 0));
        k->setForeground(QColor(40, 40, 40));
        m_table->setItem(row, 2, c);
        m_table->setItem(row, 3, m);
        m_table->setItem(row, 4, y);
        m_table->setItem(row, 5, k);
    }
}

// ------------------------------------------------------------- EmptySideSection
EmptySideSection::EmptySideSection(const QString& title, const QString& message,
                                   QWidget* parent)
    : CollapsibleSection(title, parent) {
    auto* host = new QWidget(body());
    host->setObjectName("EmptySideHost");
    auto* v = new QVBoxLayout(host);
    v->setContentsMargins(8, 20, 8, 8);
    auto* label = new QLabel(message, host);
    label->setObjectName("EmptyStateLabel");
    label->setAlignment(Qt::AlignHCenter | Qt::AlignTop);
    label->setWordWrap(true);
    v->addWidget(label);
    v->addStretch(1);
    auto* layoutHost = new QVBoxLayout();
    layoutHost->addWidget(host);
    setBodyLayout(layoutHost);
}

// ----------------------------------------------------------------------- SideDock
SideDock::SideDock(QWidget* parent) : QWidget(parent) {
    setObjectName("SideDock");
    m_layout = new QVBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);

    m_headerHost = new QWidget(this);
    m_headerHost->setObjectName("SectionHeader");
    m_headerHost->setAttribute(Qt::WA_StyledBackground, true);
    m_headerHost->setAutoFillBackground(true);
    m_headerHost->setFixedHeight(26);
    m_headerLayout = new QHBoxLayout(m_headerHost);
    m_headerLayout->setContentsMargins(8, 0, 3, 0);
    m_headerLayout->setSpacing(1);
    m_headerTitle = new QLabel(m_headerHost);
    m_headerTitle->setObjectName("SectionTitle");
    m_headerLayout->addWidget(m_headerTitle);
    m_headerLayout->addStretch(1);
    m_layout->addWidget(m_headerHost);

    m_contentHost = new QWidget(this);
    m_contentHost->setObjectName("SideDockContent");
    m_contentLayout = new QVBoxLayout(m_contentHost);
    m_contentLayout->setContentsMargins(0, 0, 0, 0);
    m_contentLayout->setSpacing(0);
    m_contentLayout->addStretch(1);
    m_layout->addWidget(m_contentHost, 1);
}

void SideDock::addPanel(const QString& key, const QString& title, QWidget* panel,
                        const QStringList& headerIcons) {
    if (!panel) return;
    // Inside the side dock the dock's own gray header replaces the section header.
    if (auto* section = dynamic_cast<CollapsibleSection*>(panel)) {
        section->header()->hide();
    }
    m_panels.insert(key, panel);
    m_titles.insert(key, title);
    m_icons.insert(key, headerIcons);
    panel->setParent(m_contentHost);
    panel->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Maximum);
    m_contentLayout->insertWidget(m_contentLayout->count() - 1, panel, 0, Qt::AlignTop);
    panel->hide();
}

void SideDock::refreshHeaderButtons() {
    for (QToolButton* b : m_headerButtons) {
        m_headerLayout->removeWidget(b);
        b->deleteLater();
    }
    m_headerButtons.clear();
    const QStringList icons = m_icons.value(m_activeKey);
    for (const QString& name : icons) {
        auto* b = makeFlatButton(name, QString(), m_headerHost, QSize(20, 20));
        b->setIconSize(QSize(14, 14));
        b->setEnabled(false);
        m_headerLayout->addWidget(b);
        m_headerButtons.push_back(b);
    }
}

void SideDock::showPanel(const QString& key) {
    if (!m_panels.contains(key)) return;
    if (m_activeKey == key) {
        hidePanels();
        return;
    }
    for (auto* p : m_panels) p->hide();
    m_activeKey = key;
    m_panels.value(key)->show();
    m_headerTitle->setText(m_titles.value(key));
    refreshHeaderButtons();
    show();
}

void SideDock::hidePanels() {
    for (auto* p : m_panels) p->hide();
    m_activeKey.clear();
    hide();
}

QWidget* SideDock::panel(const QString& key) const {
    return m_panels.value(key, nullptr);
}

// -------------------------------------------------------------- MarkInspector
MarkInspector::MarkInspector(QWidget* parent) : QFrame(parent) {
    setObjectName(QStringLiteral("MarkInspector"));
    setFrameShape(QFrame::StyledPanel);
    setFixedWidth(240);
    setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 6, 6, 6);
    layout->setSpacing(4);

    auto* attachRow = new QHBoxLayout();
    attachRow->setSpacing(4);
    auto* attachLabel = new QLabel(tr("Attach to:"), this);
    attachRow->addWidget(attachLabel);
    m_reference = new QComboBox(this);
    m_reference->setObjectName(QStringLiteral("MarkReferenceCombo"));
    m_reference->addItems({tr("Media Box"), tr("Crop Box"), tr("Bleed Box"),
                           tr("Trim Box"), tr("Art Box")});
    m_reference->setCurrentIndex(3);
    m_reference->setFixedHeight(20);
    m_reference->setFixedWidth(112);
    attachRow->addWidget(m_reference);
    attachRow->addStretch(1);
    layout->addLayout(attachRow);

    auto* offsetRow = new QHBoxLayout();
    offsetRow->setSpacing(3);
    auto* offsetIcon = new QLabel(this);
    offsetIcon->setPixmap(ArtProIcons::icon(QStringLiteral("position")).pixmap(14, 14));
    offsetRow->addWidget(offsetIcon);
    m_offset = new QDoubleSpinBox(this);
    m_offset->setObjectName(QStringLiteral("MarkOffsetSpin"));
    m_offset->setDecimals(2);
    m_offset->setRange(-10000.0, 10000.0);
    m_offset->setSuffix(QStringLiteral(" mm"));
    m_offset->setLocale(QLocale());
    m_offset->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_offset->setFixedHeight(20);
    m_offset->setFixedWidth(96);
    offsetRow->addWidget(m_offset);
    auto* fx = new QToolButton(this);
    fx->setObjectName(QStringLiteral("PanelToolButton"));
    fx->setText(QStringLiteral("fx"));
    fx->setFixedSize(22, 20);
    fx->setEnabled(false);
    fx->setToolTip(tr("Formula offset requires the expression contract"));
    offsetRow->addWidget(fx);
    offsetRow->addStretch(1);
    layout->addLayout(offsetRow);

    connect(m_reference, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this](int) { if (!m_updating) apply(); });
    connect(m_offset, &QDoubleSpinBox::editingFinished,
            this, [this]() { if (!m_updating) apply(); });
    hide();
}

void MarkInspector::showCutMark(CutMarkManager& manager, ObjectId id) {
    m_cuts = &manager;
    m_bars = nullptr;
    m_id = id;
    reload();
    show();
    raise();
}

void MarkInspector::showBearerBar(BearerBarManager& manager, ObjectId id) {
    m_bars = &manager;
    m_cuts = nullptr;
    m_id = id;
    reload();
    show();
    raise();
}

void MarkInspector::clearMark() {
    m_cuts = nullptr;
    m_bars = nullptr;
    m_id = 0;
    hide();
}

void MarkInspector::reload() {
    if (m_id == 0) return;
    m_updating = true;
    if (m_cuts) {
        if (const CutMark* mark = m_cuts->find(m_id)) {
            m_reference->setCurrentIndex(static_cast<int>(mark->params().referenceBox));
            m_offset->setValue(mark->params().offsetMm);
        }
    } else if (m_bars) {
        if (const BearerBar* bar = m_bars->find(m_id)) {
            m_reference->setCurrentIndex(static_cast<int>(bar->params().referenceBox));
            m_offset->setValue(bar->params().offsetMm);
        }
    }
    m_updating = false;
}

void MarkInspector::apply() {
    if (m_id == 0) return;
    const int referenceIndex = m_reference->currentIndex();
    const double offset = m_offset->value();
    bool ok = false;
    if (m_cuts) {
        if (CutMark* mark = m_cuts->find(m_id)) {
            CutMarkParams params = mark->params();
            params.referenceBox = static_cast<PageBoxType>(referenceIndex);
            params.offsetMm = offset;
            ok = m_cuts->setParams(m_id, params);
        }
    } else if (m_bars) {
        if (BearerBar* bar = m_bars->find(m_id)) {
            BearerBarParams params = bar->params();
            params.referenceBox = static_cast<PageBoxType>(referenceIndex);
            params.offsetMm = offset;
            ok = m_bars->setParams(m_id, params);
        }
    }
    reload();
    if (ok) emit paramsApplied();
}

} // namespace ArtPlus
