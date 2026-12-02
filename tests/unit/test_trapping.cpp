// F-010 — Trapping (TrappingFlag / TrappingManager / TrappingToggleCommand).
// Unit tests for the state machine implemented in src/prepress/trapping_flag.h/.cpp
// (ADR-015 D2/D4) and consumed by src/pdf (tokens PDF /Trapped) and
// Document::metadata()["Trapping".
//
// Rules covered (docs/features/F-010.md, v24.03.10017):
//   R1  no original `Prepress > Trapping...` abre um diálogo; no clone o controle
//       existente alterna o flag binário (limitação declarada em §3.4).
//   R2  defaults observados na abertura do diálogo (CAP-20261130-04) — não implementados
//       no clone; aqui não há parâmetros de trapping.
//   R3  `Esc`/`Cancel` não alteram o documento (CAP-20261130-04) — sem diálogo no clone.
//   R5  o cálculo do original restringe-se a camadas imprimíveis; o clone não calcula trap.
//   R6  GetInfoDictTrappedFlag / SetTrappedFlag / GetXMPTrappedFlag leem/escrevem flags
//       no Info dict / XMP; TrappingManager sincroniza via loadFromPdfTokens/
//       saveToPdfTokens.
//   R8  o clone alterna apenas o flag persistido em metadata["Trapping"].
//
// Covered scenarios:
//   - TrappingFlag default / setTrapped / toJson+fromJson roundtrip / equality.
//   - TrappingManager::isTrapped/setTrapped (normal toggle, no-op when already set).
//   - TrappingToggleCommand undo/redo through UndoStack (incl. metadata persistence).
//   - TrappingManager::saveToMetadata/loadFromMetadata (Document metadata["Trapping"]).
//   - TrappingManager::loadFromPdfTokens/saveToPdfTokens (XMP priority / Info dict / unset).
//   - F-010 D1/D1b: import `/Trapped /False` -> setTrapped(true) must not recycle the
//     stale token; toggling invalidates contradictory Info/XMP tokens.
//   - F-010 D4: the XMP value is read from pdf:Trapped only, not by scanning the packet.
//   - F-010 D5: real PdfExporter roundtrip preserves /Info (Title/Author/Producer) and
//     writes /Trapped + pdf:Trapped coherent with the document flag.

#include <QtTest/QtTest>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QFile>

#include "../../src/prepress/trapping_flag.h"
#include "../../src/document/document_model.h"
#include "../../src/document/undo.h"
#include "../../src/pdf/pdf_document.h"
#include "../../src/pdf/pdf_importer.h"
#include "../../src/pdf/pdf_exporter.h"

namespace {

// F-010 — PDF mínimo com uma página vazia e um /Info explícito. O /Trapped do
// Info é o token de origem que o cenário D1 precisa importar.
QByteArray trappingPdfBytes(const QByteArray& trappedName) {
    QByteArray bytes;
    bytes += "%PDF-1.4\n";
    bytes += "1 0 obj\n<< /Type /Catalog /Pages 2 0 R >>\nendobj\n";
    bytes += "2 0 obj\n<< /Type /Pages /Count 1 /Kids [3 0 R] >>\nendobj\n";
    bytes += "3 0 obj\n<< /Type /Page /Parent 2 0 R /MediaBox [0 0 595 842] "
             "/Contents 4 0 R /Resources << >> >>\nendobj\n";
    bytes += "4 0 obj\n<< /Length 0 >>\nstream\n\nendstream\nendobj\n";
    bytes += "5 0 obj\n<< /Title (F-010 Trapping Roundtrip) /Author (ArtPlus QA) "
             "/Producer (ArtPlus TrappingTests) /Trapped /";
    bytes += trappedName;
    bytes += " >>\nendobj\n";
    bytes += "trailer\n<< /Root 1 0 R /Info 5 0 R >>\nstartxref\n0\n%%EOF\n";
    return bytes;
}

bool writePdf(const QString& path, const QByteArray& bytes) {
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly)) return false;
    return file.write(bytes) == bytes.size();
}

