// F-020 — Dimensions (`Prepress > Add Dimensions` / `Marks > + > Add Dimensions Mark`).
//
// Testes unitários de ADR-020 D9 (testabilidade sem GUI). Nenhum widget é
// instanciado, nenhum arquivo de src/ui/ é incluído: o alvo exercita
// src/prepress/dimensions.cpp + src/document/** com Qt Core/Gui (D9.10).
//
// Evidência que fundamenta cada grupo de casos:
//   R2.6 / D5.5  CAP-20261201-08 passos 7-8 e 14 — textos `100,43 mm`, `30,62 mm`,
//                `210,00 mm`, `297,00 mm`; vírgula decimal; unidade com um espaço.
//   R3 / D9.2    CAP passos 7-8 e 14 — Arial 14 pt, 0,35 mm, 1,76 mm (4 margens), mm,
//                2 casas, zeros mantidos, tinta `Dimensions and text`.
//   R1.4 / D5.7  GHIDRA-DocumentDimensions-0x18000d3f0…-0x18000d420 (SetDoMark*Side),
//                -0x18000af10 (AddDimensionArrow: cota + extensão + seta + texto).
//   R5 / D3      GHIDRA-DocumentDimensions-0x180015460 (perfil `Dimensions and text`),
//                CAP passos 7 e 14 (camada `Dimension...`; `Dynamic M...` + `Dimensions ...`).
//   R6 / D6      CAP passos 10-11 — `Undo Add Dimensions`, uma entrada, separações de
//                volta às 4 tintas CMYK.
//   R7.4 / D8    GHIDRA-DocumentDimensions-0x180011840/-0x180016bf0 (`dimension.bounds`;
//                linhas recomputadas a partir dos parâmetros, não persistidas).
//
// Tolerância declarada (ADR-020 D9): kDimensionTolPt = 0.03 pt (mesma ordem de ADR-019 D9).
// Topologia (quantidade de linhas/extensões/setas/rótulos e camadas) é comparada exata.
//
// Divergências ADR x código encontradas ao escrever estes testes (nenhum esperado foi
// ajustado "para passar"; as correções abaixo são aritméticas, não de conveniência):
//   1. D9.1 diz `100,43 mm ⇒ "284,64 pt"`. A regra de conversão fixada em D5.1/D5.2 é
//      72/25,4: 100,43 x 72/25,4 = 284,68346... ⇒ o esperado correto é "284,68 pt".
//      O número da ADR é erro aritmético de arredondamento; o teste asserta 284,68.
//   2. D3 diz que `boundsPt` = caixa medida "expandida pelas margens ... e pelos rótulos".
//      D9.3 e dimensions.cpp:284-287 dizem/implementam apenas as margens dos lados marcados
//      (rótulos ficam fora do retângulo de representação). O teste asserta D9.3 + código e
//      registra a divergência no relatório; ambos não podem ser verdadeiros ao mesmo tempo.
//   3. D4 não lista `m_referenceBox`/`m_layerIds` em `DimensionMark`, mas dimensions.h:181-182
//      os adiciona (e D8 exige `referenceBox`/`layerIds` na metadata). Uso os getters reais.
//   4. `DimensionSpec::rotationDeg` não é gravado por `toMetadata()` (D8 também não o lista):
//      round-trip só o preserva porque o default é 0,00° — coberto em D9.9 abaixo.
//   5. O aceite "camada inválida ⇒ erro" não tem caminho na API: `addDimensions*` cria a
//      própria camada e não recebe LayerId, então só existe validação de página, de pilha de
//      undo e de geometria. O caso equivalente (página inválida) está coberto em D9.5.

#include <QtTest/QtTest>
#include <QJsonArray>
#include <QJsonObject>
#include <QLocale>
#include <QLineF>
#include <QPointF>
#include <QPolygonF>
#include <QRectF>
#include <QStringList>
#include <QTransform>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <memory>
#include <vector>

#include "../../src/prepress/dimensions.h"
#include "../../src/document/document_model.h"
#include "../../src/document/undo.h"

using namespace ArtPlus;

namespace {

// ADR-020 D9 — tolerância declarada (pt).
constexpr double kDimensionTolPt = 0.03;
// ADR-020 D5.1 — 72/25,4 é a definição de ponto PDF (mesma constante do backend).
constexpr double kPtsPerMm = 72.0 / 25.4;

double mmToPt(double mm) { return mm * kPtsPerMm; }
double ptToMm(double pt) { return pt / kPtsPerMm; }

bool nearValue(double a, double b, double tol = kDimensionTolPt) {
    return std::abs(a - b) <= tol;
}

bool nearPoint(const QPointF& a, const QPointF& b, double tol = kDimensionTolPt) {
    return std::abs(a.x() - b.x()) <= tol && std::abs(a.y() - b.y()) <= tol;
}

bool nearLine(const QLineF& a, const QLineF& b, double tol = kDimensionTolPt) {
    return nearPoint(a.p1(), b.p1(), tol) && nearPoint(a.p2(), b.p2(), tol);
}

bool nearRect(const QRectF& a, const QRectF& b, double tol = kDimensionTolPt) {
    return std::abs(a.left() - b.left()) <= tol &&
           std::abs(a.top() - b.top()) <= tol &&
           std::abs(a.right() - b.right()) <= tol &&
           std::abs(a.bottom() - b.bottom()) <= tol &&
           std::abs(a.width() - b.width()) <= tol &&
           std::abs(a.height() - b.height()) <= tol;
}

QString rectText(const QRectF& r) {
    return QStringLiteral("[%1,%2 %3x%4]")
        .arg(r.left(), 0, 'f', 4).arg(r.top(), 0, 'f', 4)
        .arg(r.width(), 0, 'f', 4).arg(r.height(), 0, 'f', 4);
}

QString pointText(const QPointF& p) {
    return QStringLiteral("(%1,%2)").arg(p.x(), 0, 'f', 4).arg(p.y(), 0, 'f', 4);
}

// A4 em pontos (210,00 x 297,00 mm) — página de CAP-20261201-08.
QRectF a4Pt() {
    return QRectF(0.0, 0.0, mmToPt(210.0), mmToPt(297.0));
}

// Página com uma camada base `Page 1`, como no fixture de ADR-018 D9.
PageId setupPage(Document& doc, const QRectF& media, const QRectF& trim) {
    auto layer = std::make_shared<Layer>(QStringLiteral("Page 1"));
    doc.addLayer(layer);

    auto page = std::make_shared<Page>();
    page->boxes().mediaBox = media;
    page->boxes().cropBox = media;
    page->boxes().bleedBox = media;
    page->boxes().trimBox = trim;
    page->boxes().artBox = trim;
    page->addLayer(layer->id());
    doc.addPage(page);
    return page->id();
}

// Separações CMYK iniciais: o undo medido devolve `Separations` a 4 tintas (CAP passo 11).
void seedCmykSeparations(Document& doc) {
    std::vector<Separation::Entry> info;
    const char* names[] = {"Cyan", "Magenta", "Yellow", "Black"};
    for (const char* name : names) {
        Separation::Entry entry;
        entry.type = Separation::Type::Process;
        entry.name = QString::fromLatin1(name);
        entry.tint = 1.0f;
        info.push_back(entry);
    }
    doc.setSeparationInfo(info);
}

// Conteúdo de fixture: retângulo fechado como PathObject na camada indicada.
ObjectId addRectPath(Document& doc, LayerId layerId, const QRectF& rect) {
    auto path = std::make_shared<PathObject>();
    path->setLayerId(layerId);
    path->addMove(rect.topLeft());
    path->addLine(rect.topRight());
    path->addLine(rect.bottomRight());
    path->addLine(rect.bottomLeft());
    path->closePath();
    doc.addObject(path);
    if (auto layer = doc.layer(layerId)) layer->addObject(path->id());
    return path->id();
}

std::vector<std::shared_ptr<TextObject>> textChildren(const Document& doc, ObjectId groupId) {
    std::vector<std::shared_ptr<TextObject>> out;
    auto group = doc.object(groupId);
    if (!group) return out;
    for (ObjectId childId : group->children()) {
        if (auto text = std::dynamic_pointer_cast<TextObject>(doc.object(childId))) out.push_back(text);
    }
    return out;
}

bool layerListContains(const std::vector<uint32_t>& layers, LayerId id) {
    return std::find(layers.begin(), layers.end(), id) != layers.end();
}

// "Nada criado" (D5.3.3 / D7): objetos, camadas, separações e metadata intactos.
struct DocState {
    size_t objects = 0;
    size_t layers = 0;
    size_t separations = 0;
    bool hasDimensionsMetadata = false;
};

DocState captureState(const Document& doc, PageId page) {
    DocState state;
    state.objects = doc.objectIds().size();
    if (auto pageObject = doc.page(page)) state.layers = pageObject->layers().size();
    state.separations = doc.separationInfo().size();
    state.hasDimensionsMetadata = doc.metadata().contains(QStringLiteral("Dimensions"));
    return state;
}

bool stateUnchanged(const Document& doc, PageId page, const DocState& before) {
    const DocState now = captureState(doc, page);
    return now.objects == before.objects &&
           now.layers == before.layers &&
           now.separations == before.separations &&
           now.hasDimensionsMetadata == before.hasDimensionsMetadata;
}

QString stateText(const Document& doc, PageId page) {
    const DocState now = captureState(doc, page);
    return QStringLiteral("objects=%1 layers=%2 separations=%3 metadata=%4")
        .arg(static_cast<qulonglong>(now.objects))
        .arg(static_cast<qulonglong>(now.layers))
        .arg(static_cast<qulonglong>(now.separations))
        .arg(now.hasDimensionsMetadata ? 1 : 0);
}

// Alvo canônico de D9.3/D9.6: 100,43 x 30,62 mm — o par medido na barra `<Dimensions>`.
QRectF measuredTargetPt() {
    return QRectF(20.0, 40.0, mmToPt(100.43), mmToPt(30.62));
}

} // namespace

