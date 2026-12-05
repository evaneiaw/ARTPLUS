#pragma once

// F-021 - Warp (DocumentWarp.dll), ADR-021-warp.md.
//
// Backend sem UI/Qt. Implementa a superficie medida na spec/ADR:
//   - Grid/GridNode (layout medido, R8);
//   - WarpGrid source/destination + sleeve (R8.4);
//   - WarpOptions defaults e chaves medidos (R3);
//   - tags/writers, camada e constantes de grupo medidos (R4/R5/R6/R7);
//   - predicado da camada de warp (R4.2);
//   - R1 cônico simples: conversao dos tres modos, validacao, rows/columns,
//     grade de origem/destino, controles Bezier e espelhamento up/down
//     (DECISAO-IMPLEMENTACAO-F021-R1-CONICO.md).
//
// Fora do escopo medido continuam retornando WarpError::NotMeasured:
// variante complexa (From Conical Label Outline), placeGrid, warpObjects,
// releaseWarpedArt, setWarpGrid, regenerateGridObject e a materializacao/
// insercao do GridObject no documento (o modelo ArtPlus nao possui GridObject).
// Nao ha stub silencioso: o chamador recebe erro.
//
// Evidencia: GHIDRA-DocumentWarp-0x180038C50 (Grid), -0x18000B1E0 (GridNode),
// -0x180028AE0 (R1 cônico simples), -0x180029B70 (CreateGridObjectFromWarpGrid),
// GHIDRA-ArtProExe-0x140962170 (tres modos), -0x140962E40 (flag up/down),
// CAP-20261201-09, CAP-20261205-01. Spec: docs/features/F-021.md R1-R8.


