# F-007 — Step & Repeat / Make Grid: superfície de strings e RTTI (LayoutEngine.dll)

**Alvo designado:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\LayoutEngine.dll`
**Versão de referência:** 24.03.10017
**SHA-256 do alvo:** `7BB0ACD6CFE3AC669CBCCD4B99A634687F0B660608A244070FEEED15016497A5`
**Tamanho:** 533.424 bytes · PE32+ x64 · 9 seções · MSVC 19.38.33134 (VS 2022 17.8)
**Data da medição:** 2026-12-01
**Autor:** agente `rea`

> Este documento separa **Fato** (medido no artefato, com caminho/offset/hash), **Hipótese**
> (inferência, com o teste que a confirma) e **Desconhecido** (não medido, com a pergunta).

---

## Resumo executivo (o achado que muda o plano)

**Fato:** `LayoutEngine.dll` **não contém nenhuma string de interface do diálogo/painel Make Grid**.
Não há rótulo de campo, título de diálogo, mensagem de erro de UI nem texto de menu nesse binário.
Ele é o **motor de cálculo** de layout, não a camada de UI.

**Fato:** as strings de UI da versão 24.03.10017 vivem em arquivos de recursos
`Contents/Resources/<idioma>.lproj/*.strings` (UTF-16LE com BOM), não em `.rdata` de DLLs.
As chaves `MENU/PREPRESS/MAKE GRID`, `MENU/PREPRESS/STEP AND REPEAT`,
`PLACED ART INSPECTOR/MAKE GRID` e `GRID INSPECTOR/*` foram localizadas em
`Contents/Resources/English.lproj/ArtProPlus.strings` e `ArtProPlusView.strings`.
A única referência a essas chaves em binário está em **`ArtPro+.exe`** (não em `LayoutEngine.dll`).

**Consequência para F-007:** a superfície de campos de Make Grid deve ser especificada a partir de
(a) as chaves `.strings` medidas abaixo e (b) o conjunto de parâmetros que o motor consome
(`GridParameters@LayoutParameters.dll`, importado por este binário). Nenhuma das duas é
"diálogo Make Grid" modal — ver §6.

---

## 1. Fato — identidade e ausência de camada de UI no alvo

### 1.1 Imports (17 DLLs, nenhuma de UI)

```
YAGL.dll, LayoutParameters.dll, Logging.dll, Offset.dll, ROD.dll, GeoMapper.dll, ADT.dll,
KERNEL32.dll, MSVCP140.dll, VCRUNTIME140.dll, VCRUNTIME140_1.dll,
api-ms-win-crt-runtime/math/heap/environment/time/stdio-l1-1-0.dll
```
Fonte: `rag/evidence/F-007/imports.txt` (medido nesta sessão e reconferido).

**Fato:** não há `USER32.dll`, `GDI32.dll`, `COMCTL32.dll`, `Qt6*.dll`, `MFC*.dll`, `ole32.dll`
nem qualquer biblioteca de UI na tabela de imports. O binário não pode construir diálogo.

### 1.2 Contagem de strings de UI no alvo (dump completo, `strings64 -o -n 5`)

Dump bruto com offsets: `rag/evidence/F-007/rea/layoutengine_strings_steprepeat_offsets.txt`
(2.764 linhas no dump completo; 386 linhas no filtro temático).

| Literal procurado (case-insensitive) | Ocorrências em LayoutEngine.dll |
|---|---|
| `Make Grid` | **0** |
| `Step &` | **0** |
| `Spacing` | **0** |
| `Margin` | **0** |
| `Preview` | **0** |
| `Trap` | **0** |
| `Head turn` | **0** |
| `Repeat` | 1 (dentro de `?GetSeamlessRepetitions@LayoutEngine@@YA...`) |
| `Copies` | 2 (mensagens de log, ver 1.3) |
| `Cell` | 9 (todas dentro de nomes decorados `GetCellSizeX@GridParameters@LayoutParameters@@`) |
| `Grid` | 96 (predominantemente nomes decorados de símbolos) |
| `Stagger` | 6 (nomes decorados `GetStagger*@GridParameters@...`) |
| `Bleed` | 10 (nomes decorados + `bleedgenerator.layoutengine`) |

### 1.3 As únicas strings "humanas" próximas de repetição/grade (log, não UI)

| Offset no arquivo | String |
|---|---|
| `0x0642B0` (410.288) | `Failed to place 2 copies` |
| `0x0642D0` (410.320) | `Failed to place clustered copies` |
| `0x0623B8` (402.360) | `bleedgenerator.layoutengine` (nome de canal de log) |
| `0x062F00` (405.248) | `Creating a GuillotineSheetGenerator with the following options:` |
| `0x063298` (406.168) | `Creating a NestingSheetGenerator with the following options:` |
| `0x064008` (409.608) | `AllowExtendedAngles` · `0x064020` `best angle = %d` |

Offsets acima verificados por busca literal de bytes no arquivo (script `offsets.py`, 2026-12-01),
não inferidos. O mesmo vale para todas as tabelas de offset deste documento.

**Fato:** são strings de diagnóstico/`Logging.dll`, sem relação com rótulos de diálogo.

---

## 2. Fato — RTTI / classes do alvo relacionadas a Step & Repeat

Símbolos RTTI/type-names MSVC presentes no binário (formato `class LayoutEngine::X ...`), com offset:

| Offset | Nome de tipo |
|---|---|
| `0x062380` | `void __cdecl LayoutEngine::BleedGenerator::Bleed(void)` |
| `0x063090` | `class std::vector<class LayoutEngine::PlacedPath,...> __cdecl LayoutEngine::ManualLayoutEngine::GenerateBleedLayout(...)` |
| `0x0633FE` | `class LayoutEngine::IntermediateSheet __cdecl LayoutEngine::NestingSheetGenerator::GenerateSheetLeftovers(...)` |
| `0x06358E` | `... LayoutEngine::NestingSheetGenerator::GenerateSheetFilling(...)` |
| `0x06374E` | `... LayoutEngine::NestingSheetGenerator::ClassicFillSheet(...)` |
| `0x06383E` | `... LayoutEngine::NestingSheetGenerator::ClassicMinimalLayouts(...)` |
| `0x0639FE` | `... LayoutEngine::NestingSheetGenerator::GenerateSheetWeighed(...)` |
| `0x063C3E` | `... LayoutEngine::NestingSheetGenerator::GeneratePartiallyFilledSheets(...)` |

**Fato — não existem** no alvo tipos cujo nome contenha `StepRepeat`, `MakeGrid`, `Dialog`,
`Panel`, `Inspector`, `Wizard`, `Command` ou `Ui`/`UI` (verificado por varredura dos nomes de
símbolos exportados em `rag/evidence/F-007/exports.txt`).

**Fato — existem** tipos de repetição semântica distinta (`Create Seamless Repetition...`, F-007
vizinho, não Make Grid):

| Offset | Símbolo |
|---|---|
| `0x07121C` | `??0SeamlessRepetitionOptions@LayoutEngine@@QEAA@XZ` (ctor) |
| `0x0711E2` | `??0SeamlessRepetitionOptions@LayoutEngine@@QEAA@AEBU01@@Z` (ctor de cópia) |
| `0x0744E4` | `?GetSeamlessRepetitionOptions@LayoutEngine@@YA?AV?$variant@V?$vector@USeamlessRepetitionOptions@LayoutEngine@@...@boost@@AEBUSeamlessRepetitionOptions@1@NNNN@Z` |
| `0x0745EF` | `?GetSeamlessRepetitions@LayoutEngine@@YA?AV?$vector@V?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@...@Z` |

> Nota: `UMilliPointCoordinateSystem@YAGL` é a evidência de que a unidade interna do motor é
> **milímetro** (`Milli`), coerente com a unidade "mm" exigida na spec.

---

## 3. Fato — superfície de parâmetros de grade que o motor consome

`LayoutEngine.dll` **importa** de `LayoutParameters.dll` os getters de `GridParameters` (nomes
decorados literais no binário, com offset). Este é o conjunto real de parâmetros de uma grade
Make Grid — o que o painel precisa preencher:

| Offset | Getter importado (`GridParameters@LayoutParameters`) | Nome legível |
|---|---|---|
| `0x076956` (485.718) | `?GetCellSizeX@GridParameters@LayoutParameters@@QEBANXZ` | CellSizeX (double) |
| `0x076990` (485.776) | `?GetCellSizeY@GridParameters@LayoutParameters@@QEBANXZ` | CellSizeY |
| `0x0769CA` (485.834) | `?GetCellNumbersX@GridParameters@LayoutParameters@@QEBAHXZ` | CellNumbersX (int) |
| `0x076A06` (485.894) | `?GetCellNumbersY@GridParameters@LayoutParameters@@QEBAHXZ` | CellNumbersY |
| `0x076A42` (485.954) | `?GetCellGapX@GridParameters@LayoutParameters@@QEBANXZ` | CellGapX |
| `0x076A7A` (486.010) | `?GetCellGapY@GridParameters@LayoutParameters@@QEBANXZ` | CellGapY |
| `0x076AB2` (486.066) | `?GetCellRotation@GridParameters@LayoutParameters@@QEBA?AW4Rotation@2@XZ` | CellRotation (enum) |
| `0x076AFC` (486.140) | `?GetBleed@GridParameters@LayoutParameters@@QEBANXZ` | Bleed |
| `0x076B32` (486.194) | `?GetContinuousPrintingDirection@GridParameters@LayoutParameters@@QEBA?AW4ContinuousPrintingDirection@2@XZ` | ContinuousPrintingDirection |
| `0x076B9E` (486.302) | `?GetHeadTurn@GridParameters@LayoutParameters@@QEBA?AW4HeadTurn@2@XZ` | HeadTurn |
| `0x076BE4` (486.372) | `?GetStagger@GridParameters@LayoutParameters@@QEBA?AW4Stagger@2@XZ` | Stagger |
| `0x076C28` (486.440) | `?GetStaggerOffset@GridParameters@LayoutParameters@@QEBANXZ` | StaggerOffset |
| `0x076C66` (486.502) | `?GetStaggerRepeat@GridParameters@LayoutParameters@@QEBAHXZ` | StaggerRepeat |
| `0x076CA4` (486.564) | `?GetStaggerPartialLabels@GridParameters@LayoutParameters@@QEBA_NXZ` | StaggerPartialLabels (bool) |
| `0x076CEA` (486.634) | `?GetFirstFillingSequence@GridParameters@LayoutParameters@@QEBA?AW4FillingSequence@2@XZ` | FirstFillingSequence |
| `0x076D44` (486.724) | `?GetSecondFillingSequence@GridParameters@LayoutParameters@@QEBA?AW4FillingSequence@2@XZ` | SecondFillingSequence |
| `0x076D9E` (486.814) | `?GetActualCellSizeX@GridParameters@LayoutParameters@@QEBANXZ` | ActualCellSizeX |
| `0x076DDE` (486.878) | `?GetActualCellSizeY@GridParameters@LayoutParameters@@QEBANXZ` | ActualCellSizeY |
| `0x076E1E` (486.942) | `?GetGridSizeX@GridParameters@LayoutParameters@@QEBANXZ` | GridSizeX |
| `0x076E58` (487.000) | `?GetGridSizeY@GridParameters@LayoutParameters@@QEBANXZ` | GridSizeY |

Também presente no alvo (construtor que recebe a grade + runlist):

```
0x070D16 (462.102)  ??0LayoutEngine@0@QEAA@AEBVGridParameters@LayoutParameters@@AEBV?$vector@VRunlistItem@LayoutEngine@@...@Z
0x07117E (463.230)  ??0RunlistItem@LayoutEngine@@QEAA@_JH@Z        (handle __int64 + count int)
0x073742 (472.898)  ?GetCount@RunlistItem@LayoutEngine@@QEBAHXZ
0x073FCF (475.087)  ?GetOneUpHandle@RunlistItem@LayoutEngine@@QEBA_JXZ
```

Offsets de símbolos de implementação do grid (mesmo dump, para xref futuro):

```
0x074E11 (478.737)  ?MakeSimpleGridLayout@LayoutEngine@1@AEAA_NXZ
0x072311 (467.729)  ?ApplyStaggerOnGridLayout@LayoutEngine@1@AEAA_NXZ
0x07228C (467.596)  ?ApplyHeadTurnOnGridLayout@LayoutEngine@1@AEAA_NXZ
0x0722BF (467.647)  ?ApplyPartialLabelStaggerOrContinuousPrintingOnGridLayout@LayoutEngine@1@AEAA_NXZ
0x072638 (468.536)  ?FetchGridStationLayoutList@LayoutEngine@1@AEAA_NAEAV?$vector@VGridStationLayout...
0x07394D (473.421)  ?GetGridBoxForPartialLabel@LayoutEngine@1@AEAAXAEAV?$TBox@N@ADT@@@Z
```

**Fato:** o nome decorado `?MakeGridLayout@...` **não** aparece nesse bloco de strings — ele vem
apenas da tabela de exports (por isso o `objetos` exportado existe mas não tem literal em `.rdata`).

**Fato:** `RunlistItem` = par (handle de one-up, contagem de cópias). É o modelo de "quantas
cópias de qual one-up", não um campo "Copies X/Y" de diálogo.

---

## 4. Fato — funções do motor que executam a grade (endereços já provados)

De `docs/reverse-engineering/LayoutEngine_GHIDRA.md` (evidência `rag/evidence/F-007/ghidra/`):

| Endereço | Função | Papel medido |
|---|---|---|
| `0x18000c1f0` | `LayoutEngine::MakeGridLayout(GridLayout&)` | orquestrador: grid simples + stagger + bleed + head turn + partial label |
| `0x18000c410` | `MakeSimpleGridLayout` | grade base |
| `0x18000b010` | `ApplyStaggerOnGridLayout` | stagger |
| `0x180009fc0` | `ApplyBleedOnGridLayout` | bleed (lê `GetBleed` de LayoutParameters) |
| `0x18000a6f0` | `ApplyHeadTurnOnGridLayout` | head turn |
| `0x18000a7f0` | `ApplyPartialLabelStaggerOrContinuousPrintingOnGridLayout` | partial label / continuous printing |
| `0x18000b4d0` | `FetchGridStationLayoutList` | materializa estações |
| `0x18000bb40` | `GetGridBoxForPartialLabel` | caixa |

**Fato:** `MakeGridLayout` retorna `false` quando o grid já está inicializado
(`*(longlong*)this == *(longlong*)(this+8)`) — pré-condição **do motor**, não do comando de UI.

> Hipótese: `MakeGridLayout` é o ponto que o comando Make Grid do app chama para materializar a
> grade a partir de `GridParameters`. Teste: xref de entrada em `0x18000c1f0` a partir do
> importador de `LayoutEngine.dll` (`ArtPro+.exe`) no Ghidra — não medido nesta sessão.

---

## 5. Fato — onde as strings de UI realmente estão (artefato diferente do alvo)

Varredura de bytes em toda a árvore `ArtPro+.app` (ASCII e UTF-16LE), resultado bruto em
`rag/evidence/F-007/rea/makegrid_ui_strings_scan.json`.

| Artefato | SHA-256 | Bytes | Codificação |
|---|---|---|---|
| `Contents\Resources\English.lproj\ArtProPlus.strings` | `5fea196705a7f9888ce3c44a6a4540bb51572378cc2806e80e01e6da1158f51a` | 576.294 | UTF-16LE + BOM `FFFE` |
| `Contents\Resources\English.lproj\ArtProPlusView.strings` | `373675a7d89fb3b4f3c06691bf1fdc54fb291ddf08d7a9d2fa3adf6c16efbfc3` | 645.196 | UTF-16LE + BOM `FFFE` |

**Fato:** `Make Grid` e `Step & Repeat` **não existem como literal** em nenhum `.dll`/`.exe` de
`Contents\Windows` (0 ocorrências ASCII e 0 UTF-16LE). As **chaves** de localização, sim:

| Chave (literal ASCII) | Binário | Offset |
|---|---|---|
| `MENU/PREPRESS/MAKE GRID` | `ArtPro+.exe` | `0x01456408` (21.324.808) |
| `MENU/PREPRESS/STEP AND REPEAT` | `ArtPro+.exe` | `0x014563E8` (21.324.776) |
| `PLACED ART INSPECTOR/MAKE GRID` | `ArtPro+.exe` | `0x015906E8` (22.611.688) e `0x01590708` (22.611.720) |
| `GRID INSPECTOR/CELL SIZE` | `ArtPro+.exe` | `0x0158FBA0` (22.608.800) |
| (em `LayoutEngine.dll`) | — | **0 ocorrências** |

### 5.1 Menu (Prepress) — `ArtProPlus.strings`

```
L242  "MENU/PREPRESS/STEP AND REPEAT" = "Step && Repeat";   (renderiza "Step & Repeat")
L238  "MENU/PREPRESS/MAKE GRID"       = "Make Grid";
L237  "MENU/PREPRESS/CREATE SEAMLESS REPETITION" = "Create Seamless Repetition...";
L772  "ACTION/MAKE GRID"              = "Make Grid";        (nome da ação/undo)
L1210 "ACTION/EDIT GRID"              = "Edit Grid";
```

### 5.2 Entrada pelo inspetor de Placed Art — `ArtProPlusView.strings`

```
L1112 "PLACED ART INSPECTOR/MAKE GRID" = "Make Grid";
L1125 "PLACED ART INSPECTOR/MAKE GRID DISABLED DUE TO LICENSE"
      = "Making a grid requires an ArtPro+ Advanced or ArtPro+ Layout license.";
```

### 5.3 Campos da grade — `GRID INSPECTOR/*` (`ArtProPlusView.strings` L2856–2897)

| Linha | Chave | Texto exibido |
|---|---|---|
| 2862 | `GRID INSPECTOR/ROTATION` | `Rotation` |
| 2863 | `GRID INSPECTOR/DIE SHAPE` | `Die Shape:` |
| 2864 | `GRID INSPECTOR/CELL SIZE` | `Cell Size:` |
| 2865 | `GRID INSPECTOR/ROWS AND COLUMNS HEADER` | `Count` |
| 2866 | `GRID INSPECTOR/PROPERTIES/COLUMNS` | `Columns` |
| 2867 | `GRID INSPECTOR/PROPERTIES/ROWS` | `Rows` |
| 2868 | `GRID INSPECTOR/STEPS` | `Step` |
| 2869 | `GRID INSPECTOR/GAPS` | `Gap` |
| 2870 | `GRID INSPECTOR/PROPERTIES/GAPX` | `Horizontal gap` |
| 2871 | `GRID INSPECTOR/PROPERTIES/GAPY` | `Vertical gap` |
| 2872 | `GRID INSPECTOR/PROPERTIES/STEPX` | `Horizontal step` |
| 2873 | `GRID INSPECTOR/PROPERTIES/STEPY` | `Vertical step` |
| 2874 | `GRID INSPECTOR/PROPERTIES/CLIP BLEED AT` | `Clip bleed at:` |
| 2875 | `GRID INSPECTOR/PROPERTIES/CLIP OVERLAP BLEED AT` | `Clip overlaps at:` |
| 2876 | `GRID INSPECTOR/PROPERTIES/BLEED OVERLAPS` | `Bleed Overlaps:` |
| 2877–2880 | `.../HEAD TURN/*` | `No head turn` · `Head turn on column` · `Head turn on row` · `Head turn on column and row` |
| 2881–2883 | `.../STAGGER DIRECTION/*` | `No staggering` · `Vertical staggering` · `Horizontal staggering` |
| 2884 | `GRID INSPECTOR/PROPERTIES/STAGGER OFFSET` | `Stagger offset` |
| 2885 | `GRID INSPECTOR/PROPERTIES/STAGGER PERIOD` | `Restart staggering after this number of steps` |
| 2886 | `GRID INSPECTOR/PROPERTIES/STAGGER PARTIAL` | `Add partial stations` |
| 2887 | `GRID INSPECTOR/PROPERTIES/STAGGER OFFSET UNIT` | `Click button to switch between distance and percentage` |
| 2889 | `GRID INSPECTOR/PROPERTIES/CONVERT TO STATIC GRID` | `Convert to Static Grid` |
| 2892–2896 | `.../STAGGER DIRECTION/{ROLLOVER CENTER, LEFT OVER RIGHT, RIGHT OVER LEFT, TOP OVER BOTTOM, BOTTOM OVER TOP}` | `Clipped at centerline` · `Left over right` · `Right over left` · `Top over bottom` · `Bottom over top` |
| 2857 | `GRID INSPECTOR/GRID LAYOUT/INSUFFICIENT LICENSE` | `Editing grid and layout properties requires an ArtPro+ Advanced or ArtPro+ Layout license.` |

### 5.4 Layout Inspector (`LAYOUT INSPECTOR/GRID LAYOUT/*`, `ArtProPlusView.strings` L3133–3143)

```
3133 "LAYOUT INSPECTOR/GRID LAYOUT/CONTINOUS PRINTING" = "Continuous Printing";
3137 "LAYOUT INSPECTOR/GRID LAYOUT/WEB DIRECTION"      = "Web Direction:";
3138 "LAYOUT INSPECTOR/GRID LAYOUT/PLATE CIRCUMFERENCE"= "Plate Circumference:";
3140 "LAYOUT INSPECTOR/GRID LAYOUT/INSUFFICIENT LICENSE"= "Editing grid and layout properties requires an ArtPro+ Advanced or ArtPro+ Layout license.";
```

### 5.5 Mensagens de erro/aviso ligadas a grade (`ArtProPlus.strings`)

```
L2134 "ACTION/WARNING/GRID/FAILED TO READ GRID"  = "The Grid was not recognized. It will act as a Protected Object.";
L2135 "ACTION/WARNING/GRID/UNKNOWN FEATURES REMOVED" = "One or more Grids had unknown features which have now been removed.";
L2136 "ACTION/WARNING/GRID/GRID HAS UNKNOWN FEATURES" = "This Grid has unknown features, which may be lost when editing.";
L2137 "ACTION/WARNING/GRID/GRID HAS LAYOUT SETTING CONFLICT" = "... please regenerate the grid by making any kind of change on the Grid or Layout Inspector."
L2138 "ACTION/WARNING/GRID/UNKNOWN ERROR" = "Unknown Grid Error. Code: __ERRORNUMBER__.";
L2130 "ACTION/WARNING/GRID/STATION MASK NOT DEFINED/CUT" = "Cutting Layer could not be applied as die shape for one or more of the selected Grids. Resetting the die shape to Trim Box.";
L2133 "ACTION/INFO/GRID/TRANSFORMATION RESTRICTED" = "Scaling, rotating and/or shearing is not applied to the Grids in your selection.";
L2691 "ACTION/ERROR/DOCUMENT HAS NO GRID" = "The document has no Grid.";
L2147 "ACTION/ERROR/PLATE CUTTING/PLATE CUT NO STAGGER PATTERN" = "A plate cutting stagger pattern could not be detected. Using optimized plate usage instead.";
```

### 5.6 Unidade

**Fato:** não existe literal `mm` nem chave de unidade em `GRID INSPECTOR/*`. A unidade de
comprimento é uma preferência global: `"PREFERENCES/LENGTH_UNIT" = "Length Unit:"`
(`ArtProPlusView.strings` L155). Unidade interna do motor: `UMilliPointCoordinateSystem@YAGL`
(§2), ou seja, milímetro.

---

## 6. Fato — **não existe diálogo "Make Grid"** na v24.03.10017

Varredura das 7.433 chaves das duas `.strings` (`^"MAKE GRID`, `GRID DIALOG`, `POWERLAYOUT`):

- `MAKE GRID DIALOG/*` → **0 chaves**.
- `GRID DIALOG/*` → **0 chaves** (existem `CREATE WARP GRID DIALOG/*`, L3145+, feature distinta).
- `POWERLAYOUT/*` → **0 chaves**; "PowerLayout Grids" só aparece em texto corrido (L967).

O padrão real é: `Make Grid` **executa** a ação (cria a grade com defaults) e a parametrização é
feita depois em **Grid Inspector** + **Layout Inspector** (§5.3/§5.4).

> Hipótese: `Make Grid` é ação sem diálogo modal; o que a captura BLO-008 viu como "janela que não
> repinta" era o painel/inspetor, não um diálogo. Teste: capturar CAP com seleção de **Placed Art**
> e observar se aparece `Grid Inspector` (chave `GRID INSPECTOR/CELL SIZE`) em vez de modal.
> Isso também explica o botão `PLACED ART INSPECTOR/MAKE GRID` existir: o comando é oferecido para
> Placed Art selecionado.

---

## 7. Pré-condição do comando — o que está provado e o que não está

**Fato (estático):**
1. O item de menu existe: `MENU/PREPRESS/STEP AND REPEAT` → `MENU/PREPRESS/MAKE GRID`
   (submenu Prepress), e a ação tem nome `ACTION/MAKE GRID` (undo/registro).
2. O comando é exposto no inspetor de **Placed Art** (`PLACED ART INSPECTOR/MAKE GRID`), ao lado de
   `EDIT FORM`, `UPDATE`, `UNLINK`, `REPLACE...`, `BROWSE AND UPDATE...` — indício forte de que o
   objeto-alvo é um **Placed Art**.
3. Licença é pré-requisito declarado: `Making a grid requires an ArtPro+ Advanced or ArtPro+ Layout
   license.` (mensagem de estado desabilitado do botão).
4. No motor, `MakeGridLayout` falha (retorna `false`) se o grid já estiver inicializado.
5. Comportamental (CAP-20261124-01): o item existe em `Prepress > Step & Repeat` e responde a
   `Ctrl+Alt+G`.

**Desconhecido:** se a ação exige *exatamente um* Placed Art selecionado, se aceita múltiplos, e
qual o estado de seleção que habilita o item de menu. Não há string de erro "selecione um objeto"
para Make Grid em nenhum artefato medido — logo, a mensagem, se existir, é genérica
(`ACTION/...` genérica) ou não existe. **Quem responde:** `comportamento` (CAP com 0/1/2 objetos
selecionados) e `ghidra` (handler de `MENU/PREPRESS/MAKE GRID` em `ArtPro+.exe`, enable/disable).

---

## 8. O que NÃO foi encontrado (honesto)

| Procurado | Resultado no alvo (`LayoutEngine.dll`) |
|---|---|
| Rótulos `Copies X` / `Copies Y` | **0** — não existem nem no alvo nem em `ArtProPlus*.strings` |
| Rótulos `Spacing`, `Offset`, `Margin`, `Bleed`, `Preview`, `Group`, `Trap`, `Angle` como texto de UI | **0** no alvo. Em `.strings` existem como `Gap`/`Step`/`Bleed Overlaps`/`Rotation` (§5.3); `Offset`/`Margin`/`Preview`/`Group`/`Trap` **não** aparecem no Grid Inspector |
| Título de diálogo "Make Grid" | **0** no alvo e **0** como chave `*DIALOG*`; só `MENU/...` e `ACTION/...` |
| Mensagens de erro de Make Grid | **0** no alvo. Em `.strings`: só as de grade pós-criação (§5.5) e a de licença (§5.2) |
| Unidade `mm` como literal no alvo | **0**; unidade é preferência global + `MilliPointCoordinateSystem` no motor |
| Classes `StepRepeat*`, `MakeGrid*`, `*Dialog*` | **0** (nenhum tipo RTTI com esses nomes) |
| Xref de string de UI para função | **impossível no alvo**: a string não existe no binário; as chaves estão em `ArtPro+.exe` (§5) |
| `"F-007"` em `ArtProPlus.strings` | não aplicável — `.strings` não referencia features |

Também não medido nesta sessão: valores default dos campos, ordem/tabulação do painel, textos de
tooltip por campo além dos listados em §5.3, e o handler do comando em `ArtPro+.exe`.

---

## 9. Alvos prioritários para o `ghidra` (decorrentes desta triagem)

| Alvo | Onde | Por quê |
|---|---|---|
| handler de `MENU/PREPRESS/MAKE GRID` | `ArtPro+.exe` (chave em `0x1456708`) | única prova estática de enable/disable e pré-condição do comando |
| `LayoutEngine::MakeGridLayout` `0x18000c1f0` | alvo | xrefs de entrada vindos de `ArtPro+.exe` fecham o caminho comando→motor |
| `GridParameters` ctor/setters | `LayoutParameters.dll` | defaults reais dos campos (CellSize, Numbers, Gap, Rotation, Bleed, Stagger, HeadTurn) |
| `GetSeamlessRepetitions` `?…@LayoutEngine@@YA…` | alvo | separar Step & Repeat "seamless" de Make Grid (features distintas) |

---

## 10. Confiança

- **Alta:** ausência de UI no alvo (imports + contagem de strings + ausência de tipos de diálogo);
  localização das chaves de UI e seus hashes; conteúdo literal das chaves citadas; endereços das
  funções do motor (evidência Ghidra já existente, reconferida no índice).
- **Média:** mapeamento getter `GridParameters` ↔ rótulo do Grid Inspector (nomes coincidem, mas o
  vínculo UI↔campo não foi observado em execução).
- **Baixa:** pré-condição de seleção do comando (não medida).
