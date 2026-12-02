# F-023 — Placed Art: índice da triagem estática

- **Feature:** F-023 — arte colocada (`Placed Art`): objeto de documento que referencia um `FormPaint`
  externo/embutido, com recorte por page box, relink e regeneração.
- **UI no clone:** painel `Placed Art` e referências no `src/ui/` (View). A UI **não** vem deste módulo
  (ver §"Fatos negativos").
- **Versão de referência:** Esko ArtPro+ **24.03.10017**.
- **Estado:** bootstrap estático (REA). Sem `GHIDRA-*` e sem `CAP-*` — `manifest.json` com
  `estatico: []` e `comportamental: []` por contrato.

## Binário

| papel | arquivo | bytes | SHA-256 |
|---|---|---|---|
| primário (hash do gate) | `DocumentPlacedArt.dll` | 192 432 | `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119` |

Diretório: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\`.
Não havia triagem anterior deste DLL; `docs/reverse-engineering/` só o menciona de passagem
(`DocumentVariableData_v240_TRIAGE.md`, `F-016.md`, `F-017.md`, `F-018.md` citam "Placed Art"
como objeto/painel — contexto, não análise do binário).

## Artefatos desta triagem

| artefato | caminho |
|---|---|
| Manifesto | `rag/evidence/F-023/manifest.json` |
| Triagem completa (fatos/hipóteses/desconhecidos) | `rag/evidence/F-023/rea/DocumentPlacedArt_v240_TRIAGE.md` |
| DIE JSON (bruto) | `rag/sources/DocumentPlacedArt_v240.diec.json` |
| Strings (dump integral, 744 linhas) | `rag/sources/DocumentPlacedArt_v240.strings.raw.txt` |
| Strings (filtrada, 39 linhas) | `rag/sources/DocumentPlacedArt_v240.strings.txt` |
| Exports com VA (53 linhas) | `rag/sources/DocumentPlacedArt_v240.exports.txt` |

## Resumo em uma tela

- **Identidade:** PE32+ x64, MSVC **19.38.33134** (VS2022 17.8), linker 14.38, POGO, Authenticode
  **válido** `CN=Esko Software` (Sectigo R36, carimbo 2024-03-12), sem packer, **sem Qt**, **sem CLR**,
  sem `VS_VERSION_INFO`. 6 seções, image base `0x180000000`, **492** funções em `.pdata`.
- **Camada:** objeto de documento (`ArtDoc::ContentObject`), não UI. **53 exports** (todos mangled),
  **305 imports** em **21 DLLs**, **113** type descriptors RTTI (29 ligados ao módulo).
- **Tipos reais:** `DocumentPlacedArt::PlacedArt` (herda `ArtDoc::Detail::ListItem<ArtDoc::ContentObject>` +
  `ArtDoc::Visitable`), `PlacedArtModule` (`ArtDoc::Module`, `kModuleID = 0x50417274` = `"PArt"` em
  `0x180018B18`), `PlacedArtActionError` (enum aninhado `Type`), visitors
  `ArtDoc::{Visitor,ConstVisitor,SimpleVisitor,SimpleVisitorBase}<PlacedArt>`.
  Internos por RTTI: `PlacedArtReader`/`PlacedArtWriter` (`?A0x2e5fbcba`), `PlacedArtActionErrorReporter`
  (`?A0xdff7525a`), `RegenerationHUB`/`RegenerationNotifier` (`?A0x48c04a40`), `RefineLinksCategory`.
- **API de manipulação:** `PlaceDocument(Content&, Layer*, path, size_t, PlaceParameters&, YAGL::Anchor,
  TransformationBase<MilliPoint>)`; `SetClippingPageBox(Content&, function<bool(const PlacedArt&)>, PageBox)
  → vector<size_t>`; `SetClippingCompound(PlacedArt&, shared_ptr<const Compound>)`; métodos
  `GetClipping{Object,PageBox}`, `SetClippingPageBox`, `GetFormInstance`, `GetSeparationInfo`, `DumpInfo`.
- **Serialização PDF+:** chave `Esko_PlacedArt` (`0x180018930`) + `Private`, `LastModified`, `Cropping`,
  `embedded`, nomes de page box (`MediaBox`…`ArtBox`), erro `Unrecognized page box`; registro por
  `ArtDoc::RegisterPieceInfoReader/Writer` com `PlacedArtReader`/`PlacedArtWriter`.
- **Categoria de links:** campos `File path/name/extension of the first placed art`
  (`0x1800194B8`/`0x1800194E8`/`0x180019518`) e formatos `[name1][ext1]` / `[path1][name1][ext1]`;
  `RefineLinksCategory` só existe por RTTI (sem export).
- **Dependências:** importa `Document.dll` (181), `PDFAccessLayer.dll` (13), `DocumentEdit.dll` (11),
  `ArtSys.dll` (9), `DocumentLayout.dll` (8), `boost_filesystem` (6), `DocumentStructuralDesign.dll` (4),
  `VariableEngine.dll` (3), `BasicFrameworkCoreLayer.dll` (3), `ExtraBoostFilesystem.dll` (3), `YAGL.dll` (2).
  **Importador reverso único:** `NDLModelLocal.dll` (15 símbolos) → cadeia
  `ArtPro+.exe (UI) → NDLModelLocal → DocumentPlacedArt → Document/PDFAccessLayer/YAGL`.
- **Fatos negativos:** não há import Qt; **não** existe `Relink`, `Replace Link` ou `Missing Link` nesta DLL
  (essas palavras estão em `NDLModelLocal.dll`, `NDLModelActionListTypes.dll`, `ArtPro+.exe`,
  `DocumentEdit.dll`); `PLACED ART INSPECTOR` só existe em `ArtPro+.exe`. Ou seja: **rótulo, menu e fluxo de
  relink não podem ser especificados a partir deste binário** — pendência de `comportamento` (CAP na GUI).
- **Bloqueio de ferramenta:** `scripts/inspect_pe.py` ignora `argv` e abre `ArtPro+.exe` fixo (linha 6)
  (defeito já registrado em `F-020_TRIAGE.md`); a saída para esta DLL é inválida (9 seções, 19 MB).
  Toda a tabela PE/export/import aqui vem de parsing próprio.

## Alvos prioritários para o Ghidra

1. `0x18000F390` `DocumentPlacedArt::PlaceDocument` — fluxo path → `MakeReferencePage` → `PlacedArt`;
   derivar `PlaceParameters` e `Anchor`.
2. `0x18000E390` `SetClippingPageBox(Content&, function, PageBox)` e `0x18000E280` `SetClippingCompound`
   — geometria do recorte e retorno de IDs.
3. `0x18000D390` `PlacedArtModule::Create` + `0x180018B18` `kModuleID` — registro do módulo.
4. `0x180004E50` / `0x180005020` / `0x180007CD0` — ctors e `Clone`: campos do objeto.
5. `0x180007D70` `ContentChangedSelf` + xref de `0x180017DD0` (`…PlacedArtRegenerationHUB`) — regeneração.
6. xref de `0x180018930` (`Esko_PlacedArt`) — `PlacedArtWriter`/`PlacedArtReader` e lambdas de
   `RegisterPieceInfo{Writer,Reader}`.
7. xref de `0x1800194B8` — `RefineLinksCategory` e registro dos campos de link.

## Próximo passo

Despachar `ghidra` para os alvos acima, começando por `PlaceDocument` (`0x18000F390`) e
`SetClippingPageBox` (`0x18000E390`), e em paralelo pedir ao `comportamento` a captura do painel
`Placed Art` + fluxo de relink na v24.03.10017 (a evidência de UI não está no binário).

## Gate nesta data

```powershell
python scripts\gate.py --feature F-023 --stage evidence   # exit 1
```

```
[GATE 0 versão] ok
=== F-023 ===   estado comprovado: triado
  [GATE 3 evidência] REPROVADO - nenhuma evidência estática válida / nenhuma comportamental válida
  ...
```

O REPROVADO de evidência é o **esperado neste estágio**: `manifest.json` tem `estatico: []` e
`comportamental: []` por contrato (IDs `GHIDRA-*` são do agente `ghidra`; `CAP-*` do `comportamento`).
Nenhum ID foi inventado para "passar" no gate. A saída literal está no HANDOFF desta sessão.