class TestDimensionsF020 : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    // D9.1 — formatação e unidades.
    void testFormatDistanceUnits_D9_1();
    void testFormatDistancePrecisionAndZeros_D9_1();
    void testFormatDistanceUnsupportedUnit_D9_5();

    // D9.2 — defaults medidos.
    void testDefaults_D9_2();

    // D9.3 — geometria pura.
    void testGeometryContentBox_D9_3();
    void testGeometryAllSides_D9_3();
    void testGeometrySingleSide_D9_3();
    void testGeometryInvalidTarget_D9_3();

    // D9.5 — validação (limite e falha).
    void testValidateErrors_D9_5();

    // D9.4 — marca da página pela Trim Box.
    void testPageMarkTrimBox_D9_4();

    // D9.6 — representação no documento (criação).
    void testCreationRepresentation_D9_6();
    void testCreationMeasuresContentUnion_D5_3();
    void testCreationSelectionOverridesContent_D5_3();
    void testCreationNoTargetNoChange_D9_5();
    void testCreationInvalidPageAndMissingUndoStack_D9_5();
    void testCreationInvalidSpecNoChange_D9_5();

    // D9.7 — separação única.
    void testSeparationNotDuplicated_D9_7();

    // D9.8 — undo/redo.
    void testUndoRedo_D9_8();

    // D9.9 — metadata.
    void testMetadataRoundTrip_D9_9();

    // R-01 — persistência/carga real (manager novo no mesmo documento).
    void testPersistedMarksContinueNumbering_F020();

private:
    QLocale m_originalLocale;
};

void TestDimensionsF020::initTestCase() {
    // Diagnóstico: sem buffer de linha, um caso que aborta apaga toda a saída do
    // QtTest (o ctest captura por pipe e o resumo é perdido). Não afeta asserções.
    std::setvbuf(stdout, nullptr, _IOLBF, 0);
    std::setvbuf(stderr, nullptr, _IOLBF, 0);
    // D5.5 — nos testes o locale é fixado; `DimensionBuilder::build` usa o locale
    // default da aplicação (dimensions.cpp:280-282) e o esperado medido tem vírgula.
    m_originalLocale = QLocale();
    QLocale::setDefault(QLocale(QLocale::Portuguese, QLocale::Brazil));
}

void TestDimensionsF020::cleanupTestCase() {
    QLocale::setDefault(m_originalLocale);
}

// ---------------------------------------------------------------- D9.1

void TestDimensionsF020::testFormatDistanceUnits_D9_1() {
    const QLocale br(QLocale::Portuguese, QLocale::Brazil);

    // R2.1/R2.4/D5.2 — as quatro unidades reconhecidas pelo leitor medido.
    QCOMPARE(DimensionFormatter::unitSuffix(DimensionUnit::Millimeter), QStringLiteral("mm"));
    QCOMPARE(DimensionFormatter::unitSuffix(DimensionUnit::Centimeter), QStringLiteral("cm"));
    QCOMPARE(DimensionFormatter::unitSuffix(DimensionUnit::Inch), QStringLiteral("in"));
    QCOMPARE(DimensionFormatter::unitSuffix(DimensionUnit::Point), QStringLiteral("pt"));

    // D5.2 — conversões a partir de mm.
    QVERIFY2(nearValue(DimensionFormatter::toUnit(100.43, DimensionUnit::Millimeter), 100.43, 1e-12),
             "mm -> mm must be the identity");
    QVERIFY2(nearValue(DimensionFormatter::toUnit(100.43, DimensionUnit::Centimeter), 10.043, 1e-12),
             "cm = mm/10");
    QVERIFY2(nearValue(DimensionFormatter::toUnit(100.43, DimensionUnit::Inch), 100.43 / 25.4, 1e-6),
             "in = mm/25,4");
    QVERIFY2(nearValue(DimensionFormatter::toUnit(25.4, DimensionUnit::Point), 72.0, 1e-9),
             "pt = mm*72/25,4 (25,4 mm == 72 pt)");

    // R2.6/D5.5 — "[valor] [unidade]", vírgula decimal, precisão 2.
    QCOMPARE(DimensionFormatter::formatDistance(100.43, DimensionUnit::Millimeter, 2, false, br),
             QStringLiteral("100,43 mm"));
    QCOMPARE(DimensionFormatter::formatDistance(100.43, DimensionUnit::Centimeter, 2, false, br),
             QStringLiteral("10,04 cm"));
    QCOMPARE(DimensionFormatter::formatDistance(100.43, DimensionUnit::Inch, 2, false, br),
             QStringLiteral("3,95 in"));
    // D9.1 traz "284,64 pt"; 100,43 x 72/25,4 = 284,68346 -> 284,68 (ver nota 1 do topo).
    QCOMPARE(DimensionFormatter::formatDistance(100.43, DimensionUnit::Point, 2, false, br),
             QStringLiteral("284,68 pt"));

    // D5.5 — exatamente um espaço antes da unidade, nenhum separador de milhar.
    const QString formatted =
        DimensionFormatter::formatDistance(100.43, DimensionUnit::Millimeter, 2, false, br);
    QCOMPARE(formatted.count(QLatin1Char(' ')), 1);
    QVERIFY2(formatted.endsWith(QStringLiteral(" mm")), "unit must be suffixed after one space");
    QCOMPARE(DimensionFormatter::formatDistance(1234.5, DimensionUnit::Millimeter, 2, false, br),
             QStringLiteral("1234,50 mm"));
}

void TestDimensionsF020::testFormatDistancePrecisionAndZeros_D9_1() {
    const QLocale br(QLocale::Portuguese, QLocale::Brazil);

    // R2.2/D5.5 — `precision` fixa as casas; valores limite 0 e 3.
    QCOMPARE(DimensionFormatter::formatDistance(100.43, DimensionUnit::Millimeter, 0, false, br),
             QStringLiteral("100 mm"));
    QCOMPARE(DimensionFormatter::formatDistance(100.43, DimensionUnit::Millimeter, 3, false, br),
             QStringLiteral("100,430 mm"));

    // R2.5/D5.5 — removeZeros=false mantém exatamente `precision` casas (medido).
    QCOMPARE(DimensionFormatter::formatDistance(100.0, DimensionUnit::Millimeter, 2, false, br),
             QStringLiteral("100,00 mm"));

    // R2.5/D5.5 — removeZeros=true com piso mindecimals:0.
    QCOMPARE(DimensionFormatter::formatDistance(100.0, DimensionUnit::Millimeter, 2, true, br),
             QStringLiteral("100 mm"));
    QCOMPARE(DimensionFormatter::formatDistance(100.43, DimensionUnit::Millimeter, 3, true, br),
             QStringLiteral("100,43 mm"));
    QCOMPARE(DimensionFormatter::formatDistance(0.0, DimensionUnit::Millimeter, 2, true, br),
             QStringLiteral("0 mm"));
    QCOMPARE(DimensionFormatter::formatDistance(10.4, DimensionUnit::Millimeter, 0, true, br),
             QStringLiteral("10 mm"));

    // Falha: precisão negativa não produz texto formatado (validate devolve InvalidGeometry).
    QVERIFY2(DimensionFormatter::formatDistance(100.43, DimensionUnit::Millimeter, -1, false, br)
                 .isEmpty(),
             "negative precision must not produce a formatted distance");
}

void TestDimensionsF020::testFormatDistanceUnsupportedUnit_D9_5() {
    const QLocale br(QLocale::Portuguese, QLocale::Brazil);
    const auto bogusUnit = static_cast<DimensionUnit>(17);

    // D5.2 — unidade fora do enum fechado: sem sufixo e sem string.
    QVERIFY2(DimensionFormatter::unitSuffix(bogusUnit).isEmpty(),
             "unit outside mm/cm/in/pt must have no suffix");
    QVERIFY2(DimensionFormatter::formatDistance(100.43, bogusUnit, 2, false, br).isEmpty(),
             "unit outside mm/cm/in/pt must not produce a formatted distance");
}

// ---------------------------------------------------------------- D9.2

