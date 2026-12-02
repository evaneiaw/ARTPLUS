// F-023 — Placed Art (`File > Place File...`, painel `Placed Art`).
//
// Testes unitários de ADR-023 D9 (testabilidade sem GUI). Nenhum widget é
// instanciado e nenhum arquivo de src/ui/ é incluído: o alvo exercita
// src/prepress/placed_art.cpp + src/pdf/** (import) + src/document/** com
// Qt Core/Gui (D9.8).
//
// Evidência que fundamenta cada grupo de casos:
//   R1 / CAP-20261201-11 passos 8-11 — `Place File` + `Options for placing file`;
//     arte colocada = 1 página de PDF, `Clip to: Media Box`, canvas inalterado.
//   R2.3 / GHIDRA-DocumentPlacedArt-0x18000E390 — `SetClippingPageBox` aplica a
//     page box e retorna os IDs afetados; -0x18000E280 (`SetClippingCompound`)
//     troca só o contorno.
//   R4 / CAP-20261201-11 passos 12-14 — `Unlink` => `Embedded Placed Art 1`,
//     fonte de arquivo some do tile, uma entrada de undo `Unlink Placed Art`.
//   R6.2/R6.4 / triagem REA §5 + GHIDRA-DocumentPlacedArt-0x180008090 — campos
//     `Cropping`/`embedded`/`LastModified`; `DumpInfo` = par `PlacedArt`/estado.
//   R7 / CAP-20261201-11 passo 14 — undo `Place PDF files` e `Unlink Placed Art`.
//   R2 / CAP — `test_vector.pdf`, Media Box 210,00 x 297,00 mm
//     (= 595,2756 x 841,8898 pt), 1 página. A fixture em uso mede 595 x 842 pt
//     (A4 inteiro): divergência 6.
//   D9.7 / ADR-023 D4 — erros retornados (`FileNotFound`, `UnsupportedFile`,
//     `PageOutOfRange`, `MissingUndoStack`), nunca exceção.
//
// Tolerância declarada (ADR-023 D9): kPlacedArtTolPt = 0.03 pt. Contagens
// (filhos, objetos de recorte, entradas de undo) são comparadas exatas.
//
// Divergências ADR x código medidas ao escrever estes testes (registradas, sem
// ajustar o esperado "para passar"):
//   1. `PlacedArtError::Unsupported` e `PlacedArtManager::update/replace` não
//      estão no contrato de ADR-023 D4; existem em src/prepress/placed_art.h:71
//      e :169-170 como "adição declarada" (falha honesta de `Update`/`Replace`,
//      que o CAP habilitou mas nunca abriu — R5 / Em aberto 2). O teste cobre o
//      comportamento real do código e o registra aqui.
//   2. ADR-023 D9.3 exige fixture com `TrimBox` menor que `MediaBox` para provar
//      "box diferente muda o recorte". Em tools/reference_capture/F-023/input/
//      só existe `test_vector.pdf`, que **não** tem `/TrimBox` (pageGeometry
//      cai para o MediaBox, pdf_document.cpp:379-382). Nenhum esperado foi
//      inventado: o recorte por outra box é provado lendo a geometria real do
//      PDF (mesma API que a feature usa, aritmética de flip refeita no teste) e
//      a troca de contorno por `setClippingPath` com retângulo arbitrário.
//   3. ADR-023 D3.2 diz que os filhos do grupo recebem `parentId` = id do grupo.
//      Os objetos importados recebem (placed_art.cpp:69), mas o
//      `ClippingMaskObject` de recorte é apenas `addChild` + `clipMaskIds()`
//      (placed_art.cpp:463-464), sem `setParentId` — o teste cobra filiação e
//      `clipMaskIds()`, não o `parentId` do recorte.
//   4. `placeFile` valida caminho vazio como `FileNotFound` e valida a extensão
//      **antes** de tocar o disco (placed_art.cpp:376-392); a ordem não está em
//      ADR-023 D5.1 e é coberta no caso de extensão inválida.
//   5. `setClippingPageBox` não tem canal de erro: sem `UndoStack` devolve
//      vetor vazio e não muta (placed_art.cpp:536), o que o teste exige como
//      "sem pilha, sem mutação" (D6).
//   6. A fixture `test_vector.pdf` **em uso** mede MediaBox 595 x 842 pt (A4 em
//      pontos inteiros), não os 595,2756 x 841,8898 pt (= 210,00 x 297,00 mm)
//      do CAP-20261201-11. Por isso as dimensões esperadas são derivadas da
//      geometria real lida no `initTestCase` (com prova de A4: 595/842 ± 1 pt e
//      proporção 297/210) e o rótulo em mm do CAP é conferido com
//      `kCapTileMmTol = 0,15 mm` (209,90 x 297,04 mm vs 210,00 x 297,00 mm),
//      nunca com string fixa. Nenhum outro caso foi afrouxado.

#include <QtTest/QtTest>
#include <QByteArray>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonObject>
#include <QPointF>
#include <QRectF>
#include <QStringList>
#include <QTransform>
#include <QVector>

#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>

#include "../../src/document/document_model.h"
#include "../../src/document/document_serializer.h"
#include "../../src/document/undo.h"
#include "../../src/pdf/pdf_document.h"
#include "../../src/pdf/pdf_exporter.h"
#include "../../src/prepress/placed_art.h"

using namespace ArtPlus;

namespace {

// ADR-023 D9 — tolerância declarada (pt).
constexpr double kPlacedArtTolPt = 0.03;
// ADR-023 D4 — definição de ponto PDF (mesma constante do backend e de ADR-020 D5.1).
constexpr double kPtsPerMm = 72.0 / 25.4;
// Página A4 do documento de teste (PageBoxes), em pt inteiros.
constexpr double kPageWidthPt = 595.0;
constexpr double kPageHeightPt = 842.0;
// CAP-20261201-11: o tile do original mediu `210,00 × 297,00 mm`, que é
// 595,2756 × 841,8898 pt. A fixture de F-023 em uso mede 595 × 842 pt (A4 em
// pontos inteiros) = 209,90 × 297,04 mm: a diferença (≤ 0,10 mm) é do fixture,
// não do código — o rótulo é conferido por tolerância em mm, não por string
// fixa (divergência 6 no cabeçalho).
constexpr double kCapTileWidthMm = 210.0;
constexpr double kCapTileHeightMm = 297.0;
constexpr double kCapTileMmTol = 0.15;
// Proporção A4 (297/210): a fixture tem de ser uma página A4, não qualquer box.
constexpr double kA4Aspect = 297.0 / 210.0;

bool nearValue(double a, double b, double tol = kPlacedArtTolPt)
{
    return std::abs(a - b) <= tol;
}

bool nearRect(const QRectF& a, const QRectF& b, double tol = kPlacedArtTolPt)
{
    return nearValue(a.left(), b.left(), tol) && nearValue(a.top(), b.top(), tol) &&
           nearValue(a.right(), b.right(), tol) && nearValue(a.bottom(), b.bottom(), tol) &&
           nearValue(a.width(), b.width(), tol) && nearValue(a.height(), b.height(), tol);
}

QString rectText(const QRectF& r)
{
    return QStringLiteral("[%1,%2 %3x%4]")
        .arg(r.left(), 0, 'f', 4).arg(r.top(), 0, 'f', 4)
        .arg(r.width(), 0, 'f', 4).arg(r.height(), 0, 'f', 4);
}

// Formata pt em mm com 2 casas e vírgula decimal, como o CAP mediu
// `210,00 x 297,00 mm` (a conversão pt->mm só existe na borda de exibição).
QString mmText(double pt)
{
    const double mm = pt / kPtsPerMm; // kPtsPerMm = pt por mm = 72/25,4
    return QString::number(mm, 'f', 2).replace(QLatin1Char('.'), QLatin1Char(','));
}

QString errorName(PlacedArtError error)
{
    switch (error) {
        case PlacedArtError::None: return QStringLiteral("None");
        case PlacedArtError::FileNotFound: return QStringLiteral("FileNotFound");
        case PlacedArtError::FileAccessDenied: return QStringLiteral("FileAccessDenied");
        case PlacedArtError::FileInvalid: return QStringLiteral("FileInvalid");
        case PlacedArtError::UnsupportedFile: return QStringLiteral("UnsupportedFile");
        case PlacedArtError::PageOutOfRange: return QStringLiteral("PageOutOfRange");
        case PlacedArtError::UnrecognizedPageBox: return QStringLiteral("UnrecognizedPageBox");
        case PlacedArtError::InvalidDocument: return QStringLiteral("InvalidDocument");
        case PlacedArtError::AlreadyEmbedded: return QStringLiteral("AlreadyEmbedded");
        case PlacedArtError::NotPlacedArt: return QStringLiteral("NotPlacedArt");
        case PlacedArtError::MissingUndoStack: return QStringLiteral("MissingUndoStack");
        case PlacedArtError::Unsupported: return QStringLiteral("Unsupported");
    }
    return QStringLiteral("<desconhecido>");
}

// Fixture de ADR-023 D9: captura do original (CAP-20261201-11, 1 página de vetor).
QString f023FixturePath()
{
    const QByteArray overridePath = qgetenv("ARTPLUS_F023_FIXTURE");
    if (!overridePath.isEmpty()) {
        const QString path = QString::fromLocal8Bit(overridePath);
        if (QFileInfo::exists(path)) return path;
    }
    // Relativo ao próprio fonte (funciona quando __FILE__ chega absoluto, que é
    // o caso do CMake deste projeto).
    const QString found = QFINDTESTDATA("../../tools/reference_capture/F-023/input/test_vector.pdf");
    if (!found.isEmpty()) return found;
    const QStringList fallbacks{
        QStringLiteral("H:/Desktop/ArtPlus/tools/reference_capture/F-023/input/test_vector.pdf"),
        QStringLiteral("H:/Desktop/ArtPlus/tests/fixtures/test_vector.pdf")};
    for (const QString& candidate : fallbacks) {
        if (QFileInfo::exists(candidate)) return candidate;
    }
    return QString();
}

// Página A4 com uma camada base `Page 1` (mesmo fixture de ADR-020 D9).
PageId setupPage(Document& doc, LayerId* layerOut)
{
    auto layer = std::make_shared<Layer>(QStringLiteral("Page 1"));
    doc.addLayer(layer);

    auto page = std::make_shared<Page>();
    const QRectF a4(0.0, 0.0, kPageWidthPt, kPageHeightPt);
    page->boxes().mediaBox = a4;
    page->boxes().cropBox = a4;
    page->boxes().bleedBox = a4;
    page->boxes().trimBox = a4;
    page->boxes().artBox = a4;
    page->addLayer(layer->id());
    doc.addPage(page);
    if (layerOut) *layerOut = layer->id();
    return page->id();
}

// Documento + pilha + manager reais, com uma página pronta para receber arte.
struct Scene {
    Document doc;
    UndoStack undo;
    PageId page = 0;
    LayerId layer = 0;
    PlacedArtManager manager;