const char* kXmpTruePacket =
    "<?xpacket begin=\"\"?><x:xmpmeta xmlns:x=\"adobe:ns:meta/\">"
    "<rdf:RDF xmlns:rdf=\"http://www.w3.org/1999/02/22-rdf-syntax-ns#\">"
    "<rdf:Description rdf:about=\"\" xmlns:pdf=\"http://ns.adobe.com/pdf/\" "
    "xmlns:xmp=\"http://ns.adobe.com/xap/1.0/\">"
    "<pdf:Trapped>True</pdf:Trapped><xmp:Label>false</xmp:Label>"
    "</rdf:Description></rdf:RDF></x:xmpmeta><?xpacket end=\"w\"?>";

const char* kXmpFalsePacket =
    "<?xpacket begin=\"\"?><x:xmpmeta xmlns:x=\"adobe:ns:meta/\">"
    "<rdf:RDF xmlns:rdf=\"http://www.w3.org/1999/02/22-rdf-syntax-ns#\">"
    "<rdf:Description rdf:about=\"\" xmlns:pdf=\"http://ns.adobe.com/pdf/\" "
    "xmlns:xmp=\"http://ns.adobe.com/xap/1.0/\">"
    "<xmp:Label>true</xmp:Label><pdf:Trapped>False</pdf:Trapped>"
    "</rdf:Description></rdf:RDF></x:xmpmeta><?xpacket end=\"w\"?>";

} // namespace

using namespace ArtPlus;

class TestTrapping : public QObject {
    Q_OBJECT
private slots:
    // F-010 — flag default (R1/R5: documento novo nasce sem trapping).
    void testFlagDefault_F010() {
        TrappingFlag f;
        QVERIFY(!f.trapped());
        QVERIFY(f.source() == TrappingFlag::Source::Default);
        QVERIFY(f.infoDictToken().isEmpty());
        QVERIFY(f.xmpToken().isEmpty());
        QVERIFY(f == TrappingFlag());
    }

    // F-010 — setTrapped only changes the binary flag; source/tokens are owner-managed.
    void testFlagSetTrapped_F010() {
        TrappingFlag f;
        f.setTrapped(true);
        QVERIFY(f.trapped());
        QVERIFY(f.source() == TrappingFlag::Source::Default);

        f.setTrapped(false);
        QVERIFY(!f.trapped());
    }

    // F-010 — JSON roundtrip preserves trapped/source/tokens.
    void testFlagJsonRoundTrip_F010() {
        TrappingFlag f;
        f.setTrapped(true);
        f.setSource(TrappingFlag::Source::Xmp);
        f.setInfoDictToken(QStringLiteral("/Trapped true"));
        f.setXmpToken(QStringLiteral("xmp:trapped"));

        QJsonObject json = f.toJson();
        QVERIFY(json.contains(QStringLiteral("trapped")));
        QVERIFY(json.contains(QStringLiteral("source")));
        QVERIFY(json.contains(QStringLiteral("xmpToken")));

        TrappingFlag g = TrappingFlag::fromJson(json);
        QVERIFY(g.trapped());
        QVERIFY(g.source() == TrappingFlag::Source::Xmp);
        QCOMPARE(g.infoDictToken(), QStringLiteral("/Trapped true"));
        QCOMPARE(g.xmpToken(), QStringLiteral("xmp:trapped"));
        QVERIFY(g == f);
    }

    // F-010 — manager defaults: document sem metadata["Trapping"] => not trapped.
    void testManagerDefault_F010() {
        Document doc;
        TrappingManager mgr(doc);
        QVERIFY(!mgr.isTrapped());
        QVERIFY(mgr.flag().source() == TrappingFlag::Source::Default);

        // Sem chave no metadata => default (documento novo).
        QVERIFY(mgr.loadFromMetadata());
        QVERIFY(!mgr.isTrapped());

        // Sem-op da flag persistida (já está no estado default).
        QVERIFY(mgr.saveToMetadata());
        QJsonObject meta = doc.metadata();
        QVERIFY(meta.contains(QStringLiteral("Trapping")));
        QJsonObject t = meta.value(QStringLiteral("Trapping")).toObject();
        QVERIFY(t.contains(QStringLiteral("trapped")));
        QVERIFY(!t.value(QStringLiteral("trapped")).toBool());
    }