void TestDimensionsF020::testDefaults_D9_2() {
    // R3/CAP passos 7-8 e 14 — defaults medidos num único lugar (DimensionSpec::defaults()).
    const DimensionSpec spec = DimensionSpec::defaults();

    QCOMPARE(spec.markTop, false);
    QCOMPARE(spec.markBottom, true); // largura abaixo (medido)
    QCOMPARE(spec.markLeft, false);
    QCOMPARE(spec.markRight, true);  // altura à direita (medido)

    QCOMPARE(spec.marginTopMm, 1.76);
    QCOMPARE(spec.marginBottomMm, 1.76);
    QCOMPARE(spec.marginLeftMm, 1.76);
    QCOMPARE(spec.marginRightMm, 1.76);

    QCOMPARE(spec.clearDistanceTopMm, 0.0); // D4: valor NÃO medido, TODO(F-020)
    QCOMPARE(spec.clearDistanceBottomMm, 0.0);
    QCOMPARE(spec.clearDistanceLeftMm, 0.0);
    QCOMPARE(spec.clearDistanceRightMm, 0.0);

    QCOMPARE(spec.unit, DimensionUnit::Millimeter);
    QCOMPARE(spec.precision, 2);
    QCOMPARE(spec.removeZeros, false);

    QCOMPARE(spec.lineStyle, 0);       // D5.6: código opaco, não aplicado
    QVERIFY(qAbs(spec.lineWidthMm - 0.35) <= 1e-12);
    QCOMPARE(spec.arrowHead, DimensionArrowHead::Outward);
    QCOMPARE(spec.boxOrigin, DimensionBoxOrigin::CenterBottom);

    QCOMPARE(spec.fontFamily, QStringLiteral("Arial"));
    QVERIFY(qAbs(spec.fontSizePt - 14.0) <= 1e-12);
    QCOMPARE(spec.separationName, QStringLiteral("Dimensions and text"));
    QVERIFY(qAbs(spec.rotationDeg - 0.0) <= 1e-12);

    // `defaults()` é o mesmo valor de um DimensionSpec{} (fonte única de defaults).
    QVERIFY2(spec == DimensionSpec(), "defaults() must equal a value-initialized DimensionSpec");
}

// ---------------------------------------------------------------- D9.3

void TestDimensionsF020::testGeometryContentBox_D9_3() {
    const DimensionSpec spec = DimensionSpec::defaults();
    const QRectF target = measuredTargetPt();
    const DimensionGeometry geometry = DimensionBuilder::build(spec, target);

    QVERIFY2(geometry.ok(), qPrintable(geometry.message));
    QVERIFY2(geometry.message.isEmpty(), "a valid build carries no message");
    QVERIFY(nearRect(geometry.targetPt, target));

    // D9.3 — boundsPt = caixa medida + 1,76 mm nos lados marcados (bottom+right).
    // D3 fala em incluir também os rótulos; nem D9.3 nem o código o fazem (nota 2 do topo).
    const double marginPt = mmToPt(1.76);
    const QRectF expectedBounds(target.left(), target.top(),
                                target.width() + marginPt, target.height() + marginPt);
    QVERIFY2(nearRect(geometry.boundsPt, expectedBounds, kDimensionTolPt),
             qPrintable(QStringLiteral("bounds: got %1, expected %2")
                            .arg(rectText(geometry.boundsPt), rectText(expectedBounds))));

    // Um lado marcado = 1 linha de cota, 2 linhas de extensão, 2 chevrons e 1 rótulo.
    QCOMPARE(geometry.dimensionLines.size(), int(2));
    QCOMPARE(geometry.extensionLines.size(), int(4));
    QCOMPARE(geometry.arrowHeads.size(), int(4));
    QCOMPARE(geometry.labels.size(), int(2));

    // Linha de cota inferior e linha de cota direita (ordem: bottom, right — D1/A2).
    const QLineF bottomLine(target.left(), target.bottom() + marginPt,
                            target.right(), target.bottom() + marginPt);
    QVERIFY2(nearLine(geometry.dimensionLines.at(0), bottomLine),
             qPrintable(QStringLiteral("bottom dimension line: %1,%2 -> %3,%4")
                            .arg(geometry.dimensionLines.at(0).x1())
                            .arg(geometry.dimensionLines.at(0).y1())
                            .arg(geometry.dimensionLines.at(0).x2())
                            .arg(geometry.dimensionLines.at(0).y2())));
    const QLineF rightLine(target.right() + marginPt, target.top(),
                           target.right() + marginPt, target.bottom());
    QVERIFY2(nearLine(geometry.dimensionLines.at(1), rightLine),
             "right dimension line must sit at target.right + margin");

    // Extensões: duas por lado marcado, da caixa até o eixo da cota.
    QVERIFY(nearLine(geometry.extensionLines.at(0),
                     QLineF(target.left(), target.top(), target.left(), target.bottom() + marginPt)));
    QVERIFY(nearLine(geometry.extensionLines.at(1),
                     QLineF(target.right(), target.bottom(),
                            target.right(), target.bottom() + marginPt)));
    QVERIFY(nearLine(geometry.extensionLines.at(2),
                     QLineF(target.left(), target.top(), target.right() + marginPt, target.top())));
    QVERIFY(nearLine(geometry.extensionLines.at(3),
                     QLineF(target.right(), target.bottom(),
                            target.right() + marginPt, target.bottom())));

    // Chevrons `Outward` (D5.7, construção declarada): 3 pontos com o bico na ponta.
    for (const QPolygonF& chevron : geometry.arrowHeads) {
        QCOMPARE(chevron.size(), int(3));
    }
    QVERIFY(nearPoint(geometry.arrowHeads.at(0).at(1), QPointF(target.left(), target.bottom() + marginPt)));
    QVERIFY(nearPoint(geometry.arrowHeads.at(1).at(1), QPointF(target.right(), target.bottom() + marginPt)));
    QVERIFY(nearPoint(geometry.arrowHeads.at(2).at(1), QPointF(target.right() + marginPt, target.top())));
    QVERIFY(nearPoint(geometry.arrowHeads.at(3).at(1), QPointF(target.right() + marginPt, target.bottom())));

    // R2.6 — rótulos coerentes com a caixa medida (100,43 x 30,62 mm, medido).
    QCOMPARE(geometry.labels.at(0).text, QStringLiteral("100,43 mm"));
    QCOMPARE(geometry.labels.at(0).rotationDeg, 0.0);
    QCOMPARE(geometry.labels.at(1).text, QStringLiteral("30,62 mm"));
    QCOMPARE(geometry.labels.at(1).rotationDeg, 90.0); // medido: texto de altura girado 90°

    // D5.4 (declarado, sem QFontMetrics): âncora = ponto médio da cota + 0,7 x fontSizePt.
    const double textOffsetPt = 0.7 * spec.fontSizePt;
    const QPointF bottomAnchor((target.left() + target.right()) / 2.0,
                               target.bottom() + marginPt + textOffsetPt);
    const QPointF rightAnchor(target.right() + marginPt + textOffsetPt,
                              (target.top() + target.bottom()) / 2.0);
    QVERIFY2(nearPoint(geometry.labels.at(0).anchorPt, bottomAnchor),
             qPrintable(QStringLiteral("width label anchor: got %1, expected %2")
                            .arg(pointText(geometry.labels.at(0).anchorPt), pointText(bottomAnchor))));
    QVERIFY2(nearPoint(geometry.labels.at(1).anchorPt, rightAnchor),
             qPrintable(QStringLiteral("height label anchor: got %1, expected %2")
                            .arg(pointText(geometry.labels.at(1).anchorPt), pointText(rightAnchor))));
}

void TestDimensionsF020::testGeometryAllSides_D9_3() {
    // R1.4 — presença de cota por lado é opcional; os 4 lados usam a mesma construção.
    DimensionSpec spec = DimensionSpec::defaults();
    spec.markTop = true;
    spec.markBottom = true;
    spec.markLeft = true;
    spec.markRight = true;

    const QRectF target = measuredTargetPt();
    const DimensionGeometry geometry = DimensionBuilder::build(spec, target);
    QVERIFY2(geometry.ok(), qPrintable(geometry.message));

    const double marginPt = mmToPt(1.76);
    const QRectF expectedBounds = target.adjusted(-marginPt, -marginPt, marginPt, marginPt);
    QVERIFY2(nearRect(geometry.boundsPt, expectedBounds),
             qPrintable(QStringLiteral("4 sides bounds: got %1, expected %2")
                            .arg(rectText(geometry.boundsPt), rectText(expectedBounds))));

    QCOMPARE(geometry.dimensionLines.size(), int(4));
    QCOMPARE(geometry.extensionLines.size(), int(8));
    QCOMPARE(geometry.arrowHeads.size(), int(8));
    QCOMPARE(geometry.labels.size(), int(4));

    // Ordem de construção: bottom (largura), right (altura), top (largura), left (altura).
    QCOMPARE(geometry.labels.at(0).text, QStringLiteral("100,43 mm"));
    QCOMPARE(geometry.labels.at(1).text, QStringLiteral("30,62 mm"));
    QCOMPARE(geometry.labels.at(2).text, QStringLiteral("100,43 mm"));
    QCOMPARE(geometry.labels.at(3).text, QStringLiteral("30,62 mm"));
    QCOMPARE(geometry.labels.at(0).rotationDeg, 0.0);
    QCOMPARE(geometry.labels.at(1).rotationDeg, 90.0);
    QCOMPARE(geometry.labels.at(2).rotationDeg, 0.0);
    QCOMPARE(geometry.labels.at(3).rotationDeg, 90.0);
}