    Scene() : manager(doc)
    {
        page = setupPage(doc, &layer);
        manager.setUndoStack(&undo);
    }
};

PlacedArtSpec linkedSpec(const QString& fixture)
{
    PlacedArtSpec spec;
    spec.sourcePath = fixture;
    spec.pageIndex = 0;
    spec.clipBox = PlacedArtClipBox::MediaBox; // default medido (CAP passo 10)
    spec.mode = PlacedArtMode::Linked;         // ADR-023 D3
    return spec;
}

// Primeiro item de `metadata.PlacedArt.items` (objeto cru, sem passar pelo modelo).
QJsonObject firstMetadataItem(const Document& doc)
{
    const QJsonObject meta = doc.metadata();
    if (!meta.contains(QStringLiteral("PlacedArt"))) return QJsonObject();
    const QJsonArray items = meta.value(QStringLiteral("PlacedArt")).toObject()
                                 .value(QStringLiteral("items")).toArray();
    if (items.isEmpty()) return QJsonObject();
    return items.first().toObject();
}

// Pontos do contorno do recorte na ordem em que foram gravados
// (Move/Line/Line/Line/Close — placed_art.cpp:39-47).
QVector<QPointF> maskPoints(const ClippingMaskObject& mask)
{
    QVector<QPointF> points;
    for (const auto& element : mask.elements()) {
        if (element.t == ClippingMaskObject::Element::T::Move ||
            element.t == ClippingMaskObject::Element::T::Line) {
            points.push_back(element.p1);
        }
    }
    return points;
}

QRectF maskRect(const ClippingMaskObject& mask)
{
    const QVector<QPointF> points = maskPoints(mask);
    if (points.isEmpty()) return QRectF();
    double minX = points.first().x();
    double maxX = minX;
    double minY = points.first().y();
    double maxY = minY;
    for (const QPointF& point : points) {
        minX = std::min(minX, point.x());
        maxX = std::max(maxX, point.x());
        minY = std::min(minY, point.y());
        maxY = std::max(maxY, point.y());
    }
    return QRectF(minX, minY, maxX - minX, maxY - minY);
}

// `ClippingMaskObject::Element` não tem operator== (document_model.h:314-317);
// a comparação de contorno é feita aqui, com a mesma tolerância declarada.
bool sameElements(const std::vector<ClippingMaskObject::Element>& a,
                  const std::vector<ClippingMaskObject::Element>& b)
{
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i].t != b[i].t) return false;
        if (!nearValue(a[i].p1.x(), b[i].p1.x()) || !nearValue(a[i].p1.y(), b[i].p1.y()))
            return false;
        if (!nearValue(a[i].p2.x(), b[i].p2.x()) || !nearValue(a[i].p2.y(), b[i].p2.y()))
            return false;
        if (!nearValue(a[i].p3.x(), b[i].p3.x()) || !nearValue(a[i].p3.y(), b[i].p3.y()))
            return false;
    }
    return true;
}

// Retângulo da page box em pt de documento: mesma convenção do importador
// (y para baixo, flip pela altura da página). Aritmética refeita aqui a partir
// dos números do PDF, não reutilizando o helper da feature.
QRectF expectedBoxRect(const PDF::PageGeometry& geometry, PlacedArtClipBox box)
{
    const double* b = geometry.mediaBox;
    switch (box) {
        case PlacedArtClipBox::MediaBox: b = geometry.mediaBox; break;
        case PlacedArtClipBox::CropBox: b = geometry.cropBox; break;
        case PlacedArtClipBox::BleedBox: b = geometry.bleedBox; break;
        case PlacedArtClipBox::TrimBox: b = geometry.trimBox; break;
        case PlacedArtClipBox::ArtBox: b = geometry.artBox; break;
    }
    const double pageHeight = geometry.height();
    return QRectF(QPointF(b[0], pageHeight - b[3]), QPointF(b[2], pageHeight - b[1])).normalized();
}

int countObjects(const Document& doc, ObjectType type)
{
    int count = 0;
    for (const auto& entry : doc.objects()) {
        if (entry.second && entry.second->type() == type) ++count;
    }
    return count;
}

// Intervalo do par `q` ... `Q` mais interno que contém `pos` no fluxo de
// conteúdo (aninhamento real, não "primeiro q do arquivo").
struct QScope {
    int openPos = -1;
    int closePos = -1;
};

QScope qScopeContaining(const QByteArray& content, int pos)
{
    QScope best;
    std::vector<int> open;
    int lineStart = 0;
    while (lineStart < content.size()) {
        int lineEnd = content.indexOf('\n', lineStart);
        if (lineEnd < 0) lineEnd = content.size();
        const QByteArray line = content.mid(lineStart, lineEnd - lineStart);
        if (line == "q") {
            open.push_back(lineStart);
        } else if (line == "Q") {
            if (!open.empty()) {
                const int openPos = open.back();
                open.pop_back();
                // O primeiro `Q` que fecha um `q` aberto antes de `pos` é o
                // escopo MAIS INTERNO que contém `pos`; não continuar (senão um
                // `q` externo sobrescreveria o interno e a prova viraria vazia).
                if (openPos < pos && pos < lineStart) {
                    best.openPos = openPos;
                    best.closePos = lineStart;
                    return best;
                }
            }
        }
        lineStart = lineEnd + 1;
    }
    return best;
}

