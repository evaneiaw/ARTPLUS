// F-021 - Warp (DocumentWarp.dll), ADR-021-warp.md.
//
// Testes da superficie medida (R3/R4/R5/R6/R8). Nao exercitam a matematica
// nem o documento: essas operacoes retornam WarpError::NotMeasured de forma
// explicita (sem stub silencioso).
//
// Evidencia: GHIDRA-DocumentWarp-0x180038C50 (Grid), -0x18000B1E0 (GridNode),
// -0x18006B1F0 (WarpOptions), -0x180054DB0 (IsWarpLayer), -0x18005F620/
// -0x180064A90 (writers), -0x180062450 (GridInfoResources), -0x18007A3A0
// (WarpModule), CAP-20261201-09.

#include <QtTest/QtTest>

#include "../../src/prepress/warp.h"

#include <map>
#include <cmath>
#include <memory>
#include <string>
#include <variant>

using namespace ArtPlus;

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 2.0 * kPi;

bool near(double actual, double expected, double epsilon = 1e-6) {
    return std::abs(actual - expected) <= epsilon;
}

bool isInvalidGrid(const std::variant<WarpGrid, WarpError>& result) {
    return std::holds_alternative<WarpError>(result) &&
           std::get<WarpError>(result) == WarpError::InvalidGrid;
}

bool nodeNear(const GridNode& node, double x, double y, double epsilon = 1e-6) {
    return near(node.point.xMm, x, epsilon) && near(node.point.yMm, y, epsilon);
}

ConicalLabelParameters defaultConicalParameters() {
    ConicalLabelParameters parameters;
    parameters.mode = WarpGridMode::TotalWidth;
    parameters.totalWidthMm = 257.12;
    parameters.baselineShiftPercent = 50.0;
    parameters.heightMm = 100.0;
    parameters.largeRadiusMm = 200.0;
    return parameters;
}

}  // namespace

class TestWarpF021 : public QObject {
    Q_OBJECT

private slots:
    void gridNodeHasRequiredAndFourOptionalPoints();
    void gridNodeRejectsOutOfRangeOptionalPoint();
    void gridIndexesRectangularNodes();
    void gridRejectsInvalidShape();
    void gridRowsHandlesInvalidColumns();
    void gridNodeAtRejectsOutOfBounds();
    void singleColumnGridIsValid();
    void warpGridRequiresSourceAndDestination();
    void warpGridRejectsInvalidGrids();
    void optionsUseMeasuredDefaults();
    void optionsReadMeasuredUserKeys();
    void optionsIgnoreInvalidAndUnknownSettings();
    void optionsBoolParsingIsCaseInsensitive();
    void engineDefaultOptionsMatchesDefaults();
    void layerTagIsMeasuredKey();
    void layerTagIsCaseSensitive();
    void tagsAndGroupTypesAreMeasured();
    void unmeasuredOperationsFailExplicitly();
    void conicalDefaultParametersProduceMeasuredGrid();
    void conicalTotalWidthConvertsToAngle();
    void conicalAngleConvertsAndClamps();
    void conicalOuterArcLengthConvertsAndClamps();
    void conicalRejectsInvalidRadiiAndHeight();
    void conicalNormalizesAngleAndBaseline();
    void conicalComputesRowsAndColumns();
    void conicalSourceGridMatchesMeasuredDimensions();
    void conicalDestinationGridMatchesMeasuredNodes();
    void conicalBezierControlsMatchMeasuredValues();
    void conicalMirrorsUpDown();
    void gridObjectSpecHasMeasuredType3();
};

