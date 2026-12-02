---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x180041d20
nome: DocumentEdit::ExportGravureTIFF
confianca: media
xrefs: [0x180044e80, 0x180041a20, 0x18003f920]
strings: ["documentedit.exportgravure"]
---

# O que a função faz

`ExportGravureTIFF` exporta conteúdo de gravura para TIFF. Calcula ambiente/matriz de transformação e retângulo interno, configura `ArtSc::Environment/ScanConverter/ResampleEnvironment`, coleta objetos/formas (`CollectObjects`), rasteriza linhas em planos intercalados, escreve strips TIFF (`TIFFWriteEncodedStrip`) e acumula propriedades de exportação (`ExportedGravureTIFFProperties`). Faz reporting de progresso/status e tratamento de erros via `Document::GetErrorReporter`.

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_53b3855f5eab143287f11ceaecabce43df9f243c250cacfed8c83f37bbed0a1c` (parent `ev_751a05556be8827d63944c85e055c57a4004135f65e3c410d8a451ff2ceb07a6`).
- Assinatura observada: `std::vector<DocumentEdit::ExportedGravureTIFFProperties,...> DocumentEdit::ExportGravureTIFF(ArtDoc::Content const&, YAGL::RectangleBase<MilliPointCoordinateSystem> const&, std::function<bool(shared_ptr<ArtDoc::LayerProperties> const&)>, ArtColor::ColorList<ColorSpacePolicy> const&, ExportGravureTIFFOptions const&, boost::filesystem::path const&, std::string const&)`.
- Xrefs de entrada (summary): 2 incoming refs, 0 callers diretos reportados.
- Chamadas observadas (64 callees, 10 unresolved): `ArtSc::Environment`, `ScanConverter::{GetLine255PlaneInterleaved,~ScanConverter}`, `ResampleEnvironment/Resampler`, `CollectObjects`, `ObjectCollection`, `TIFFWriteEncodedStrip`, `StatusReporting::{BeginProgressMap,EndProgressMap,ProgressInitialize,ProgressUpdate}`, `Document::GetErrorReporter`, múltiplos helpers internos `FUN_1800...`.
- Xrefs de saída (summary): 697 outgoing refs, 311 referenced names.
- Strings vizinhas: `documentedit.exportgravure` (triagem REA); tipo `ExportGravureError`/`UExportedGravureTIFFProperties` no módulo.

## Inferência

> Inferência: a função é o núcleo de exportação gravura/TIFF exposto por `DocumentEdit` (nome + options/properties + TIFF strip write). O alto número de helpers internos indica pipeline de raster/resample/plane interleaving específico de gravura. Base: assinatura, uso de ArtSc/TIFF e nomes de tipos exportados.

## Confiança

`media` — nome e assinatura desmangled fortes e pipeline TIFF/scan evidente, mas função muito grande (1142 asm, value-flow truncado) e muitos helpers internos não nomeados; comportamento de UI/entrada exata não comprovado aqui.