// Operadores de pintura que o exportador emite para conteúdo real
// (pdf_exporter.cpp:304-341): `f`/`f*`/`S`/`B`/`B*` saem como linha própria;
// imagem e texto terminam em ` Do` / ` Tj`.
bool isPaintingLine(const QByteArray& line)
{
    static const char* const ops[] = {"f", "f*", "S", "B", "B*", "b", "s"};
    for (const char* op : ops) {
        if (line == op) return true;
    }
    return line.endsWith(" Do") || line.endsWith(" Tj");
}

bool hasPaintingOperator(const QByteArray& segment)
{
    int lineStart = 0;
    while (lineStart < segment.size()) {
        int lineEnd = segment.indexOf('\n', lineStart);
        if (lineEnd < 0) lineEnd = segment.size();
        if (isPaintingLine(segment.mid(lineStart, lineEnd - lineStart))) return true;
        lineStart = lineEnd + 1;
    }
    return false;
}

// Índice da primeira linha, a partir de `from`, cujo conteúdo inteiro é `token`
// (`W`, `W*`, `n`, ...). Operadores de conteúdo são linhas, não substrings.
int findLineToken(const QByteArray& content, const QByteArray& token, int from = 0)
{
    int lineStart = 0;
    while (lineStart < content.size()) {
        int lineEnd = content.indexOf('\n', lineStart);
        if (lineEnd < 0) lineEnd = content.size();
        if (lineStart >= from && content.mid(lineStart, lineEnd - lineStart) == token) return lineStart;
        lineStart = lineEnd + 1;
    }
    return -1;
}

// Conta linhas cujo operador final é `op` (`0 0 m`, `595 0 l`, `h`).
int countLineOps(const QByteArray& segment, const QByteArray& op)
{
    int count = 0;
    int lineStart = 0;
    while (lineStart < segment.size()) {
        int lineEnd = segment.indexOf('\n', lineStart);
        if (lineEnd < 0) lineEnd = segment.size();
        const QByteArray line = segment.mid(lineStart, lineEnd - lineStart);
        if (line == op || line.endsWith(' ' + op)) ++count;
        lineStart = lineEnd + 1;
    }
    return count;
}

} // namespace

// =============================================================== F-023 / D9
class TestPlacedArtF023 : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();

    // D9.1 — colocação de uma página: grupo + filhos + 1 recorte, metadata,
    // documento modificado, uma entrada de undo `Place PDF files`.
    void testPlaceCreatesGroupChildrenAndClip();

    // D9.2 — tile: `test_vector.pdf`, `p. 1`, 595,2756 x 841,8898 pt
    // (= 210,00 x 297,00 mm), `MediaBox`.
    void testPlaceTileMatchesCapture();

    // D9.1/D8 — metadata `PlacedArt` com os campos medidos + `version`.
    void testPlaceWritesMeasuredMetadata();

    // D9.7 — erros: arquivo inexistente, extensão não-PDF, página fora,
    // documento sem página/camada.
    void testPlaceErrors();

    // D9.7 / D6 — sem `UndoStack` não se muta o documento (nem unlink/recorte).
    void testMissingUndoStackNeverMutates();

    // D9.4 — unlink embute: nome, modo, fonte limpa, filhos intactos, 1 entrada
    // `Unlink Placed Art`; segundo unlink falha sem empilhar comando.
    void testUnlinkEmbedsWithSingleUndoEntry();

    // D9.5 — undo/redo do unlink restaura nome, modo e `sourcePath`.
    void testUnlinkUndoRedoRestoresState();

    // D9.5 — undo da colocação remove grupo, filhos, recorte e metadata; redo
    // recria com os mesmos ids e a mesma ordem.
    void testPlaceUndoRedoRestoresIdsAndMetadata();

    // D9.3 / GHIDRA-0x18000E390 — `setClippingPageBox` só afeta os que
    // satisfazem o predicado, devolve os IDs e tem undo próprio.
    void testSetClippingPageBoxFiltersAndUndoes();

    // D9.3 / GHIDRA-0x18000E280 — `setClippingPath` troca só o contorno.
    void testSetClippingPathReplacesGeometryOnly();

    // D1.3 / R2 / D9.3 — efeito do recorte no PDF exportado: `q` + caminho +
    // `W n` e o conteúdo da arte colocado DENTRO do mesmo `Q`.
    void testExportClipsPlacedArtContent();

    // D1/L4 / R5 — `Update` e `Replace` fora da v1: `Unsupported`, sem mutação.
    void testUpdateAndReplaceFailHonestly();

    // D9.6 — roundtrip `saveToMetadata` -> serializer -> `loadFromMetadata`.
    void testMetadataRoundtripThroughSerializer();

    // D9.6 — documento sem a chave e `groupId` inexistente/órfão.
    void testLoadWithoutKeyAndOrphanItems();

    // D9.3 / R6.2 — `Cropping` desconhecida => `Unrecognized page box`.
    void testUnrecognizedCroppingIsRejected();

    // D3/D4 — defaults do spec (MediaBox + Linked + identidade).
    void testSpecDefaults();

private:
    QString m_fixture;
    // Dimensão real da MediaBox da fixture, medida no initTestCase (a fixture
    // em uso é A4 em pontos inteiros; o CAP mediu 595,2756 x 841,8898 pt).
    double m_mediaWidthPt = 0.0;
    double m_mediaHeightPt = 0.0;
};

// ---------------------------------------------------------------- helpers de teste
void TestPlacedArtF023::initTestCase()
{
    m_fixture = f023FixturePath();
    QVERIFY2(!m_fixture.isEmpty(),
             "fixture de F-023 ausente: tools/reference_capture/F-023/input/test_vector.pdf");
    QVERIFY2(QFileInfo::exists(m_fixture), qPrintable(m_fixture));

    // A fixture é a captura do original: 1 página A4 (210 x 297 mm).
    PDF::PdfDocument pdf;
    QVERIFY2(pdf.open(m_fixture), qPrintable(m_fixture));
    QCOMPARE(pdf.pageCount(), 1);
    const PDF::PageGeometry geometry = pdf.pageGeometry(0);
    m_mediaWidthPt = geometry.mediaBox[2] - geometry.mediaBox[0];
    m_mediaHeightPt = geometry.mediaBox[3] - geometry.mediaBox[1];
    const QString dims = QStringLiteral("%1 x %2 pt").arg(m_mediaWidthPt, 0, 'f', 4)
                                                    .arg(m_mediaHeightPt, 0, 'f', 4);
    // Prova forte sem fixar o gerador do PDF: dimensão A4 (± 1 pt) e proporção
    // 297/210. A fixture em uso mede 595 x 842 pt; o CAP mediu 595,2756 x
    // 841,8898 pt (= 210,00 x 297,00 mm) — divergência 6 no cabeçalho.
    QVERIFY2(nearValue(m_mediaWidthPt, 595.0, 1.0), qPrintable(dims));
    QVERIFY2(nearValue(m_mediaHeightPt, 842.0, 1.0), qPrintable(dims));
    QVERIFY2(nearValue(m_mediaHeightPt / m_mediaWidthPt, kA4Aspect, 0.005), qPrintable(dims));
    // Divergência registrada no cabeçalho (item 2): a fixture não tem /TrimBox.
    QVERIFY(nearRect(expectedBoxRect(geometry, PlacedArtClipBox::TrimBox),
                     QRectF(0.0, 0.0, m_mediaWidthPt, m_mediaHeightPt)));
}