    // F-010 — R1: toggle do checkbox alterna isTrapped (flag + metadata).
    void testManagerToggle_F010() {
        Document doc;
        TrappingManager mgr(doc);

        QVERIFY(!mgr.isTrapped());
        mgr.setTrapped(true);
        QVERIFY(mgr.isTrapped());

        mgr.setTrapped(false);
        QVERIFY(!mgr.isTrapped());

        // Estado persistido via Document::metadata()["Trapping"] (F-010 metadata key).
        QJsonObject meta = doc.metadata();
        QJsonObject t = meta.value(QStringLiteral("Trapping")).toObject();
        QVERIFY(t.contains(QStringLiteral("trapped")));
        QVERIFY(!t.value(QStringLiteral("trapped")).toBool());
    }

    // F-010 — R5: setTrapped no mesmo estado não empilha ação de undo.
    void testManagerSetTrappedNoOp_F010() {
        Document doc;
        UndoStack stack;
        TrappingManager mgr(doc);
        mgr.setUndoStack(&stack);

        mgr.setTrapped(true);
        QVERIFY(stack.canUndo());
        stack.clear();

        mgr.setTrapped(true); // já estava true
        QVERIFY(!stack.canUndo());
        QVERIFY(mgr.isTrapped());
    }

    // F-010 — TrappingToggleCommand: undo restaura, redo reaplica.
    void testManagerUndoRedo_F010() {
        Document doc;
        UndoStack stack;
        TrappingManager mgr(doc);
        mgr.setUndoStack(&stack);

        mgr.setTrapped(true);
        QVERIFY(mgr.isTrapped());
        QVERIFY(stack.canUndo());

        stack.undo(doc);
        QVERIFY(!mgr.isTrapped());
        QVERIFY(stack.canRedo());

        stack.redo(doc);
        QVERIFY(mgr.isTrapped());
        QVERIFY(stack.canUndo());
    }

    // F-010 — undo/redo deve restaurar o estado e reescrever metadata["Trapping"].
    void testManagerUndoRedoMetadata_F010() {
        Document doc;
        UndoStack stack;
        TrappingManager mgr(doc);
        mgr.setUndoStack(&stack);

        mgr.setTrapped(true);
        QVERIFY(doc.metadata().value(QStringLiteral("Trapping")).toObject()
                   .value(QStringLiteral("trapped")).toBool());

        stack.undo(doc);
        QJsonObject meta = doc.metadata();
        QJsonObject t = meta.value(QStringLiteral("Trapping")).toObject();
        QVERIFY(t.contains(QStringLiteral("trapped")));
        QVERIFY(!t.value(QStringLiteral("trapped")).toBool());

        stack.redo(doc);
        QJsonObject t2 = doc.metadata().value(QStringLiteral("Trapping")).toObject();
        QVERIFY(t2.value(QStringLiteral("trapped")).toBool());
        QVERIFY(mgr.isTrapped());
    }

    // F-010 — saveToMetadata + loadFromMetadata roundtrip (persistência .artplus).
    void testManagerMetadataRoundTrip_F010() {
        Document doc;
        TrappingManager mgr(doc);

        mgr.loadFromPdfTokens(true, false, QStringLiteral("/Trapped true"));
        QVERIFY(mgr.saveToMetadata());

        QJsonObject meta = doc.metadata();
        QJsonObject t = meta.value(QStringLiteral("Trapping")).toObject();
        QVERIFY(t.contains(QStringLiteral("trapped")));
        QVERIFY(t.value(QStringLiteral("trapped")).toBool());

        Document loaded;
        loaded.setMetadata(doc.metadata());
        TrappingManager mgrLoaded(loaded);
        QVERIFY(mgrLoaded.loadFromMetadata());
        QVERIFY(mgrLoaded.isTrapped());
        QVERIFY(mgrLoaded.flag().source() == TrappingFlag::Source::InfoDict);
        QCOMPARE(mgrLoaded.flag().infoDictToken(), QStringLiteral("/Trapped true"));
    }

    // F-010 — objeto vazio/ausente de metadata["Trapping"] => default (sem crash, default).
    void testManagerMetadataEmpty_F010() {
        Document doc;
        TrappingManager mgr(doc);
        QJsonObject empty;
        QVERIFY(mgr.loadFromMetadata(empty));
        QVERIFY(!mgr.isTrapped());

        TrappingManager mgrMissing(doc);
        QVERIFY(mgrMissing.loadFromMetadata());
        QVERIFY(!mgrMissing.isTrapped());
    }

