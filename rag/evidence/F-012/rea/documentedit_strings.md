# DocumentEdit.dll — Strings relevantes (REA, triagem leve)

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll`
- **SHA-256**: `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54`
- **Fonte bruta**: `rag/sources/DocumentEdit_strings_v240.txt` (comando: `strings64 -n 8 <bin>`)
- **Contagem bruta**: 279071 bytes de saída (strings64); 3826 strings capturadas na auto-triagem anterior (não usada como evidência primária devido a divergência de hash).

## Categorias observadas

### Identidade / configuração do módulo

| String | Observação |
|---|---|
| `DocumentEdit.dll` | Nome do módulo |
| `DocumentEdit.ChangeCollectorExtension` | Extensão de coleta de mudanças |
| `DocumentEdit.ChangeTracker` | Rastreador de mudanças |
| `DocumentEdit.SourcePage` | Referência a página fonte |
| `documentedit.exportgravure` | Chave de configuração/exportação gravura |

### Erros / warnings tipados

| String | Observação |
|---|---|
| `DocumentEdit::HalftoneError (use GetError() for more details on the error)` | Erro de meio-tom |
| `DocumentEdit::PasteActionError (use GetErrorType() for more details on the error)` | Erro de ação de colar |
| `ExportGravureError` (mangled exports) | Erro de exportação gravura |
| `BlendableError`, `FillableError`, `StrokableError`, `CompoundError` | Erros por tipo de objeto editável |
| `ImageActionError` | Erro de ação de imagem |
| `ReferencePageLinkActionError` | Erro de link de página de referência |
| `DistortionFactorsIgnoredError`, `GroupTransparencyRemovedError`, `UpgradedFormPaintError` | Warnings/erros específicos |
| `SeparationWarning` | Aviso de separação |

### Ações de edição (nomes de classe exportados)

| Classe/ação | Evidência |
|---|---|
| `BringForwardAction`, `BringToFrontAction`, `SendBackwardAction`, `SendToBackAction` | Ordenação z-order |
| `RestructureAction` | Reestruturação de conteúdo |
| `PathAction` | Ação sobre path |
| `StrokePropertiesAction`, `StrokableAction` | Edição de traço/propriedades de traço |
| `PageCrosshairAction`, `ReferencePageCrosshairAction` | Crosshair de página/referência |
| `ChangeCollectorExtension` | Extensão de coletor de mudanças |

### Estruturas / helpers

| String/classe | Observação |
|---|---|
| `Expander` | Expansão de conteúdo/grupo |
| `Pasteboard` | Área de transferência/pasteboard |
| `LocationSpecifier` | Especificação de localização/inserção |
| `Appearance` | Aparência |
| `ReferencePageLink` | Link de página de referência |
| `ConstContentObjectVisitor`, `ContentObjectVisitor`, `ConstLayerVisitor`, `LayerVisitor` | Visitors sobre conteúdo/camadas |
| `DefaultPathDelegate`, `PathDelegate` | Delegates de path |

### Metadados de referência/separação

| String | Observação |
|---|---|
| `ReferencePage.SeparationInfo` | Info de separação de página de referência |
| `ReferencePage.HalftoneSets` | Conjuntos de meio-tom |
| `ReferencePage.SeparationMapping` | Mapeamento de separação |
| `ReferencePage.OverrulingHalftoneSet` | Meio-tom sobreposto |
| `Colorants` | Colorantes |
| `Esko_LegacyLink`, `Esko_PageRef`, `Esko_Crosshair`, `EskoPNBrix` | Metadados Esko |

### MIME/formatos

| String | Observação |
|---|---|
| `application/vnd.esko.ct` | MIME Esko CT |
| `application/vnd.esko.lp` | MIME Esko LP |

## Ausências notáveis (fato negativo dentro do sample)

- Não foram observadas strings de menu/tooltip/atalho de UI no sample inspecionado; o módulo parece ser lógica de edição/documento, não camada de UI direta.
- Não foram observadas strings Qt (`QWidget`, `QAction`, `QMenu`) no sample inicial; confirmar com grep amplo se necessário. > Hipótese: UI exposta via camadas ViewLayer/ToolsLayer.

## Limitação

Esta é triagem leve por strings; strings presentes não provam comportamento. Endereços de função/fluxo exigem análise Ghidra.
