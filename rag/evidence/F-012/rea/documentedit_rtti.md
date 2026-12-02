# DocumentEdit.dll — RTTI / Classes (REA, triagem leve)

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll`
- **SHA-256**: `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54`
- **Fonte**: `rag/sources/DocumentEdit_rtti_v240.txt` (extraído de strings64; filtro `.?AV/..?AU/RTTI Type Descriptor`)
- **Contagem**: 603 linhas RTTI únicas (inclui std/boost/lambdas internas)

## Classes/tipos DocumentEdit (nomeados)

| Tipo RTTI | Interpretação provável |
|---|---|
| `BlendableError@DocumentEdit` | Erro para objetos blendable |
| `CompoundError@DocumentEdit` | Erro composto |
| `FillableError@DocumentEdit` | Erro para objetos fillable |
| `StrokableError@DocumentEdit` | Erro para objetos strokable |
| `ImageActionError@DocumentEdit` | Erro em ação de imagem |
| `PasteActionError@DocumentEdit` | Erro em colar |
| `ExportGravureError@DocumentEdit` (por exports) | Erro de export gravura |
| `HalftoneError@DocumentEdit` (por exports/strings) | Erro de meio-tom |
| `ReferencePageLinkActionError@DocumentEdit` | Erro de link de página de referência |
| `DistortionFactorsIgnoredError@DocumentEdit` | Distorção ignorada |
| `GroupTransparencyRemovedError@DocumentEdit` | Transparência de grupo removida |
| `UpgradedFormPaintError@DocumentEdit` | FormPaint atualizado |
| `SeparationWarning@DocumentEdit` | Aviso de separação |
| `ChangeCollectorExtension@DocumentEdit` | Extensão de ChangeCollector |
| `ChangeTracker@DocumentEdit` (string) | Rastreador de mudanças |

## Classes ArtDoc referenciadas (dependência de modelo)

`ContentObject@ArtDoc`, `Strokable@ArtDoc`, `Fillable@ArtDoc`, `Blendable@ArtDoc`, `Group@ArtDoc`, `TextGroup@ArtDoc`, `Text@ArtDoc`, `Layer@ArtDoc`, `Content@ArtDoc`, `Document@ArtDoc`, `Page@ArtDoc`, `Path@ArtDoc`, `Image@ArtDoc`.

## RTTI de infra/boost/std observada

- `std::exception`, `std::runtime_error`, `std::logic_error`, `std::invalid_argument`, `std::bad_alloc`, `std::bad_array_new_length`, `std::bad_variant_access`, `std::bad_cast`
- `boost::exception`, `boost::container::exception`, `boost::container::length_error`, `boost::bad_any_cast`
- `boost::signals2` / `invocation_state` / `connection_body` (sinais de documento/form paint)
- `ArtSys::Core::Error` (base de erros)

## Lambdas internas (amostra, indicam fluxos)

- `BlendableAction@DocumentEdit` (lambdas)
- `ChangeCollectorExtension@DocumentEdit` (lambda)
- `DeleteAction`/`DoRestructureActionSelf` (namespace anônimo, via RTTI)
- `EnsureUniqueLayerPropertiesAction` (namespace anônimo)
- `ExecuteClip@DocumentEdit`
- `ExpandAction`, `ExpandPatternAction`
- `ExportGravureTIFF@DocumentEdit`
- `CreateRasterizedForm@FormRasterizer`
- `InsertionAction` (namespace anônimo)

> Hipótese: essas lambdas indicam ações internas (delete, clip, expand, export gravura, rasterização de form) não todas expostas diretamente como classes exportadas com o mesmo nome. Confirmar com xrefs/decompilação no Ghidra.

## Limitação

RTTI por strings é evidência estática de presença de tipos/símbolos; não prova layout de vtable, métodos virtuais completos ou comportamento em runtime. Vtables/endereços exigem Ghidra.