void TestDimensionsF020::testGeometrySingleSide_D9_3() {
    DimensionSpec spec = DimensionSpec::defaults();
    spec.markRight = false; // só o lado inferior (largura)

    const QRectF target = measuredTargetPt();
    const DimensionGeometry geometry = DimensionBuilder::build(spec, target);
    QVERIFY2(geometry.ok(), qPrintable(geometry.message));

    QCOMPARE(geometry.dimensionLines.size(), int(1));
    QCOMPARE(geometry.extensionLines.size(), int(2));
    QCOMPARE(geometry.arrowHeads.size(), int(2));
    QCOMPARE(geometry.labels.size(), int(1));
    QCOMPARE(geometry.labels.at(0).text, QStringLiteral("100,43 mm"));

    // Nenhuma margem nos lados não marcados: right/top da caixa de representação intactos.
    const double marginPt = mmToPt(1.76);
    QVERIFY(qAbs(geometry.boundsPt.right() - target.right()) <= kDimensionTolPt);
    QVERIFY(qAbs(geometry.boundsPt.top() - target.top()) <= kDimensionTolPt);
    QVERIFY(qAbs(geometry.boundsPt.left() - target.left()) <= kDimensionTolPt);
    QVERIFY(qAbs(geometry.boundsPt.bottom() - (target.bottom() + marginPt)) <= kDimensionTolPt);
}

void TestDimensionsF020::testGeometryInvalidTarget_D9_3() {
    const DimensionSpec spec = DimensionSpec::defaults();

    // Falha: caixa de área zero não tem cota possível (D4 InvalidGeometry, mensagem vazia).
    const DimensionGeometry empty = DimensionBuilder::build(spec, QRectF(10.0, 10.0, 0.0, 50.0));
    QCOMPARE(empty.error, DimensionError::InvalidGeometry);
    QVERIFY2(empty.message.isEmpty(), "InvalidGeometry has no measured literal (D4)");
    QVERIFY(!empty.ok());
    QCOMPARE(empty.dimensionLines.size(), int(0));
    QCOMPARE(empty.labels.size(), int(0));

    // Limite: precisão negativa impede o build (validate roda antes da geometria).
    DimensionSpec badPrecision = spec;
    badPrecision.precision = -1;
    const DimensionGeometry invalid = DimensionBuilder::build(badPrecision, measuredTargetPt());
    QCOMPARE(invalid.error, DimensionError::InvalidGeometry);
    QVERIFY(invalid.message.isEmpty());
    QCOMPARE(invalid.dimensionLines.size(), int(0));
}

// ---------------------------------------------------------------- D9.5 (validação)

void TestDimensionsF020::testValidateErrors_D9_5() {
    const DimensionSpec good = DimensionSpec::defaults();
    QString message = QStringLiteral("sentinel");

    // Caso normal.
    QCOMPARE(DimensionBuilder::validate(good, &message), DimensionError::None);
    QVERIFY2(message.isEmpty(), "a valid spec clears the message");

    // Limite/falha — mesmas condições que D4 promete e o builder aplica.
    {
        DimensionSpec spec = good;
        spec.markBottom = false; // nenhum lado marcado (defaults: bottom e right true)
        spec.markRight = false;
        message = QStringLiteral("sentinel");
        QCOMPARE(DimensionBuilder::validate(spec, &message), DimensionError::InvalidGeometry);
        QVERIFY2(message.isEmpty(), "no measured literal for InvalidGeometry");
    }
    {
        DimensionSpec spec = good;
        spec.marginBottomMm = -1.0;
        QCOMPARE(DimensionBuilder::validate(spec), DimensionError::InvalidGeometry);
    }
    {
        DimensionSpec spec = good;
        spec.clearDistanceLeftMm = -0.5;
        QCOMPARE(DimensionBuilder::validate(spec), DimensionError::InvalidGeometry);
    }
    {
        DimensionSpec spec = good;
        spec.lineWidthMm = -0.1;
        QCOMPARE(DimensionBuilder::validate(spec), DimensionError::InvalidGeometry);
    }
    {
        DimensionSpec spec = good;
        spec.precision = -1;
        QCOMPARE(DimensionBuilder::validate(spec), DimensionError::InvalidGeometry);
    }
    {
        DimensionSpec spec = good;
        spec.fontSizePt = 0.0;
        QCOMPARE(DimensionBuilder::validate(spec), DimensionError::InvalidGeometry);
    }
    {
        DimensionSpec spec = good;
        spec.separationName = QStringLiteral("   ");
        QCOMPARE(DimensionBuilder::validate(spec), DimensionError::InvalidGeometry);
    }
    {
        // Exceção medida `Unsupported Font` (spec §Exceções).
        DimensionSpec spec = good;
        spec.fontFamily = QStringLiteral("  ");
        message.clear();
        QCOMPARE(DimensionBuilder::validate(spec, &message), DimensionError::UnsupportedFont);
        QCOMPARE(message, QStringLiteral("Unsupported Font"));
    }
    {
        // Exceção medida `Unsupported Unit` (GHIDRA-DocumentDimensions-0x180011840).
        DimensionSpec spec = good;
        spec.unit = static_cast<DimensionUnit>(9);
        message.clear();
        QCOMPARE(DimensionBuilder::validate(spec, &message), DimensionError::UnsupportedUnit);
        QCOMPARE(message, QStringLiteral("Unsupported Unit"));
    }
    {
        // Exceção medida `Unsupported Arrowhead Style` (-0x180012620).
        DimensionSpec spec = good;
        spec.arrowHead = static_cast<DimensionArrowHead>(3);
        message.clear();
        QCOMPARE(DimensionBuilder::validate(spec, &message), DimensionError::UnsupportedArrowHead);
        QCOMPARE(message, QStringLiteral("Unsupported Arrowhead Style"));
    }
    {
        // A7 — `BoxOrigin` só tem o pictograma medido e não tem literal próprio.
        DimensionSpec spec = good;
        spec.boxOrigin = static_cast<DimensionBoxOrigin>(4);
        message = QStringLiteral("sentinel");
        QCOMPARE(DimensionBuilder::validate(spec, &message), DimensionError::InvalidGeometry);
        QVERIFY2(message.isEmpty(), "BoxOrigin has no measured literal");
    }
}

// ---------------------------------------------------------------- D9.4

void TestDimensionsF020::testPageMarkTrimBox_D9_4() {
    const QRectF pageBox = a4Pt();

    Document doc;
    const PageId pageId = setupPage(doc, pageBox, pageBox);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    const size_t layersBefore = doc.page(pageId)->layers().size();
    const DimensionResult result = manager.addDimensionsMark(pageId);

    QVERIFY2(result.ok(), qPrintable(result.message));
    QCOMPARE(result.error, DimensionError::None);
    QVERIFY(result.message.isEmpty());

    // R4/CAP passo 14 — `Dimensions Mark 1` medindo a página pela Trim Box.
    QCOMPARE(manager.marks().size(), int(1));
    const DimensionMark& mark = manager.marks().first();
    QVERIFY(mark.isPageMark());
    QCOMPARE(mark.referenceBox(), PageBoxType::TrimBox);
    QCOMPARE(mark.displayName(), QStringLiteral("Dimensions Mark 1"));
    QCOMPARE(mark.objectId(), result.groupId);

    // R5.4 — o fluxo B cria DUAS camadas, na ordem observada.
    QCOMPARE(mark.layerIds().size(), int(2));
    QCOMPARE(doc.page(pageId)->layers().size(), layersBefore + 2);
    auto parentLayer = doc.layer(mark.layerIds().at(0));
    auto contentLayer = doc.layer(mark.layerIds().at(1));
    QVERIFY2(parentLayer != nullptr, "first page-mark layer must exist");
    QVERIFY2(contentLayer != nullptr, "second page-mark layer must exist");
    QCOMPARE(parentLayer->name(), QStringLiteral("Dynamic Marks"));
    QCOMPARE(contentLayer->name(), QStringLiteral("Dimensions"));
    QVERIFY(layerListContains(doc.page(pageId)->layers(), mark.layerIds().at(0)));
    QVERIFY(layerListContains(doc.page(pageId)->layers(), mark.layerIds().at(1)));

    auto group = doc.object(result.groupId);
    QVERIFY(group != nullptr);
    QCOMPARE(group->layerId(), mark.layerIds().at(1));

    // R4.2/CAP passo 14 — a cota mede 210,00 x 297,00 mm (Trim Box do fixture).
    const std::vector<std::shared_ptr<TextObject>> texts = textChildren(doc, result.groupId);
    QCOMPARE(texts.size(), size_t(2));
    QCOMPARE(texts.at(0)->text(), QStringLiteral("210,00 mm"));
    QCOMPARE(texts.at(1)->text(), QStringLiteral("297,00 mm"));
    QVERIFY2(qAbs(texts.at(1)->transform().m12() - 1.0) <= 1e-9, "height label rotated 90°");
    QVERIFY2(qAbs(texts.at(1)->transform().m11()) <= 1e-9, "height label rotated 90°");

    // D8 — boundsMm equivalente ao `dimension.bounds` (mm): 210+1,76 x 297+1,76.
    QVERIFY2(qAbs(mark.boundsMm().width() - (210.0 + 1.76)) <= 1e-6,
             qPrintable(QStringLiteral("boundsMm.width = %1").arg(mark.boundsMm().width())));
    QVERIFY2(qAbs(mark.boundsMm().height() - (297.0 + 1.76)) <= 1e-6,
             qPrintable(QStringLiteral("boundsMm.height = %1").arg(mark.boundsMm().height())));
    QVERIFY(qAbs(mark.boundsMm().x() - 0.0) <= 1e-6);
    QVERIFY(qAbs(mark.boundsMm().y() - 0.0) <= 1e-6);

    // D6 — uma única entrada de undo (rótulo do fluxo B é declaração de projeto, A4/L8).
    QCOMPARE(history.undoDescription(), QStringLiteral("Add Dimensions Mark"));

    // Limite: trocar a Trim Box no fixture muda a cota da próxima marca.
    QRectF smaller = pageBox;
    smaller.adjust(mmToPt(10.0), mmToPt(10.0), -mmToPt(10.0), -mmToPt(10.0));
    doc.page(pageId)->boxes().trimBox = smaller;

    const DimensionResult second = manager.addDimensionsMark(pageId);
    QVERIFY2(second.ok(), qPrintable(second.message));
    QCOMPARE(manager.marks().size(), int(2));
    QCOMPARE(manager.marks().at(1).displayName(), QStringLiteral("Dimensions Mark 2"));
    const std::vector<std::shared_ptr<TextObject>> secondTexts = textChildren(doc, second.groupId);
    QCOMPARE(secondTexts.size(), size_t(2));
    QCOMPARE(secondTexts.at(0)->text(), QStringLiteral("190,00 mm"));
    QCOMPARE(secondTexts.at(1)->text(), QStringLiteral("277,00 mm"));
    QVERIFY(secondTexts.at(0)->text() != texts.at(0)->text());
}

