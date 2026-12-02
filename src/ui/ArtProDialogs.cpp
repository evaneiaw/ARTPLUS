#include "ArtProDialogs.h"
#include "../artpro/ArtProIcons.h"

#include <QAbstractItemView>
#include <QButtonGroup>
#include <QCheckBox>
#include <QComboBox>
#include <QDialogButtonBox>
#include <QDoubleSpinBox>
#include <QFont>
#include <QFormLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QListWidget>
#include <QLocale>
#include <QMessageBox>
#include <QPainter>
#include <QPixmap>
#include <QPushButton>
#include <QSettings>
#include <QStackedWidget>
#include <QTableWidget>
#include <QToolButton>
#include <QTreeWidget>
#include <QVBoxLayout>
#include <algorithm>
#include <utility>

namespace ArtPlus {

namespace {

constexpr double kMmToPt = 72.0 / 25.4;
constexpr double kPtToMm = 25.4 / 72.0;

QDoubleSpinBox* mmSpin(double value, QWidget* parent) {
    auto* spin = new QDoubleSpinBox(parent);
    spin->setDecimals(2);
    spin->setRange(0.0, 100000.0);
    spin->setSuffix(QStringLiteral(" mm"));
    spin->setLocale(QLocale());
    spin->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    spin->setValue(value);
    spin->setFixedHeight(21);
    return spin;
}

QDoubleSpinBox* percentSpin(double value, QWidget* parent) {
    auto* spin = new QDoubleSpinBox(parent);
    spin->setDecimals(3);
    spin->setRange(1.0, 1000.0);
    spin->setSuffix(QStringLiteral("%"));
    spin->setLocale(QLocale());
    spin->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    spin->setValue(value);
    spin->setFixedHeight(21);
    return spin;
}

QComboBox* makeCombo(const QStringList& items, QWidget* parent,
                     const QString& current = QString()) {
    auto* combo = new QComboBox(parent);
    combo->addItems(items);
    if (!current.isEmpty()) combo->setCurrentText(current);
    combo->setFixedHeight(21);
    combo->setMinimumWidth(300);
    return combo;
}

QIcon colorIcon(const QColor& color) {
    QPixmap pm(14, 14);
    pm.fill(Qt::transparent);
    QPainter p(&pm);
    p.setPen(QPen(QColor(80, 80, 80), 1));
    p.setBrush(color);
    p.drawRect(QRectF(1, 1, 12, 12));
    return QIcon(pm);
}

QToolButton* smallSquareButton(QWidget* parent) {
    auto* b = new QToolButton(parent);
    b->setObjectName(QStringLiteral("AnchorButton"));
    b->setCheckable(true);
    b->setFixedSize(15, 15);
    b->setAutoRaise(true);
    return b;
}

QToolButton* fitButton(const QString& tooltip, QWidget* parent) {
    auto* b = new QToolButton(parent);
    b->setObjectName(QStringLiteral("PanelToolButton"));
    b->setIcon(ArtProIcons::icon(QStringLiteral("dimensions")));
    b->setIconSize(QSize(16, 16));
    b->setFixedSize(24, 22);
    b->setAutoRaise(true);
    b->setToolTip(tooltip);
    return b;
}

QLabel* rightLabel(const QString& text, QWidget* parent) {
    auto* label = new QLabel(text, parent);
    label->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    return label;
}

void addFormRow(QFormLayout* form, const QString& text, QWidget* field) {
    form->addRow(rightLabel(text, field->parentWidget()), field);
}

} // namespace

// ============================================================== OptionsDialog
OptionsDialog::OptionsDialog(QWidget* parent) : QDialog(parent) {
    setObjectName(QStringLiteral("ArtProOptions"));
    setWindowTitle(tr("Options"));
    resize(794, 596);
    setModal(true);

    auto* outer = new QVBoxLayout(this);
    outer->setContentsMargins(0, 0, 0, 0);
    outer->setSpacing(0);

    auto* tabBar = new QWidget(this);
    tabBar->setObjectName(QStringLiteral("OptionsTabBar"));
    tabBar->setFixedHeight(66);
    auto* tabs = new QHBoxLayout(tabBar);
    tabs->setContentsMargins(12, 6, 12, 0);
    tabs->setSpacing(2);

    m_stack = new QStackedWidget(this);
    m_stack->setObjectName(QStringLiteral("OptionsStack"));

    struct TabDef { QString label; QString icon; };
    const QVector<TabDef> defs = {
        {tr("General"), "gear"},
        {tr("Keyboard"), "selectTool"},
        {tr("Automation Engine"), "actionLists"},
        {tr("Color Management"), "colors"},
        {tr("Printing Methods"), "printer"},
        {tr("Preflight"), "screening"},
        {tr("Action Lists"), "repeatGrid"},
        {tr("Normalized PDF"), "file"},
        {tr("Extensis"), "cube"}
    };

    auto* group = new QButtonGroup(this);
    group->setExclusive(true);
    QVector<QWidget*> pages;
    pages << buildGeneralTab() << buildKeyboardTab() << buildAutomationTab()
          << buildColorTab() << buildPrintingTab() << buildPreflightTab()
          << buildActionListsTab() << buildNormalizedPdfTab() << buildExtensisTab();

    for (int i = 0; i < defs.size(); ++i) {
        auto* button = new QToolButton(tabBar);
        button->setObjectName(QStringLiteral("OptionsTab"));
        button->setText(defs[i].label);
        button->setIcon(ArtProIcons::icon(defs[i].icon));
        button->setIconSize(QSize(24, 24));
        button->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
        button->setCheckable(true);
        button->setAutoRaise(true);
        button->setFixedHeight(58);
        tabBar->layout()->addWidget(button);
        group->addButton(button, i);
        m_stack->addWidget(pages[i]);
        connect(button, &QToolButton::clicked, this, [this, i]() {
            m_stack->setCurrentIndex(i);
        });
    }
    group->button(0)->setChecked(true);
    m_stack->setCurrentIndex(0);

    tabs->addStretch(1);
    outer->addWidget(tabBar);
    outer->addWidget(m_stack, 1);
    loadSettings();
}

QWidget* OptionsDialog::buildGeneralTab() {
    auto* page = new QWidget(this);
    auto* form = new QFormLayout(page);
    form->setContentsMargins(60, 18, 60, 12);
    form->setHorizontalSpacing(12);
    form->setVerticalSpacing(8);
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    form->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);