void TestWarpF021::gridNodeHasRequiredAndFourOptionalPoints() {
    QCOMPARE(GridNode::kOptionalPointCount, std::size_t(4));
    QCOMPARE(GridNode::kMeasuredSizeBytes, std::size_t(0xC0));

    GridNode node;
    node.point = WarpPoint{10.0, 20.0};
    QCOMPARE(node.point.xMm, 10.0);
    QCOMPARE(node.point.yMm, 20.0);
    QVERIFY(!node.optionalPoint(0).has_value());

    node.setOptionalPoint(2, WarpPoint{30.0, 40.0});
    QVERIFY(node.optionalFlags[2]);
    const auto optional = node.optionalPoint(2);
    QVERIFY(optional.has_value());
    QCOMPARE(optional->xMm, 30.0);
    QCOMPARE(optional->yMm, 40.0);
}

void TestWarpF021::gridIndexesRectangularNodes() {
    Grid grid;
    grid.columns = 3;
    grid.nodes.resize(6);
    for (std::size_t i = 0; i < grid.nodes.size(); ++i) {
        grid.nodes[i].point = WarpPoint{static_cast<double>(i), 0.0};
    }

    QVERIFY(grid.isValid());
    QCOMPARE(grid.rows(), std::size_t(2));
    const GridNode* node = grid.nodeAt(1, 2);
    QVERIFY(node != nullptr);
    QCOMPARE(node->point.xMm, 5.0);
    QVERIFY(grid.nodeAt(2, 0) == nullptr);
    QVERIFY(grid.nodeAt(0, 3) == nullptr);
}

void TestWarpF021::gridRejectsInvalidShape() {
    Grid zeroColumns;
    zeroColumns.nodes.resize(3);
    QVERIFY(!zeroColumns.isValid());

    Grid notMultiple;
    notMultiple.columns = 4;
    notMultiple.nodes.resize(6);
    QVERIFY(!notMultiple.isValid());
}

void TestWarpF021::warpGridRequiresSourceAndDestination() {
    WarpGrid empty;
    QVERIFY(!empty.isValid());

    auto source = std::make_shared<Grid>();
    source->columns = 2;
    source->nodes.resize(4);
    auto destination = std::make_shared<Grid>();
    destination->columns = 2;
    destination->nodes.resize(4);

    WarpGrid grid;
    grid.source = source;
    grid.destination = destination;
    QVERIFY(grid.isValid());
    QVERIFY(!grid.sleeveMode);

    grid.source.reset();
    QVERIFY(!grid.isValid());
}

void TestWarpF021::optionsUseMeasuredDefaults() {
    const WarpOptions options = WarpOptions::defaults();
    QCOMPARE(options.epsilonDistance, 1e-3);
    QCOMPARE(options.minimumImageResolutionDpi, 300.0);
    QCOMPARE(options.addGradientNoisePercent, 2.0);
    QCOMPARE(options.warpOutsideGridMm, 0.0);
    QVERIFY(!options.sampleDistance.has_value());
    QVERIFY(!options.createCompoundFromWarpGrid.has_value());
    QVERIFY(!options.executeInMultipleThreads.has_value());
}

void TestWarpF021::optionsReadMeasuredUserKeys() {
    std::map<std::string, std::string> settings{
        {"WarpEpsilonDistance", "0.002"},
        {"WarpSampleDistance", "1.5"},
        {"MinimumImageResolution", "600"},
        {"CreateCompoundFromWarpGrid", "true"},
        {"ExecuteInMultipleThreads", "0"},
    };
    const WarpOptions options = WarpOptions::fromUserSettings(settings);
    QCOMPARE(options.epsilonDistance, 0.002);
    QVERIFY(options.sampleDistance.has_value());
    QCOMPARE(*options.sampleDistance, 1.5);
    QCOMPARE(options.minimumImageResolutionDpi, 600.0);
    QVERIFY(options.createCompoundFromWarpGrid.has_value());
    QVERIFY(*options.createCompoundFromWarpGrid);
    QVERIFY(options.executeInMultipleThreads.has_value());
    QVERIFY(!*options.executeInMultipleThreads);
}

void TestWarpF021::layerTagIsMeasuredKey() {
    QVERIFY(WarpEngine::isWarpLayerTag("DocumentWarp.WarpLayer"));
    QVERIFY(!WarpEngine::isWarpLayerTag("LogicalLayerExpression"));
    QVERIFY(!WarpEngine::isWarpLayerTag(""));
}