// ---------------------------------------------------------------- D9.6

void TestDimensionsF020::testCreationRepresentation_D9_6() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    seedCmykSeparations(doc);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    const DimensionSpec spec = DimensionSpec::defaults();
    const QRectF target = measuredTargetPt();
    const size_t layersBefore = doc.page(pageId)->layers().size();

    const DimensionResult result = manager.addDimensions(pageId, target, spec);
    QVERIFY2(result.ok(), qPrintable(result.message));
    QVERIFY(result.groupId != 0);

    // D3 — um GroupObject sem ObjectType novo, nome do estilo/tinta (R1.5).
    auto group = doc.object(result.groupId);
    QVERIFY2(group != nullptr, "the shown group must exist in the document");
    QCOMPARE(group->type(), ObjectType::Group);
    QCOMPARE(group->parentId(), ObjectId(0));
    QCOMPARE(group->name(), QStringLiteral("Dimensions and text"));

    // R5.4 — uma camada nova, acima da camada corrente, pertencente à página.
    const LayerId layerId = group->layerId();
    QVERIFY(layerId != 0);
    auto layer = doc.layer(layerId);
    QVERIFY2(layer != nullptr, "the created layer must exist");
    QCOMPARE(layer->name(), QStringLiteral("Dimensions"));
    QVERIFY2(layerListContains(doc.page(pageId)->layers(), layerId),
             "the created layer must belong to the page");
    QCOMPARE(doc.page(pageId)->layers().size(), layersBefore + 1);
    QCOMPARE(doc.page(pageId)->layers().back(), layerId);

    // D3 — 1 PathObject + 1 TextObject por rótulo (2 no par medido bottom+right).
    QCOMPARE(group->children().size(), size_t(3));
    auto path = std::dynamic_pointer_cast<PathObject>(doc.object(group->children().at(0)));
    QVERIFY2(path != nullptr, "the first child must be the PathObject");
    QCOMPARE(path->layerId(), layerId);
    QCOMPARE(path->parentId(), result.groupId);
    QCOMPARE(path->fillStroke().stroke.type, Color::Type::Spot);
    QCOMPARE(path->fillStroke().stroke.spotName, QStringLiteral("Dimensions and text"));
    QCOMPARE(path->fillStroke().fill.type, Color::Type::None); // cota sem preenchimento (D3)
    QVERIFY2(qAbs(path->fillStroke().strokeWidth - 0.992126) <= 1e-4,
             qPrintable(QStringLiteral("strokeWidth = %1 pt (0,35 mm)")
                            .arg(path->fillStroke().strokeWidth)));

    // D3 — o PathObject carrega cotas, extensões e chevrons em subpaths separadas:
    // 2 linhas de cota + 4 extensões (Move+Line) + 4 chevrons (Move+2 Line) = 24 elementos.
    QCOMPARE(path->elements().size(), int(24));
    int moves = 0;
    int lines = 0;
    for (const PathObject::PathElement& element : path->elements()) {
        if (element.type == PathObject::PathElement::Type::Move) ++moves;
        if (element.type == PathObject::PathElement::Type::Line) ++lines;
    }
    QCOMPARE(moves, 10);  // 2 cotas + 4 extensões + 4 chevrons
    QCOMPARE(lines, 14);  // 2 (cotas) + 4 (extensões) + 8 (2 por chevron)

    // D3/R2.6 — um TextObject por rótulo, com fonte, corpo, tinta e rotação medidos.
    const std::vector<std::shared_ptr<TextObject>> texts = textChildren(doc, result.groupId);
    QCOMPARE(texts.size(), size_t(2));
    const QStringList expectedTexts{QStringLiteral("100,43 mm"), QStringLiteral("30,62 mm")};
    QCOMPARE(texts.at(0)->text(), expectedTexts.at(0));
    QCOMPARE(texts.at(1)->text(), expectedTexts.at(1));
    for (const auto& text : texts) {
        QCOMPARE(text->layerId(), layerId);
        QCOMPARE(text->parentId(), result.groupId);
        QCOMPARE(text->fontFamily(), QStringLiteral("Arial"));
        QVERIFY2(qAbs(text->fontSize() - 14.0f) <= 1e-4f,
                 qPrintable(QStringLiteral("fontSize = %1").arg(text->fontSize())));
        QCOMPARE(text->bold(), false);
        QCOMPARE(text->fillStroke().fill.type, Color::Type::Spot);
        QCOMPARE(text->fillStroke().fill.spotName, QStringLiteral("Dimensions and text"));
        QCOMPARE(text->fillStroke().stroke.type, Color::Type::None);
    }
    // Largura sem rotação; altura girada 90° no transform (medido, CAP passo 7).
    QVERIFY2(qAbs(texts.at(0)->transform().m12()) <= 1e-9, "width label must not be rotated");
    QVERIFY2(qAbs(texts.at(1)->transform().m12() - 1.0) <= 1e-9, "height label must be rotated 90°");
    QVERIFY2(qAbs(texts.at(1)->transform().m11()) <= 1e-9, "height label must be rotated 90°");

    // D3 — a cota entra no topo (Group::AddOnTop medido; spec R1.2).
    QVERIFY(!doc.zOrderTopLevel().empty());
    QCOMPARE(doc.zOrderTopLevel().back(), result.groupId);

    // R5.1 — tinta `Dimensions and text` como 5ª separação (4 CMYK do fixture + 1 spot).
    const std::vector<Separation::Entry> separations = doc.separationInfo();
    QCOMPARE(separations.size(), size_t(5));
    QCOMPARE(separations.back().name, QStringLiteral("Dimensions and text"));
    QCOMPARE(separations.back().type, Separation::Type::Spot);
    QVERIFY2(separations.back().cmykEquivalent.isEmpty(),
             "spot colour value was not measured (D3/L7)");

    // D8 — o item aparece em metadata.Dimensions já na criação.
    QVERIFY(doc.metadata().contains(QStringLiteral("Dimensions")));
    const QJsonArray items = doc.metadata().value(QStringLiteral("Dimensions")).toObject()
                                 .value(QStringLiteral("items")).toArray();
    QCOMPARE(items.size(), int(1));
    QCOMPARE(items.at(0).toObject().value(QStringLiteral("groupId")).toInt(),
             static_cast<int>(result.groupId));

    // D6 — exatamente uma ação de undo, com o rótulo medido.
    QCOMPARE(history.undoDescription(), QStringLiteral("Add Dimensions"));
    QCOMPARE(manager.marks().size(), int(1));
    QVERIFY(!manager.marks().first().isPageMark());
}