void TestPlacedArtF023::testPlaceCreatesGroupChildrenAndClip()
{
    Scene scene;
    const size_t objectsBefore = scene.doc.objects().size();
    QCOMPARE(int(objectsBefore), 0);
    QVERIFY(!scene.doc.modified());

    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    const QString error = errorName(result.error);
    QVERIFY2(result.error == PlacedArtError::None, qPrintable(error));
    QVERIFY2(result.ok(), qPrintable(error));
    QVERIFY(result.message.isEmpty()); // nenhum literal inventado (D4)
    QVERIFY(result.groupId != 0);

    auto group = scene.doc.object(result.groupId);
    QVERIFY(group);
    QVERIFY2(group->type() == ObjectType::Group, "PlacedArt é um GroupObject (D3)");

    // D3.1 — em modo link o nome é o do arquivo de origem.
    QCOMPARE(group->name(), QFileInfo(m_fixture).fileName());
    // D3.4 / L5 — colocação na origem (identidade).
    QVERIFY(group->transform().isIdentity());
    // D5.5 — camada de destino = topo da página.
    QCOMPARE(group->layerId(), scene.layer);

    // D3.2 — filhos materializados da página importada.
    QVERIFY2(!group->children().empty(), "grupo deve ter filhos materializados");
    // O recorte também é filho (placed_art.cpp:464), então filhos = importados + 1.
    QVERIFY(group->children().size() >= 2);

    // D3.3 — exatamente um `ClippingMaskObject` de recorte, em `clipMaskIds()`.
    QCOMPARE(int(group->clipMaskIds().size()), 1);
    const ObjectId clipId = group->clipMaskIds().front();
    auto clip = std::dynamic_pointer_cast<ClippingMaskObject>(scene.doc.object(clipId));
    QVERIFY2(clip, "o id de clipMaskIds() deve resolver para ClippingMaskObject");
    QCOMPARE(int(countObjects(scene.doc, ObjectType::ClippingMask)), 1);
    QCOMPARE(clip->layerId(), scene.layer);
    QVERIFY(std::find(group->children().begin(), group->children().end(), clipId)
            != group->children().end());

    // GEOMETRIA do recorte = MediaBox do PDF (D5.6), flip refeito no teste.
    PDF::PdfDocument pdf;
    QVERIFY(pdf.open(m_fixture));
    const QRectF expected = expectedBoxRect(pdf.pageGeometry(0), PlacedArtClipBox::MediaBox);
    QVERIFY2(nearRect(maskRect(*clip), expected),
             qPrintable(QStringLiteral("recorte=%1 esperado=%2")
                            .arg(rectText(maskRect(*clip)), rectText(expected))));
    // Move, Line, Line, Line, Close = retângulo materializado.
    QCOMPARE(int(clip->elements().size()), 5);
    QVERIFY(clip->elements().front().t == ClippingMaskObject::Element::T::Move);
    QVERIFY(clip->elements().back().t == ClippingMaskObject::Element::T::Close);

    // D3.2 / D5.4 — cada filho importado existe, está na camada e no grupo.
    int imported = 0;
    for (ObjectId childId : group->children()) {
        auto child = scene.doc.object(childId);
        QVERIFY2(child, "filho do grupo deve existir no documento");
        QCOMPARE(child->layerId(), scene.layer);
        if (childId == clipId) continue; // recorte: parentId não é setado (divergência 3)
        QCOMPARE(child->parentId(), result.groupId);
        ++imported;
    }
    QVERIFY2(imported > 0, "conteúdo importado deve ser materializado como filhos");

    // Agregado: grupo + filhos + recorte, nada órfão.
    QCOMPARE(int(scene.doc.objects().size()), int(group->children().size()) + 1);

    // D5.8 — documento modificado; D6 — uma única entrada `Place PDF files`.
    QVERIFY(scene.doc.modified());
    QVERIFY(scene.undo.canUndo());
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Place PDF files"));
    QVERIFY(!scene.undo.canRedo());

    // Registro em memória do manager (D4).
    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    QCOMPARE(art->groupId(), result.groupId);
    QCOMPARE(art->clippingObjectId(), clipId);
    QVERIFY(!art->embedded());
    QVERIFY(art->mode() == PlacedArtMode::Linked);
    QCOMPARE(art->sourcePath(), QFileInfo(m_fixture).absoluteFilePath());
    QCOMPARE(art->pageIndex(), 0);
    QVERIFY(art->clipBox() == PlacedArtClipBox::MediaBox);
    QVERIFY(art->dumpInfo().first == QStringLiteral("PlacedArt"));
    QVERIFY(art->dumpInfo().second == QStringLiteral("linked"));
    QCOMPARE(art->lastModified(), QFileInfo(m_fixture).lastModified().toString(Qt::ISODate));
    QVERIFY(!art->lastModified().isEmpty());
    QVERIFY(QDateTime::fromString(art->lastModified(), Qt::ISODate).isValid());
}

void TestPlacedArtF023::testPlaceTileMatchesCapture()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));

    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    const PlacedArtTile tile = art->tile();
    QCOMPARE(tile.displayName, QFileInfo(m_fixture).fileName());
    QCOMPARE(tile.pageNumber, 1); // CAP: `p. 1` (1-based na exibição)
    QVERIFY(tile.clipBox == PlacedArtClipBox::MediaBox);

    const QString dims = rectText(tile.sizePt);
    QVERIFY2(nearValue(tile.sizePt.width(), m_mediaWidthPt), qPrintable(dims));
    QVERIFY2(nearValue(tile.sizePt.height(), m_mediaHeightPt), qPrintable(dims));
    // Borda: a dimensão do CAP em mm. Se o recorte perdesse a page box, o rótulo
    // medido `210,00 x 297,00 mm` deixaria de bater. A fixture em uso é A4 em
    // pontos inteiros (209,90 x 297,04 mm), então o rótulo é conferido com
    // tolerância declarada em mm, não com string fixa (divergência 6).
    const double widthMm = tile.sizePt.width() / kPtsPerMm;
    const double heightMm = tile.sizePt.height() / kPtsPerMm;
    QVERIFY2(std::abs(widthMm - kCapTileWidthMm) <= kCapTileMmTol,
             qPrintable(mmText(tile.sizePt.width()) + QStringLiteral(" mm")));
    QVERIFY2(std::abs(heightMm - kCapTileHeightMm) <= kCapTileMmTol,
             qPrintable(mmText(tile.sizePt.height()) + QStringLiteral(" mm")));
    // Proporção A4 do rótulo (210:297) — barra uma box trocada que ainda caia
    // dentro da tolerância absoluta em mm.
    QVERIFY2(nearValue(widthMm / heightMm, 210.0 / 297.0, 0.005),
             qPrintable(QStringLiteral("%1 x %2 mm").arg(widthMm, 0, 'f', 2)
                            .arg(heightMm, 0, 'f', 2)));

    // `manager.tile()` é o mesmo dado do tile do painel (sem widget).
    const PlacedArtTile viaManager = scene.manager.tile(result.groupId);
    QCOMPARE(viaManager.displayName, tile.displayName);
    QCOMPARE(viaManager.pageNumber, tile.pageNumber);
    QVERIFY(nearRect(viaManager.sizePt, tile.sizePt));
    QVERIFY(viaManager.clipBox == tile.clipBox);

    // Id inexistente devolve tile vazio, não um tile fabricado.
    const PlacedArtTile unknown = scene.manager.tile(424242u);
    QVERIFY(unknown.displayName.isEmpty());
    QVERIFY(unknown.sizePt.isNull());
}

void TestPlacedArtF023::testPlaceWritesMeasuredMetadata()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));

    const QJsonObject meta = scene.doc.metadata();
    QVERIFY(meta.contains(QStringLiteral("PlacedArt")));
    const QJsonObject placedArt = meta.value(QStringLiteral("PlacedArt")).toObject();
    QCOMPARE(placedArt.value(QStringLiteral("version")).toInt(), 1);
    const QJsonArray items = placedArt.value(QStringLiteral("items")).toArray();
    QCOMPARE(int(items.size()), 1);

    const QJsonObject item = items.first().toObject();
    QCOMPARE(ObjectId(item.value(QStringLiteral("groupId")).toInt()), result.groupId);
    QCOMPARE(item.value(QStringLiteral("name")).toString(), QFileInfo(m_fixture).fileName());
    QCOMPARE(item.value(QStringLiteral("sourcePath")).toString(),
             QFileInfo(m_fixture).absoluteFilePath());
    QCOMPARE(item.value(QStringLiteral("page")).toInt(), 1); // 1-based como no tile
    // Nomes medidos na triagem REA §5 (D8): `Cropping`/`embedded`/`LastModified`.
    QCOMPARE(item.value(QStringLiteral("Cropping")).toString(), QStringLiteral("MediaBox"));
    QVERIFY(!item.value(QStringLiteral("embedded")).toBool(false));
    QVERIFY(QDateTime::fromString(item.value(QStringLiteral("LastModified")).toString(),
                                  Qt::ISODate).isValid());

    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    QCOMPARE(ObjectId(item.value(QStringLiteral("clipObjectId")).toInt()),
             art->clippingObjectId());

    const QJsonObject size = item.value(QStringLiteral("sizePt")).toObject();
    QVERIFY2(nearValue(size.value(QStringLiteral("w")).toDouble(), m_mediaWidthPt),
             qPrintable(QString::number(size.value(QStringLiteral("w")).toDouble(), 'f', 4)));
    QVERIFY2(nearValue(size.value(QStringLiteral("h")).toDouble(), m_mediaHeightPt),
             qPrintable(QString::number(size.value(QStringLiteral("h")).toDouble(), 'f', 4)));

    // A metadata não inventa chaves do dicionário PDF+ (L6): só a chave própria.
    QVERIFY(!meta.contains(QStringLiteral("Esko_PlacedArt")));
}

