// F-012 — behavioral unit coverage for the implemented DocumentEdit APIs.
#include "document/document_model.h"
#include "document/expander.h"
#include "document/stroke_properties.h"
#include "document/z_order_restructurer.h"
#include "prepress/gravure_exporter.h"

#include <QtTest/QtTest>
#include <QFile>
#include <QTemporaryDir>

#include <algorithm>
#include <memory>
#include <vector>

using namespace ArtPlus;

class DocumentEditF012Tests : public QObject {
    Q_OBJECT

private:
    static std::shared_ptr<PathObject> addPath(Document& document,
                                               const QPointF& from = QPointF(0, 0),
                                               const QPointF& to = QPointF(10, 5))
    {
        auto path = std::make_shared<PathObject>();
        path->addMove(from);
        path->addLine(to);
        document.addObject(path);
        return path;
    }

private slots:
    void zOrder_forwardAndBackwardMoveOneTopLevelNeighbor()
    {
        Document document;
        const auto first = addPath(document);
        const auto middle = addPath(document);
        const auto last = addPath(document);
        ZOrderRestructurer zOrder(document);

        zOrder.bringForward({middle->id()});
        QCOMPARE(document.zOrderTopLevel(),
                 (std::vector<ObjectId>{first->id(), last->id(), middle->id()}));

        zOrder.sendBackward({middle->id()});
        QCOMPARE(document.zOrderTopLevel(),
                 (std::vector<ObjectId>{first->id(), middle->id(), last->id()}));

        // Boundary objects cannot move beyond the ends of the top-level order.
        zOrder.sendBackward({first->id()});
        zOrder.bringForward({last->id()});
        QCOMPARE(document.zOrderTopLevel(),
                 (std::vector<ObjectId>{first->id(), middle->id(), last->id()}));
    }

    void zOrder_toFrontAndToBackMoveObjectsToExtremes()
    {
        Document document;
        const auto first = addPath(document);
        const auto middle = addPath(document);
        const auto last = addPath(document);
        ZOrderRestructurer zOrder(document);

        zOrder.bringToFront({first->id()});
        QCOMPARE(document.zOrderTopLevel(),
                 (std::vector<ObjectId>{middle->id(), last->id(), first->id()}));

        zOrder.sendToBack({first->id()});
        QCOMPARE(document.zOrderTopLevel(),
                 (std::vector<ObjectId>{first->id(), middle->id(), last->id()}));
    }

    void strokeProperties_acceptsOnlyExistingPathObjects()
    {
        Document document;
        const auto path = addPath(document);
        auto text = std::make_shared<TextObject>();
        document.addObject(text);
        StrokeProperties stroke(document);

        QVERIFY(stroke.isStrokable(path->id()));
        QVERIFY(!stroke.isStrokable(text->id()));
        QVERIFY(!stroke.isStrokable(0)); // No object with this ID exists.
    }

    void strokeProperties_applyAndFlagsRoundTripImplementedFields()
    {
        Document document;
        const auto path = addPath(document);
        StrokeProperties stroke(document);

        StrokeFlags requested;
        requested.width = true;
        requested.dash = true;
        requested.paint = true;
        stroke.apply(path->id(), requested, 2.75, {3.0, 1.5}, 0.5);

        const FillStroke& actual = path->fillStroke();
        QVERIFY(qAbs(actual.strokeWidth - 2.75f) < 0.0001f);
        QCOMPARE(actual.dashPattern.size(), size_t(2));
        QVERIFY(qAbs(actual.dashPattern[0] - 3.0f) < 0.0001f);
        QVERIFY(qAbs(actual.dashPattern[1] - 1.5f) < 0.0001f);
        QVERIFY(qAbs(actual.dashOffset - 0.5f) < 0.0001f);
        QCOMPARE(actual.stroke.type, Color::Type::CMYK);
        QCOMPARE(actual.stroke.components.size(), qsizetype(4));
        QVERIFY(qAbs(actual.stroke.components[3] - 1.0f) < 0.0001f);
        QVERIFY(qAbs(actual.strokeAlpha - 1.0f) < 0.0001f);

        const StrokeFlags actualFlags = stroke.flags(path->id());
        QVERIFY(actualFlags.width);
        QVERIFY(actualFlags.dash);
        QVERIFY(actualFlags.paint);
        QVERIFY(!actualFlags.cap);
        QVERIFY(!actualFlags.join);
        QVERIFY(!actualFlags.miter);
    }

    void expander_reinsertsExistingObjectAtRootTop()
    {
        Document document;
        const auto first = addPath(document);
        const auto cloned = addPath(document);
        const auto last = addPath(document);
        Expander expander(document);

        expander.insertClonedObject(cloned->id(), true);

        QCOMPARE(document.zOrderTopLevel(),
                 (std::vector<ObjectId>{first->id(), last->id(), cloned->id()}));
        const auto& zOrder = document.zOrderTopLevel();
        QVERIFY(std::count(zOrder.begin(), zOrder.end(), cloned->id()) == 1);
    }

    void gravureExporter_writesTiffHeaderAndFinishesProgressForNonEmptyBounds()
    {
        Document document;
        const auto path = addPath(document, QPointF(0, 0), QPointF(12, 8));
        QVERIFY(!path->boundingBox().isEmpty());

        QTemporaryDir temporaryDirectory;
        QVERIFY(temporaryDirectory.isValid());
        const QString outputPath =
            temporaryDirectory.filePath(QStringLiteral("f012-gravure.tiff"));

        ExportedGravureTIFFProperties properties;
        properties.resolutionDpi = 72;
        std::vector<int> progress;
        GravureExporter exporter(document);

        QVERIFY(exporter.exportTIFF(outputPath, properties,
                                    [&progress](int percent) {
                                        progress.push_back(percent);
                                    }));

        QFile output(outputPath);
        QVERIFY(output.open(QIODevice::ReadOnly));
        const QByteArray header = output.read(4);
        QCOMPARE(header.size(), qsizetype(4));
        QCOMPARE(header.left(2), QByteArray("II", 2));
        QCOMPARE(static_cast<quint8>(header[2]), quint8(42));
        QCOMPARE(static_cast<quint8>(header[3]), quint8(0));
        QVERIFY(!progress.empty());
        QCOMPARE(progress.back(), 100);
    }

    void gravureExporter_rejectsAnEmptyDocument()
    {
        Document document;
        QTemporaryDir temporaryDirectory;
        QVERIFY(temporaryDirectory.isValid());
        const QString outputPath =
            temporaryDirectory.filePath(QStringLiteral("empty-gravure.tiff"));
        GravureExporter exporter(document);

        QVERIFY(!exporter.exportTIFF(outputPath, exporter.defaultProperties()));
        QVERIFY(!QFile::exists(outputPath));
    }
};

QTEST_APPLESS_MAIN(DocumentEditF012Tests)
#include "test_document_edit_f012.moc"