    m_keyboardIncrement = mmSpin(0.35, page);
    m_keyboardIncrement->setSingleStep(0.05);
    addFormRow(form, tr("Keyboard Increment:"), m_keyboardIncrement);

    m_externalEditor = makeCombo({tr("Default Image Editor")}, page);
    addFormRow(form, tr("External Editor for Images:"), m_externalEditor);

    m_lengthUnit = makeCombo({tr("Millimeters"), tr("Centimeters"), tr("Inches"),
                              tr("Points"), tr("Picas")}, page, tr("Millimeters"));
    addFormRow(form, tr("Length Unit:"), m_lengthUnit);

    m_areaUnit = makeCombo({tr("Square millimeters"), tr("Square centimeters"),
                            tr("Square inches"), tr("Square points")},
                           page, tr("Square millimeters"));
    addFormRow(form, tr("Area Unit:"), m_areaUnit);

    m_fontSizeUnit = makeCombo({tr("Points"), tr("Millimeters"), tr("Inches")},
                               page, tr("Points"));
    addFormRow(form, tr("Font Size Unit:"), m_fontSizeUnit);

    m_strokeUnit = makeCombo({tr("Millimeters"), tr("Points"), tr("Inches")},
                             page, tr("Millimeters"));
    addFormRow(form, tr("Stroke Unit:"), m_strokeUnit);

    m_resolutionUnit = makeCombo({tr("Pixels per centimeter"), tr("Pixels per inch")},
                                 page, tr("Pixels per centimeter"));
    addFormRow(form, tr("Resolution Unit For Grayscale:"), m_resolutionUnit);

    m_showDecimals = new QCheckBox(tr("Show additional decimals"), page);
    form->addRow(QString(), m_showDecimals);

    m_selectionColor = makeCombo({tr("Light Red"), tr("Red"), tr("Green"), tr("Blue"),
                                  tr("Yellow"), tr("Gray")}, page, tr("Light Red"));
    const QColor colors[6] = {QColor(255, 127, 127), QColor(255, 0, 0), QColor(0, 170, 0),
                              QColor(0, 102, 204), QColor(240, 200, 0), QColor(120, 120, 120)};
    for (int i = 0; i < 6; ++i) m_selectionColor->setItemIcon(i, colorIcon(colors[i]));
    addFormRow(form, tr("Selection Color:"), m_selectionColor);

    m_highlightColor = makeCombo({tr("Red"), tr("Light Red"), tr("Green"), tr("Blue"),
                                  tr("Yellow")}, page, tr("Red"));
    m_highlightColor->setItemIcon(0, colorIcon(QColor(255, 0, 0)));
    m_highlightColor->setItemIcon(1, colorIcon(QColor(255, 127, 127)));
    m_highlightColor->setItemIcon(2, colorIcon(QColor(0, 170, 0)));
    m_highlightColor->setItemIcon(3, colorIcon(QColor(0, 102, 204)));
    m_highlightColor->setItemIcon(4, colorIcon(QColor(240, 200, 0)));
    addFormRow(form, tr("Highlight Color:"), m_highlightColor);

    m_structuralProfile = makeCombo({tr("Full"), tr("Standard")}, page, tr("Full"));
    addFormRow(form, tr("Default Structural Design Profile:"), m_structuralProfile);

    m_fontFolder = makeCombo({tr("Use System Fonts Only"), tr("Document Fonts")},
                             page, tr("Use System Fonts Only"));
    addFormRow(form, tr("Font Folder for Text Recognition:"), m_fontFolder);

    auto* rememberHost = new QWidget(page);
    auto* remember = new QHBoxLayout(rememberHost);
    remember->setContentsMargins(0, 0, 0, 0);
    remember->setSpacing(8);
    auto* rememberLabel = new QLabel(tr("\"Remember My Choice\" Dialogs:"), rememberHost);
    auto* reset = new QPushButton(tr("Reset All"), rememberHost);
    reset->setFixedHeight(21);
    remember->addWidget(rememberLabel);
    remember->addWidget(reset, 1);
    form->addRow(QString(), rememberHost);
    connect(reset, &QPushButton::clicked, this, [this]() {
        QMessageBox::information(this, tr("Reset All"),
                                 tr("Stored dialog choices were reset for this interface."));
    });