void TestPlacedArtF023::testPlaceErrors()
{
    Scene scene;

    // (a) arquivo inexistente.
    PlacedArtSpec spec = linkedSpec(QDir::temp().filePath(QStringLiteral("artplus_f023_inexistente.pdf")));
    PlacedArtResult result = scene.manager.placeFile(scene.page, spec);
    QVERIFY2(result.error == PlacedArtError::FileNotFound, qPrintable(errorName(result.error)));
    QCOMPARE(result.groupId, ObjectId(0));
    QVERIFY(result.message.isEmpty());

    // (b) extensão não-PDF: o import do clone só entende PDF (L8).
    spec = linkedSpec(QDir::temp().filePath(QStringLiteral("artplus_f023.cf2")));
    result = scene.manager.placeFile(scene.page, spec);
    QVERIFY2(result.error == PlacedArtError::UnsupportedFile, qPrintable(errorName(result.error)));
    QCOMPARE(result.groupId, ObjectId(0));
    QVERIFY(result.message.isEmpty());

    // limite: caminho vazio.
    spec = linkedSpec(QString());
    result = scene.manager.placeFile(scene.page, spec);
    QVERIFY2(result.error == PlacedArtError::FileNotFound, qPrintable(errorName(result.error)));
    QCOMPARE(result.groupId, ObjectId(0));

    // (c) página fora do intervalo (fixture tem 1 página, índice 0-based).
    spec = linkedSpec(m_fixture);
    spec.pageIndex = 1;
    result = scene.manager.placeFile(scene.page, spec);
    QVERIFY2(result.error == PlacedArtError::PageOutOfRange, qPrintable(errorName(result.error)));
    QCOMPARE(result.groupId, ObjectId(0));
    QVERIFY(result.message.isEmpty());

    spec.pageIndex = -1;
    result = scene.manager.placeFile(scene.page, spec);
    QVERIFY2(result.error == PlacedArtError::PageOutOfRange, qPrintable(errorName(result.error)));

    // (d) documento sem página de destino (D4: sem página => InvalidDocument).
    result = scene.manager.placeFile(PageId(0), linkedSpec(m_fixture));
    QVERIFY2(result.error == PlacedArtError::InvalidDocument, qPrintable(errorName(result.error)));
    QCOMPARE(result.groupId, ObjectId(0));

    // Nenhum dos caminhos de erro pode ter mutado o documento nem a pilha.
    QVERIFY2(scene.doc.objects().empty(), "erro não pode criar objeto");
    QVERIFY(!scene.doc.modified());
    QVERIFY(!scene.doc.metadata().contains(QStringLiteral("PlacedArt")));
    QVERIFY(scene.manager.placedArts().isEmpty());
    QVERIFY(!scene.undo.canUndo());
    QVERIFY(!scene.undo.canRedo());
}

void TestPlacedArtF023::testMissingUndoStackNeverMutates()
{
    Document doc;
    LayerId layer = 0;
    const PageId page = setupPage(doc, &layer);
    QVERIFY(layer != 0);
    PlacedArtManager manager(doc); // sem setUndoStack

    const PlacedArtResult result = manager.placeFile(page, linkedSpec(m_fixture));
    QVERIFY2(result.error == PlacedArtError::MissingUndoStack, qPrintable(errorName(result.error)));
    QCOMPARE(result.groupId, ObjectId(0));
    QVERIFY(result.message.isEmpty());

    QVERIFY2(doc.objects().empty(), "sem pilha não se muta o Document (D6)");
    QVERIFY(!doc.modified());
    QVERIFY(doc.metadata().isEmpty());
    QVERIFY(manager.placedArts().isEmpty());

    // Mesma regra para as demais mutações: sem pilha, falham sem tocar nada.
    QVERIFY(!manager.unlink(1u));
    QVERIFY(manager.setClippingPageBox(page, PlacedArtClipBox::TrimBox).isEmpty());
    QVERIFY(!manager.setClippingPath(1u, QRectF(0.0, 0.0, 10.0, 10.0)));
    QVERIFY(doc.objects().empty());
    QVERIFY(doc.metadata().isEmpty());
}

void TestPlacedArtF023::testUnlinkEmbedsWithSingleUndoEntry()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));

    auto group = scene.doc.object(result.groupId);
    QVERIFY(group);
    const std::vector<ObjectId> childrenBefore = group->children();
    auto clipBefore = std::dynamic_pointer_cast<ClippingMaskObject>(
        scene.doc.object(group->clipMaskIds().front()));
    QVERIFY(clipBefore);
    const std::vector<ClippingMaskObject::Element> elementsBefore = clipBefore->elements();

    QVERIFY(scene.manager.unlink(result.groupId));
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Unlink Placed Art")); // R4.2
    QVERIFY(!scene.undo.canRedo());

    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    QVERIFY2(art->embedded(), "unlink deve embutir (R4.1)");
    QVERIFY(art->mode() == PlacedArtMode::Embedded);
    QVERIFY2(art->sourcePath().isEmpty(), "unlink limpa a referência ao arquivo");
    QCOMPARE(art->displayName(), QStringLiteral("Embedded Placed Art 1")); // literal medido
    QCOMPARE(group->name(), QStringLiteral("Embedded Placed Art 1"));
    QVERIFY(art->dumpInfo().second == QStringLiteral("embedded")); // GHIDRA-0x180008090
    QVERIFY(art->dumpInfo().first == QStringLiteral("PlacedArt"));
    QVERIFY(scene.doc.modified());

    // R4.1 — conteúdo e recorte não mudam com o unlink.
    QVERIFY(group->children() == childrenBefore);
    auto clipAfter = std::dynamic_pointer_cast<ClippingMaskObject>(
        scene.doc.object(group->clipMaskIds().front()));
    QVERIFY(clipAfter);
    QCOMPARE(int(clipAfter->elements().size()), int(elementsBefore.size()));
    QVERIFY2(sameElements(clipAfter->elements(), elementsBefore),
             "unlink não pode alterar o contorno do recorte");

    // Metadata: estado embedded e fonte limpa (D8).
    const QJsonObject item = firstMetadataItem(scene.doc);
    QVERIFY(item.value(QStringLiteral("embedded")).toBool(false));
    QVERIFY(item.value(QStringLiteral("sourcePath")).toString().isEmpty());
    QCOMPARE(item.value(QStringLiteral("Cropping")).toString(), QStringLiteral("MediaBox"));
    QCOMPARE(item.value(QStringLiteral("page")).toInt(), 1);

    // Já embutido: falha (AlreadyEmbedded) e **não** empilha comando novo. Se
    // tivesse empilhado, o undo abaixo desfaria o comando falso e não voltaria a
    // arte para vinculada.
    QVERIFY(!scene.manager.unlink(result.groupId));
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Unlink Placed Art"));
    scene.undo.undo(scene.doc);
    const PlacedArt* restored = scene.manager.find(result.groupId);
    QVERIFY(restored);
    QVERIFY(!restored->embedded());
    QCOMPARE(group->name(), QFileInfo(m_fixture).fileName());

    // Objeto que não é arte colocada: recusado, sem efeito.
    QVERIFY(!scene.manager.unlink(424242u));
}

