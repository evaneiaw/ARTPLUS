#include "warp.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <limits>
#include <string>

namespace ArtPlus {

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr double kTwoPi = 2.0 * kPi;
constexpr double kBaseAngularStep = kPi / 3.0;
constexpr double kMaxSegments = 96.0;
constexpr double kMinSegments = 4.0;
constexpr double kMinRowsMinusOne = 3.0;
constexpr double kBezierControlFactor = 4.0 / 3.0;

bool isFinite(double value) {
    return std::isfinite(value);
}

double normalizeAngle(double angle) {
    // O backend medido normaliza para (0, 2pi] (GHIDRA-DocumentWarp-0x180028AE0).
    double normalized = std::fmod(angle, kTwoPi);
    if (normalized <= 0.0) {
        normalized += kTwoPi;
    }
    return normalized;
}

void mirrorNodeVertically(GridNode& node) {
    node.point.yMm = -node.point.yMm;
    for (std::size_t i = 0; i < GridNode::kOptionalPointCount; ++i) {
        if (node.optionalFlags[i] && node.optionalPoints[i].has_value()) {
            node.optionalPoints[i]->yMm = -node.optionalPoints[i]->yMm;
        }
    }
}

}  // namespace

void GridNode::setOptionalPoint(std::size_t index, const WarpPoint& p) {
    if (index >= kOptionalPointCount) {
        return;
    }
    optionalPoints[index] = p;
    optionalFlags[index] = true;
}

std::optional<WarpPoint> GridNode::optionalPoint(std::size_t index) const {
    if (index >= kOptionalPointCount || !optionalFlags[index]) {
        return std::nullopt;
    }
    return optionalPoints[index];
}

std::size_t Grid::rows() const {
    if (columns <= 0) {
        return 0;
    }
    return nodes.size() / static_cast<std::size_t>(columns);
}

bool Grid::isValid() const {
    if (columns <= 0 || nodes.empty()) {
        return false;
    }
    return nodes.size() % static_cast<std::size_t>(columns) == 0;
}

GridNode* Grid::nodeAt(int row, int column) {
    if (!isValid() || row < 0 || column < 0) {
        return nullptr;
    }
    const auto r = static_cast<std::size_t>(row);
    const auto c = static_cast<std::size_t>(column);
    if (r >= rows() || c >= static_cast<std::size_t>(columns)) {
        return nullptr;
    }
    return &nodes[r * static_cast<std::size_t>(columns) + c];
}

const GridNode* Grid::nodeAt(int row, int column) const {
    return const_cast<Grid*>(this)->nodeAt(row, column);
}

bool WarpGrid::isValid() const {
    return source != nullptr && destination != nullptr &&
           source->isValid() && destination->isValid();
}

namespace {

bool parseDouble(const std::string& text, double* out) {
    try {
        std::size_t consumed = 0;
        const double value = std::stod(text, &consumed);
        if (consumed != text.size()) {
            return false;
        }
        *out = value;
        return true;
    } catch (...) {
        return false;
    }
}

bool parseBool(const std::string& text, bool* out) {
    std::string low;
    low.reserve(text.size());
    for (char ch : text) {
        low.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(ch))));
    }
    if (low == "1" || low == "true" || low == "yes" || low == "on") {
        *out = true;
        return true;
    }
    if (low == "0" || low == "false" || low == "no" || low == "off") {
        *out = false;
        return true;
    }
    return false;
}

}  // namespace

WarpOptions WarpOptions::defaults() {
    // Defaults medidos em GHIDRA-DocumentWarp-0x18006B1F0 e CAP-20261201-09.
    return WarpOptions{};
}

WarpOptions WarpOptions::fromUserSettings(
    const std::map<std::string, std::string>& settings) {
    WarpOptions options = defaults();
    for (const auto& entry : settings) {
        const std::string& key = entry.first;
        const std::string& value = entry.second;
        if (key == "WarpEpsilonDistance") {
            double parsed = 0.0;
            if (parseDouble(value, &parsed)) {
                options.epsilonDistance = parsed;
            }
        } else if (key == "WarpSampleDistance") {
            double parsed = 0.0;
            if (parseDouble(value, &parsed)) {
                options.sampleDistance = parsed;
            }
        } else if (key == "MinimumImageResolution") {
            double parsed = 0.0;
            if (parseDouble(value, &parsed)) {
                options.minimumImageResolutionDpi = parsed;
            }
        } else if (key == "CreateCompoundFromWarpGrid") {
            bool parsed = false;
            if (parseBool(value, &parsed)) {
                options.createCompoundFromWarpGrid = parsed;
            }
        } else if (key == "ExecuteInMultipleThreads") {
            bool parsed = false;
            if (parseBool(value, &parsed)) {
                options.executeInMultipleThreads = parsed;
            }
        }
        // `WarpObjects`, `NoiseForShadings` e `ClipOnBoundary` nao tem
        // semantica medicao suficiente; ficam fora desta API (ADR-021).
    }
    return options;
}