void TestWarpF021::tagsAndGroupTypesAreMeasured() {
    QVERIFY(WarpEngine::kWarpGridTag == "Esko_WarpGrid");
    QVERIFY(WarpEngine::kWarpedArtTag == "Esko_WarpedArt");
    QVERIFY(WarpEngine::kGridInfoResources == "DocumentWarp::GridInfoResources");
    QVERIFY(WarpEngine::kWarpModuleName == "Warp module");
    QCOMPARE(WarpEngine::kGroupTypeWarpedArt, 0x1FEu);
    QCOMPARE(WarpEngine::kGroupTypeRelease, 0x1FFu);
}

void TestWarpF021::unmeasuredOperationsFailExplicitly() {
    // O caminho conico simples de R1 esta medido e NAO falha mais.
    const auto created = WarpEngine::createWarpGridFromParameters(defaultConicalParameters());
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);
    QVERIFY(grid.isValid());

    WarpOptions options;
    // Materializacao no documento e operacoes de R2-R8 continuam explicitas.
    QVERIFY(WarpEngine::createGridObjectFromWarpGrid(grid) == WarpError::NotMeasured);
    QVERIFY(WarpEngine::placeGrid("grid.dae") == WarpError::NotMeasured);
    QVERIFY(WarpEngine::warpObjects(grid, options) == WarpError::NotMeasured);
    QVERIFY(WarpEngine::releaseWarpedArt() == WarpError::NotMeasured);
    QVERIFY(WarpEngine::setWarpGrid(grid) == WarpError::NotMeasured);
    QVERIFY(WarpEngine::regenerateGridObject() == WarpError::NotMeasured);
}


void TestWarpF021::gridNodeRejectsOutOfRangeOptionalPoint() {
    GridNode node;
    node.setOptionalPoint(GridNode::kOptionalPointCount, WarpPoint{1.0, 2.0});
    for (std::size_t i = 0; i < GridNode::kOptionalPointCount; ++i) {
        QVERIFY(!node.optionalFlags[i]);
        QVERIFY(!node.optionalPoint(i).has_value());
    }
    node.setOptionalPoint(0, WarpPoint{3.0, 4.0});
    node.setOptionalPoint(3, WarpPoint{5.0, 6.0});
    QVERIFY(node.optionalFlags[0]);
    QVERIFY(node.optionalFlags[3]);
    QCOMPARE(node.optionalPoint(0)->xMm, 3.0);
    QCOMPARE(node.optionalPoint(3)->yMm, 6.0);
}

void TestWarpF021::gridRowsHandlesInvalidColumns() {
    Grid grid;
    grid.nodes.resize(3);
    QCOMPARE(grid.rows(), std::size_t(0));
    QVERIFY(!grid.isValid());

    grid.columns = 2;
    QVERIFY(!grid.isValid());  // 3 nao e multiplo de 2
}

void TestWarpF021::gridNodeAtRejectsOutOfBounds() {
    Grid grid;
    grid.columns = 2;
    grid.nodes.resize(4);
    QVERIFY(grid.nodeAt(-1, 0) == nullptr);
    QVERIFY(grid.nodeAt(0, -1) == nullptr);
    QVERIFY(grid.nodeAt(2, 0) == nullptr);
    QVERIFY(grid.nodeAt(0, 2) == nullptr);
    QVERIFY(grid.nodeAt(0, 0) != nullptr);
    QVERIFY(grid.nodeAt(1, 1) != nullptr);
}

void TestWarpF021::singleColumnGridIsValid() {
    Grid grid;
    grid.columns = 1;
    grid.nodes.resize(3);
    QVERIFY(grid.isValid());
    QCOMPARE(grid.rows(), std::size_t(3));
    QVERIFY(grid.nodeAt(2, 0) != nullptr);
}