#include <array>
#include <cstddef>
#include <cstdint>
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace ArtPlus {

enum class WarpError {
    None,
    InvalidGrid,
    InvalidGridNode,
    InvalidOptions,
    NotMeasured,  // operacao sem evidencia comportamental/estatica suficiente
};

// Ponto em milimetros. A spec mede PointBase<Milli> com 24 B, mas o layout
// binario interno nao foi recuperado; este tipo e a representacao semantica.
struct WarpPoint {
    double xMm = 0.0;
    double yMm = 0.0;
};

// GridNode medido: 0xC0 bytes, 1 ponto obrigatorio + 4 pontos opcionais
// (flags em +0x40/+0x68/+0x90/+0xB8). O tamanho e documentado, nao replicado
// byte-a-byte.
struct GridNode {
    static constexpr std::size_t kOptionalPointCount = 4;
    static constexpr std::size_t kMeasuredSizeBytes = 0xC0;

    WarpPoint point;
    std::array<std::optional<WarpPoint>, kOptionalPointCount> optionalPoints{};
    std::array<bool, kOptionalPointCount> optionalFlags{};

    void setOptionalPoint(std::size_t index, const WarpPoint& p);
    std::optional<WarpPoint> optionalPoint(std::size_t index) const;
};

// Contorno opaco: a presenca dos shared_ptr origem/destino e medida; o layout
// do composto nao foi recuperado.
struct GridBoundary {
    virtual ~GridBoundary() = default;
};

// Grid medido: stride de linha (+0x08), vetor de nos (+0x10), flags (+0x28)
// e contornos origem/destino (+0x30..+0x68).
struct Grid {
    int columns = 0;
    std::vector<GridNode> nodes;
    std::array<bool, 2> flags{};
    std::shared_ptr<GridBoundary> sourceBoundary;
    std::shared_ptr<GridBoundary> destinationBoundary;

    std::size_t rows() const;
    bool isValid() const;
    GridNode* nodeAt(int row, int column);
    const GridNode* nodeAt(int row, int column) const;
};

// WarpGrid = source/destination + modo sleeve (R8.4).
struct WarpGrid {
    std::shared_ptr<const Grid> source;
    std::shared_ptr<const Grid> destination;
    bool sleeveMode = false;

    bool isValid() const;
};

// Modos do seletor medido no dialogo Create Warp Grid (R1.1).
enum class WarpGridMode { TotalWidth, Angle, OuterArcLength };

// Parametros do caminho conico simples (R1.1). Unidades do contrato medido:
//   - TotalWidth: totalWidthMm (mm, corda da circunferencia externa);
//   - Angle: angleRad (radianos; o contrato interno do modulo usa radianos,
//     a conversao graus->radianos da UI nao faz parte deste backend);
//   - OuterArcLength: outerArcLengthMm (mm, arco sobre o raio externo).
// `baselineShiftPercent` e a porcentagem da UI; o backend converte para fracao.
// `mirrorVertically` e a flag up/down medida (GHIDRA-ArtProExe-0x140962E40).
// `presetIndex` NAO mapeia aba->flag: essa associacao ficou fora do escopo
// (DECISAO-IMPLEMENTACAO-F021-R1-CONICO.md).
struct ConicalLabelParameters {
    WarpGridMode mode = WarpGridMode::TotalWidth;
    double totalWidthMm = 257.12;
    double angleRad = 0.0;
    double outerArcLengthMm = 0.0;
    double baselineShiftPercent = 50.0;
    double heightMm = 100.0;
    double largeRadiusMm = 200.0;
    bool mirrorVertically = false;
    int presetIndex = 0;
};

// Dados medidos de R1.4 para o GridObject tipo 3. O modelo ArtPlus nao possui
// um GridObject/DocumentEdit correspondente; esta struct representa somente o
// conteudo medido (GridInfo + WarpGrid + nome) sem insercao no documento.
struct GridObjectSpec {
    static constexpr std::uint32_t kMeasuredObjectType = 3;
    std::uint32_t objectType = kMeasuredObjectType;
    std::string name = "Warp Grid";
    std::shared_ptr<const WarpGrid> warpGrid;
};


// WarpOptions medidos (R3). `sampleDistance` e os dois bools nao tem default
// explicito medido; ficam opcionais para nao inventar valor.
struct WarpOptions {
    static constexpr double kDefaultEpsilonDistance = 1e-3;
    static constexpr double kDefaultMinimumImageResolutionDpi = 300.0;
    static constexpr double kDefaultAddGradientNoisePercent = 2.0;
    static constexpr double kDefaultWarpOutsideGridMm = 0.0;

    double epsilonDistance = kDefaultEpsilonDistance;
    std::optional<double> sampleDistance;
    double minimumImageResolutionDpi = kDefaultMinimumImageResolutionDpi;
    std::optional<bool> createCompoundFromWarpGrid;
    std::optional<bool> executeInMultipleThreads;
    double addGradientNoisePercent = kDefaultAddGradientNoisePercent;
    double warpOutsideGridMm = kDefaultWarpOutsideGridMm;

    static WarpOptions defaults();
    static WarpOptions fromUserSettings(const std::map<std::string, std::string>& settings);
};

class WarpEngine {
public:
    static constexpr std::string_view kWarpGridTag = "Esko_WarpGrid";
    static constexpr std::string_view kWarpedArtTag = "Esko_WarpedArt";
    static constexpr std::string_view kGridInfoResources = "DocumentWarp::GridInfoResources";
    static constexpr std::string_view kWarpLayerTag = "DocumentWarp.WarpLayer";
    static constexpr std::string_view kWarpModuleName = "Warp module";
    static constexpr std::uint32_t kGroupTypeWarpedArt = 0x1FE;
    static constexpr std::uint32_t kGroupTypeRelease = 0x1FF;

    static bool isWarpLayerTag(std::string_view tag);
    static WarpOptions defaultOptions();

    // Operacoes com interface medida, mas cujo algoritmo/fluxo nao foi medido.
    // `createWarpGridFromParameters` implementa o caminho conico simples medido;
    // a variante complexa nao esta representada nesta API.
    static std::variant<WarpGrid, WarpError>
    createWarpGridFromParameters(const ConicalLabelParameters& parameters);
    static WarpError createGridObjectFromWarpGrid(const WarpGrid& grid);
    static std::variant<GridObjectSpec, WarpError>
    createGridObjectSpec(const WarpGrid& grid);
    static WarpError placeGrid(const std::string& path);
    static WarpError warpObjects(const WarpGrid& grid, const WarpOptions& options);
    static WarpError releaseWarpedArt();
    static WarpError setWarpGrid(const WarpGrid& grid);
    static WarpError regenerateGridObject();
};

}  // namespace ArtPlus