bool WarpEngine::isWarpLayerTag(std::string_view tag) {
    // IsWarpLayer compara a chave medida DocumentWarp.WarpLayer (R4.2).
    return tag == kWarpLayerTag;
}

WarpOptions WarpEngine::defaultOptions() {
    return WarpOptions::defaults();
}

std::variant<WarpGrid, WarpError>
WarpEngine::createWarpGridFromParameters(const ConicalLabelParameters& parameters) {
    // R1 conico simples. Evidencia:
    //   GHIDRA-DocumentWarp-0x180028AE0 (geometria/validacao/rows/cols),
    //   GHIDRA-ArtProExe-0x140962170 (conversao dos tres modos),
    //   GHIDRA-ArtProExe-0x140962E40 (innerRadius = R - height, flag),
    //   CAP-20261205-01 (valores e controles).
    const double largeRadius = parameters.largeRadiusMm;
    if (!isFinite(largeRadius) || largeRadius <= 0.0 ||
        !isFinite(parameters.heightMm)) {
        return WarpError::InvalidGrid;
    }

    const double innerRadius = largeRadius - parameters.heightMm;
    if (!isFinite(innerRadius) || innerRadius < 0.0 || largeRadius < innerRadius) {
        return WarpError::InvalidGrid;
    }

    double angle = 0.0;
    switch (parameters.mode) {
        case WarpGridMode::TotalWidth: {
            const double width = parameters.totalWidthMm;
            if (!isFinite(width)) {
                return WarpError::InvalidGrid;
            }
            if (width > 2.0 * largeRadius) {
                angle = kPi;  // clamp medido em 0x140962170
            } else {
                // O binario nao valida width < -2R; a UI impede. Guarda de
                // implementacao para manter asin no dominio.
                if (width < -2.0 * largeRadius) {
                    return WarpError::InvalidGrid;
                }
                angle = 2.0 * std::asin(width / (2.0 * largeRadius));
            }
            break;
        }
        case WarpGridMode::Angle: {
            const double requested = parameters.angleRad;
            if (!isFinite(requested)) {
                return WarpError::InvalidGrid;
            }
            // 0x140962170: angle = min(valor_rad, 2pi); o backend normaliza
            // valores <= 0 para (0, 2pi].
            angle = (requested >= kTwoPi) ? kTwoPi : requested;
            break;
        }
        case WarpGridMode::OuterArcLength: {
            const double arcLength = parameters.outerArcLengthMm;
            if (!isFinite(arcLength)) {
                return WarpError::InvalidGrid;
            }
            if (arcLength >= kTwoPi * largeRadius) {
                angle = kTwoPi;  // clamp medido em 0x140962170
            } else {
                angle = arcLength / largeRadius;
            }
            break;
        }
        default:
            return WarpError::InvalidGrid;
    }

    if (!isFinite(angle)) {
        return WarpError::InvalidGrid;
    }
    angle = normalizeAngle(angle);

    double baseline = parameters.baselineShiftPercent / 100.0;
    if (!isFinite(baseline) || baseline < 0.0 || baseline > 1.0) {
        baseline = 0.5;  // default medido em 0x180028AE0
    }

    const double height = largeRadius - innerRadius;
    const double arcBaseline = (height * baseline + innerRadius) * angle;
    if (!isFinite(arcBaseline) || arcBaseline <= 0.0) {
        // Guarda de implementacao (o binario nao trata arc == 0; a UI impede).
        return WarpError::InvalidGrid;
    }

    double halfSteps = std::ceil(angle / kBaseAngularStep);
    double segmentsValue = std::min(2.0 * halfSteps, kMaxSegments);
    segmentsValue = std::max(segmentsValue, kMinSegments);
    const int segments = static_cast<int>(segmentsValue);
    const int columns = segments + 1;

    const double rawRowsMinusOne = std::ceil(height / (arcBaseline / segments));
    double rowsMinusOne = std::min(rawRowsMinusOne, kMaxSegments);
    rowsMinusOne = std::max(rowsMinusOne, kMinRowsMinusOne);
    const int rows = static_cast<int>(rowsMinusOne) + 1;

    const double rowStep = height / static_cast<double>(rows - 1);

    auto source = std::make_shared<Grid>();
    source->columns = columns;
    source->nodes.resize(static_cast<std::size_t>(rows) *
                         static_cast<std::size_t>(columns));

    for (int row = 0; row < rows; ++row) {
        const double y = largeRadius - static_cast<double>(row) * rowStep;
        for (int column = 0; column < columns; ++column) {
            const double x = -arcBaseline / 2.0 +
                             static_cast<double>(column) * (arcBaseline / segments);
            GridNode& node = source->nodes[static_cast<std::size_t>(row) *
                                               static_cast<std::size_t>(columns) +
                                           static_cast<std::size_t>(column)];
            node.point = WarpPoint{x, y};
        }
    }

    auto destination = std::make_shared<Grid>();
    destination->columns = columns;
    destination->nodes.resize(static_cast<std::size_t>(rows) *
                              static_cast<std::size_t>(columns));

    const double angularStep = angle / static_cast<double>(segments);
    const double controlFactor =
        kBezierControlFactor * std::tan(angularStep / 4.0);

    for (int row = 0; row < rows; ++row) {
        const double radius =
            largeRadius - static_cast<double>(row) * rowStep;
        for (int column = 0; column < columns; ++column) {
            const double phi =
                -angle / 2.0 + static_cast<double>(column) * angularStep;
            const double sinPhi = std::sin(phi);
            const double cosPhi = std::cos(phi);
            const double controlDistance = controlFactor * radius;

            GridNode& node = destination->nodes[static_cast<std::size_t>(row) *
                                                     static_cast<std::size_t>(columns) +
                                                 static_cast<std::size_t>(column)];
            node.point = WarpPoint{radius * sinPhi, radius * cosPhi};

            // slots medidos em CAP-20261205-01:
            //   0 = controle angular para a coluna anterior;
            //   1 = controle radial para a linha anterior (para fora);
            //   2 = controle angular para a coluna seguinte;
            //   3 = controle radial para a linha seguinte (para dentro).
            if (column > 0) {
                node.setOptionalPoint(
                    0, WarpPoint{radius * sinPhi - controlDistance * cosPhi,
                                 radius * cosPhi + controlDistance * sinPhi});
            }
            if (row > 0) {
                const double outward = radius + rowStep / 3.0;
                node.setOptionalPoint(1, WarpPoint{outward * sinPhi,
                                                   outward * cosPhi});
            }
            if (column < columns - 1) {
                node.setOptionalPoint(
                    2, WarpPoint{radius * sinPhi + controlDistance * cosPhi,
                                 radius * cosPhi - controlDistance * sinPhi});
            }
            if (row < rows - 1) {
                const double inward = radius - rowStep / 3.0;
                node.setOptionalPoint(3, WarpPoint{inward * sinPhi,
                                                   inward * cosPhi});
            }
        }
    }

    if (parameters.mirrorVertically) {
        for (GridNode& node : source->nodes) {
            mirrorNodeVertically(node);
        }
        for (GridNode& node : destination->nodes) {
            mirrorNodeVertically(node);
        }
    }

    WarpGrid grid;
    grid.source = source;
    grid.destination = destination;
    grid.sleeveMode = false;
    return grid;
}