void TestWarpF021::warpGridRejectsInvalidGrids() {
    auto valid = std::make_shared<Grid>();
    valid->columns = 2;
    valid->nodes.resize(4);
    auto invalid = std::make_shared<Grid>();
    invalid->columns = 0;
    invalid->nodes.resize(4);

    WarpGrid grid;
    grid.source = valid;
    grid.destination = invalid;
    QVERIFY(!grid.isValid());

    grid.source = nullptr;
    grid.destination = valid;
    QVERIFY(!grid.isValid());
}

void TestWarpF021::optionsIgnoreInvalidAndUnknownSettings() {
    std::map<std::string, std::string> settings{
        {"WarpEpsilonDistance", "not-a-number"},
        {"MinimumImageResolution", ""},
        {"WarpObjects", "1"},
        {"NoiseForShadings", "2.0"},
        {"ClipOnBoundary", "0.0"},
    };
    const WarpOptions options = WarpOptions::fromUserSettings(settings);
    QCOMPARE(options.epsilonDistance, 1e-3);
    QCOMPARE(options.minimumImageResolutionDpi, 300.0);
    QVERIFY(!options.sampleDistance.has_value());
    QVERIFY(!options.createCompoundFromWarpGrid.has_value());
    QVERIFY(!options.executeInMultipleThreads.has_value());
}

void TestWarpF021::optionsBoolParsingIsCaseInsensitive() {
    std::map<std::string, std::string> settings{
        {"CreateCompoundFromWarpGrid", "TRUE"},
        {"ExecuteInMultipleThreads", "False"},
    };
    const WarpOptions options = WarpOptions::fromUserSettings(settings);
    QVERIFY(options.createCompoundFromWarpGrid.has_value());
    QVERIFY(*options.createCompoundFromWarpGrid);
    QVERIFY(options.executeInMultipleThreads.has_value());
    QVERIFY(!*options.executeInMultipleThreads);
}

void TestWarpF021::engineDefaultOptionsMatchesDefaults() {
    const WarpOptions direct = WarpOptions::defaults();
    const WarpOptions engine = WarpEngine::defaultOptions();
    QCOMPARE(engine.epsilonDistance, direct.epsilonDistance);
    QCOMPARE(engine.minimumImageResolutionDpi, direct.minimumImageResolutionDpi);
    QCOMPARE(engine.addGradientNoisePercent, direct.addGradientNoisePercent);
    QCOMPARE(engine.warpOutsideGridMm, direct.warpOutsideGridMm);
    QVERIFY(!engine.sampleDistance.has_value());
}

void TestWarpF021::layerTagIsCaseSensitive() {
    QVERIFY(WarpEngine::isWarpLayerTag("DocumentWarp.WarpLayer"));
    QVERIFY(!WarpEngine::isWarpLayerTag("documentwarp.warplayer"));
    QVERIFY(!WarpEngine::isWarpLayerTag("DOCUMENTWARP.WARPLAYER"));
}

void TestWarpF021::conicalDefaultParametersProduceMeasuredGrid() {
    // CAP-20261201-09 / CAP-20261205-01: defaults do dialogo.
    const auto created = WarpEngine::createWarpGridFromParameters(defaultConicalParameters());
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);
    QVERIFY(grid.isValid());
    QVERIFY(!grid.sleeveMode);

    QCOMPARE(grid.source->rows(), std::size_t(4));
    QCOMPARE(grid.source->columns, 5);
    QCOMPARE(grid.destination->rows(), std::size_t(4));
    QCOMPARE(grid.destination->columns, 5);

    QVERIFY(nodeNear(*grid.source->nodeAt(0, 0), -104.722181297, 200.0));
    QVERIFY(nodeNear(*grid.source->nodeAt(0, 4), 104.722181297, 200.0));
    QVERIFY(nodeNear(*grid.source->nodeAt(3, 4), 104.722181297, 100.0));

    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 0), -128.56, 153.206809248));
    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 2), 0.0, 200.0));
    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 4), 128.56, 153.206809248));
    QVERIFY(nodeNear(*grid.destination->nodeAt(3, 4), 64.28, 76.603404624));
}

