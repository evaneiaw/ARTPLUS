#include "InspectorPanel.h"

#include "../../prepress/cut_mark.h"
#include "../../prepress/bearer_bar.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QDoubleSpinBox>
#include <QComboBox>
#include <QSpinBox>
#include <QFormLayout>

namespace ArtPlus {

InspectorPanel::InspectorPanel(QWidget* parent)
    : QWidget(parent)
{
    setObjectName(QStringLiteral("InspectorPanel"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(8);

    m_title = new QLabel(tr("No marks selected"), this);
    m_title->setObjectName(QStringLiteral("InspectorTitle"));
    QFont titleFont = m_title->font();
    titleFont.setBold(true);
    m_title->setFont(titleFont);
    layout->addWidget(m_title);

    m_hint = new QLabel(tr("Select a dynamic mark to inspect its parameters."), this);
    m_hint->setObjectName(QStringLiteral("InspectorHint"));
    m_hint->setWordWrap(true);
    layout->addWidget(m_hint);

    m_form = new QFormLayout();
    m_form->setObjectName(QStringLiteral("InspectorParamsLayout"));
    m_form->setContentsMargins(0, 0, 0, 0);
    m_form->setLabelAlignment(Qt::AlignRight | Qt::AlignVCenter);
    m_form->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    m_form->setHorizontalSpacing(8);
    m_form->setVerticalSpacing(4);
    layout->addLayout(m_form);

    layout->addStretch();
}

void InspectorPanel::clearForm() {
    while (QLayoutItem* it = m_form->takeAt(0)) {
        if (QWidget* w = it->widget()) w->deleteLater();
        delete it;
    }
    m_lastComboIndex = -1;
}

void InspectorPanel::addRow(const QString& label, const QString& value) {
    auto* l = new QLabel(label, this);
    auto* v = new QLabel(value, this);
    v->setObjectName(QStringLiteral("InspectorValue"));
    v->setTextInteractionFlags(Qt::TextSelectableByMouse);
    m_form->addRow(l, v);
}

QString InspectorPanel::boxName(int pageBoxType) {
    switch (static_cast<PageBoxType>(pageBoxType)) {
        case PageBoxType::MediaBox: return QStringLiteral("Media Box");
        case PageBoxType::CropBox:  return QStringLiteral("Crop Box");
        case PageBoxType::BleedBox: return QStringLiteral("Bleed Box");
        case PageBoxType::TrimBox:  return QStringLiteral("Trim Box");
        case PageBoxType::ArtBox:   return QStringLiteral("Art Box");
    }
    return QStringLiteral("Unknown");
}

void InspectorPanel::clearInspection() {
    clearForm();
    m_title->setText(tr("No marks selected"));
    m_hint->setVisible(true);
    m_hint->setText(tr("Select a dynamic mark to inspect its parameters."));
}

void InspectorPanel::showCutMark(const CutMark& mark) {
    clearForm();
    m_hint->setVisible(false);
    m_title->setText(mark.displayName());
    const auto& p = mark.params();

    // Type (read-only)
    m_form->addRow(tr("Type"), new QLabel(tr("Cut Mark"), this));

    // Reference (editable combo)
    auto* refCombo = new QComboBox(this);
    refCombo->setObjectName(QStringLiteral("InspectorField"));
    refCombo->addItems({QStringLiteral("Media Box"), QStringLiteral("Crop Box"),
                       QStringLiteral("Bleed Box"), QStringLiteral("Trim Box"),
                       QStringLiteral("Art Box")});
    m_lastComboIndex = static_cast<int>(p.referenceBox);
    refCombo->setCurrentIndex(m_lastComboIndex);
    m_form->addRow(tr("Reference"), refCombo);
    connect(refCombo, &QComboBox::currentIndexChanged, this,
            [this](int idx) {
                if (idx == m_lastComboIndex) return;
                m_lastComboIndex = idx;
                emit propertyChanged(QStringLiteral("Reference"), QString::number(idx));
            });

    // Offset (editable spinbox)
    auto* offSpin = new QDoubleSpinBox(this);
    offSpin->setObjectName(QStringLiteral("InspectorField"));
    offSpin->setRange(-999.99, 999.99);
    offSpin->setDecimals(2);
    offSpin->setSuffix(QStringLiteral(" mm"));
    offSpin->setValue(p.offsetMm);
    m_form->addRow(tr("Offset"), offSpin);
    connect(offSpin, &QDoubleSpinBox::editingFinished, this,
            [this, offSpin]() {
                emit propertyChanged(QStringLiteral("Offset"),
                                    QString::number(offSpin->value(), 'f', 2));
            });

    // Length
    auto* lenSpin = new QDoubleSpinBox(this);
    lenSpin->setObjectName(QStringLiteral("InspectorField"));
    lenSpin->setRange(0.01, 999.99);
    lenSpin->setDecimals(2);
    lenSpin->setSuffix(QStringLiteral(" mm"));
    lenSpin->setValue(p.lengthMm);
    m_form->addRow(tr("Length"), lenSpin);
    connect(lenSpin, &QDoubleSpinBox::editingFinished, this,
            [this, lenSpin]() {
                emit propertyChanged(QStringLiteral("Length"),
                                    QString::number(lenSpin->value(), 'f', 2));
            });

    // Stroke
    auto* strokeSpin = new QDoubleSpinBox(this);
    strokeSpin->setObjectName(QStringLiteral("InspectorField"));
    strokeSpin->setRange(0.01, 99.99);
    strokeSpin->setDecimals(2);
    strokeSpin->setSuffix(QStringLiteral(" pt"));
    strokeSpin->setValue(p.strokeWidthPt);
    m_form->addRow(tr("Stroke"), strokeSpin);
    connect(strokeSpin, &QDoubleSpinBox::editingFinished, this,
            [this, strokeSpin]() {
                emit propertyChanged(QStringLiteral("Stroke"),
                                    QString::number(strokeSpin->value(), 'f', 2));
            });
}

void InspectorPanel::showBearerBar(const BearerBar& mark) {
    clearForm();
    m_hint->setVisible(false);
    m_title->setText(mark.displayName());
    const auto& p = mark.params();

    m_form->addRow(tr("Type"), new QLabel(tr("Bearer Bar"), this));

    // Reference (editable combo)
    auto* refCombo = new QComboBox(this);
    refCombo->setObjectName(QStringLiteral("InspectorField"));
    refCombo->addItems({QStringLiteral("Media Box"), QStringLiteral("Crop Box"),
                       QStringLiteral("Bleed Box"), QStringLiteral("Trim Box"),
                       QStringLiteral("Art Box")});
    m_lastComboIndex = static_cast<int>(p.referenceBox);
    refCombo->setCurrentIndex(m_lastComboIndex);
    m_form->addRow(tr("Reference"), refCombo);
    connect(refCombo, &QComboBox::currentIndexChanged, this,
            [this](int idx) {
                if (idx == m_lastComboIndex) return;
                m_lastComboIndex = idx;
                emit propertyChanged(QStringLiteral("Reference"), QString::number(idx));
            });

    // Width
    auto* wSpin = new QDoubleSpinBox(this);
    wSpin->setObjectName(QStringLiteral("InspectorField"));
    wSpin->setRange(0.01, 999.99);
    wSpin->setDecimals(2);
    wSpin->setSuffix(QStringLiteral(" mm"));
    wSpin->setValue(p.widthMm);
    m_form->addRow(tr("Width"), wSpin);
    connect(wSpin, &QDoubleSpinBox::editingFinished, this,
            [this, wSpin]() {
                emit propertyChanged(QStringLiteral("Width"),
                                    QString::number(wSpin->value(), 'f', 2));
            });

    // Extend
    auto* eSpin = new QDoubleSpinBox(this);
    eSpin->setObjectName(QStringLiteral("InspectorField"));
    eSpin->setRange(-999.99, 999.99);
    eSpin->setDecimals(2);
    eSpin->setSuffix(QStringLiteral(" mm"));
    eSpin->setValue(p.extendMm);
    m_form->addRow(tr("Extend"), eSpin);
    connect(eSpin, &QDoubleSpinBox::editingFinished, this,
            [this, eSpin]() {
                emit propertyChanged(QStringLiteral("Extend"),
                                    QString::number(eSpin->value(), 'f', 2));
            });

    // Offset
    auto* oSpin = new QDoubleSpinBox(this);
    oSpin->setObjectName(QStringLiteral("InspectorField"));
    oSpin->setRange(-999.99, 999.99);
    oSpin->setDecimals(2);
    oSpin->setSuffix(QStringLiteral(" mm"));
    oSpin->setValue(p.offsetMm);
    m_form->addRow(tr("Offset"), oSpin);
    connect(oSpin, &QDoubleSpinBox::editingFinished, this,
            [this, oSpin]() {
                emit propertyChanged(QStringLiteral("Offset"),
                                    QString::number(oSpin->value(), 'f', 2));
            });

    // Location (bitmask, editable as integer 1..15)
    auto* locSpin = new QSpinBox(this);
    locSpin->setObjectName(QStringLiteral("InspectorField"));
    locSpin->setRange(1, 15);
    locSpin->setValue(p.locationMask);
    m_form->addRow(tr("Location"), locSpin);
    connect(locSpin, &QSpinBox::editingFinished, this,
            [this, locSpin]() {
                emit propertyChanged(QStringLiteral("Location"),
                                    QString::number(locSpin->value()));
            });
}

void InspectorPanel::editProperty(const QString& propertyName, const QString& value) {
    qDebug() << "Editing" << propertyName << "to" << value;
}

void InspectorPanel::commitEdit() {
    qDebug() << "Commiting edit...";
}

} // namespace ArtPlus