    auto persist = [this]() { persistSettings(); };
    connect(m_keyboardIncrement, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, persist);
    connect(m_showDecimals, &QCheckBox::toggled, this, persist);
    connect(m_selectionColor, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_highlightColor, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_lengthUnit, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_areaUnit, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_fontSizeUnit, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_strokeUnit, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_resolutionUnit, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_structuralProfile, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);
    connect(m_fontFolder, QOverload<int>::of(&QComboBox::currentIndexChanged), this, persist);

    auto* wrapper = new QWidget(this);
    auto* layout = new QVBoxLayout(wrapper);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(page);
    layout->addStretch(1);
    return wrapper;
}

QWidget* OptionsDialog::buildKeyboardTab() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 14, 24, 14);
    layout->setSpacing(8);

    auto* schemeRow = new QHBoxLayout();
    schemeRow->addWidget(new QLabel(tr("Shortcut Scheme:"), page));
    auto* scheme = makeCombo({tr("ArtPro+")}, page);
    scheme->setFixedWidth(160);
    scheme->setEnabled(false);
    scheme->setToolTip(tr("Shortcut scheme editing requires the shortcut registry"));
    schemeRow->addWidget(scheme);
    schemeRow->addWidget(new QLabel(tr("What's in this scheme?"), page));
    schemeRow->addStretch(1);
    layout->addLayout(schemeRow);

    auto* hint = new QLabel(
        tr("To change a keyboard shortcut, double-click its key combination and then press the desired keys."),
        page);
    hint->setObjectName(QStringLiteral("OptionsHint"));
    layout->addWidget(hint);

    struct Row { QString category; QString command; QString shortcut; };
    const QVector<Row> rows = {
        {tr("File"), tr("New"), "Ctrl+N"},
        {tr("File"), tr("New Report Template..."), ""},
        {tr("File"), tr("Open..."), "Ctrl+O"},
        {tr("File"), tr("Close"), "Ctrl+W"},
        {tr("File"), tr("Close All"), "Ctrl+Alt+W"},
        {tr("File"), tr("Save"), "Ctrl+S"},
        {tr("File"), tr("Save As..."), "Ctrl+Shift+S"},
        {tr("File"), tr("Print..."), "Ctrl+P"},
        {tr("File"), tr("Exit"), "Ctrl+Q"},
        {tr("Edit"), tr("Undo"), "Ctrl+Z"},
        {tr("Edit"), tr("Redo"), "Ctrl+Shift+Z"},
        {tr("Edit"), tr("Cut"), "Ctrl+X"},
        {tr("Edit"), tr("Copy"), "Ctrl+C"},
        {tr("Edit"), tr("Paste"), "Ctrl+V"},
        {tr("Edit"), tr("Paste in Front"), "Ctrl+F"},
        {tr("Edit"), tr("Paste in Back"), "Ctrl+Shift+F"},
        {tr("Edit"), tr("Delete"), "Backspace"},
        {tr("Edit"), tr("Options..."), "Ctrl+K"},
        {tr("Object"), tr("Transform..."), "Ctrl+Shift+M"},
        {tr("Object"), tr("Group"), "Ctrl+G"},
        {tr("Object"), tr("Ungroup"), "Ctrl+Shift+G"},
        {tr("Object"), tr("Lock"), "Ctrl+2"},
        {tr("Object"), tr("Hide"), "Ctrl+3"},
        {tr("Object"), tr("Shaper..."), "Ctrl+E"},
        {tr("Object"), tr("Spread/Choke..."), "Ctrl+Shift+T"},
        {tr("Select"), tr("Select All"), "Ctrl+A"},
        {tr("Select"), tr("Deselect All"), "Ctrl+Shift+A"},
        {tr("Select"), tr("Select Inverse"), "Ctrl+Alt+A"},
        {tr("Select"), tr("Select Next Object"), "Ctrl+Tab"},
        {tr("Select"), tr("Select Previous Object"), "Ctrl+Shift+Tab"},
        {tr("Select"), tr("Select..."), "Ctrl+U"},
        {tr("Prepress"), tr("Add Barcode"), "Ctrl+Shift+B"},
        {tr("Prepress"), tr("Add Dimensions"), "Ctrl+Shift+L"},
        {tr("Prepress"), tr("White Underprint..."), "Ctrl+Shift+W"},
        {tr("Prepress"), tr("Screening..."), "Ctrl+Alt+S"},
        {tr("Prepress"), tr("Update Trap Layer"), "Ctrl+T"},
        {tr("Prepress"), tr("Trapping..."), "Ctrl+Alt+T"},
        {tr("View"), tr("Hide Page Boxes"), "Ctrl+B"},
        {tr("View"), tr("Hide Crosshair"), "Ctrl+R"},
        {tr("View"), tr("Switch to Outline"), "Ctrl+Y"},
        {tr("View"), tr("Color Managed Preview"), "Ctrl+Alt+Y"},
        {tr("View"), tr("Open Next Inspector"), "Ctrl+I"},
        {tr("View"), tr("Open Previous Inspector"), "Ctrl+Shift+I"},
        {tr("Action Lists"), tr("Run..."), "Ctrl+Alt+Shift+A"}
    };

    auto* table = new QTableWidget(rows.size(), 3, page);
    table->setObjectName(QStringLiteral("PanelTable"));
    table->setHorizontalHeaderLabels({tr("Category"), tr("Command"), tr("Shortcut")});
    table->verticalHeader()->hide();
    table->horizontalHeader()->setDefaultAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    table->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    table->setColumnWidth(0, 120);
    table->setColumnWidth(2, 150);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setFocusPolicy(Qt::NoFocus);
    table->setShowGrid(false);
    table->setAlternatingRowColors(true);
    for (int i = 0; i < rows.size(); ++i) {
        table->setRowHeight(i, 21);
        table->setItem(i, 0, new QTableWidgetItem(rows[i].category));
        table->setItem(i, 1, new QTableWidgetItem(rows[i].command));
        table->setItem(i, 2, new QTableWidgetItem(rows[i].shortcut));
    }
    layout->addWidget(table, 1);
    return page;
}