void TestWarpF021::conicalTotalWidthConvertsToAngle() {
    ConicalLabelParameters parameters = defaultConicalParameters();
    parameters.totalWidthMm = 100.0;

    const auto created = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);
    QCOMPARE(grid.source->rows(), std::size_t(7));
    QCOMPARE(grid.source->columns, 5);
    QVERIFY(nodeNear(*grid.source->nodeAt(0, 0), -37.902038274, 200.0));
    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 0), -50.000000004, 193.649167309));

    // Total Width = 2R (corda maxima) -> angle = pi; acima de 2R -> mesmo clamp.
    parameters.totalWidthMm = 400.0;
    const auto atDiameter = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(atDiameter));
    const WarpGrid& diameterGrid = std::get<WarpGrid>(atDiameter);
    QCOMPARE(diameterGrid.source->columns, 7);
    QVERIFY(nodeNear(*diameterGrid.source->nodeAt(0, 0), -235.619449019, 200.0));

    parameters.totalWidthMm = 500.0;
    const auto overDiameter = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(overDiameter));
    const WarpGrid& overGrid = std::get<WarpGrid>(overDiameter);
    QCOMPARE(overGrid.source->columns, 7);
    QVERIFY(nodeNear(*overGrid.source->nodeAt(0, 0), -235.619449019, 200.0));
}

void TestWarpF021::conicalAngleConvertsAndClamps() {
    ConicalLabelParameters parameters = defaultConicalParameters();
    parameters.mode = WarpGridMode::Angle;
    parameters.angleRad = kPi / 2.0;

    const auto created = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);
    QCOMPARE(grid.source->rows(), std::size_t(4));
    QCOMPARE(grid.source->columns, 5);
    QVERIFY(nodeNear(*grid.source->nodeAt(0, 0), -117.809724510, 200.0));
    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 0), -141.421356237, 141.421356237));

    // 0 normaliza para 2pi; > 2pi sofre clamp em 2pi.
    parameters.angleRad = 0.0;
    const auto zero = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(zero));
    const WarpGrid& zeroGrid = std::get<WarpGrid>(zero);
    QCOMPARE(zeroGrid.source->columns, 13);
    QVERIFY(nodeNear(*zeroGrid.source->nodeAt(0, 0), -471.238898038, 200.0));

    parameters.angleRad = kTwoPi + 1.0;
    const auto over = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(over));
    const WarpGrid& overGrid = std::get<WarpGrid>(over);
    QCOMPARE(overGrid.source->columns, 13);
    QVERIFY(nodeNear(*overGrid.source->nodeAt(0, 0), -471.238898038, 200.0));
}

void TestWarpF021::conicalOuterArcLengthConvertsAndClamps() {
    ConicalLabelParameters parameters = defaultConicalParameters();
    parameters.mode = WarpGridMode::OuterArcLength;
    parameters.outerArcLengthMm = 157.08;

    const auto created = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);
    QCOMPARE(grid.source->rows(), std::size_t(5));
    QCOMPARE(grid.source->columns, 5);
    QVERIFY(nodeNear(*grid.source->nodeAt(0, 0), -58.905, 200.0));
    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 0), -76.536856153, 184.775836218));

    // Comprimento >= 2piR -> angle = 2pi.
    parameters.outerArcLengthMm = kTwoPi * 200.0;
    const auto atLimit = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(atLimit));
    const WarpGrid& limitGrid = std::get<WarpGrid>(atLimit);
    QCOMPARE(limitGrid.source->columns, 13);
    QVERIFY(nodeNear(*limitGrid.source->nodeAt(0, 0), -471.238898038, 200.0));
}