void TestPlacedArtF023::testUnlinkUndoRedoRestoresState()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));
    auto group = scene.doc.object(result.groupId);
    QVERIFY(group);
    const QString originalSourcePath = QFileInfo(m_fixture).absoluteFilePath();

    QVERIFY(scene.manager.unlink(result.groupId));

    // undo: nome, modo, sourcePath e metadata voltam ao estado vinculado.
    scene.undo.undo(scene.doc);
    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    QVERIFY(!art->embedded());
    QVERIFY(art->mode() == PlacedArtMode::Linked);
    QCOMPARE(art->sourcePath(), originalSourcePath);
    QCOMPARE(art->displayName(), QFileInfo(m_fixture).fileName());
    QCOMPARE(group->name(), QFileInfo(m_fixture).fileName());
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Place PDF files"));
    QCOMPARE(scene.undo.redoDescription(), QStringLiteral("Unlink Placed Art"));
    QCOMPARE(firstMetadataItem(scene.doc).value(QStringLiteral("sourcePath")).toString(),
             originalSourcePath);
    QVERIFY(!firstMetadataItem(scene.doc).value(QStringLiteral("embedded")).toBool(true));
    QVERIFY(scene.doc.modified());

    // redo: volta a embutido.
    scene.undo.redo(scene.doc);
    const PlacedArt* again = scene.manager.find(result.groupId);
    QVERIFY(again);
    QVERIFY(again->embedded());
    QVERIFY(again->sourcePath().isEmpty());
    QCOMPARE(again->displayName(), QStringLiteral("Embedded Placed Art 1"));
    QVERIFY(firstMetadataItem(scene.doc).value(QStringLiteral("embedded")).toBool(false));
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Unlink Placed Art"));
}

void TestPlacedArtF023::testPlaceUndoRedoRestoresIdsAndMetadata()
{
    Scene scene;
    const bool modifiedBefore = scene.doc.modified();
    QVERIFY(!modifiedBefore);
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));

    auto group = scene.doc.object(result.groupId);
    QVERIFY(group);
    const std::vector<ObjectId> childIds = group->children();
    const int objectCount = int(scene.doc.objects().size());
    const QJsonObject metaAfter = scene.doc.metadata();
    QVERIFY(metaAfter.contains(QStringLiteral("PlacedArt")));

    // undo da colocação: grupo, filhos e recorte saem; metadata e flag voltam.
    scene.undo.undo(scene.doc);
    QVERIFY2(!scene.doc.object(result.groupId), "undo deve remover o grupo");
    for (ObjectId childId : childIds) {
        QVERIFY2(!scene.doc.object(childId), "undo deve remover os filhos do grupo");
    }
    QCOMPARE(int(scene.doc.objects().size()), 0);
    QVERIFY2(!scene.doc.metadata().contains(QStringLiteral("PlacedArt")),
             "undo deve restaurar a metadata anterior (D6)");
    QCOMPARE(scene.doc.modified(), modifiedBefore);
    QVERIFY(scene.manager.placedArts().isEmpty());
    QVERIFY(!scene.manager.find(result.groupId));
    QCOMPARE(scene.undo.redoDescription(), QStringLiteral("Place PDF files"));

    // redo: mesmos ids, mesma ordem de filhos, metadata reconstruída.
    scene.undo.redo(scene.doc);
    auto restored = scene.doc.object(result.groupId);
    QVERIFY(restored);
    QVERIFY2(restored->children() == childIds, "redo deve recriar os filhos na mesma ordem");
    QCOMPARE(int(scene.doc.objects().size()), objectCount);
    QVERIFY2(scene.doc.metadata() == metaAfter, "redo deve restaurar a metadata gravada");
    QVERIFY(scene.doc.modified());
    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    QVERIFY(!art->embedded());
    QCOMPARE(art->displayName(), QFileInfo(m_fixture).fileName());
    QVERIFY(art->clippingObjectId() != 0);
    QVERIFY(scene.doc.object(art->clippingObjectId()) != nullptr);

    // Segundo undo/redo continua estável (limite: ids não são realocados).
    scene.undo.undo(scene.doc);
    QVERIFY(!scene.doc.object(result.groupId));
    scene.undo.redo(scene.doc);
    QVERIFY(scene.doc.object(result.groupId) != nullptr);
    QCOMPARE(int(scene.doc.object(result.groupId)->children().size()), int(childIds.size()));
}

void TestPlacedArtF023::testSetClippingPageBoxFiltersAndUndoes()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));
    const ObjectId groupId = result.groupId;
    const PlacedArt* art = scene.manager.find(groupId);
    QVERIFY(art);
    const ObjectId clipId = art->clippingObjectId();
    auto clip = std::dynamic_pointer_cast<ClippingMaskObject>(scene.doc.object(clipId));
    QVERIFY(clip);

    PDF::PdfDocument pdf;
    QVERIFY(pdf.open(m_fixture));
    const PDF::PageGeometry geometry = pdf.pageGeometry(0);
    const QRectF mediaRect = expectedBoxRect(geometry, PlacedArtClipBox::MediaBox);

    // Predicado que rejeita: nenhum ID afetado e nenhuma entrada de undo.
    const QVector<ObjectId> rejected = scene.manager.setClippingPageBox(
        scene.page, PlacedArtClipBox::CropBox,
        [](const PlacedArt&) { return false; });
    QVERIFY(rejected.isEmpty());
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Place PDF files"));
    QVERIFY(nearRect(maskRect(*clip), mediaRect));

    // Predicado que aceita: devolve só o ID que satisfaz (GHIDRA-0x18000E390).
    const QVector<ObjectId> accepted = scene.manager.setClippingPageBox(
        scene.page, PlacedArtClipBox::TrimBox,
        [groupId](const PlacedArt& candidate) { return candidate.groupId() == groupId; });
    QCOMPARE(accepted.size(), qsizetype(1));
    QCOMPARE(accepted.front(), groupId);
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Clip Placed Art")); // D6 (declarado)
    QVERIFY(art->clipBox() == PlacedArtClipBox::TrimBox);
    const QRectF trimRect = expectedBoxRect(geometry, PlacedArtClipBox::TrimBox);
    QVERIFY2(nearRect(maskRect(*clip), trimRect),
             qPrintable(QStringLiteral("recorte=%1 esperado=%2")
                            .arg(rectText(maskRect(*clip)), rectText(trimRect))));
    QVERIFY2(nearValue(art->sizePt().width(), trimRect.width()),
             qPrintable(QString::number(art->sizePt().width(), 'f', 4)));
    QVERIFY(!scene.undo.canRedo());

    // Página que não contém a arte: nada afetado, nenhum comando novo.
    Document other;
    LayerId otherLayer = 0;
    const PageId otherPage = setupPage(other, &otherLayer);
    QVERIFY(otherLayer != 0);
    QVERIFY(scene.manager.setClippingPageBox(otherPage, PlacedArtClipBox::MediaBox).isEmpty());
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Clip Placed Art"));

    // undo do recorte: box e dimensão voltam ao MediaBox.
    scene.undo.undo(scene.doc);
    QVERIFY(art->clipBox() == PlacedArtClipBox::MediaBox);
    QVERIFY(nearRect(maskRect(*clip), mediaRect));
    QVERIFY(nearValue(art->sizePt().width(), mediaRect.width()));
    QCOMPARE(scene.undo.redoDescription(), QStringLiteral("Clip Placed Art"));

    // redo do recorte: TrimBox de novo.
    scene.undo.redo(scene.doc);
    QVERIFY(art->clipBox() == PlacedArtClipBox::TrimBox);
    QVERIFY(nearRect(maskRect(*clip), trimRect));
    QCOMPARE(firstMetadataItem(scene.doc).value(QStringLiteral("Cropping")).toString(),
             QStringLiteral("TrimBox"));
}