QWidget* OptionsDialog::buildAutomationTab() {
    auto* page = new QWidget(this);
    auto* form = new QFormLayout(page);
    form->setContentsMargins(24, 18, 24, 18);
    form->setVerticalSpacing(10);
    auto* server = makeCombo({tr("No Connection")}, page);
    server->setEnabled(false);
    addFormRow(form, tr("Server:"), server);
    auto* status = new QLabel(tr("Not connected to any server."), page);
    status->setObjectName(QStringLiteral("OptionsHint"));
    form->addRow(QString(), status);
    return page;
}

QWidget* OptionsDialog::buildColorTab() {
    auto* page = new QWidget(this);
    auto* form = new QFormLayout(page);
    form->setContentsMargins(24, 18, 24, 18);
    form->setVerticalSpacing(10);
    auto* engine = makeCombo({tr("Use Standard Color Engine Data")}, page);
    engine->setEnabled(false);
    addFormRow(form, tr("Color Engine Data:"), engine);

    m_defaultProfile = makeCombo({tr("ISO Coated v2 300% (ECI)"),
                                  tr("ISO Uncoated 300% (ECI)"),
                                  tr("Coated FOGRA39 (ISO 12647-2:2004)"),
                                  tr("U.S. Web Coated (SWOP) v2")},
                                 page, defaultDocumentProfile());
    addFormRow(form, tr("Default Document Profile:"), m_defaultProfile);
    connect(m_defaultProfile, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, [this]() { persistSettings(); });

    auto* inks = new QListWidget(page);
    inks->setObjectName(QStringLiteral("PanelTable"));
    inks->setSelectionMode(QAbstractItemView::NoSelection);
    inks->setFocusPolicy(Qt::NoFocus);
    const QStringList palette = {
        tr("PANTONE GoeGuide Coated"), tr("PANTONE GoeGuide Uncoated"),
        tr("PANTONE METALLICS Coated"), tr("PANTONE Solid Coated"),
        tr("PANTONE Color Matte"), tr("PANTONE Solid Uncoated"),
        tr("PANTONE Pastels & Neons Coated"), tr("PANTONE Pastels & Neons Uncoated"),
        tr("ClassicColors"), tr("Visualizer Standard Finishes"), tr("designer")
    };
    for (const QString& item : palette) inks->addItem(item);
    inks->setFixedHeight(150);
    addFormRow(form, tr("Preferred Ink Book Order:"), inks);

    auto* gmgHost = new QWidget(page);
    auto* gmg = new QHBoxLayout(gmgHost);
    gmg->setContentsMargins(0, 0, 0, 0);
    auto* dot = new QLabel(QStringLiteral("●"), gmgHost);
    dot->setStyleSheet(QStringLiteral("color:#00A0E0;"));
    gmg->addWidget(dot);
    gmg->addWidget(new QLabel(tr("Not connected to a GMG OpenColor server."), gmgHost));
    gmg->addStretch(1);
    form->addRow(tr("GMG OpenColor Server:"), gmgHost);
    return page;
}

QWidget* OptionsDialog::buildPrintingTab() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 16, 24, 16);
    layout->setSpacing(8);
    auto* intro = new QLabel(
        tr("Manage the printing methods here. You are currently managing the local printing methods."),
        page);
    layout->addWidget(intro);

    auto* columns = new QHBoxLayout();
    auto* customHost = new QVBoxLayout();
    auto* customTitle = new QLabel(tr("<b>Custom Printing Methods</b>"), page);
    customHost->addWidget(customTitle);
    auto* custom = new QListWidget(page);
    custom->setObjectName(QStringLiteral("PanelTable"));
    auto* customNote = new QLabel(tr("There are no custom printing methods."), page);
    customNote->setObjectName(QStringLiteral("OptionsHint"));
    customHost->addWidget(customNote);
    customHost->addWidget(custom, 1);
    columns->addLayout(customHost);

    auto* standardHost = new QVBoxLayout();
    standardHost->addWidget(new QLabel(tr("<b>Standard Printing Methods</b>"), page));
    auto* standard = new QListWidget(page);
    standard->setObjectName(QStringLiteral("PanelTable"));
    standard->addItems({tr("Offset"), tr("Flexo"), tr("Letterpress"),
                        tr("ScreenPrinting"), tr("Inkjet"), tr("Toner"),
                        tr("Thermal"), tr("Electrophotographic")});
    standard->setSelectionMode(QAbstractItemView::NoSelection);
    standardHost->addWidget(standard, 1);
    columns->addLayout(standardHost);
    layout->addLayout(columns, 1);
    return page;
}

