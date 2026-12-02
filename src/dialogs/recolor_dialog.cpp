#include "recolor_dialog.h"
#include "ui/recolor_dialog.ui"
#include "color_manipulation.h"
#include "color_lib_info.h"
#include "main_window.h"
#include <QComboBox>
#include <QCheckBox>
#include <QLineEdit>
#include <QColorDialog>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include "color_lib_info.h"
#include "color_manipulation.h"

namespace artplus {

RecolorDialog::RecolorDialog(QWidget* parent) : QDialog(parent) {
    setupUI();
}

void RecolorDialog::setupUI() {
    setWindowTitle(tr("Recolor Object"));
    setModal(true);
    
    QWidget* mainWidget = new QWidget(this);
    QVBoxLayout* mainLayout = new QVBoxLayout(mainWidget);
    setLayout(mainLayout);
    
    QFormLayout* formLayout = new QFormLayout;
    mainLayout->addLayout(formLayout);
    
    m_colorTypeCombo = new QComboBox(this);
    m_colorTypeCombo->addItems({tr("RGB"), tr("CMYK"), tr("Lab"), tr("Gray")});
    formLayout->addRow(tr("Color Type:"), m_colorTypeCombo);
    
    m_categoryCombo = new QComboBox(this);
    m_categoryCombo->addItems({tr("Default"), tr("Override"), tr("DeviceLink"), tr("Proof")});
    formLayout->addRow(tr("Category:"), m_categoryCombo);
    
    m_iccProfileCombo = new QComboBox(this);
    formLayout->addRow(tr("ICC Profile:"), m_iccProfileCombo);
    
    m_bpcCheckbox = new QCheckBox(tr("Black Point Compensation"), this);
    formLayout->addRow(tr("Black Point Compensation:"), m_bpcCheckbox);
    
    m_customColorEdit = new QLineEdit(this);
    m_customColorEdit->setPlaceholderText(tr("Custom color (hex, rgb, etc.)"));
    formLayout->addRow(tr("Custom Color:"), m_customColorEdit);
    
    m_colorDialog = new QColorDialog(this);
    formLayout->addRow(tr("Color:"), m_colorDialog);
    
    QHBoxLayout* buttonLayout = new QHBoxLayout;
    QPushButton* okButton = new QPushButton(tr("OK"), this);
    QPushButton* cancelButton = new QPushButton(tr("Cancel"), this);
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonLayout);
    
    connect(okButton, &QPushButton::clicked, this, &RecolorDialog::accept);
    connect(cancelButton, &QPushButton::clicked, this, &RecolorDialog::reject);
}

void RecolorDialog::loadObjectColors() {
    if (m_selectedId.isNull()) return;
    
    auto obj = m_document.object(m_selectedId);
    if (!obj) return;
    
    m_selectedColorName = obj->fillStroke().fill.color().name();
    m_selectedProfile = obj->fillStroke().fill.iccProfile().name();
    
    // Load available profiles
    loadProfiles();
}

void RecolorDialog::loadProfiles() {
    // Load available ICC profiles
    auto profiles = ColorManipulation::instance().builtinProfiles();
    m_iccProfileCombo->clear();
    m_iccProfileCombo->addItems(profiles.keys());
}

void RecolorDialog::applySettings() {
    if (m_selectedId.isNull()) return;
    
    auto obj = m_document.object(m_selectedId);
    if (!obj) return;
    
    // Apply color changes
    QColor newColor;
    if (!m_customColorEdit->text().isEmpty()) {
        // Parse custom color
        newColor = QColor::fromString(m_customColorEdit->text());
    } else {
        // Use selected color from color picker
        newColor = m_colorDialog->color();
    }
    
    // Set the color
    obj->setFillColor(newColor);
    obj->setFillStroke(QColor(newColor));
    
    // Update metadata
    ColorLibInfo info;
    info.setColorName(m_selectedColorName);
    info.setColorSpaceType(obj->fillStroke().fill.colorSpaceType());
    info.setProfile(m_iccProfileCombo->currentData().value<QSharedPointer<ICCProfile>>());
    info.setLabDefined(true);
    info.setCmykDefined(true);
    
    obj->setColorLibInfo(info);
    m_document.setModified(true);
    updateModifiedIndicator();
}

void RecolorDialog::accept() {
    if (m_selectedId.isNull()) {
        QMessageBox::warning(this, tr("Error"), tr("No color object selected"));
        return;
    }
    
    applySettings();
    accept();
}

void RecolorDialog::setColorObject(ObjectId id) {
    m_selectedId = id;
    loadObjectColors();
    loadProfiles();
}

ObjectId RecolorDialog::getColorObject() const {
    return m_selectedId;
}

QStringList RecolorDialog::getColors() {
    return {m_selectedColorName};
}

QString RecolorDialog::getSelectedColorName() {
    return m_selectedColorName;
}

QString RecolorDialog::getSelectedColorProfile() {
    return m_selectedProfile;
}

RenderingIntent RecolorDialog::getRenderingIntent() {
    return m_renderingIntent;
}

bool RecolorDialog::getBlackPointCompensation() {
    return m_blackPointCompensation;
}

} // namespace artplus