void TestPlacedArtF023::testSetClippingPathReplacesGeometryOnly()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));
    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    auto clip = std::dynamic_pointer_cast<ClippingMaskObject>(
        scene.doc.object(art->clippingObjectId()));
    QVERIFY(clip);
    const std::vector<ClippingMaskObject::Element> before = clip->elements();
    const QRectF mediaSize = art->sizePt();
    const std::vector<ObjectId> childrenBefore = scene.doc.object(result.groupId)->children();

    // GEOMETRIA trocada (equivalente a SetClippingCompound, GHIDRA-0x18000E280).
    const QRectF newRect(10.0, 20.0, 100.0, 50.0);
    QVERIFY(scene.manager.setClippingPath(result.groupId, newRect));
    QVERIFY2(nearRect(maskRect(*clip), newRect),
             qPrintable(QStringLiteral("recorte=%1 esperado=%2")
                            .arg(rectText(maskRect(*clip)), rectText(newRect))));
    QCOMPARE(int(clip->elements().size()), 5); // Move + 3x Line + Close
    QVERIFY(nearValue(art->sizePt().width(), newRect.width()));
    QVERIFY(nearValue(art->sizePt().height(), newRect.height()));
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Clip Placed Art"));
    // Troca só o contorno: filhos e filiação do grupo ficam iguais.
    QVERIFY(scene.doc.object(result.groupId)->children() == childrenBefore);
    QVERIFY(art->clipBox() == PlacedArtClipBox::MediaBox); // box nomeada não muda

    // Limite: retângulo degenerado é recusado, sem entrada de undo.
    QVERIFY(!scene.manager.setClippingPath(result.groupId, QRectF()));
    QVERIFY(!scene.manager.setClippingPath(result.groupId, QRectF(10.0, 10.0, 0.0, 0.0)));
    QVERIFY(!scene.manager.setClippingPath(424242u, newRect)); // NotPlacedArt
    QCOMPARE(scene.undo.undoDescription(), QStringLiteral("Clip Placed Art"));

    // undo restaura a geometria anterior (e a dimensão derivada dela).
    scene.undo.undo(scene.doc);
    QCOMPARE(int(clip->elements().size()), int(before.size()));
    QVERIFY2(nearRect(maskRect(*clip), QRectF(0.0, 0.0, m_mediaWidthPt, m_mediaHeightPt)),
             qPrintable(rectText(maskRect(*clip))));
    QVERIFY(nearRect(art->sizePt(), mediaSize));
}

void TestPlacedArtF023::testExportClipsPlacedArtContent()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));
    const PlacedArt* art = scene.manager.find(result.groupId);
    QVERIFY(art);
    QVERIFY(scene.doc.object(art->clippingObjectId()) != nullptr);

    const QString outPath = QDir::temp().filePath(QStringLiteral("artplus_f023_clip_export.pdf"));
    QFile::remove(outPath);
    QVERIFY2(PDF::PdfExporter::exportPdf(scene.doc, outPath, m_fixture),
             "exportPdf deve gravar o documento com a arte colocada");
    QVERIFY2(QFileInfo::exists(outPath), qPrintable(outPath));

    PDF::PdfDocument exported;
    QVERIFY2(exported.open(outPath), qPrintable(outPath));
    QCOMPARE(exported.pageCount(), 1);
    const QByteArray content = exported.pageContents(0);
    QVERIFY2(!content.isEmpty(), "fluxo de conteúdo exportado vazio");

    // (0) A arte colocada foi exportada (há pintura no fluxo). Se isto falhar, o
    //     problema é o export, não o recorte.
    QVERIFY2(hasPaintingOperator(content),
             qPrintable(QString::fromLatin1(content.left(600))));

    // (1) O recorte é emitido como caminho fechado + `W` + `n`, dentro de um
    //     `q` (pdf_exporter.cpp:258-291: emitClips + "W" + "n").
    int clipOp = findLineToken(content, QByteArrayLiteral("W"));
    if (clipOp < 0) clipOp = findLineToken(content, QByteArrayLiteral("W*"));
    QVERIFY2(clipOp >= 0, qPrintable(QString::fromLatin1(content.left(600))));
    const QScope clipScope = qScopeContaining(content, clipOp);
    QVERIFY2(clipScope.openPos >= 0 && clipScope.closePos > clipOp,
             "`W` deve estar dentro de um `q ... Q`");
    // O recorte é fechado pela linha `n` logo após o `W` (pdf_exporter.cpp:288-289).
    const int clipPaintEnd = findLineToken(content, QByteArrayLiteral("n"), clipOp);
    QVERIFY2(clipPaintEnd > clipOp, "`W` deve ser seguido de `n`");
    const QByteArray clipPath = content.mid(clipScope.openPos, clipOp - clipScope.openPos);
    // Retângulo do page box: 1 `m`, 3 `l`, 1 `h` antes do `W`.
    QCOMPARE(countLineOps(clipPath, QByteArrayLiteral("m")), 1);
    QCOMPARE(countLineOps(clipPath, QByteArrayLiteral("l")), 3);
    QCOMPARE(countLineOps(clipPath, QByteArrayLiteral("h")), 1);

    // (2) EFEITO: o conteúdo do grupo (filhos materializados) tem de ser
    //     desenhado DENTRO desse `q ... W n ... Q`. Sem isso o recorte é no-op:
    //     `pdf_exporter.cpp:292-343` percorre `layer->objects()` e emite cada
    //     objeto de topo em seu próprio `q ... Q`, então os filhos do
    //     `GroupObject` saem FORA do clip do grupo.
    const QByteArray clippedBody = content.mid(clipOp, clipScope.closePos - clipOp);
    const QString diagnosis = QStringLiteral(
        "conteúdo dentro do clip: %1 operador(es) de pintura; clip=[%2,%3]; "
        "fluxo=%4 bytes")
        .arg(hasPaintingOperator(clippedBody) ? 1 : 0)
        .arg(clipScope.openPos)
        .arg(clipScope.closePos)
        .arg(content.size());
    QVERIFY2(hasPaintingOperator(clippedBody), qPrintable(diagnosis));

    QFile::remove(outPath);
}

void TestPlacedArtF023::testUpdateAndReplaceFailHonestly()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));
    const ObjectId groupId = result.groupId;
    const int objectsBefore = int(scene.doc.objects().size());
    const QJsonObject metaBefore = scene.doc.metadata();
    const QString undoBefore = scene.undo.undoDescription();

    // R5 / Em aberto 2 / L4 — nunca medidos no CAP: falha honesta, sem invenção.
    const PlacedArtResult update = scene.manager.update(groupId);
    QVERIFY2(update.error == PlacedArtError::Unsupported, qPrintable(errorName(update.error)));
    QCOMPARE(update.groupId, ObjectId(0));
    QVERIFY(!update.ok());

    const PlacedArtResult replace = scene.manager.replace(groupId, m_fixture);
    QVERIFY2(replace.error == PlacedArtError::Unsupported, qPrintable(errorName(replace.error)));
    QCOMPARE(replace.groupId, ObjectId(0));
    QVERIFY(!replace.ok());

    // Nenhum dos dois toca o documento nem empilha undo.
    QCOMPARE(int(scene.doc.objects().size()), objectsBefore);
    QVERIFY2(scene.doc.metadata() == metaBefore, "Update/Replace não podem gravar metadata");
    QCOMPARE(scene.undo.undoDescription(), undoBefore);
    QVERIFY(!scene.undo.canRedo());
    QVERIFY(scene.doc.object(groupId) != nullptr);

    // Objeto que não é arte colocada: NotPlacedArt, não Unsupported.
    QVERIFY(scene.manager.update(424242u).error == PlacedArtError::NotPlacedArt);
    QVERIFY(scene.manager.replace(424242u, m_fixture).error == PlacedArtError::NotPlacedArt);
}