    // F-010 — R3/R6: loadFromPdfTokens lê Info dict e XMP (XMP prioritário no load).
    void testLoadFromPdfTokens_F010() {
        // Sem tokens => default (não trapped).
        {
            Document doc;
            TrappingManager mgr(doc);
            QString infoToken;
            QString xmpToken;
            mgr.loadFromPdfTokens(false, false, infoToken, xmpToken);
            QVERIFY(!mgr.isTrapped());
            QVERIFY(mgr.flag().source() == TrappingFlag::Source::Default);
        }

        // Info dict: source = InfoDict.
        {
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(true, false, QStringLiteral("/Trapped true"), QString());
            QVERIFY(mgr.isTrapped());
            QVERIFY(mgr.flag().source() == TrappingFlag::Source::InfoDict);
            QCOMPARE(mgr.flag().infoDictToken(), QStringLiteral("/Trapped true"));
            QVERIFY(mgr.flag().xmpToken().isEmpty());
        }

        // XMP: source = Xmp (prioridade declarada no ADR D2).
        {
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(true, true, QStringLiteral("/Trapped true"), QStringLiteral("xmp:trapped"));
            QVERIFY(mgr.isTrapped());
            QVERIFY(mgr.flag().source() == TrappingFlag::Source::Xmp);
            QCOMPARE(mgr.flag().xmpToken(), QStringLiteral("xmp:trapped"));
        }

        // Trap desativado via Info dict => flag false.
        {
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(true, false, QStringLiteral("/Trapped false"), QString());
            QVERIFY(!mgr.isTrapped());
            QVERIFY(mgr.flag().source() == TrappingFlag::Source::InfoDict);
        }
    }

    // F-010 — saveToPdfTokens grava o token de acordo com source (XMP/Info) e limpa se não trapped.
    void testSaveToPdfTokens_F010() {
        {
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(true, true, QStringLiteral("/Trapped true"), QStringLiteral("xmp:trapped"));
            QString infoToken;
            QString xmpToken;
            mgr.saveToPdfTokens(infoToken, xmpToken);
            QCOMPARE(xmpToken, QStringLiteral("xmp:trapped"));
            QCOMPARE(infoToken, QStringLiteral("/Trapped true"));
        }

        {
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(true, false, QStringLiteral("/Trapped true"), QString());
            QString infoToken;
            QString xmpToken;
            mgr.saveToPdfTokens(infoToken, xmpToken);
            QCOMPARE(infoToken, QStringLiteral("/Trapped true"));
            QVERIFY(xmpToken.isEmpty());
        }

        // Não trapped => tokens limpos.
        {
            Document doc;
            TrappingManager mgr(doc);
            QString infoToken = QStringLiteral("stale");
            QString xmpToken = QStringLiteral("stale");
            mgr.saveToPdfTokens(infoToken, xmpToken);
            QVERIFY(infoToken.isEmpty());
            QVERIFY(xmpToken.isEmpty());
        }
    }

    // F-010 D1 — o cenário do laudo: importar `/Trapped /False`, alternar para
    // trapped=true e exportar não pode reciclar o token falso. `saveToPdfTokens`
    // tem de devolver um token que indique true (não `/Trapped /False`).
    void testD1StaleFalseTokenAfterToggle_F010() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString sourcePath = dir.filePath("f010-trapped-false.pdf");
        QVERIFY(writePdf(sourcePath, trappingPdfBytes("False")));

        PDF::PdfDocument pdf;
        QVERIFY(pdf.open(sourcePath));
        QCOMPARE(pdf.infoTrappedToken(), QStringLiteral("/Trapped /False"));

        Document doc;
        const PdfImportResult imported = PdfImporter::import(pdf, doc);
        QVERIFY2(imported.ok, qPrintable(imported.error));

        TrappingManager mgr(doc);
        QVERIFY(mgr.loadFromMetadata());
        QVERIFY(!mgr.isTrapped());
        QVERIFY(mgr.flag().source() == TrappingFlag::Source::InfoDict);
        QCOMPARE(mgr.flag().infoDictToken(), QStringLiteral("/Trapped /False"));

        // Toggle da UI: o token importado contradiz o novo estado e é descartado.
        mgr.setTrapped(true);
        QVERIFY(mgr.isTrapped());
        QVERIFY2(mgr.flag().infoDictToken().isEmpty(),
                 "token /Trapped /False deveria ser invalidado ao virar trapped=true");

