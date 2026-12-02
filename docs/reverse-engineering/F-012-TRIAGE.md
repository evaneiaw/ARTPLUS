# F-012 — DocumentEdit.dll — Triagem e mapa de superfície

- **Feature candidata**: `F-012` (nova; não existe `docs/features/F-012.md`, não existe linha em `docs/reverse-engineering/INVENTORY.md`, não existe `rag/evidence/F-012/manifest.json`)
- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll`
- **Versão de referência**: `24.03.10017` (fonte: `docs/agents/REFERENCE_VERSION.md`)
- **Tamanho**: `1557936` bytes
- **SHA-256 (real, medido do arquivo v240)**: `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54`
- **Data da triagem**: 2026-11-26
- **Triagem**: leve (REA estático — DIE, strings64, pefile/inspect, exports/imports, RTTI). Sem Ghidra/decompile.

## 1. Justificativa da escolha (AUTOPILOT §2)

**Regra aplicada** (`docs/agents/AUTOPILOT.md` §2): "Módulos de **UI/documento** primeiro, depois domínio Esko, depois infra; pular terceiros (Qt, OpenCV, ICU, Xerces, OpenImageIO, OpenEXR, zlib) e módulos já `auditado`."

**Módulos já cobertos como feature (não elegíveis)** — evidência: `docs/reverse-engineering/INVENTORY.md` (F-001..F-011):
- `DocumentMarks.dll` — F-001/F-002/F-003 (e F-006 ligado ao fluxo de marcas/salvar conforme inventário)
- `PDFObjectActions.dll` — F-004 (fora-do-escopo-v24 por CAP negativo)
- `Document.dll` — F-005/F-009
- `LayoutEngine.dll` — F-007 (bloqueado, BLO-008)
- `ColorManipulationLayer.dll` — F-008
- `PDFObjectLayer.dll` — F-010
- `DocumentAutomationEngine.dll` — F-011

**Por que `DocumentEdit.dll`**:
- É módulo de **documento/edição** (nome `DocumentEdit`, namespace exportado `DocumentEdit`, classe `EditModule`), não terceiro. Classifica-se como "UI/documento" no sentido de operações de edição de documento usadas pela UI.
- Alto impacto funcional: 625 exports, 47 classes/tipos nomeados em `DocumentEdit`, incluindo ações de ordenação z-order (`BringForwardAction`, `BringToFrontAction`, `SendBackwardAction`, `SendToBackAction`), reestruturação (`RestructureAction`), edição de traço/path (`StrokableAction`, `StrokePropertiesAction`, `PathAction`), expansão (`Expander`), crosshair/referência de página (`PageCrosshairAction`, `ReferencePageCrosshairAction`, `ReferencePageLink`), clipboard/pasteboard (`Pasteboard`), erros tipados de edição/halftone/gravura/imagem/colar.
- Forte acoplamento com `Document.dll` (789 símbolos importados) e com camadas de geometria/PDF (`YAGL.dll` 48, `PDFAccessLayer.dll` 48) — indica papel central no modelo de edição.
- Já aparece como dependência de outro módulo rastreado: `DEPENDENCY_MAP.md` registra `DocumentEdit.dll` entre imports de `DocumentAutomationEngine.dll` (F-011).
- Não é terceiro (Qt/OpenCV/ICU/Xerces/OpenImageIO/OpenEXR/zlib). Não está coberto por F-001..F-011.

**Candidatos considerados e não escolhidos nesta triagem** (decisão de prioridade, não exclusão definitiva): `DocumentTypesetting.dll` (3.5M, documento mas mais especializado), `PreflightProfileLayer.dll` (2.4M, domínio preflight/QA), `DocumentStructuralDesign.dll` (2.4M, domínio Esko embalagem/CAD), `PDFObjectToolsLayer.dll`/`PDFObjectActionViewLayer.dll` (camadas UI/tools, impacto relevante mas mais dependente de mapeamento de ações já parcialmente cobertas por PDFObjectActions/PDFObjectLayer). `DocumentEdit.dll` foi priorizado por ser base de edição de documento com ampla superfície de ações.

## 2. Identidade do binário

| Campo | Valor | Evidência |
|---|---|---|
| Caminho | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll` | medição local |
| Tamanho | 1557936 bytes | `Get-Item ... \| Select-Object Length` |
| SHA-256 | `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54` | `Get-FileHash ... -Algorithm SHA256` |
| Machine | AMD64 (`0x8664`) | `rag/sources/DocumentEdit_pefile_v240.txt` |
| TimeDateStamp | `0x65f084f0` | `rag/sources/DocumentEdit_pefile_v240.txt` |
| ImageBase | `0x180000000` | `rag/sources/DocumentEdit_pefile_v240.txt` |
| Sections | 6 (`.text`, `.rdata`, `.data`, `.pdata`, `.rsrc`, `.reloc`) | `rag/sources/DocumentEdit_pefile_v240.txt` |
| Linker/Compiler | MSVC Linker 14.38.33134 / MSVC C++ 19.38.33134 / VS 2022 17.8 | `rag/sources/DocumentEdit_die_v240.json` |
| Assinatura | Windows Authenticode (PKCS #7) | `rag/sources/DocumentEdit_die_v240.json` |
| Debug | POGO | `rag/sources/DocumentEdit_die_v240.json` |

**Comandos de medição/coleta executados**:
- `Get-FileHash 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll' -Algorithm SHA256 | Format-List`
- `Get-Item 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll' | Select-Object Name,Length,FullName`
- `diec -j <bin> | Out-File -Encoding utf8 rag/sources/DocumentEdit_die_v240.json`
- `strings64 -n 8 <bin> | Out-File -Encoding utf8 rag/sources/DocumentEdit_strings_v240.txt`
- Extração PE via `pefile` (Python) para `rag/sources/DocumentEdit_pefile_v240.txt`, `DocumentEdit_inspect_pe_v240.txt`, `DocumentEdit_exports_v240.txt`.

**Discrepância com auto-triagem anterior (fato)**: `docs/reverse-engineering/DocumentEdit_AUTO_TRIAGE.md` (2026-11-18) registra hash `c228a1e0bc3c16b06ffc650768fd49a05b7d9fe62dda9f550d238f54dbbee524`, tamanho `1550376` e toolchain `14.41/19.41/17.11`. Os valores diferem do binário v240 medido aqui. Esta triagem usa apenas o binário real em `bg_prog_artpro+_v240`. A auto-triagem anterior não deve ser usada como evidência primária da v24 sem reconciliação.

**Nota de ferramenta**: `scripts/inspect_pe.py` tem caminho hardcoded para `ArtPro+.exe` e ignora argumento; a inspeção correta foi feita com `pefile`.

## 3. Superfície funcional observada

### 3.1 Exports (625) — classes/ações de alto sinal

Fonte: `rag/evidence/F-012/rea/documentedit_imports_exports.md`, `rag/sources/DocumentEdit_exports_v240.txt`.

| Grupo | Classes/exports observados | Observação |
|---|---|---|
| Ordenação z-order | `BringForwardAction`, `BringToFrontAction`, `SendBackwardAction`, `SendToBackAction` | 4 ações de ordenação |
| Reestruturação | `RestructureAction` | Reestruturação de conteúdo/ordem |
| Traço/preenchimento | `StrokableAction` (18 símbolos), `StrokePropertiesAction` (7), `USetPaint` (6) | Edição de stroke/fill/paint |
| Path | `PathAction` (7), `DefaultPathDelegate` (20), `UPathDelegate` (7) | Edição/delegação de paths |
| Expansão | `Expander` (13) | Expansão de conteúdo/grupos |
| Crosshair/referência | `PageCrosshairAction` (4), `ReferencePageCrosshairAction` (4), `UReferencePageLink` (11), `ReferencePageLinkActionError` (2) | Crosshair e links de página de referência |
| Clipboard/paste | `Pasteboard` (3), `PasteActionError` (3) | Pasteboard/erro de colar |
| Coleta/mudança | `ChangeCollectorExtension` (6), `EditModule` (3) | Rastreamento/coleta de mudanças |
| Aparência/localização | `Appearance` (24), `LocationSpecifier` (4) | Aparência e posição/inserção |
| Visitors | `ContentObjectVisitor` (3), `ConstContentObjectVisitor` (3), `LayerVisitor` (3), `ConstLayerVisitor` (3) | Visitação de conteúdo/camadas |
| Erros/warnings | `BlendableError`, `FillableError`, `StrokableError`, `CompoundError`, `HalftoneError`, `ImageActionError`, `PasteActionError`, `ExportGravureError`, `ReferencePageLinkActionError`, `DistortionFactorsIgnoredError`, `GroupTransparencyRemovedError`, `UpgradedFormPaintError`, `SeparationWarning` | Tipos de erro/aviso tipados |
| Gravura/export | `UExportedGravureTIFFProperties` (1), `ExportGravureError` (2), string `documentedit.exportgravure` | Exportação gravura/TIFF |

### 3.2 Imports/dependências (22 DLLs, 1130 símbolos)

Fonte: `rag/evidence/F-012/rea/documentedit_imports_exports.md`.

| DLL | Count | Papel provável |
|---|---:|---|
| `Document.dll` | 789 | Modelo de documento ArtDoc (núcleo) |
| `YAGL.dll` | 48 | Geometria vetorial |
| `PDFAccessLayer.dll` | 48 | Acesso PDF |
| `DocumentScanConverter.dll` | 29 | Scan/raster/conversão |
| `ArtSys.dll` | 15 | Infra Esko |
| `boost_filesystem.dll` | 11 | Filesystem |
| `BasicFrameworkCoreLayer.dll` | 10 | Framework base Esko |
| `ExtraBoostFilesystem.dll` | 8 | Filesystem Esko |
| `tiff.dll` | 6 | TIFF |
| `REUSE.dll` | 5 | Utilitários Esko |
| `Logging.dll` | 3 | Logging |
| `WS2_32.dll` | 2 | Socket (dependência infra) |
| CRT MSVC/api-ms-win-crt-* | 133 | Runtime C/C++ |

**Observação**: não há imports Qt6* no resumo de DLLs; > Hipótese: lógica de edição não-UI, exposta a camadas de UI/View.

### 3.3 RTTI / classes

Fonte: `rag/evidence/F-012/rea/documentedit_rtti.md`, `rag/sources/DocumentEdit_rtti_v240.txt`.

- 603 linhas RTTI únicas (inclui std/boost/lambdas).
- Classes DocumentEdit confirmadas por RTTI/exports: `BlendableError`, `ChangeCollectorExtension`, `ImageActionError`, `PasteActionError`, `FillableError`, `StrokableError`, `CompoundError`, `HalftoneError`, `ReferencePageLinkActionError`, `SeparationWarning`, `DistortionFactorsIgnoredError`, `GroupTransparencyRemovedError`, `UpgradedFormPaintError`, etc.
- Classes ArtDoc referenciadas: `ContentObject`, `Strokable`, `Fillable`, `Blendable`, `Group`, `TextGroup`, `Text`, `Layer`, `Content`, `Document`, `Page`, `Path`, `Image`.
- Lambdas internas sugerem fluxos: `BlendableAction`, `DeleteAction/DoRestructureActionSelf`, `EnsureUniqueLayerPropertiesAction`, `ExecuteClip`, `ExpandAction/ExpandPatternAction`, `ExportGravureTIFF`, `CreateRasterizedForm`, `InsertionAction`.

### 3.4 Strings de interesse

Fonte: `rag/evidence/F-012/rea/documentedit_strings.md`, `rag/sources/DocumentEdit_strings_v240.txt`.

- Identidade/config: `DocumentEdit.dll`, `DocumentEdit.ChangeCollectorExtension`, `DocumentEdit.ChangeTracker`, `DocumentEdit.SourcePage`, `documentedit.exportgravure`.
- Erros: `DocumentEdit::HalftoneError ...`, `DocumentEdit::PasteActionError ...`.
- Referência/separação: `ReferencePage.SeparationInfo`, `ReferencePage.HalftoneSets`, `ReferencePage.SeparationMapping`, `ReferencePage.OverrulingHalftoneSet`, `Colorants`.
- Metadados Esko: `Esko_LegacyLink`, `Esko_PageRef`, `Esko_Crosshair`, `EskoPNBrix`.
- MIME: `application/vnd.esko.ct`, `application/vnd.esko.lp`.

## 4. Dependências e contexto no ecossistema

- **Dependência upstream forte**: `Document.dll` (789 imports) — confirma que DocumentEdit opera sobre o modelo ArtDoc.
- **Dependências de domínio**: `YAGL.dll`, `PDFAccessLayer.dll`, `DocumentScanConverter.dll`, `tiff.dll`.
- **Dependência downstream conhecida**: `DocumentAutomationEngine.dll` importa `DocumentEdit.dll` (fato registrado em `docs/reverse-engineering/DEPENDENCY_MAP.md`).
- **Relação com features existentes**: F-009 (Gerenciamento de Objetos, `Document.dll`) e F-005/F-006 (Open/Save, `Document.dll`) são de outro módulo; F-012 cobre operações de edição (ordenação, stroke/path, expand, pasteboard, crosshair, restructure) que não são o mesmo escopo de F-009.

## 5. Fato, Hipótese, Desconhecido

### Fato (o que o PE/strings provam)

- `DocumentEdit.dll` existe em `bg_prog_artpro+_v240` com 1557936 bytes e SHA-256 `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54`.
- É PE64 AMD64, MSVC 19.38/14.38, VS 2022 17.8, Authenticode PKCS#7, POGO, 6 seções.
- Exporta 625 símbolos; 47 classes/tipos nomeados no namespace `DocumentEdit` (incluindo ações de z-order, restructure, stroke/path, expand, crosshair, pasteboard, appearance, visitors e erros tipados).
- Importa 22 DLLs / 1130 símbolos, com maior dependência de `Document.dll` (789).
- Strings/RTTI confirmam presença de `ChangeCollectorExtension`, `ChangeTracker`, `HalftoneError`, `PasteActionError`, `ExportGravureError`, `ReferencePage*`, `SeparationWarning`, `Esko_LegacyLink/Esko_PageRef/Esko_Crosshair/EskoPNBrix`, MIME `application/vnd.esko.ct|lp`.
- A auto-triagem anterior `DocumentEdit_AUTO_TRIAGE.md` tem hash/tamanho/toolchain diferentes do binário v240 medido nesta triagem.

### Hipótese (inferência, a confirmar)

- > Hipótese: `DocumentEdit.dll` é a biblioteca de lógica de edição de documento (ações de edição, erros tipados, visitors, expansão/reestruturação) usada por camadas de UI/View/Tools. Confirmar com xrefs de imports no Ghidra e com captura comportamental de menus de edição/objeto.
- > Hipótese: `BringForward/BringToFront/SendBackward/SendToBack/RestructureAction` implementam comandos de ordenação/rearranjo de objetos visíveis na UI. Confirmar com CAP de menu Object/Arrange.
- > Hipótese: `StrokableAction`/`StrokePropertiesAction`/`PathAction` suportam edição de traço e geometria de path. Confirmar com CAP de inspector/propriedades de traço.
- > Hipótese: `PageCrosshairAction`/`ReferencePageCrosshairAction`/`ReferencePageLink` implementam crosshair/páginas de referência. Confirmar com CAP e xrefs Ghidra.
- > Hipótese: `ExportGravureTIFF`/`documentedit.exportgravure` estão ligados a exportação gravura/TIFF. Confirmar com Ghidra e fluxo de export.
- > Hipótese: ausência de imports Qt6* indica módulo não-UI; UI exposta por ViewLayer/ToolsLayer. Confirmar por xrefs reversos.

### Desconhecido (não medido)

- Desconhecido: endereços VA de funções/vtables/classes — exige Ghidra.
- Desconhecido: comportamento observável na GUI v24 (menus, atalhos, diálogos, defaults) — exige captura comportamental.
- Desconhecido: contrato exato de `RestructureAction` (quais operações cobre além de z-order) — exige Ghidra.
- Desconhecido: semântica de `USetPaint`/`Appearance` e relação com registro/paint — exige Ghidra.
- Desconhecido: se `Pasteboard` é clipboard interno, integração com sistema, ou ambos — exige Ghidra/CAP.
- Desconhecido: cobertura real de "export gravura" na v24 UI — exige CAP.

## 6. Recomendações para próximas etapas (não executadas)

1. **Ghidra**: importar `DocumentEdit.dll` (v240 hash acima) e exportar funções/endereços para ações principais (`Bring*`, `Send*`, `RestructureAction`, `StrokableAction`, `StrokePropertiesAction`, `PathAction`, `Expander`, `Pasteboard`, `ChangeCollectorExtension`, `PageCrosshairAction`, `ReferencePage*`, `ExportGravureTIFF`). Registrar IDs `GHIDRA-DocumentEdit-0x...`.
2. **Comportamento**: capturar na v24 menus Object/Arrange (z-order), edição de traço/path, paste, crosshair/reference page, e qualquer fluxo gravura/export associado. Produzir `CAP-*`.
3. **Documentação**: após evidência estática+comportamental, criar `docs/features/F-012.md` com escopo recortado (evitar feature monolítica; considerar split F-012a/b por domínio se necessário).
4. **Manifest**: criar `rag/evidence/F-012/manifest.json` somente quando houver IDs GHIDRA/CAP reais (não nesta triagem).

## 7. Arquivos gerados nesta triagem

- `docs/reverse-engineering/F-012-TRIAGE.md` (este arquivo)
- `rag/evidence/F-012/rea/documentedit_identity.md`
- `rag/evidence/F-012/rea/documentedit_strings.md`
- `rag/evidence/F-012/rea/documentedit_imports_exports.md`
- `rag/evidence/F-012/rea/documentedit_rtti.md`
- `rag/sources/DocumentEdit_die_v240.json`
- `rag/sources/DocumentEdit_strings_v240.txt`
- `rag/sources/DocumentEdit_inspect_pe_v240.txt`
- `rag/sources/DocumentEdit_pefile_v240.txt`
- `rag/sources/DocumentEdit_exports_v240.txt`
- `rag/sources/DocumentEdit_rtti_v240.txt`

Nenhum `manifest.json` foi criado. Nenhum ID `GHIDRA-*` ou `CAP-*` foi inventado.
