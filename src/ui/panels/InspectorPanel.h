#pragma once

#include <QWidget>
#include <QLabel>
#include <QFormLayout>

namespace ArtPlus {

class CutMark;
class BearerBar;

class InspectorPanel : public QWidget {
    Q_OBJECT
public:
    explicit InspectorPanel(QWidget* parent = nullptr);

    void clearInspection();
    void showCutMark(const CutMark& mark);
    void showBearerBar(const BearerBar& mark);
    void editProperty(const QString& propertyName, const QString& value);
    void commitEdit();

    QLabel* titleLabel() const { return m_title; }
    QLabel* hintLabel() const { return m_hint; }
    QFormLayout* formLayout() const { return m_form; }

signals:
    void propertyChanged(const QString& propertyName, const QString& value);
    void editingFinished();

private:
    void clearForm();
    void addRow(const QString& label, const QString& value);
    static QString boxName(int pageBoxType);
    void commitPropertyChange(const QString& propertyName, const QString& value);

    QLabel* m_title = nullptr;
    QLabel* m_hint = nullptr;
    QFormLayout* m_form = nullptr;
    int m_currentRow = -1;
    bool m_isEditing = false;
    int m_lastComboIndex = -1;
};

} // namespace ArtPlus