WarpError WarpEngine::createGridObjectFromWarpGrid(const WarpGrid&) {
    // A materializacao/insercao do GridObject exige um GridObject/DocumentEdit
    // que nao existe no modelo ArtPlus. O conteudo medido (tipo 3 + GridInfo +
    // nome) esta em createGridObjectSpec; a insercao permanece nao medida.
    return WarpError::NotMeasured;
}

std::variant<GridObjectSpec, WarpError>
WarpEngine::createGridObjectSpec(const WarpGrid& grid) {
    // R1.4 medido: CreateGridObjectFromWarpGrid cria GridObject tipo 3 com
    // GridInfo derivado do WarpGrid (GHIDRA-DocumentWarp-0x180029B70).
    if (!grid.isValid()) {
        return WarpError::InvalidGrid;
    }
    GridObjectSpec spec;
    spec.warpGrid = std::make_shared<const WarpGrid>(grid);
    return spec;
}

WarpError WarpEngine::placeGrid(const std::string&) {
    // Formato Artpro Warp File V1.0 / Collada nao medido em runtime (D2).
    return WarpError::NotMeasured;
}

WarpError WarpEngine::warpObjects(const WarpGrid&, const WarpOptions&) {
    // Matematica/CloneStrategy/resultado WarpedArt nao medidos (D1/D6).
    return WarpError::NotMeasured;
}

WarpError WarpEngine::releaseWarpedArt() {
    // Fluxo de documento (0x1FE/0x1FF) medido em pseudocodigo, mas nao
    // implementado sem o contrato de documento/teste correspondente.
    return WarpError::NotMeasured;
}

WarpError WarpEngine::setWarpGrid(const WarpGrid&) {
    return WarpError::NotMeasured;
}

WarpError WarpEngine::regenerateGridObject() {
    return WarpError::NotMeasured;
}

}  // namespace ArtPlus