void TestDimensionsF020::testCreationMeasuresContentUnion_D5_3() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    const LayerId baseLayer = doc.page(pageId)->layers().front();
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    // Dois objetos cuja união é 100,43 x 30,62 mm (D5.3.2: seleção vazia ⇒ conteúdo).
    const QRectF first(10.0, 20.0, mmToPt(40.0), mmToPt(15.0));
    const QRectF second(10.0 + mmToPt(30.0), 20.0 + mmToPt(10.0),
                        mmToPt(70.43), mmToPt(20.62));
    addRectPath(doc, baseLayer, first);
    addRectPath(doc, baseLayer, second);

    const DimensionResult result = manager.addDimensions(pageId);
    QVERIFY2(result.ok(), qPrintable(result.message));

    const std::vector<std::shared_ptr<TextObject>> texts = textChildren(doc, result.groupId);
    QCOMPARE(texts.size(), size_t(2));
    QCOMPARE(texts.at(0)->text(), QStringLiteral("100,43 mm"));
    QCOMPARE(texts.at(1)->text(), QStringLiteral("30,62 mm"));

    // boundsMm = união + margem dos lados marcados (bottom+right).
    const DimensionMark* mark = manager.find(result.groupId);
    QVERIFY(mark != nullptr);
    QVERIFY2(qAbs(mark->boundsMm().x() - ptToMm(10.0)) <= 1e-6,
             qPrintable(QStringLiteral("boundsMm.x = %1").arg(mark->boundsMm().x())));
    QVERIFY2(qAbs(mark->boundsMm().y() - ptToMm(20.0)) <= 1e-6,
             qPrintable(QStringLiteral("boundsMm.y = %1").arg(mark->boundsMm().y())));
    QVERIFY2(qAbs(mark->boundsMm().width() - (100.43 + 1.76)) <= 1e-6,
             qPrintable(QStringLiteral("boundsMm.w = %1").arg(mark->boundsMm().width())));
    QVERIFY2(qAbs(mark->boundsMm().height() - (30.62 + 1.76)) <= 1e-6,
             qPrintable(QStringLiteral("boundsMm.h = %1").arg(mark->boundsMm().height())));

    // D5.3.2 — a própria cota não se mede: a segunda criação devolve os mesmos rótulos.
    const DimensionResult again = manager.addDimensions(pageId);
    QVERIFY2(again.ok(), qPrintable(again.message));
    const std::vector<std::shared_ptr<TextObject>> againTexts = textChildren(doc, again.groupId);
    QCOMPARE(againTexts.size(), size_t(2));
    QCOMPARE(againTexts.at(0)->text(), QStringLiteral("100,43 mm"));
    QCOMPARE(againTexts.at(1)->text(), QStringLiteral("30,62 mm"));
}

void TestDimensionsF020::testCreationSelectionOverridesContent_D5_3() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    const LayerId baseLayer = doc.page(pageId)->layers().front();
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    const QRectF smaller(15.0, 25.0, mmToPt(40.0), mmToPt(15.0));
    const ObjectId selected = addRectPath(doc, baseLayer, smaller);
    addRectPath(doc, baseLayer, QRectF(0.0, 0.0, mmToPt(200.0), mmToPt(280.0)));

    // D5.3.1 — seleção não vazia vence o conteúdo da página.
    doc.selectObject(selected);
    const DimensionResult result = manager.addDimensions(pageId);
    QVERIFY2(result.ok(), qPrintable(result.message));

    const std::vector<std::shared_ptr<TextObject>> texts = textChildren(doc, result.groupId);
    QCOMPARE(texts.size(), size_t(2));
    QCOMPARE(texts.at(0)->text(), QStringLiteral("40,00 mm"));
    QCOMPARE(texts.at(1)->text(), QStringLiteral("15,00 mm"));
}

void TestDimensionsF020::testCreationNoTargetNoChange_D9_5() {
    // D5.3.3 — união vazia ⇒ InvalidGeometry, nenhum objeto, nenhum comando empilhado.
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    seedCmykSeparations(doc);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    const DocState before = captureState(doc, pageId);
    const DimensionResult result = manager.addDimensions(pageId);

    QCOMPARE(result.error, DimensionError::InvalidGeometry);
    QCOMPARE(result.groupId, ObjectId(0));
    QVERIFY(!result.ok());
    QVERIFY2(result.message.isEmpty(), "no measured literal for InvalidGeometry (D4)");
    QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));
    QVERIFY2(!history.canUndo(), "a failed creation must not push an undo command");
    QCOMPARE(manager.marks().size(), int(0));
}

void TestDimensionsF020::testCreationInvalidPageAndMissingUndoStack_D9_5() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    seedCmykSeparations(doc);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    // Falha: página inexistente (fluxo A e fluxo B).
    {
        const DocState before = captureState(doc, pageId);
        const DimensionResult result = manager.addDimensions(PageId(987654));
        QCOMPARE(result.error, DimensionError::InvalidPage);
        QCOMPARE(result.groupId, ObjectId(0));
        QVERIFY2(result.message.isEmpty(), "no measured literal for InvalidPage (D4)");
        QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));
        QVERIFY2(!history.canUndo(), "invalid page must not push an undo command");
    }
    {
        const DocState before = captureState(doc, pageId);
        const DimensionResult result = manager.addDimensionsMark(PageId(987654));
        QCOMPARE(result.error, DimensionError::InvalidPage);
        QCOMPARE(result.groupId, ObjectId(0));
        QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));
        QVERIFY2(!history.canUndo(), "invalid page must not push an undo command");
    }

    // D6 — sem UndoStack nada é mutado no documento (regra estrita de ADR-019 D6).
    {
        DimensionManager noHistory(doc);
        const DocState before = captureState(doc, pageId);
        const DimensionResult result = noHistory.addDimensions(pageId);
        QCOMPARE(result.error, DimensionError::MissingUndoStack);
        QCOMPARE(result.groupId, ObjectId(0));
        QVERIFY2(result.message.isEmpty(), "MissingUndoStack emits no message");
        QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));

        const DimensionResult markResult = noHistory.addDimensionsMark(pageId);
        QCOMPARE(markResult.error, DimensionError::MissingUndoStack);
        QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));
    }
}

void TestDimensionsF020::testCreationInvalidSpecNoChange_D9_5() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    seedCmykSeparations(doc);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    // Unidade fora do enum fechado ⇒ UnsupportedUnit com o literal medido.
    {
        DimensionSpec spec = DimensionSpec::defaults();
        spec.unit = static_cast<DimensionUnit>(9);
        const DocState before = captureState(doc, pageId);
        const DimensionResult result = manager.addDimensions(pageId, measuredTargetPt(), spec);
        QCOMPARE(result.error, DimensionError::UnsupportedUnit);
        QCOMPARE(result.message, QStringLiteral("Unsupported Unit"));
        QCOMPARE(result.groupId, ObjectId(0));
        QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));
        QVERIFY2(!history.canUndo(), "invalid spec must not push an undo command");
    }

    // Seta fora de `Outward` ⇒ UnsupportedArrowHead com o literal medido.
    {
        DimensionSpec spec = DimensionSpec::defaults();
        spec.arrowHead = static_cast<DimensionArrowHead>(3);
        const DocState before = captureState(doc, pageId);
        const DimensionResult result = manager.addDimensionsMark(pageId, PageBoxType::TrimBox,
                                                                 QString(), spec);
        QCOMPARE(result.error, DimensionError::UnsupportedArrowHead);
        QCOMPARE(result.message, QStringLiteral("Unsupported Arrowhead Style"));
        QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));
        QVERIFY2(!history.canUndo(), "invalid spec must not push an undo command");
    }

    // Sem lado marcado ⇒ InvalidGeometry.
    {
        DimensionSpec spec = DimensionSpec::defaults();
        spec.markBottom = false;
        spec.markRight = false;
        const DocState before = captureState(doc, pageId);
        const DimensionResult result = manager.addDimensions(pageId, measuredTargetPt(), spec);
        QCOMPARE(result.error, DimensionError::InvalidGeometry);
        QVERIFY2(result.message.isEmpty(), "no measured literal for InvalidGeometry");
        QVERIFY2(stateUnchanged(doc, pageId, before), qPrintable(stateText(doc, pageId)));
        QVERIFY2(!history.canUndo(), "invalid spec must not push an undo command");
    }
}

// ---------------------------------------------------------------- D9.7

void TestDimensionsF020::testSeparationNotDuplicated_D9_7() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    seedCmykSeparations(doc);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    QCOMPARE(doc.separationInfo().size(), size_t(4));

    const DimensionResult first = manager.addDimensions(pageId, measuredTargetPt(),
                                                        DimensionSpec::defaults());
    QVERIFY2(first.ok(), qPrintable(first.message));
    QCOMPARE(doc.separationInfo().size(), size_t(5));
    QCOMPARE(doc.separationInfo().back().name, QStringLiteral("Dimensions and text"));

    // Criar duas cotas NÃO duplica a entrada (nem pela marca da página).
    const DimensionResult second = manager.addDimensions(pageId, measuredTargetPt(),
                                                         DimensionSpec::defaults());
    QVERIFY2(second.ok(), qPrintable(second.message));
    QCOMPARE(doc.separationInfo().size(), size_t(5));

    const DimensionResult pageMark = manager.addDimensionsMark(pageId);
    QVERIFY2(pageMark.ok(), qPrintable(pageMark.message));
    QCOMPARE(doc.separationInfo().size(), size_t(5));

    int matching = 0;
    for (const Separation::Entry& entry : doc.separationInfo()) {
        if (entry.name == QStringLiteral("Dimensions and text")) ++matching;
        if (entry.name == QStringLiteral("Dimensions and text")) {
            QCOMPARE(entry.type, Separation::Type::Spot);
            QVERIFY(qAbs(entry.tint - 1.0f) <= 1e-6f);
        }
    }
    QCOMPARE(matching, 1);
}

