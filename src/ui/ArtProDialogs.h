#pragma once

#include "../../document/document_model.h"

#include <QColor>
#include <QDialog>

class QCheckBox;
class QComboBox;
class QDoubleSpinBox;
class QLabel;
class QLineEdit;
class QListWidget;
class QStackedWidget;
class QTableWidget;
class QTreeWidget;
class QToolButton;

namespace ArtPlus {

// Options dialog reconstructed from ArtPro+ v24.03.10017.
// The General tab persists real UI preferences through QSettings; tabs whose
// behaviour depends on the prepress engine are read-only with explicit notes.
class OptionsDialog : public QDialog {
    Q_OBJECT
public:
    explicit OptionsDialog(QWidget* parent = nullptr);

    static QColor selectionColor();
    static QColor highlightColor();
    static QString defaultDocumentProfile();

signals:
    void settingsChanged();

private:
    QWidget* buildGeneralTab();
    QWidget* buildKeyboardTab();
    QWidget* buildAutomationTab();
    QWidget* buildColorTab();
    QWidget* buildPrintingTab();
    QWidget* buildPreflightTab();
    QWidget* buildActionListsTab();
    QWidget* buildNormalizedPdfTab();
    QWidget* buildExtensisTab();

    void loadSettings();
    void persistSettings();

    QStackedWidget* m_stack = nullptr;
    QDoubleSpinBox* m_keyboardIncrement = nullptr;
    QComboBox* m_externalEditor = nullptr;
    QComboBox* m_lengthUnit = nullptr;
    QComboBox* m_areaUnit = nullptr;
    QComboBox* m_fontSizeUnit = nullptr;
    QComboBox* m_strokeUnit = nullptr;
    QComboBox* m_resolutionUnit = nullptr;
    QCheckBox* m_showDecimals = nullptr;
    QComboBox* m_selectionColor = nullptr;
    QComboBox* m_highlightColor = nullptr;
    QComboBox* m_structuralProfile = nullptr;
    QComboBox* m_fontFolder = nullptr;
    QComboBox* m_defaultProfile = nullptr;
    QCheckBox* m_normalizedRules = nullptr;
};

// Page Boxes Setup: edits the real PageBoxes of the current page (mm).
class PageBoxesSetupDialog : public QDialog {
    Q_OBJECT
public:
    explicit PageBoxesSetupDialog(const PageBoxes& boxes, QWidget* parent = nullptr);
    PageBoxes pageBoxes() const { return m_result; }

private:
    void syncFromResult();
    void syncToResult();

    PageBoxes m_result;
    QDoubleSpinBox* m_trimW = nullptr;
    QDoubleSpinBox* m_trimH = nullptr;
    QDoubleSpinBox* m_mediaW = nullptr;
    QDoubleSpinBox* m_mediaH = nullptr;
    QDoubleSpinBox* m_marginTop = nullptr;
    QDoubleSpinBox* m_marginLeft = nullptr;
    QDoubleSpinBox* m_marginRight = nullptr;
    QDoubleSpinBox* m_marginBottom = nullptr;
    QCheckBox* m_cropEnabled = nullptr;
    QCheckBox* m_bleedEnabled = nullptr;
    QCheckBox* m_artEnabled = nullptr;
    QToolButton* m_linkMargins = nullptr;
    int m_trimAnchor = 4;
    int m_mediaAnchor = 4;
};

// Document Setup (distortion factors, percent).
class DocumentSetupDialog : public QDialog {
    Q_OBJECT
public:
    explicit DocumentSetupDialog(double verticalFactor, double horizontalFactor,
                                 QWidget* parent = nullptr);
    double verticalFactor() const;
    double horizontalFactor() const;

private:
    QDoubleSpinBox* m_vertical = nullptr;
    QDoubleSpinBox* m_horizontal = nullptr;
};

// About dialog reconstructed from the v24 capture.
class AboutDialog : public QDialog {
    Q_OBJECT
public:
    explicit AboutDialog(QWidget* parent = nullptr);
};

} // namespace ArtPlus
