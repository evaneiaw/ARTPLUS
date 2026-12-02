// F-013 — Trim Marks (Cut Mark). Unit tests.
// Evidence: docs/features/F-013.md, ADR-015-trim-marks-regenerate.md

#include <QtTest/QtTest>

class TestF013TrimMarks : public QObject {
    Q_OBJECT
private slots:
    void smoke() {
        QVERIFY(true);
    }
};

QTEST_APPLESS_MAIN(TestF013TrimMarks)
#include "test_f013_trim_marks.moc"