// ---------------------------------------------------------------- D9.8

void TestDimensionsF020::testUndoRedo_D9_8() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    seedCmykSeparations(doc);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    const DimensionResult result = manager.addDimensions(pageId, measuredTargetPt(),
                                                         DimensionSpec::defaults());
    QVERIFY2(result.ok(), qPrintable(result.message));

    const ObjectId groupId = result.groupId;
    auto group = doc.object(groupId);
    QVERIFY(group != nullptr);
    const LayerId layerId = group->layerId();
    const std::vector<ObjectId> childIds = group->children();
    QCOMPARE(childIds.size(), size_t(3));

    // D6 — uma única ação por criação (não N ações de objeto).
    QCOMPARE(history.undoDescription(), QStringLiteral("Add Dimensions"));
    QCOMPARE(doc.separationInfo().size(), size_t(5));
    QVERIFY(doc.metadata().contains(QStringLiteral("Dimensions")));
    QCOMPARE(manager.marks().size(), int(1));

    history.undo(doc);

    // O grupo e os filhos somem; separações e metadata voltam ao estado anterior.
    QVERIFY2(doc.object(groupId) == nullptr, "undo must remove the group");
    for (ObjectId childId : childIds) {
        QVERIFY2(doc.object(childId) == nullptr, "undo must remove every child object");
    }
    QCOMPARE(doc.separationInfo().size(), size_t(4));
    QVERIFY2(!doc.metadata().contains(QStringLiteral("Dimensions")),
             "undo must restore metadata.Dimensions (absent before creation)");
    QCOMPARE(manager.marks().size(), int(0));
    QVERIFY2(history.canRedo(), "undo of a creation must be redoable");
    QCOMPARE(history.redoDescription(), QStringLiteral("Add Dimensions"));

    // L5/D6 — limite declarado: a camada criada permanece após o undo. O teste assere a
    // política em vez de mascará-la.
    QVERIFY2(doc.layer(layerId) != nullptr, "the created layer outlives undo (D6/L5)");
    QVERIFY2(layerListContains(doc.page(pageId)->layers(), layerId),
             "the created layer stays in the page after undo (D6/L5)");

    history.redo(doc);

    // Redo recria com os mesmos ids, mesma ordem e mesmo z-order.
    auto restored = doc.object(groupId);
    QVERIFY2(restored != nullptr, "redo must recreate the group with the same id");
    const std::vector<ObjectId> restoredChildIds = restored->children();
    QCOMPARE(restoredChildIds.size(), childIds.size());
    for (size_t i = 0; i < childIds.size(); ++i) {
        QCOMPARE(restoredChildIds.at(i), childIds.at(i));
        auto child = doc.object(restoredChildIds.at(i));
        QVERIFY2(child != nullptr, "every child must be recreated");
        QCOMPARE(child->layerId(), layerId);
        QCOMPARE(child->parentId(), groupId);
    }
    QVERIFY(!doc.zOrderTopLevel().empty());
    QCOMPARE(doc.zOrderTopLevel().back(), groupId);
    QCOMPARE(doc.separationInfo().size(), size_t(5));
    QVERIFY(doc.metadata().contains(QStringLiteral("Dimensions")));
    QCOMPARE(manager.marks().size(), int(1));
    QCOMPARE(manager.marks().first().objectId(), groupId);

    const DimensionResult again = manager.addDimensions(pageId, measuredTargetPt(),
                                                        DimensionSpec::defaults());
    QVERIFY2(again.ok(), qPrintable(again.message));
    QCOMPARE(manager.marks().size(), int(2));
    history.undo(doc);
    QCOMPARE(manager.marks().size(), int(1));
    QCOMPARE(history.undoDescription(), QStringLiteral("Add Dimensions"));
}

// ---------------------------------------------------------------- D9.9