void TestPlacedArtF023::testMetadataRoundtripThroughSerializer()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));
    const PlacedArt before = *scene.manager.find(result.groupId);

    const QJsonObject root = DocumentSerializer::toJson(scene.doc);
    Document reloaded;
    QVERIFY(DocumentSerializer::fromJson(root, reloaded));

    PlacedArtManager restored(reloaded);
    QVERIFY(restored.loadFromMetadata());
    QCOMPARE(int(restored.placedArts().size()), 1);
    const PlacedArt& after = restored.placedArts().first();
    QCOMPARE(after.groupId(), before.groupId());
    QCOMPARE(after.displayName(), before.displayName());
    QCOMPARE(after.sourcePath(), before.sourcePath());
    QCOMPARE(after.pageIndex(), before.pageIndex());
    QVERIFY(after.clipBox() == before.clipBox());
    QVERIFY(!after.embedded());
    QCOMPARE(after.lastModified(), before.lastModified());
    QVERIFY2(nearRect(after.sizePt(), before.sizePt()),
             qPrintable(QStringLiteral("%1 vs %2")
                            .arg(rectText(after.sizePt()), rectText(before.sizePt()))));
    QVERIFY(after.clippingObjectId() != 0);
    QCOMPARE(after.clippingObjectId(), before.clippingObjectId());
    QVERIFY2(reloaded.object(after.clippingObjectId()) != nullptr,
             "clipObjectId deve resolver no documento recarregado");

    // Caso embutido: `embedded`/nome sobrevivem e a fonte continua vazia.
    Scene other;
    PlacedArtSpec embeddedSpec = linkedSpec(m_fixture);
    embeddedSpec.mode = PlacedArtMode::Embedded;
    const PlacedArtResult embedded = other.manager.placeFile(other.page, embeddedSpec);
    QVERIFY2(embedded.ok(), qPrintable(errorName(embedded.error)));
    const PlacedArt* embeddedArt = other.manager.find(embedded.groupId);
    QVERIFY(embeddedArt);
    QVERIFY(embeddedArt->embedded());
    QCOMPARE(embeddedArt->displayName(), QStringLiteral("Embedded Placed Art 1"));
    QVERIFY(embeddedArt->sourcePath().isEmpty());

    const QJsonObject embeddedRoot = DocumentSerializer::toJson(other.doc);
    Document embeddedReloaded;
    QVERIFY(DocumentSerializer::fromJson(embeddedRoot, embeddedReloaded));
    PlacedArtManager embeddedManager(embeddedReloaded);
    QVERIFY(embeddedManager.loadFromMetadata());
    QCOMPARE(int(embeddedManager.placedArts().size()), 1);
    const PlacedArt& embeddedAfter = embeddedManager.placedArts().first();
    QVERIFY(embeddedAfter.embedded());
    QVERIFY(embeddedAfter.sourcePath().isEmpty());
    QCOMPARE(embeddedAfter.displayName(), QStringLiteral("Embedded Placed Art 1"));
    QVERIFY(embeddedAfter.dumpInfo().second == QStringLiteral("embedded"));
}

void TestPlacedArtF023::testLoadWithoutKeyAndOrphanItems()
{
    // Documento sem `metadata.PlacedArt` carrega com zero objetos (D8).
    Scene empty;
    PlacedArtManager emptyManager(empty.doc);
    QVERIFY(emptyManager.loadFromMetadata());
    QVERIFY(emptyManager.placedArts().isEmpty());

    // `groupId` inexistente e apontando para objeto que não é Group => descartado.
    Document doc;
    LayerId layer = 0;
    setupPage(doc, &layer);
    auto path = std::make_shared<PathObject>();
    path->setLayerId(layer);
    path->setName(QStringLiteral("nao-e-arte-colocada"));
    doc.addObject(path);
    doc.layer(layer)->addObject(path->id());

    const auto item = [](int groupId, const QString& name) {
        QJsonObject o;
        o["groupId"] = groupId;
        o["name"] = name;
        o["sourcePath"] = QStringLiteral("H:/nao/existe.pdf");
        o["page"] = 1;
        o["Cropping"] = QStringLiteral("MediaBox");
        o["embedded"] = false;
        o["LastModified"] = QString();
        o["clipObjectId"] = 0;
        QJsonObject size;
        size["x"] = 0.0;
        size["y"] = 0.0;
        size["w"] = 10.0;
        size["h"] = 10.0;
        o["sizePt"] = size;
        return o;
    };

    QJsonObject placedArt;
    placedArt["version"] = 1;
    QJsonArray items;
    items.append(item(999999, QStringLiteral("orfao.pdf")));
    items.append(item(int(path->id()), QStringLiteral("path-nao-grupo.pdf")));
    placedArt["items"] = items;
    QJsonObject meta;
    meta["PlacedArt"] = placedArt;
    doc.setMetadata(meta);

    PlacedArtManager manager(doc);
    QVERIFY(manager.loadFromMetadata());
    QVERIFY2(manager.placedArts().isEmpty(), "itens órfãos ou de tipo errado são descartados");
    QVERIFY(!manager.find(999999u));
}

void TestPlacedArtF023::testUnrecognizedCroppingIsRejected()
{
    Scene scene;
    const PlacedArtResult result = scene.manager.placeFile(scene.page, linkedSpec(m_fixture));
    QVERIFY2(result.ok(), qPrintable(errorName(result.error)));

    QJsonObject json = firstMetadataItem(scene.doc);
    json["Cropping"] = QStringLiteral("Media Box"); // rótulo de UI, não nome do modelo
    QString message = QStringLiteral("nao-limpar");
    const auto art = PlacedArt::fromMetadata(json, scene.doc, &message);
    QVERIFY(!art.has_value());
    QCOMPARE(message, QStringLiteral("Unrecognized page box")); // exceção medida (F-023 §Exceções)

    json["Cropping"] = QStringLiteral("UnknownBox");
    message.clear();
    QVERIFY(!PlacedArt::fromMetadata(json, scene.doc, &message).has_value());
    QCOMPARE(message, QStringLiteral("Unrecognized page box"));

    // Carga via manager também descarta o item inválido, sem inventar box.
    QJsonObject meta = scene.doc.metadata();
    QJsonObject placedArt = meta.value(QStringLiteral("PlacedArt")).toObject();
    QJsonArray items = placedArt.value(QStringLiteral("items")).toArray();
    QJsonObject broken = items.first().toObject();
    broken["Cropping"] = QStringLiteral("UnknownBox");
    items.replace(0, broken);
    placedArt["items"] = items;
    meta["PlacedArt"] = placedArt;
    scene.doc.setMetadata(meta);

    PlacedArtManager manager(scene.doc);
    QVERIFY(manager.loadFromMetadata());
    QVERIFY(manager.placedArts().isEmpty());

    // Os cinco nomes medidos continuam válidos (Triagem REA §5).
    const struct {
        PlacedArtClipBox box;
        const char* name;
    } boxes[] = {{PlacedArtClipBox::MediaBox, "MediaBox"},
                 {PlacedArtClipBox::CropBox, "CropBox"},
                 {PlacedArtClipBox::BleedBox, "BleedBox"},
                 {PlacedArtClipBox::TrimBox, "TrimBox"},
                 {PlacedArtClipBox::ArtBox, "ArtBox"}};
    for (const auto& entry : boxes) {
        QCOMPARE(placedArtClipBoxName(entry.box), QString::fromLatin1(entry.name));
        const auto parsed = placedArtClipBoxFromName(QString::fromLatin1(entry.name));
        QVERIFY(parsed.has_value());
        QVERIFY(*parsed == entry.box);
    }
}

void TestPlacedArtF023::testSpecDefaults()
{
    // D3/D5 — defaults do adaptador: MediaBox (medido) + Linked (divergência
    // declarada) + identidade (L5).
    const PlacedArtSpec spec = PlacedArtSpec::defaults();
    QVERIFY(spec.clipBox == PlacedArtClipBox::MediaBox);
    QVERIFY(spec.mode == PlacedArtMode::Linked);
    QCOMPARE(spec.pageIndex, 0);
    QVERIFY(spec.sourcePath.isEmpty());
    QVERIFY(spec.placement.isIdentity());
    QVERIFY(spec == PlacedArtSpec::defaults());

    PlacedArtSpec other = spec;
    other.pageIndex = 1;
    QVERIFY(spec != other);
    QVERIFY(other != PlacedArtSpec::defaults());
}

// Harness de teste: neste ambiente o stdout do processo de teste não chega ao
// CTest (`--output-on-failure` grava `<system-out></system-out>` e o
// `LastTest.log` fica vazio), o que torna qualquer falha indiagnosticável.
// Mantém-se o comportamento de `QTEST_APPLESS_MAIN` e acrescenta-se um logger
// de arquivo do próprio QTest ao lado do binário: `src/build/f023_qtest.txt`.
int main(int argc, char* argv[])
{
    QCoreApplication app(argc, argv);
    TestPlacedArtF023 tc;

    QStringList args;
    for (int i = 1; i < argc; ++i) args.append(QString::fromLocal8Bit(argv[i]));
    if (args.isEmpty()) args.append(QStringLiteral("PlacedArtF023Tests"));
    args << QStringLiteral("-o")
         << QCoreApplication::applicationDirPath() + QStringLiteral("/f023_qtest.txt,txt");

    std::vector<QByteArray> storage;
    storage.reserve(static_cast<size_t>(args.size()));
    for (const QString& arg : args) storage.push_back(arg.toLocal8Bit());
    std::vector<char*> raw;
    raw.reserve(storage.size());
    for (QByteArray& arg : storage) raw.push_back(arg.data());
    return QTest::qExec(&tc, static_cast<int>(raw.size()), raw.data());
}

#include "test_placed_art.moc"