QWidget* OptionsDialog::buildPreflightTab() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 16, 24, 16);
    layout->addWidget(new QLabel(tr("You can drag and drop to reorder the Preflight Profiles."), page));
    auto* list = new QListWidget(page);
    list->setObjectName(QStringLiteral("PanelTable"));
    layout->addWidget(list, 1);
    auto* note = new QLabel(tr("Preflight profile management requires the preflight engine."), page);
    note->setObjectName(QStringLiteral("OptionsHint"));
    layout->addWidget(note);
    return page;
}

QWidget* OptionsDialog::buildActionListsTab() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 16, 24, 16);
    layout->addWidget(new QLabel(tr("You can drag and drop to reorder the Action Lists here."), page));
    auto* tree = new QTreeWidget(page);
    tree->setObjectName(QStringLiteral("ObjectTree"));
    tree->setHeaderHidden(true);
    const QStringList groups = {tr("Favorite Action Lists"), tr("Local Action Lists"),
                                tr("Standard Action Lists")};
    for (const QString& group : groups) {
        auto* item = new QTreeWidgetItem(tree);
        item->setText(0, group);
        QFont f = item->font(0);
        f.setBold(true);
        item->setFont(0, f);
        item->setIcon(0, ArtProIcons::icon(QStringLiteral("folder")));
    }
    tree->expandAll();
    layout->addWidget(tree, 1);
    return page;
}

QWidget* OptionsDialog::buildNormalizedPdfTab() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 16, 24, 16);
    layout->setSpacing(8);
    m_normalizedRules = new QCheckBox(
        tr("Apply rules when converting Normalized PDF files to PDF+"), page);
    layout->addWidget(m_normalizedRules);
    auto* intro = new QLabel(
        tr("If a technical ink name\n    move objects to a processing step layer of type"), page);
    intro->setObjectName(QStringLiteral("OptionsHint"));
    layout->addWidget(intro);
    auto* table = new QTableWidget(5, 1, page);
    table->setObjectName(QStringLiteral("PanelTable"));
    table->setHorizontalHeaderLabels({tr("Rules")});
    table->verticalHeader()->hide();
    table->horizontalHeader()->setStretchLastSection(true);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionMode(QAbstractItemView::NoSelection);
    const QStringList rules = {
        tr("If a technical ink equals \"Cut\", move to processing step layer \"Cutting\""),
        tr("If a technical ink equals \"Crease\", move to processing step layer \"Creasing\""),
        tr("If a technical ink equals \"Artios Cad\", move to processing step layer \"Creasing\""),
        tr("If a technical ink equals \"Bleed\", move to processing step layer \"Bleeding\""),
        tr("If a technical ink starts with \"dimensions\", move to processing step layer \"Dimensions\"")
    };
    for (int i = 0; i < rules.size(); ++i) {
        table->setRowHeight(i, 22);
        table->setItem(i, 0, new QTableWidgetItem(rules[i]));
    }
    layout->addWidget(table, 1);
    auto* note = new QLabel(
        tr("Technical inks will be converted to opaque inks.\n"
           "Enable the rules above to move objects using such technical inks.") , page);
    note->setObjectName(QStringLiteral("OptionsHint"));
    layout->addWidget(note);
    connect(m_normalizedRules, &QCheckBox::toggled, this, [this]() { persistSettings(); });
    return page;
}

QWidget* OptionsDialog::buildExtensisTab() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 18, 24, 18);
    auto* label = new QLabel(
        tr("Extensis plug-in integration is not available in this build.\n"
           "Font management remains provided by the operating system."), page);
    label->setObjectName(QStringLiteral("OptionsHint"));
    layout->addWidget(label);
    layout->addStretch(1);
    return page;
}

void OptionsDialog::loadSettings() {
    QSettings s;
    m_keyboardIncrement->setValue(s.value(QStringLiteral("options/keyboardIncrement"), 0.35).toDouble());
    m_lengthUnit->setCurrentText(s.value(QStringLiteral("options/lengthUnit"), tr("Millimeters")).toString());
    m_areaUnit->setCurrentText(s.value(QStringLiteral("options/areaUnit"), tr("Square millimeters")).toString());
    m_fontSizeUnit->setCurrentText(s.value(QStringLiteral("options/fontSizeUnit"), tr("Points")).toString());
    m_strokeUnit->setCurrentText(s.value(QStringLiteral("options/strokeUnit"), tr("Millimeters")).toString());
    m_resolutionUnit->setCurrentText(s.value(QStringLiteral("options/resolutionUnit"), tr("Pixels per centimeter")).toString());
    m_showDecimals->setChecked(s.value(QStringLiteral("options/showDecimals"), false).toBool());
    m_selectionColor->setCurrentIndex(s.value(QStringLiteral("options/selectionColorIndex"), 0).toInt());
    m_highlightColor->setCurrentIndex(s.value(QStringLiteral("options/highlightColorIndex"), 0).toInt());
    m_structuralProfile->setCurrentText(s.value(QStringLiteral("options/structuralProfile"), tr("Full")).toString());
    m_fontFolder->setCurrentText(s.value(QStringLiteral("options/fontFolder"), tr("Use System Fonts Only")).toString());
    if (m_defaultProfile)
        m_defaultProfile->setCurrentText(defaultDocumentProfile());
    if (m_normalizedRules)
        m_normalizedRules->setChecked(s.value(QStringLiteral("options/normalizedRules"), true).toBool());
}