void TestWarpF021::conicalRejectsInvalidRadiiAndHeight() {
    ConicalLabelParameters parameters = defaultConicalParameters();
    parameters.largeRadiusMm = 0.0;
    QVERIFY(isInvalidGrid(WarpEngine::createWarpGridFromParameters(parameters)));

    parameters = defaultConicalParameters();
    parameters.largeRadiusMm = -1.0;
    QVERIFY(isInvalidGrid(WarpEngine::createWarpGridFromParameters(parameters)));

    parameters = defaultConicalParameters();
    parameters.heightMm = 250.0;  // innerRadius < 0
    QVERIFY(isInvalidGrid(WarpEngine::createWarpGridFromParameters(parameters)));

    parameters = defaultConicalParameters();
    parameters.heightMm = -10.0;  // innerRadius > largeRadius
    QVERIFY(isInvalidGrid(WarpEngine::createWarpGridFromParameters(parameters)));
}

void TestWarpF021::conicalNormalizesAngleAndBaseline() {
    // baseline 0/100% altera a largura da grade de origem conforme arcBaseline.
    ConicalLabelParameters zeroBaseline = defaultConicalParameters();
    zeroBaseline.baselineShiftPercent = 0.0;
    const auto zeroBaselineResult = WarpEngine::createWarpGridFromParameters(zeroBaseline);
    QVERIFY(std::holds_alternative<WarpGrid>(zeroBaselineResult));
    const WarpGrid& zeroBaselineGrid = std::get<WarpGrid>(zeroBaselineResult);
    QVERIFY(nodeNear(*zeroBaselineGrid.source->nodeAt(0, 0), -69.814787531, 200.0));

    ConicalLabelParameters fullBaseline = defaultConicalParameters();
    fullBaseline.baselineShiftPercent = 100.0;
    const auto fullBaselineResult = WarpEngine::createWarpGridFromParameters(fullBaseline);
    QVERIFY(std::holds_alternative<WarpGrid>(fullBaselineResult));
    const WarpGrid& fullBaselineGrid = std::get<WarpGrid>(fullBaselineResult);
    QVERIFY(nodeNear(*fullBaselineGrid.source->nodeAt(0, 0), -139.629575063, 200.0));

    // baseline fora de [0,1] cai para 0.5 (backend medido).
    ConicalLabelParameters outside = defaultConicalParameters();
    outside.baselineShiftPercent = 200.0;
    const auto outsideResult = WarpEngine::createWarpGridFromParameters(outside);
    QVERIFY(std::holds_alternative<WarpGrid>(outsideResult));
    const WarpGrid& outsideGrid = std::get<WarpGrid>(outsideResult);
    QVERIFY(nodeNear(*outsideGrid.source->nodeAt(0, 0), -104.722181297, 200.0));

    ConicalLabelParameters negative = defaultConicalParameters();
    negative.baselineShiftPercent = -50.0;
    const auto negativeResult = WarpEngine::createWarpGridFromParameters(negative);
    QVERIFY(std::holds_alternative<WarpGrid>(negativeResult));
    const WarpGrid& negativeGrid = std::get<WarpGrid>(negativeResult);
    QVERIFY(nodeNear(*negativeGrid.source->nodeAt(0, 0), -104.722181297, 200.0));

    // Angle negativo e normalizado para (0, 2pi].
    ConicalLabelParameters angle = defaultConicalParameters();
    angle.mode = WarpGridMode::Angle;
    angle.angleRad = -kPi / 2.0;
    const auto angleResult = WarpEngine::createWarpGridFromParameters(angle);
    QVERIFY(std::holds_alternative<WarpGrid>(angleResult));
    const WarpGrid& angleGrid = std::get<WarpGrid>(angleResult);
    QCOMPARE(angleGrid.source->columns, 11);  // 3pi/2 -> 10 segmentos
}

