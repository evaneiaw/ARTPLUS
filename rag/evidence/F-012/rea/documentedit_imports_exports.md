# DocumentEdit.dll — Imports/Exports (REA, triagem leve)

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll`
- **SHA-256**: `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54`
- **Fonte**: `rag/sources/DocumentEdit_pefile_v240.txt`, `rag/sources/DocumentEdit_exports_v240.txt`
- **Extração**: `pefile` (Python) sobre o binário v240 real.

## Resumo

| Métrica | Valor |
|---:|---:|
| Exports | 625 |
| DLLs importadas | 22 |
| Símbolos importados | 1130 |

## Imports por DLL

| DLL | Count | Papel provável |
|---|---:|---|
| `Document.dll` | 789 | Modelo de documento ArtDoc (Content, Layer, Group, Path, Strokable, Fillable, Blendable, Page, etc.) |
| `MSVCP140.dll` | 70 | CRT C++ MSVC |
| `YAGL.dll` | 48 | Geometria vetorial (Compound, Transformation, Rectangle) |
| `PDFAccessLayer.dll` | 48 | Acesso/renderização PDF |
| `DocumentScanConverter.dll` | 29 | Conversão/rasterização/scan |
| `KERNEL32.dll` | 23 | Win32 base |
| `VCRUNTIME140.dll` | 17 | CRT VC runtime |
| `ArtSys.dll` | 15 | Infra/base Esko |
| `api-ms-win-crt-stdio-l1-1-0.dll` | 13 | CRT stdio |
| `api-ms-win-crt-runtime-l1-1-0.dll` | 12 | CRT runtime |
| `boost_filesystem.dll` | 11 | Filesystem |
| `BasicFrameworkCoreLayer.dll` | 10 | Framework base Esko |
| `api-ms-win-crt-math-l1-1-0.dll` | 10 | CRT math |
| `ExtraBoostFilesystem.dll` | 8 | Extensões filesystem Esko |
| `tiff.dll` | 6 | TIFF |
| `REUSE.dll` | 5 | Utilitários Esko |
| `api-ms-win-crt-string-l1-1-0.dll` | 5 | CRT string |
| `Logging.dll` | 3 | Logging Esko |
| `api-ms-win-crt-heap-l1-1-0.dll` | 3 | CRT heap |
| `WS2_32.dll` | 2 | Sockets (dependência indireta/infra) |
| `api-ms-win-crt-filesystem-l1-1-0.dll` | 2 | CRT filesystem |
| `VCRUNTIME140_1.dll` | 1 | CRT VC runtime |

## Classes exportadas (namespace DocumentEdit, por contagem de símbolos)

| Classe | Símbolos | Observação |
|---|---:|---|
| `Appearance` | 24 | Aparência de objeto/conteúdo |
| `DefaultPathDelegate` | 20 | Delegate padrão de path |
| `StrokableAction` | 18 | Ação sobre objetos com traço |
| `Expander` | 13 | Expansão de conteúdo/grupos |
| `UReferencePageLink` | 11 | Link de página de referência (struct/util) |
| `RestructureAction` | 8 | Reestruturação/ordenação estrutural |
| `UPathDelegate` | 7 | Delegate de path |
| `PathAction` | 7 | Ação sobre path |
| `StrokePropertiesAction` | 7 | Propriedades de traço |
| `ChangeCollectorExtension` | 6 | Coleta de mudanças |
| `USetPaint` | 6 | Definição de paint |
| `UObjectContainer` | 6 | Container de objetos |
| `CompoundError` | 4 | Erro composto |
| `PageCrosshairAction` | 4 | Crosshair de página |
| `ReferencePageCrosshairAction` | 4 | Crosshair de referência |
| `LocationSpecifier` | 4 | Especificação de local/inserção |
| `Pasteboard` | 3 | Pasteboard/clipboard interno |
| `HalftoneError` | 3 | Erro de meio-tom |
| `ImageActionError` | 3 | Erro de ação de imagem |
| `PasteActionError` | 3 | Erro de colar |
| `SeparationWarning` | 3 | Aviso de separação |
| `EditModule` | 3 | Módulo de edição |
| `ConstContentObjectVisitor` | 3 | Visitor const de ContentObject |
| `ConstLayerVisitor` | 3 | Visitor const de Layer |
| `ContentObjectVisitor` | 3 | Visitor de ContentObject |
| `LayerVisitor` | 3 | Visitor de Layer |
| `W4Sides` | 3 | Enum/lados |
| `Create` | 2 | Factory/create helper |
| `BlendableError` | 2 | Erro blendable |
| `ExportGravureError` | 2 | Erro export gravura |
| `FillableError` | 2 | Erro fillable |
| `ReferencePageLinkActionError` | 2 | Erro link referência |
| `StrokableError` | 2 | Erro strokable |
| `Detail` | 2 | Detalhe interno |
| `DistortionFactorsIgnoredError` | 1 | Warning distorção ignorada |
| `GroupTransparencyRemovedError` | 1 | Warning transparência de grupo removida |
| `UpgradedFormPaintError` | 1 | Erro form paint atualizado |
| `VPageCrosshairAction` | 1 | Vtable/tipo crosshair |
| `VReferencePageCrosshairAction` | 1 | Vtable/tipo crosshair referência |
| `Direct` | 1 | Modo direto |
| `BringForwardAction` | 1 | Trazer para frente (um nível) |
| `BringToFrontAction` | 1 | Trazer para frente (topo) |
| `SendBackwardAction` | 1 | Enviar para trás (um nível) |
| `SendToBackAction` | 1 | Enviar para trás (fundo) |
| `UExportedGravureTIFFProperties` | 1 | Propriedades de export TIFF gravura |
| `UObjectAndPosContainer` | 1 | Container objeto+posição |
| `USubpathSelectionEntry` | 1 | Entrada de seleção de subpath |

## Exports de alto sinal (amostra)

- Ordenação: `BringForwardAction`, `BringToFrontAction`, `SendBackwardAction`, `SendToBackAction`
- Reestruturação: `RestructureAction`
- Traço/preenchimento: `StrokableAction`, `StrokePropertiesAction`, `USetPaint`
- Path: `PathAction`, `DefaultPathDelegate`, `UPathDelegate`
- Expansão: `Expander`
- Crosshair/referência: `PageCrosshairAction`, `ReferencePageCrosshairAction`, `UReferencePageLink`, `ReferencePageLinkActionError`
- Erros/warnings: `BlendableError`, `FillableError`, `StrokableError`, `CompoundError`, `HalftoneError`, `ImageActionError`, `PasteActionError`, `ExportGravureError`, `SeparationWarning`, `DistortionFactorsIgnoredError`, `GroupTransparencyRemovedError`, `UpgradedFormPaintError`
- Infra de edição: `ChangeCollectorExtension`, `EditModule`, `Pasteboard`, `LocationSpecifier`, `Appearance`, visitors

Lista completa de exports: `rag/sources/DocumentEdit_exports_v240.txt`.