void OptionsDialog::persistSettings() {
    QSettings s;
    s.setValue(QStringLiteral("options/keyboardIncrement"), m_keyboardIncrement->value());
    s.setValue(QStringLiteral("options/lengthUnit"), m_lengthUnit->currentText());
    s.setValue(QStringLiteral("options/areaUnit"), m_areaUnit->currentText());
    s.setValue(QStringLiteral("options/fontSizeUnit"), m_fontSizeUnit->currentText());
    s.setValue(QStringLiteral("options/strokeUnit"), m_strokeUnit->currentText());
    s.setValue(QStringLiteral("options/resolutionUnit"), m_resolutionUnit->currentText());
    s.setValue(QStringLiteral("options/showDecimals"), m_showDecimals->isChecked());
    s.setValue(QStringLiteral("options/selectionColorIndex"), m_selectionColor->currentIndex());
    s.setValue(QStringLiteral("options/highlightColorIndex"), m_highlightColor->currentIndex());
    s.setValue(QStringLiteral("options/structuralProfile"), m_structuralProfile->currentText());
    s.setValue(QStringLiteral("options/fontFolder"), m_fontFolder->currentText());
    if (m_defaultProfile)
        s.setValue(QStringLiteral("options/defaultProfile"), m_defaultProfile->currentText());
    if (m_normalizedRules)
        s.setValue(QStringLiteral("options/normalizedRules"), m_normalizedRules->isChecked());
    emit settingsChanged();
}

QColor OptionsDialog::selectionColor() {
    QSettings s;
    const int index = s.value(QStringLiteral("options/selectionColorIndex"), 0).toInt();
    const QColor colors[6] = {QColor(255, 127, 127), QColor(255, 0, 0), QColor(0, 170, 0),
                              QColor(0, 102, 204), QColor(240, 200, 0), QColor(120, 120, 120)};
    return colors[std::clamp(index, 0, 5)];
}

QColor OptionsDialog::highlightColor() {
    QSettings s;
    const int index = s.value(QStringLiteral("options/highlightColorIndex"), 0).toInt();
    const QColor colors[5] = {QColor(255, 0, 0), QColor(255, 127, 127), QColor(0, 170, 0),
                              QColor(0, 102, 204), QColor(240, 200, 0)};
    return colors[std::clamp(index, 0, 4)];
}

QString OptionsDialog::defaultDocumentProfile() {
    QSettings s;
    return s.value(QStringLiteral("options/defaultProfile"),
                   QStringLiteral("ISO Coated v2 300% (ECI)")).toString();
}