void TestWarpF021::conicalComputesRowsAndColumns() {
    // Total Width 257,12/200 -> 4 linhas x 5 colunas.
    const auto standard = WarpEngine::createWarpGridFromParameters(defaultConicalParameters());
    QVERIFY(std::holds_alternative<WarpGrid>(standard));
    QCOMPARE(std::get<WarpGrid>(standard).source->rows(), std::size_t(4));
    QCOMPARE(std::get<WarpGrid>(standard).source->columns, 5);

    // Total Width 100 -> 7 linhas x 5 colunas.
    ConicalLabelParameters narrow = defaultConicalParameters();
    narrow.totalWidthMm = 100.0;
    const auto narrowResult = WarpEngine::createWarpGridFromParameters(narrow);
    QVERIFY(std::holds_alternative<WarpGrid>(narrowResult));
    QCOMPARE(std::get<WarpGrid>(narrowResult).source->rows(), std::size_t(7));
    QCOMPARE(std::get<WarpGrid>(narrowResult).source->columns, 5);

    // Outer Arc 157,08 -> 5 linhas x 5 colunas.
    ConicalLabelParameters outer = defaultConicalParameters();
    outer.mode = WarpGridMode::OuterArcLength;
    outer.outerArcLengthMm = 157.08;
    const auto outerResult = WarpEngine::createWarpGridFromParameters(outer);
    QVERIFY(std::holds_alternative<WarpGrid>(outerResult));
    QCOMPARE(std::get<WarpGrid>(outerResult).source->rows(), std::size_t(5));
    QCOMPARE(std::get<WarpGrid>(outerResult).source->columns, 5);
}

void TestWarpF021::conicalSourceGridMatchesMeasuredDimensions() {
    const auto created = WarpEngine::createWarpGridFromParameters(defaultConicalParameters());
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);

    // Largura = arcBaseline = (H*baseline + innerRadius)*angle = 209.444362594.
    const double width = grid.source->nodeAt(0, 4)->point.xMm -
                         grid.source->nodeAt(0, 0)->point.xMm;
    QVERIFY(near(width, 209.444362594));
    const double height = grid.source->nodeAt(0, 0)->point.yMm -
                          grid.source->nodeAt(3, 0)->point.yMm;
    QVERIFY(near(height, 100.0));

    for (const GridNode& node : grid.source->nodes) {
        for (std::size_t i = 0; i < GridNode::kOptionalPointCount; ++i) {
            QVERIFY(!node.optionalPoint(i).has_value());
        }
    }
}

void TestWarpF021::conicalDestinationGridMatchesMeasuredNodes() {
    const auto created = WarpEngine::createWarpGridFromParameters(defaultConicalParameters());
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);
    const Grid& destination = *grid.destination;

    QVERIFY(nodeNear(*destination.nodeAt(0, 0), -128.56, 153.206809248));
    QVERIFY(nodeNear(*destination.nodeAt(0, 1), -68.405548570, 187.937970950));
    QVERIFY(nodeNear(*destination.nodeAt(0, 2), 0.0, 200.0));
    QVERIFY(nodeNear(*destination.nodeAt(0, 3), 68.405548570, 187.937970950));
    QVERIFY(nodeNear(*destination.nodeAt(0, 4), 128.56, 153.206809248));

    // Raios das linhas: 200, 166.667, 133.333, 100.
    QVERIFY(near(destination.nodeAt(1, 2)->point.yMm, 166.666666667));
    QVERIFY(near(destination.nodeAt(2, 2)->point.yMm, 133.333333333));
    QVERIFY(near(destination.nodeAt(3, 2)->point.yMm, 100.0));
}

