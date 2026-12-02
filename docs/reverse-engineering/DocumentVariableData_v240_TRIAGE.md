# DocumentVariableData.dll — triagem v24.03.10017 (índice)

- **Feature**: F-016 (bootstrap/reassociação de Variable Data)
- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentVariableData.dll`
- **Tamanho**: 1.376.688 bytes
- **SHA-256**: `C168206B41FBA0DC36B05510ADA8B3DA027255624BF31B7AC5B25E39C1C684CC`
- **Evidência detalhada**: `rag/evidence/F-016/rea/DocumentVariableData_v240_TRIAGE.md`
- **Strings medidas**: `rag/sources/DocumentVariableData_v240.strings.txt`
- **Manifest**: `rag/evidence/F-016/manifest.json` (sem IDs estáticos/comportamentais — merge é do orquestrador)
- **Medido em**: 2026-12-01, com `diec`, `strings64`, `pefile 2024.8.26` e `scripts/inspect_pe.py`

> **Atenção — build diferente.** `docs/reverse-engineering/DocumentVariableData_AUTO_TRIAGE.md` e
> `dossiers/DocumentVariableData/DOSSIER.md` descrevem **1.435.176 bytes / SHA-256 `B5742334…`**.
> A medição atual no caminho v240 dá **1.376.688 bytes / `C168206B…`**. São builds distintos; os
> documentos antigos ficam como registro histórico e **não** são evidência de F-016.

## Identidade

PE32+ x64, DLL, MSVC 19.38.33134 (VS 2022 17.8), linker 14.38.33134, `TimeDateStamp 0x65f0851b`
(2024-03-12T16:38:51Z), `ImageBase 0x180000000`, 6 seções, entropia máx. 6.27 (sem packer),
assinado Authenticode (cadeia Sectigo, diretório de segurança de 11.184 bytes). `.rsrc` contém
**somente** um `RT_MANIFEST` de 381 bytes — sem versão, diálogos ou string table.

## Superfície

- **404 exports, todos nomeados**: 57 ctors, 26 dtors, 31 vtables/RTTI, 1 vbase dtor, 289 funções/dados.
- **866 imports em 33 DLLs**, sem delay-import.
- **531 strings RTTI**, 257 com `DocumentVariableData`.
- Classes: `Object`, `AreaText`, `Barcode`, `ExternalFile`, `PlacedArt`, `ChangeTracker`, `Database`,
  `Template`, `RecordIndexProvider`, `RecordRanges`, `ExportInterface`, `PDFVTExport`,
  `ExportWarning`, `ObjectError`, `RecordError`, `DatabaseError`, `DatabaseActionError`,
  `AreaTextErrorReporter`, `VariableDataModule`.
- Mark types: `VariableData_AreaText`, `VariableData_Barcode`, `VariableData_ExternalFile`,
  `VariableData_PlacedArt`.
- Chaves de serialização: `DocumentVariableData.{Variable,VariableFillColor,VariableStrokeColor,
  VariableColorSeparationInfo,VariableColor,VariableSpans,ChangeTracker,Template,Index,Errors,
  Warnings,ObjectReferenceID}`, `VariableName`, `VariableRules`, `GlobalRules`.

## Dependências

- Importa (principais): `Document.dll` 410, `DocumentMarks.dll` 58, `PDFAccessLayer.dll` 51,
  `DocumentTypesetting.dll` 29, **`VariableEngine.dll` 24**, `DocumentBarCode.dll` 18,
  `BarCodeWrapper.dll` 16, `CMS.dll` 14, `ArtSys.dll` 13, `DocumentEdit.dll` 11, `Localization.dll` 8,
  `DocumentEditSeparations.dll` 1, `YAGL.dll` 2; runtime MSVC/UCRT.
- Importado por: **`NDLModelLocal.dll`** (214 funções) — único importador estático no diretório
  `…\Windows`; `ArtPro+.exe` **não** importa diretamente. Carga em runtime: desconhecida.

## Alvos prioritários para o Ghidra

| RVA | Símbolo |
|---|---|
| `0x4b1d0` | `VariableDataModule::Create` |
| `0x29730` | `GetChangeTracker` |
| `0x3e2e0` | `ExpandDocument` |
| `0x73670` / `0x74970` | `PDFVTExport::AddRecord` / `Finalize` |
| `0x7b690`,`0x7c580`,`0x7db20` | `Template` ctor / `SetTemplate` / `SetTemplateAsAction` |
| `0x52cf0` / `0x52b40` | `GetSourceContentOwner` / `GetObjectsInContent` |
| `0x33cc0` / `0x34e80` | `Database` ctor / `ExecuteChecks` |
| (sem RVA) | `InitializeVDCategory`, `InstallPDFPlusObjectIO`, `ReadVariableDataTemplate` — via RTTI/xref |

## Confiança

Identidade/superfície: **alta** (medição direta). Papel funcional: **média** (nome+assinatura).
Fluxo de bootstrap: **baixa** até o Ghidra decompilar os alvos acima.

## Nota de ferramenta

`scripts/inspect_pe.py` ignora `sys.argv` e sempre lê `ArtPro+.exe` (linha 5). A saída dele **não**
vale para este módulo; use `pefile` até o script ser corrigido.