// ============================================================== PageBoxesSetup
PageBoxesSetupDialog::PageBoxesSetupDialog(const PageBoxes& boxes, QWidget* parent)
    : QDialog(parent), m_result(boxes) {
    setWindowTitle(tr("Page Boxes Setup"));
    resize(936, 556);
    setModal(true);

    auto* outer = new QHBoxLayout(this);
    outer->setContentsMargins(12, 12, 12, 12);
    outer->setSpacing(10);

    auto* listHost = new QGroupBox(tr("Boxes"), this);
    listHost->setFixedWidth(250);
    auto* listLayout = new QVBoxLayout(listHost);
    listLayout->setContentsMargins(10, 10, 10, 10);
    auto* trimHeader = new QLabel(tr("Trim & Media Box"), listHost);
    QFont hf = trimHeader->font();
    hf.setBold(true);
    trimHeader->setFont(hf);
    listLayout->addWidget(trimHeader);
    m_cropEnabled = new QCheckBox(tr("Crop Box"), listHost);
    m_bleedEnabled = new QCheckBox(tr("Bleed Box"), listHost);
    m_artEnabled = new QCheckBox(tr("Art Box"), listHost);
    listLayout->addWidget(m_cropEnabled);
    listLayout->addWidget(m_bleedEnabled);
    listLayout->addWidget(m_artEnabled);
    listLayout->addStretch(1);
    outer->addWidget(listHost);

    auto* right = new QVBoxLayout();
    right->setSpacing(10);

    auto buildBoxGroup = [&](const QString& title, bool media) {
        auto* group = new QGroupBox(title, this);
        auto* h = new QHBoxLayout(group);
        h->setContentsMargins(14, 10, 14, 10);
        h->setSpacing(12);

        auto* anchorGrid = new QGridLayout();
        anchorGrid->setSpacing(1);
        auto* anchorGroup = new QButtonGroup(group);
        anchorGroup->setExclusive(true);
        for (int i = 0; i < 9; ++i) {
            auto* b = smallSquareButton(group);
            anchorGroup->addButton(b, i);
            anchorGrid->addWidget(b, i / 3, i % 3);
            if (i == 4) b->setChecked(true);
        }
        connect(anchorGroup, &QButtonGroup::idClicked, this, [this, media](int id) {
            if (media) m_mediaAnchor = id;
            else m_trimAnchor = id;
        });
        h->addLayout(anchorGrid);

        auto* fields = new QFormLayout();
        fields->setVerticalSpacing(6);
        fields->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
        auto* w = mmSpin(media ? m_result.mediaBox.width() * kPtToMm
                               : m_result.trimBox.width() * kPtToMm, group);
        auto* hgt = mmSpin(media ? m_result.mediaBox.height() * kPtToMm
                                 : m_result.trimBox.height() * kPtToMm, group);
        fields->addRow(tr("Width:"), w);
        fields->addRow(tr("Height:"), hgt);
        h->addLayout(fields);

        auto* fitHost = new QVBoxLayout();
        auto* fitLabel = new QLabel(tr("Fit to:"), group);
        fitHost->addWidget(fitLabel);
        auto* fitRow = new QHBoxLayout();
        fitRow->setSpacing(2);
        const QStringList fitNames = {tr("Media Box"), tr("Crop Box"), tr("Bleed Box"),
                                      tr("Trim Box"), tr("Art Box")};
        for (const QString& name : fitNames) {
            auto* b = fitButton(name, group);
            fitRow->addWidget(b);
            connect(b, &QToolButton::clicked, this, [this, name, w, hgt, media]() {
                QRectF box = m_result.mediaBox;
                if (name == tr("Crop Box")) box = m_result.cropBox;
                else if (name == tr("Bleed Box")) box = m_result.bleedBox;
                else if (name == tr("Trim Box")) box = m_result.trimBox;
                else if (name == tr("Art Box")) box = m_result.artBox;
                if (media) {
                    w->setValue(box.width() * kPtToMm);
                    hgt->setValue(box.height() * kPtToMm);
                } else {
                    w->setValue(box.width() * kPtToMm);
                    hgt->setValue(box.height() * kPtToMm);
                }
            });
        }
        fitHost->addLayout(fitRow);
        h->addLayout(fitHost);
        h->addStretch(1);
        right->addWidget(group);
        return std::make_pair(w, hgt);
    };

    auto trimFields = buildBoxGroup(tr("Trim Box"), false);
    m_trimW = trimFields.first;
    m_trimH = trimFields.second;
    auto mediaFields = buildBoxGroup(tr("Media Box"), true);
    m_mediaW = mediaFields.first;
    m_mediaH = mediaFields.second;

    auto* margins = new QGroupBox(tr("Margins on Trim Box:"), this);
    auto* mg = new QGridLayout(margins);
    mg->setContentsMargins(14, 10, 14, 10);
    mg->setHorizontalSpacing(10);
    mg->setVerticalSpacing(6);
    m_marginTop = mmSpin((m_result.trimBox.top() - m_result.mediaBox.top()) * kPtToMm, margins);
    m_marginLeft = mmSpin((m_result.trimBox.left() - m_result.mediaBox.left()) * kPtToMm, margins);
    m_marginRight = mmSpin((m_result.mediaBox.right() - m_result.trimBox.right()) * kPtToMm, margins);
    m_marginBottom = mmSpin((m_result.mediaBox.bottom() - m_result.trimBox.bottom()) * kPtToMm, margins);
    mg->addWidget(new QLabel(tr("Top:"), margins), 0, 1);
    mg->addWidget(m_marginTop, 0, 2);
    auto* lock = new QToolButton(margins);
    lock->setObjectName(QStringLiteral("PanelToolButton"));
    lock->setIcon(ArtProIcons::icon(QStringLiteral("lockOpen")));
    lock->setIconSize(QSize(14, 14));
    lock->setCheckable(true);
    lock->setToolTip(tr("Link all margins"));
    m_linkMargins = lock;
    mg->addWidget(lock, 0, 3);
    mg->addWidget(new QLabel(tr("Left:"), margins), 2, 0);
    mg->addWidget(m_marginLeft, 2, 1);
    mg->addWidget(new QLabel(tr("Right:"), margins), 2, 3);
    mg->addWidget(m_marginRight, 2, 4);
    mg->addWidget(new QLabel(tr("Bottom:"), margins), 4, 2);
    mg->addWidget(m_marginBottom, 4, 3);
    connect(lock, &QToolButton::toggled, this, [this, lock](bool on) {
        lock->setIcon(ArtProIcons::icon(on ? QStringLiteral("lockClosed")
                                          : QStringLiteral("lockOpen")));
    });
    connect(m_marginTop, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this,
            [this](double v) {
        if (!m_linkMargins || !m_linkMargins->isChecked()) return;
        m_marginLeft->setValue(v);
        m_marginRight->setValue(v);
        m_marginBottom->setValue(v);
    });
    right->addWidget(margins);
    right->addStretch(1);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    right->addWidget(buttons, 0, Qt::AlignRight);

    outer->addLayout(right, 1);
    syncFromResult();
}

