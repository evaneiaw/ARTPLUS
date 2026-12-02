#pragma once

#include "main_window.h"

namespace artplus {
class RecolorDialog : public QDialog {
    Q_OBJECT

public:
    explicit RecolorDialog(QWidget* parent = nullptr);
    
    void setColorObject(ObjectId id);
    ObjectId getColorObject() const;
    QStringList getColors();
    QString getSelectedColorName();
    QString getSelectedColorProfile();
    RenderingIntent getRenderingIntent();
    bool getBlackPointCompensation();
    
    void accept() override;

signals:
    void colorRecolored(ObjectId id, QString colorName, QString profile);

private:
    QComboBox* m_colorTypeCombo;
    QComboBox* m_categoryCombo;
    QComboBox* m_iccProfileCombo;
    QCheckBox* m_bpcCheckbox;
    QLineEdit* m_customColorEdit;
    QColorDialog* m_colorDialog;
    ObjectId m_selectedId;
    QString m_selectedColorName;
    QString m_selectedProfile;
    RenderingIntent m_renderingIntent = RenderingIntent::Perceptual;
    bool m_blackPointCompensation = false;
    
    void setupUI();
    void loadObjectColors();
    void loadProfiles();
    void applySettings();
};
} // namespace artplus