void TestDimensionsF020::testMetadataRoundTrip_D9_9() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());
    seedCmykSeparations(doc);
    UndoStack history;
    DimensionManager manager(doc);
    manager.setUndoStack(&history);

    // Spec deliberadamente diferente dos defaults, para provar que TODOS os campos de D8
    // são gravados e relidos (não só os defaults).
    DimensionSpec spec = DimensionSpec::defaults();
    spec.markTop = false;
    spec.markBottom = true;
    spec.markLeft = true;   // non-default
    spec.markRight = false; // non-default
    spec.marginBottomMm = 3.5;
    spec.marginLeftMm = 4.5;
    spec.marginRightMm = 5.5;
    spec.clearDistanceBottomMm = 2.0;
    spec.clearDistanceLeftMm = 1.5;
    spec.unit = DimensionUnit::Centimeter;
    spec.precision = 3;
    spec.removeZeros = true;
    spec.lineStyle = 2;
    spec.lineWidthMm = 0.5;
    spec.fontSizePt = 12.5;

    const QRectF target = measuredTargetPt();
    const DimensionResult result = manager.addDimensions(pageId, target, spec);
    QVERIFY2(result.ok(), qPrintable(result.message));
    const ObjectId groupId = result.groupId;
    const LayerId layerId = doc.object(groupId)->layerId();

    // D8 — esquema gravado em metadata.Dimensions (chaves e valores).
    const QJsonObject dimensions = doc.metadata().value(QStringLiteral("Dimensions")).toObject();
    QCOMPARE(dimensions.value(QStringLiteral("version")).toInt(), 1);
    const QJsonArray items = dimensions.value(QStringLiteral("items")).toArray();
    QCOMPARE(items.size(), int(1));
    const QJsonObject item = items.at(0).toObject();
    QCOMPARE(item.value(QStringLiteral("groupId")).toInt(), static_cast<int>(groupId));
    QCOMPARE(item.value(QStringLiteral("kind")).toString(), QStringLiteral("content"));
    QCOMPARE(item.value(QStringLiteral("pageMark")).toBool(), false);
    QCOMPARE(item.value(QStringLiteral("unit")).toString(), QStringLiteral("cm"));
    QCOMPARE(item.value(QStringLiteral("precision")).toInt(), 3);
    QCOMPARE(item.value(QStringLiteral("removeZeros")).toBool(), true);
    QCOMPARE(item.value(QStringLiteral("lineStyle")).toInt(), 2);
    QVERIFY(qAbs(item.value(QStringLiteral("lineWidthMm")).toDouble() - 0.5) <= 1e-9);
    QCOMPARE(item.value(QStringLiteral("arrowHead")).toString(), QStringLiteral("outward"));
    QCOMPARE(item.value(QStringLiteral("boxOrigin")).toString(), QStringLiteral("centerBottom"));
    QCOMPARE(item.value(QStringLiteral("fontFamily")).toString(), QStringLiteral("Arial"));
    QVERIFY(qAbs(item.value(QStringLiteral("fontSizePt")).toDouble() - 12.5) <= 1e-9);
    QCOMPARE(item.value(QStringLiteral("separationName")).toString(),
             QStringLiteral("Dimensions and text"));

    const QJsonObject sides = item.value(QStringLiteral("sides")).toObject();
    QCOMPARE(sides.size(), int(4));
    QCOMPARE(sides.value(QStringLiteral("top")).toBool(), false);
    QCOMPARE(sides.value(QStringLiteral("bottom")).toBool(), true);
    QCOMPARE(sides.value(QStringLiteral("left")).toBool(), true);
    QCOMPARE(sides.value(QStringLiteral("right")).toBool(), false);

    const QJsonObject margins = item.value(QStringLiteral("marginMm")).toObject();
    QVERIFY(qAbs(margins.value(QStringLiteral("top")).toDouble() - 1.76) <= 1e-9);
    QVERIFY(qAbs(margins.value(QStringLiteral("bottom")).toDouble() - 3.5) <= 1e-9);
    QVERIFY(qAbs(margins.value(QStringLiteral("left")).toDouble() - 4.5) <= 1e-9);
    QVERIFY(qAbs(margins.value(QStringLiteral("right")).toDouble() - 5.5) <= 1e-9);

    const QJsonObject clearDistance =
        item.value(QStringLiteral("clearDistanceMm")).toObject();
    QVERIFY(qAbs(clearDistance.value(QStringLiteral("bottom")).toDouble() - 2.0) <= 1e-9);
    QVERIFY(qAbs(clearDistance.value(QStringLiteral("left")).toDouble() - 1.5) <= 1e-9);
    QVERIFY(qAbs(clearDistance.value(QStringLiteral("top")).toDouble() - 0.0) <= 1e-9);
    QVERIFY(qAbs(clearDistance.value(QStringLiteral("right")).toDouble() - 0.0) <= 1e-9);

    const QJsonObject boundsMm = item.value(QStringLiteral("boundsMm")).toObject();
    QVERIFY(boundsMm.contains(QStringLiteral("x")));
    QVERIFY(boundsMm.contains(QStringLiteral("y")));
    QVERIFY(boundsMm.contains(QStringLiteral("w")));
    QVERIFY(boundsMm.contains(QStringLiteral("h")));
    // boundsMm = alvo + margens dos lados marcados (bottom 3,5 e left 4,5), em mm.
    QVERIFY(qAbs(boundsMm.value(QStringLiteral("x")).toDouble() - (ptToMm(target.left()) - 4.5)) <= 1e-6);
    QVERIFY(qAbs(boundsMm.value(QStringLiteral("y")).toDouble() - ptToMm(target.top())) <= 1e-6);
    QVERIFY(qAbs(boundsMm.value(QStringLiteral("w")).toDouble() - (100.43 + 4.5)) <= 1e-6);
    QVERIFY(qAbs(boundsMm.value(QStringLiteral("h")).toDouble() - (30.62 + 3.5)) <= 1e-6);

    const QJsonArray layerIds = item.value(QStringLiteral("layerIds")).toArray();
    QCOMPARE(layerIds.size(), int(1));
    QCOMPARE(layerIds.at(0).toInt(), static_cast<int>(layerId));

    // Round-trip real: saveToMetadata já gravou; um manager novo relê do documento.
    DimensionManager reloaded(doc);
    QVERIFY2(reloaded.loadFromMetadata(), "loadFromMetadata must succeed on a valid document");
    QCOMPARE(reloaded.marks().size(), int(1));
    const DimensionMark& mark = reloaded.marks().first();
    QVERIFY2(mark.spec() == spec, "every DimensionSpec field must round-trip (D8/D9.9)");
    QCOMPARE(mark.objectId(), groupId);
    QCOMPARE(mark.displayName(), QString());
    QVERIFY(!mark.isPageMark());
    QCOMPARE(mark.referenceBox(), PageBoxType::TrimBox);
    QCOMPARE(mark.layerIds().size(), int(1));
    QCOMPARE(mark.layerIds().first(), layerId);
    QVERIFY(qAbs(mark.boundsMm().x() - boundsMm.value(QStringLiteral("x")).toDouble()) <= 1e-6);
    QVERIFY(qAbs(mark.boundsMm().width() - boundsMm.value(QStringLiteral("w")).toDouble()) <= 1e-6);

    // Documento sem metadata.Dimensions ⇒ zero cotas (D8: chave opcional, sem migração).
    {
        Document plain;
        DimensionManager plainManager(plain);
        QVERIFY(plainManager.loadFromMetadata());
        QCOMPARE(plainManager.marks().size(), int(0));
    }

    // item com groupId inexistente ⇒ descartado (NonMatchingGroup).
    const QJsonObject savedMetadata = doc.metadata();
    {
        QJsonObject mutated = savedMetadata;
        QJsonObject mutatedDimensions = mutated.value(QStringLiteral("Dimensions")).toObject();
        QJsonArray mutatedItems = mutatedDimensions.value(QStringLiteral("items")).toArray();
        QJsonObject entry = mutatedItems.at(0).toObject();
        entry[QStringLiteral("groupId")] = 999999;
        mutatedItems[0] = entry;
        mutatedDimensions[QStringLiteral("items")] = mutatedItems;
        mutated[QStringLiteral("Dimensions")] = mutatedDimensions;

        doc.setMetadata(mutated);
        DimensionManager probe(doc);
        QVERIFY(probe.loadFromMetadata());
        QCOMPARE(probe.marks().size(), int(0));
    }

    // item apontando para objeto de tipo divergente ⇒ descartado (NonMatchingType).
    {
        Document typed;
        const PageId typedPage = setupPage(typed, a4Pt(), a4Pt());
        const LayerId baseLayer = typed.page(typedPage)->layers().front();
        const ObjectId pathId = addRectPath(typed, baseLayer,
                                           QRectF(0.0, 0.0, mmToPt(10.0), mmToPt(10.0)));

        QJsonObject mutated = savedMetadata;
        QJsonObject mutatedDimensions = mutated.value(QStringLiteral("Dimensions")).toObject();
        QJsonArray mutatedItems = mutatedDimensions.value(QStringLiteral("items")).toArray();
        QJsonObject entry = mutatedItems.at(0).toObject();
        entry[QStringLiteral("groupId")] = static_cast<int>(pathId);
        mutatedItems[0] = entry;
        mutatedDimensions[QStringLiteral("items")] = mutatedItems;
        mutated[QStringLiteral("Dimensions")] = mutatedDimensions;

        typed.setMetadata(mutated);
        DimensionManager probe(typed);
        QVERIFY(probe.loadFromMetadata());
        QCOMPARE(probe.marks().size(), int(0));
    }
}

// ---------------------------------------------------------------- R-01

// F-020 / R-01 — persistência e carga reais, sem GUI: as marcas são gravadas em
// `metadata.Dimensions` por `saveToMetadata()` e relidas por um `DimensionManager`
// NOVO no mesmo `Document`; a numeração `Dimensions Mark N` continua a partir do
// que foi carregado (não reinicia em 1) e um item com `groupId` inexistente é
// descartado na carga (NonMatchingGroup, D8), sem derrubar os demais.
void TestDimensionsF020::testPersistedMarksContinueNumbering_F020() {
    Document doc;
    const PageId pageId = setupPage(doc, a4Pt(), a4Pt());

    // Criação inicial: duas marcas de página ⇒ `Dimensions Mark 1` e `Dimensions Mark 2`.
    {
        UndoStack history;
        DimensionManager manager(doc);
        manager.setUndoStack(&history);

        const DimensionResult first = manager.addDimensionsMark(pageId);
        QVERIFY2(first.ok(), qPrintable(first.message));
        const DimensionResult second = manager.addDimensionsMark(pageId);
        QVERIFY2(second.ok(), qPrintable(second.message));

        QCOMPARE(manager.marks().size(), int(2));
        QCOMPARE(manager.marks().at(0).displayName(), QStringLiteral("Dimensions Mark 1"));
        QCOMPARE(manager.marks().at(1).displayName(), QStringLiteral("Dimensions Mark 2"));
        QVERIFY2(manager.saveToMetadata(), "saveToMetadata must succeed");
    }

    // Manager NOVO no MESMO documento: relê o estado persistido do zero.
    UndoStack reloadedHistory;
    DimensionManager reloaded(doc);
    reloaded.setUndoStack(&reloadedHistory);
    QVERIFY2(reloaded.loadFromMetadata(), "loadFromMetadata must succeed");
    QCOMPARE(reloaded.marks().size(), int(2));
    QVERIFY(reloaded.marks().at(0).isPageMark());
    QVERIFY(reloaded.marks().at(1).isPageMark());
    QCOMPARE(reloaded.marks().at(0).displayName(), QStringLiteral("Dimensions Mark 1"));
    QCOMPARE(reloaded.marks().at(1).displayName(), QStringLiteral("Dimensions Mark 2"));

    // R-01 — a numeração CONTINUA: a próxima marca é a 3ª, não reinicia em 1.
    const DimensionResult third = reloaded.addDimensionsMark(pageId);
    QVERIFY2(third.ok(), qPrintable(third.message));
    QCOMPARE(reloaded.marks().size(), int(3));
    QCOMPARE(reloaded.marks().at(2).displayName(), QStringLiteral("Dimensions Mark 3"));
    QCOMPARE(reloaded.marks().at(2).objectId(), third.groupId);
    QVERIFY(reloaded.marks().at(2).isPageMark());

    // Os três itens estão persistidos em metadata.Dimensions.
    const QJsonArray items = doc.metadata().value(QStringLiteral("Dimensions")).toObject()
                                 .value(QStringLiteral("items")).toArray();
    QCOMPARE(items.size(), int(3));

    // groupId inexistente ⇒ item descartado (NonMatchingGroup); os outros dois sobrevivem.
    QJsonObject mutated = doc.metadata();
    QJsonObject mutatedDimensions = mutated.value(QStringLiteral("Dimensions")).toObject();
    QJsonArray mutatedItems = mutatedDimensions.value(QStringLiteral("items")).toArray();
    QJsonObject entry = mutatedItems.at(0).toObject();
    entry[QStringLiteral("groupId")] = 999999;
    mutatedItems[0] = entry;
    mutatedDimensions[QStringLiteral("items")] = mutatedItems;
    mutated[QStringLiteral("Dimensions")] = mutatedDimensions;

    doc.setMetadata(mutated);
    DimensionManager probe(doc);
    QVERIFY(probe.loadFromMetadata());
    QCOMPARE(probe.marks().size(), int(2));
    QCOMPARE(probe.marks().at(0).displayName(), QStringLiteral("Dimensions Mark 2"));
    QCOMPARE(probe.marks().at(1).displayName(), QStringLiteral("Dimensions Mark 3"));
}

QTEST_APPLESS_MAIN(TestDimensionsF020)
#include "test_dimensions.moc"