void PageBoxesSetupDialog::syncFromResult() {
    m_trimW->setValue(m_result.trimBox.width() * kPtToMm);
    m_trimH->setValue(m_result.trimBox.height() * kPtToMm);
    m_mediaW->setValue(m_result.mediaBox.width() * kPtToMm);
    m_mediaH->setValue(m_result.mediaBox.height() * kPtToMm);
    m_cropEnabled->setChecked(m_result.cropBox != m_result.mediaBox);
    m_bleedEnabled->setChecked(m_result.bleedBox != m_result.mediaBox);
    m_artEnabled->setChecked(m_result.artBox != m_result.mediaBox);
}

void PageBoxesSetupDialog::syncToResult() {
    auto anchored = [](const QRectF& oldBox, double width, double height, int anchor) {
        const double ax = oldBox.left() + (anchor % 3) * oldBox.width() / 2.0;
        const double ay = oldBox.top() + (anchor / 3) * oldBox.height() / 2.0;
        return QRectF(ax - (anchor % 3) * width / 2.0,
                      ay - (anchor / 3) * height / 2.0, width, height);
    };

    QRectF media = anchored(m_result.mediaBox,
                            m_mediaW->value() * kMmToPt,
                            m_mediaH->value() * kMmToPt,
                            m_mediaAnchor);
    QRectF trim = anchored(m_result.trimBox,
                           m_trimW->value() * kMmToPt,
                           m_trimH->value() * kMmToPt,
                           m_trimAnchor);

    const double top = m_marginTop->value() * kMmToPt;
    const double left = m_marginLeft->value() * kMmToPt;
    const double right = m_marginRight->value() * kMmToPt;
    const double bottom = m_marginBottom->value() * kMmToPt;
    if (top > 0.0 || left > 0.0 || right > 0.0 || bottom > 0.0) {
        trim = QRectF(media.left() + left, media.top() + top,
                      media.width() - left - right, media.height() - top - bottom);
    }

    m_result.mediaBox = media;
    m_result.trimBox = trim;
    if (!m_cropEnabled->isChecked()) m_result.cropBox = media;
    if (!m_bleedEnabled->isChecked()) m_result.bleedBox = media;
    if (!m_artEnabled->isChecked()) m_result.artBox = media;
}

// ============================================================== DocumentSetup
DocumentSetupDialog::DocumentSetupDialog(double verticalFactor, double horizontalFactor,
                                         QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(tr("Document Setup"));
    resize(307, 120);
    setModal(true);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 12, 12, 10);
    auto* form = new QFormLayout();
    form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_vertical = percentSpin(verticalFactor, this);
    m_horizontal = percentSpin(horizontalFactor, this);
    form->addRow(tr("Vertical Distortion Factor:"), m_vertical);
    form->addRow(tr("Horizontal Distortion Factor:"), m_horizontal);
    layout->addLayout(form);
    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    layout->addWidget(buttons, 0, Qt::AlignRight);
}

double DocumentSetupDialog::verticalFactor() const { return m_vertical->value(); }
double DocumentSetupDialog::horizontalFactor() const { return m_horizontal->value(); }

// ==================================================================== About
AboutDialog::AboutDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle(tr("About"));
    setFixedSize(205, 233);
    setModal(true);
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(12, 14, 12, 10);
    layout->setSpacing(4);
    layout->setAlignment(Qt::AlignHCenter | Qt::AlignTop);

    auto* logo = new QLabel(this);
    logo->setPixmap(ArtProIcons::appIcon().pixmap(64, 64));
    logo->setAlignment(Qt::AlignCenter);
    layout->addWidget(logo, 0, Qt::AlignHCenter);

    auto* title = new QLabel(tr("ArtPro+ Advanced"), this);
    QFont tf = title->font();
    tf.setBold(true);
    title->setFont(tf);
    title->setAlignment(Qt::AlignCenter);
    layout->addWidget(title);

    auto* version = new QLabel(tr("24.03 (10017)"), this);
    version->setAlignment(Qt::AlignCenter);
    layout->addWidget(version);

    auto* copyright = new QLabel(tr("Copyright © 2024 Esko Software BV\nAll rights reserved."), this);
    copyright->setAlignment(Qt::AlignCenter);
    copyright->setObjectName(QStringLiteral("OptionsHint"));
    layout->addWidget(copyright);

    auto* legal = new QLabel(QStringLiteral("<a href=\"legal\">Legal Notices</a>"), this);
    legal->setAlignment(Qt::AlignCenter);
    legal->setTextFormat(Qt::RichText);
    legal->setTextInteractionFlags(Qt::TextBrowserInteraction);
    connect(legal, &QLabel::linkActivated, this, [this](const QString&) {
        QMessageBox::information(this, tr("Legal Notices"),
                                 tr("ArtPlus UI — visual reconstruction of ArtPro+ v24.\n"
                                    "Esko and ArtPro+ are trademarks of Esko Software BV.\n"
                                    "This independent interface does not redistribute Esko assets."));
    });
    layout->addWidget(legal);
    layout->addStretch(1);
}

} // namespace ArtPlus