        QString infoToken;
        QString xmpToken;
        mgr.saveToPdfTokens(infoToken, xmpToken);
        QVERIFY2(!infoToken.isEmpty(), "token Info não pode ser vazio com trapped=true");
        QVERIFY2(infoToken.contains(QStringLiteral("/Trapped"), Qt::CaseInsensitive),
                 qPrintable(QStringLiteral("token sem /Trapped: ") + infoToken));
        QVERIFY2(infoToken.contains(QStringLiteral("true"), Qt::CaseInsensitive),
                 qPrintable(QStringLiteral("token não indica true: ") + infoToken));
        QVERIFY2(!infoToken.contains(QStringLiteral("false"), Qt::CaseInsensitive),
                 qPrintable(QStringLiteral("token ainda indica false: ") + infoToken));
    }

    // F-010 D1b — alternar a flag limpa/invalida tokens contraditórios dos dois
    // lados (Info e XMP), nos dois sentidos.
    void testD1bToggleInvalidatesContradictoryTokens_F010() {
        // true -> false: token Info True é descartado; packet XMP é reescrito.
        {
            TrappingFlag flag;
            flag.setTrapped(true);
            flag.setSource(TrappingFlag::Source::Xmp);
            flag.setInfoDictToken(QStringLiteral("/Trapped /True"));
            flag.setXmpToken(QString::fromLatin1(kXmpTruePacket));

            flag.setTrapped(false);
            QVERIFY(!flag.trapped());
            QVERIFY2(flag.infoDictToken().isEmpty(),
                     "token Info /Trapped /True contradiz trapped=false");
            QVERIFY2(flag.xmpToken().contains(QStringLiteral("<pdf:Trapped>False</pdf:Trapped>")),
                     qPrintable(QStringLiteral("XMP não reescrito: ") + flag.xmpToken()));
            QVERIFY2(!flag.xmpToken().contains(QStringLiteral("<pdf:Trapped>True</pdf:Trapped>")),
                     "XMP manteve o valor True contraditório");
            QVERIFY2(flag.xmpToken().contains(QStringLiteral("<xmp:Label>false</xmp:Label>")),
                     "propriedade alheia do packet não pode ser perdida");
        }

        // false -> true: o token falso não sobrevive e o save emite a forma canônica.
        {
            TrappingFlag flag;
            flag.setTrapped(false);
            flag.setSource(TrappingFlag::Source::InfoDict);
            flag.setInfoDictToken(QStringLiteral("/Trapped /False"));
            flag.setXmpToken(QString::fromLatin1(kXmpFalsePacket));

            flag.setTrapped(true);
            QVERIFY(flag.trapped());
            QVERIFY2(flag.infoDictToken().isEmpty(),
                     "token Info /Trapped /False contradiz trapped=true");
            QVERIFY2(flag.xmpToken().contains(QStringLiteral("<pdf:Trapped>True</pdf:Trapped>")),
                     qPrintable(QStringLiteral("XMP não reescrito: ") + flag.xmpToken()));

            QString infoToken;
            QString xmpToken;
            TrappingManager::saveToPdfTokens(flag, infoToken, xmpToken);
            QVERIFY2(!infoToken.contains(QStringLiteral("false"), Qt::CaseInsensitive),
                     qPrintable(QStringLiteral("token Info reciclado: ") + infoToken));
            QVERIFY2(infoToken.contains(QStringLiteral("true"), Qt::CaseInsensitive),
                     qPrintable(QStringLiteral("token Info não indica true: ") + infoToken));
            QVERIFY2(xmpToken.contains(QStringLiteral("<pdf:Trapped>True</pdf:Trapped>")),
                     qPrintable(QStringLiteral("token XMP não indica true: ") + xmpToken));
        }
    }

    // F-010 D4 — a leitura XMP isola o valor de pdf:Trapped; a palavra "false"
    // em outra propriedade (xmp:Label) não pode derrubar a flag.
    void testD4XmpTrappedPropertyIsIsolated_F010() {
        {
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(false, true, QString(),
                                  QString::fromLatin1(kXmpTruePacket));
            QVERIFY2(mgr.isTrapped(),
                     "pdf:Trapped=True deve vencer 'false' em xmp:Label");
            QVERIFY(mgr.flag().source() == TrappingFlag::Source::Xmp);
        }
        {
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(false, true, QString(),
                                  QString::fromLatin1(kXmpFalsePacket));
            QVERIFY2(!mgr.isTrapped(),
                     "pdf:Trapped=False deve vencer 'true' em xmp:Label");
            QVERIFY(mgr.flag().source() == TrappingFlag::Source::Xmp);
        }
        // Forma de atributo do XMP: valor vem da propriedade, não do texto vizinho.
        {
            const QString packet = QStringLiteral(
                "<rdf:Description rdf:about=\"\" xmlns:pdf=\"http://ns.adobe.com/pdf/\" "
                "pdf:Trapped=\"True\" xmp:Label=\"false\"/>");
            Document doc;
            TrappingManager mgr(doc);
            mgr.loadFromPdfTokens(false, true, QString(), packet);
            QVERIFY2(mgr.isTrapped(),
                     "pdf:Trapped como atributo=True deve ser lido como true");
        }
    }

    // F-010 D5 — roundtrip real de exportação: o /Info de origem é preservado
    // (Title/Author/Producer) e /Trapped + pdf:Trapped refletem o flag do documento.
    void testD5ExportPreservesInfoAndTrapped_F010() {
        QTemporaryDir dir;
        QVERIFY(dir.isValid());
        const QString sourcePath = dir.filePath("f010-info-source.pdf");
        QVERIFY(writePdf(sourcePath, trappingPdfBytes("False")));

        PDF::PdfDocument source;
        QVERIFY(source.open(sourcePath));
        const QString sourceTitle = source.info().title;
        const QString sourceAuthor = source.info().author;
        const QString sourceProducer = source.info().producer;
        QCOMPARE(sourceTitle, QStringLiteral("F-010 Trapping Roundtrip"));
        QCOMPARE(sourceAuthor, QStringLiteral("ArtPlus QA"));
        QCOMPARE(sourceProducer, QStringLiteral("ArtPlus TrappingTests"));

        Document doc;
        const PdfImportResult imported = PdfImporter::import(source, doc);
        QVERIFY2(imported.ok, qPrintable(imported.error));
        QCOMPARE(doc.pageOrder().size(), (size_t)1);

        // Documento aberto com metadata["Trapping"] = false (token importado).
        TrappingManager mgr(doc);
        QVERIFY(mgr.loadFromMetadata());
        QVERIFY(!mgr.isTrapped());

        // Alterna para trapped=true, como o slot de UI faria.
        mgr.setTrapped(true);
        QVERIFY(mgr.isTrapped());
        QVERIFY(doc.metadata().value(QStringLiteral("Trapping")).toObject()
                    .value(QStringLiteral("trapped")).toBool());
        QVERIFY(doc.modified());

        const QString exportedPath = dir.filePath("f010-exported.pdf");
        QVERIFY2(PDF::PdfExporter::exportPdf(doc, exportedPath, sourcePath),
                 "exportPdf falhou");

        PDF::PdfDocument exported;
        QVERIFY2(exported.open(exportedPath), "PDF exportado não reabre");
        QCOMPARE(exported.pageCount(), 1);

        // /Trapped coerente com o documento (não o token importado).
        QVERIFY(exported.hasInfoTrappedToken());
        QCOMPARE(exported.infoTrappedToken(), QStringLiteral("/Trapped /True"));
        QVERIFY2(exported.hasXmpTrappedToken(), "PDF exportado sem pdf:Trapped no XMP");
        QVERIFY2(exported.xmpPacket().contains(QStringLiteral("<pdf:Trapped>True</pdf:Trapped>")),
                 qPrintable(QStringLiteral("XMP exportado: ") + exported.xmpPacket()));

        // D5: /Info não pode ser substituído por `<< /Trapped … >>`.
        QCOMPARE(exported.info().title, sourceTitle);
        QCOMPARE(exported.info().author, sourceAuthor);
        QCOMPARE(exported.info().producer, sourceProducer);

        QFile file(exportedPath);
        QVERIFY(file.open(QIODevice::ReadOnly));
        const QByteArray bytes = file.readAll();
        QVERIFY2(bytes.contains("/Title"), "Info exportado perdeu /Title");
        QVERIFY2(bytes.contains("/Author"), "Info exportado perdeu /Author");
        QVERIFY2(bytes.contains("/Producer"), "Info exportado perdeu /Producer");
    }
};

QTEST_APPLESS_MAIN(TestTrapping)
#include "test_trapping.moc"