void TestWarpF021::conicalBezierControlsMatchMeasuredValues() {
    const auto created = WarpEngine::createWarpGridFromParameters(defaultConicalParameters());
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);
    const Grid& destination = *grid.destination;

    // node[1] (linha 0, coluna 1): angular anterior, angular seguinte, radial interna.
    const GridNode& node01 = *destination.nodeAt(0, 1);
    QVERIFY(node01.optionalPoint(0).has_value());
    QVERIFY(node01.optionalPoint(2).has_value());
    QVERIFY(node01.optionalPoint(3).has_value());
    QVERIFY(near(node01.optionalPoint(0)->xMm, -90.329314955));
    QVERIFY(near(node01.optionalPoint(0)->yMm, 179.958171771));
    QVERIFY(near(node01.optionalPoint(2)->xMm, -46.481782186));
    QVERIFY(near(node01.optionalPoint(2)->yMm, 195.917770129));
    QVERIFY(near(node01.optionalPoint(3)->xMm, -64.605240316));
    QVERIFY(near(node01.optionalPoint(3)->yMm, 177.496972564));

    // node[5] (linha 1, coluna 0): radial externa, angular seguinte, radial interna.
    const GridNode& node10 = *destination.nodeAt(1, 0);
    QVERIFY(!node10.optionalPoint(0).has_value());
    QVERIFY(node10.optionalPoint(1).has_value());
    QVERIFY(node10.optionalPoint(2).has_value());
    QVERIFY(node10.optionalPoint(3).has_value());
    QVERIFY(near(node10.optionalPoint(1)->xMm, -114.275555556));
    QVERIFY(near(node10.optionalPoint(1)->yMm, 136.183830443));
    QVERIFY(near(node10.optionalPoint(2)->xMm, -92.239809877));
    QVERIFY(near(node10.optionalPoint(2)->yMm, 140.169901592));
    QVERIFY(near(node10.optionalPoint(3)->xMm, -99.991111111));
    QVERIFY(near(node10.optionalPoint(3)->yMm, 119.160851637));

    // Ultima coluna nao tem controle seguinte; ultima linha nao tem radial interna.
    QVERIFY(!destination.nodeAt(0, 4)->optionalPoint(2).has_value());
    QVERIFY(!destination.nodeAt(3, 2)->optionalPoint(3).has_value());
}

void TestWarpF021::conicalMirrorsUpDown() {
    ConicalLabelParameters parameters = defaultConicalParameters();
    parameters.mirrorVertically = true;

    const auto created = WarpEngine::createWarpGridFromParameters(parameters);
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);

    QVERIFY(nodeNear(*grid.source->nodeAt(0, 0), -104.722181297, -200.0));
    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 0), -128.56, -153.206809248));
    QVERIFY(nodeNear(*grid.destination->nodeAt(0, 2), 0.0, -200.0));

    const GridNode& node01 = *grid.destination->nodeAt(0, 1);
    QVERIFY(node01.optionalPoint(0).has_value());
    QVERIFY(node01.optionalPoint(2).has_value());
    QVERIFY(node01.optionalPoint(3).has_value());
    QVERIFY(near(node01.optionalPoint(0)->yMm, -179.958171771));
    QVERIFY(near(node01.optionalPoint(2)->yMm, -195.917770129));
    QVERIFY(near(node01.optionalPoint(3)->yMm, -177.496972564));
}

void TestWarpF021::gridObjectSpecHasMeasuredType3() {
    const auto created = WarpEngine::createWarpGridFromParameters(defaultConicalParameters());
    QVERIFY(std::holds_alternative<WarpGrid>(created));
    const WarpGrid& grid = std::get<WarpGrid>(created);

    const auto specResult = WarpEngine::createGridObjectSpec(grid);
    QVERIFY(std::holds_alternative<GridObjectSpec>(specResult));
    const GridObjectSpec& spec = std::get<GridObjectSpec>(specResult);
    QCOMPARE(spec.objectType, std::uint32_t(3));
    QCOMPARE(spec.name, std::string("Warp Grid"));
    QVERIFY(spec.warpGrid != nullptr);
    QVERIFY(spec.warpGrid->isValid());

    WarpGrid invalid;
    const auto invalidResult = WarpEngine::createGridObjectSpec(invalid);
    QVERIFY(std::holds_alternative<WarpError>(invalidResult));
    QVERIFY(std::get<WarpError>(invalidResult) == WarpError::InvalidGrid);
}


QTEST_APPLESS_MAIN(TestWarpF021)
#include "test_warp.moc"
