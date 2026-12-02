#pragma once

#include "../document/document_model.h"

#include <QString>

#include <functional>

namespace ArtPlus {

// Propriedades de exportação gravura/TIFF.
// GHIDRA-DocumentEdit-0x180041d20: `ExportGravureTIFF` recebe as opções
// (`ExportGravureTIFFOptions`) e acumula `ExportedGravureTIFFProperties` como
// **resultado** do pipeline — não existe sidecar a escrever. Esta struct é,
// portanto, entrada do exportador; o retorno do binário é a lista de
// propriedades acumuladas (fora do escopo do ArtPlus até haver evidência do
// conteúdo de cada campo).
struct ExportedGravureTIFFProperties {
    QString format = "TIFF";
    int resolutionDpi = 300;
    bool progressEnabled = true;
    bool grayscale = true;   // modo gravura típico
    int compression = 0;     // 0 = sem compressão
    QString outputName;
};

class GravureExporter {
public:
    explicit GravureExporter(Document& doc);

    // R8 — Exportação gravura/TIFF (GHIDRA-DocumentEdit-0x180041d20)
    //
    // Renderiza a geometria vetorial real dos `PathObject` (Move/Line/Curve/Close
    // + `DocumentObject::transform()`), escala por `resolutionDpi` e escreve um
    // TIFF grayscale 8-bit em strips (`TIFFWriteEncodedStrip` no binário).
    //
    // Limitações declaradas (sem evidência para além disto):
    // - `ArtSc::ResampleEnvironment` (resample/planar interleaving da gravura) não
    //   está reproduzido; a rasterização é Qt a `resolutionDpi`.
    // - `format`, `grayscale`, `compression` e `outputName` são carregados da
    //   opção de origem; o encoder embutido produz grayscale 8-bit sem compressão
    //   e ignora esses campos em vez de fabricar outra saída.
    bool exportTIFF(const QString& outputPath,
                    const ExportedGravureTIFFProperties& properties,
                    std::function<void(int percent)> progressCallback = nullptr);

    // R8 — Propriedades default da exportação corrente.
    ExportedGravureTIFFProperties defaultProperties() const;

private:
    Document& m_doc;
};

} // namespace ArtPlus
