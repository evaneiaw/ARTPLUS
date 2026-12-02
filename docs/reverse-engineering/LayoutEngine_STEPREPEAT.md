# Step & Repeat — `Make Grid`: análise estática Ghidra (v24.03.10017)

**Alvo do despacho:** comando `Make Grid` e construtor do diálogo.
**Binário analisado:** `LayoutEngine.dll` (+ `LayoutParameters.dll`, + `DocumentLayout.dll` para o esquema de parâmetros).
**Versão de referência:** 24.03.10017 (`C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows`).
**Ghidra:** 12.2 headless, JDK 25. Projetos reutilizados: `LayoutEngine` (existente), `ArtProPlus_DocumentLayout` (existente), `LayoutParameters` (import novo, 81.328 bytes, análise padrão).
**Script:** `tools/ghidra_analysis/DecompileByString.java` (novo; decompila por string ASCII ou por endereço e emite evidência com frontmatter do gate).
**Data:** 2026-12-01.

---

## 0. Resultado em uma frase

`LayoutEngine.dll` **não contém** o comando nem o construtor de diálogo: é uma biblioteca de cálculo sem
uma única importação de UI (`USER32`, MFC, Qt). O comando `Make Grid` é registrado em **`ArtPro+.exe`**
(chaves `MENU/PREPRESS/MAKE GRID`, `ACTION/MAKE GRID`, `PLACED ART INSPECTOR/MAKE GRID`) e é uma ação de
**inspector de Placed Art**, condicionada a **licença** (`ArtPro+ Advanced` ou `ArtPro+ Layout`).
O que o `LayoutEngine.dll` faz é o cálculo do grid a partir de `GridParameters` + runlist de one-ups —
e é isso que está decompilado aqui.

---

## 1. Prova de que o comando/diálogo não está no `LayoutEngine.dll`

| Fato | Evidência |
|---|---|
| Importações do módulo são só de cálculo/geometria: `YAGL.dll`, `LayoutParameters.dll`, `Logging.dll`, `Offset.dll`, `ROD.dll`, `GeoMapper.dll`, `ADT.dll`, CRT | `rag/evidence/F-007/imports.txt` (18 DLLs, nenhuma de UI) |
| Nenhuma string de menu, diálogo, rótulo de campo ou mensagem de licença nas 772 strings exportadas | `rag/ghidra/exports/LayoutEngine.dll/strings.csv` |
| As chaves do comando existem **apenas** em `ArtPro+.exe` (ASCII, contagem de ocorrências): `PLACED ART INSPECTOR/MAKE GRID` = 2, `MENU/PREPRESS/MAKE GRID` = 1, `ACTION/MAKE GRID` = 1 | varredura binária ASCII/UTF-16 de todos os `.exe`/`.dll` da instalação v240 nesta sessão |
| Os rótulos visíveis vêm de localização UTF-16, não do módulo de engine | `Contents\Resources\English.lproj\ArtProPlus.strings` linha 237 (`"MENU/PREPRESS/MAKE GRID" = "Make Grid";`) e linha 771 (`"ACTION/MAKE GRID"`); `ArtProPlusView.strings` linha 1111 (`"PLACED ART INSPECTOR/MAKE GRID"`) e linha 1124 (`"PLACED ART INSPECTOR/MAKE GRID DISABLED DUE TO LICENSE" = "Making a grid requires an ArtPro+ Advanced or ArtPro+ Layout license.";`) |

**Conclusão (alta confiança):** qualquer "construtor de diálogo Make Grid" decompilado em
`LayoutEngine.dll` seria invenção. O módulo não tem camada de UI. O comando vive no executável.

**Import do executável:** `ArtPro+.exe` (31.276.976 bytes) **não estava** em nenhum projeto Ghidra
(`ArtProPlus.rep` contém `ArtPro+.exe_libFNP.dll`, outro arquivo, 10.144.296 bytes). Import com análise
padrão iniciado nesta sessão no projeto `ArtProExe_v240`; status no §6.

---

## 2. Cadeia do grid no engine (decompilada)

### 2.1 `LayoutEngine::LayoutEngine(GridParameters const&, vector<RunlistItem> const&)` — `0x1800094e0`

- Copia **0x78 bytes** de `GridParameters` para `this+0x18 … this+0x88` (cópia campo a campo, 8 bytes por vez).
- Constrói duas listas com nó-sentinela (`operator new(0xf8)` e `new(0x70)`, cabeça `head->next = head`):
  `this+0x90` (mapa de estações, usada por `GetGridStation`/`SetGridStation`) e `this+0xd0`.
- `this+0xe0 = 1`, `this+0xe4 = 1` (contadores/flags iniciais).
- **Assinatura demangled** (`symbols.csv` 0x1800094e0): `??0LayoutEngine@0@QEAA@AEBVGridParameters@LayoutParameters@@AEBV?$vector@VRunlistItem@LayoutEngine@@…` — prova que a entrada do engine é **(parâmetros de grid) + (lista de one-ups)**; não há seleção de página/artboard nem estado de impressão na API.

### 2.2 `MakeGridLayout(GridLayout&)` — `0x18000c1f0`

```
if (this[0] == this[8])  return false;              // runlist vazia -> sai sem fazer nada
b = MakeSimpleGridLayout(this);                     // estações base
b = ApplyHeadTurnOnGridLayout(this);
b = ApplyStaggerOnGridLayout(this);
b = ApplyPartialLabelStaggerOrContinuousPrintingOnGridLayout(this);
b = ApplyBleedOnGridLayout(this);
b = FetchGridStationLayoutList(this, &tmp);         // materializa vector<GridStationLayout>
GetGridBoxForPartialLabel(this, &box);
param_1->stations = tmp;                            // box em param_1+0x18..+0x30 (x,y,w,h)
```

- **Convenção de retorno (inferência, média):** em todas as funções do grid `false` = "ok/continuar" e
  `true` = "abortar". `MakeSimpleGridLayout` retorna `false` nos dois caminhos; `MakeGridLayout` retorna
  `false` no fim. Ou seja, **o `bool` não é "sucesso"** — é "abortado".
- Guarda de entrada explícita: runlist vazia (`this[0] == this[8]`, begin==end) ⇒ retorno imediato.

### 2.3 `MakeSimpleGridLayout(void)` — `0x18000c410`

Lê de `GridParameters` (`this+0x18`):

`GetActualCellSizeX/Y`, `GetCellGapX/Y`, `GetCellRotation`, `GetCellNumbersX/Y`,
`GetFirstFillingSequence`, `GetSecondFillingSequence`.

- Loop `iVar9` de `0` até `NumbersX*NumbersY-1`, aninhado com o runlist (`p_Var8[1]` = `RunlistItem::GetCount()`).
- `FirstFillingSequence`: 0 = linha a linha (x = i % cols, y = i / cols); 1 = RTL; 2 = coluna a coluna;
  3 = bottom-up. `SecondFillingSequence`: 1 = inverte coluna; 3 = inverte linha.
- Posição da estação: `offsetX = (gapX + cellX) * coluna`, `offsetY = (gapY + cellY) * linha`;
  `GridStation::SetRotation(rotation)`; estação inserida no mapa por `(row, col)`.

### 2.4 `GetGridStation(row, col, GridStation&)` — `0x18000bdf0`

Busca em árvore ordenada (`this+0x90`) pela chave `(row,col)` (campos em `+0x24` e `+0x24+4` do nó);
retorna `true` quando **não encontra**. Usada por `CreatePartialGridStation` (`0x18000b170`).

### 2.5 Demais peças decompiladas nesta rodada

`GetGridBox` `0x18000baf0`, `GetGridBoxForPartialLabel` `0x18000bb40`, `FetchGridStationLayoutList` `0x18000b4d0`,
`ApplyStaggerOnGridLayout` `0x18000b010`, `SetGridStation` `0x18000c7f0` — arquivos em
`rag/evidence/F-007/ghidra/LayoutEngine__0x*.md`.

---

## 3. Pré-condição: por que o comando não abre diálogo

O que está **provado por código** (engine):

1. O engine exige **runlist não vazia**; sem one-ups não há estação nenhuma (`0x18000c1f0`).
2. O engine exige **`GridParameters` já preenchido**: o construtor default deixa
   `CellSizeX/Y = 0.0`, `NumbersX/Y = 1`, `Gaps = 0.0`, `Bleed = 0.0` (`0x180001000`). Um grid "padrão"
   é 1×1 de tamanho zero — o chamador **tem** que definir o tamanho da célula (o tamanho da arte colocada).

O que está **provado por string** (executável, sem decompilação):

3. A ação pertence ao **inspector de Placed Art** (`PLACED ART INSPECTOR/MAKE GRID`) — ou seja, o objeto
   que habilita o comando é **arte colocada (station/one-up)**, não um `<Path>` qualquer.
4. Existe mensagem dedicada de **bloqueio por licença** para exatamente esse botão/menu:
   `PLACED ART INSPECTOR/MAKE GRID DISABLED DUE TO LICENSE` = *"Making a grid requires an ArtPro+ Advanced
   or ArtPro+ Layout license."* — logo há um predicado de licença no caminho de habilitação.

**Por que nenhum diálogo aparece (leitura mais provável, marcada como inferência de confiança média):**

- Não existe **diálogo modal** de Make Grid. Procurando o padrão de chaves de diálogo da própria
  localização (`TRAPPING DIALOG/…`, `WARPING DIALOG/…`, `PLATE CUTTING DIALOG/…`, `LICENSE INFO DIALOG/…`
  existem), **não há nenhuma chave `MAKE GRID DIALOG/…`** em `ArtProPlus.strings` nem em
  `ArtProPlusView.strings`. Os parâmetros do grid são editados no inspector (`ACTION/EDIT GRID` = "Edit Grid"),
  não num diálogo do comando.
- Portanto `Make Grid` é **ação de uma tecla** (converte a arte colocada em grid com os parâmetros correntes),
  e "não abrir diálogo" é o comportamento normal; o que falhou nas capturas (CAP-20261130-03/04) foi a
  **execução**, não a abertura de uma janela.
- As duas causas estáticas candidatas para a execução não fazer nada: (a) seleção não é arte colocada
  (CAP usou `<Path>`); (b) predicado de licença avaliado como falso. **Qual das duas ocorreu não está provado
  por este binário** — exige a decompilação do handler no `ArtPro+.exe` (§6).

O que **não** se pode afirmar: que o comando exija "grupo", "artboard", "printing state" ou "camada
específica". Nenhuma dessas condições aparece na API do engine (`GridParameters` + `RunlistItem`) nem nas
strings do comando.

---

## 4. Campos e parâmetros (ordem, rótulos, defaults, unidades)

### 4.1 `GridParameters` — mapa de offsets (decompilado, alta confiança)

Fonte: construtor `0x180001000` + getters `0x1800010c0 … 0x1800012f0` (`LayoutParameters.dll`).

| Offset | Getter | Tipo | Default (ctor) | Papel |
|---|---|---|---|---|
| `0x00` | `GetCellSizeX` / `GetActualCellSizeX` | double | `0.0` | largura da célula |
| `0x08` | `GetCellSizeY` / `GetActualCellSizeY` | double | `0.0` | altura da célula |
| `0x10` | `GetCellNumbersX` | int | `1` | nº de colunas |
| `0x14` | `GetCellNumbersY` | int | `1` | nº de linhas |
| `0x18` | `GetCellGapX` | double | `0.0` | gap horizontal |
| `0x20` | `GetCellGapY` | double | `0.0` | gap vertical |
| `0x28` | `GetCellRotation` | enum `Rotation` | `0` | rotação da célula |
| `0x30` | `GetBleed` | double | `0.0` | sangria |
| `0x38` | `GetRollover` | enum `RolloverType` | `0` | tipo de rollover |
| `0x3c` | `GetClipOverlaps` | bool | `false` | cortar sobreposições |
| `0x40` | `GetOverlapDistance` | double | `0.0` | distância de sobreposição |
| `0x48` | `GetContinuousPrintingDirection` | enum | `0` | direção de impressão contínua |
| `0x4c` | `GetHeadTurn` | enum `HeadTurn` | `0` (`NoHeadTurn`) | head turn |
| `0x50` | `GetStagger` | enum `Stagger` | `0` (`NoStagger`) | stagger |
| `0x58` | `GetStaggerOffset` | double | `0.0` | offset do stagger |
| `0x60` | `GetStaggerRepeat` | int | `0` | repetição do stagger |
| `0x64` | `GetStaggerPartialLabels` | bool | `false` | stagger com rótulos parciais |
| `0x68` | `GetFirstFillingSequence` | enum `FillingSequence` | `2` | sequência de preenchimento 1 |
| `0x6c` | `GetSecondFillingSequence` | enum `FillingSequence` | `0` | sequência de preenchimento 2 |
| `0x70` | `GetVersion` | int | `1` | versão do formato de parâmetros |

`GetGridSizeX` (`0x1800011d0`) = `(NumbersX-1)*GapX + NumbersX*CellSizeX`; `GetGridSizeY` (`0x180001220`) idem em Y.

**Unidades:** os valores são `double` crus, sem conversão no módulo. O modelo de documento que consome o
mesmo grid declara `CoordinateBase<YAGL::MilliPointCoordinateSystem>` (`DocumentLayout::Grid::GetGridBox`,
`GetGridBleed`, `GetGridGaps`), então a unidade é **milímetro (MilliPoint)**. *Inferência de confiança
média* — o nome do sistema de coordenadas é evidência, não uma conversão observada.

### 4.2 Esquema do arquivo/XML de parâmetros (`GridParameters::FromXml` `0x1800024b0` → `FUN_180002f20`)

`FromXml` monta um `XercesDOMParser` sobre o buffer e delega a leitura a `FUN_180002f20`. As chaves
literais referenciadas por essa rotina, na ordem em que aparecem:

```
Layout
  Version, Numbers, Rotation, Value, Bleed,
  Rollover: LeftOverRight | RightOverLeft | TopOverBottom | BottomOverTop
  ClipOverlaps, OverlapDistance,
  ContinuousPrinting: NoContinuousPrinting | ContinuousPrintingDirectionHorizontal | ContinuousPrintingDirectionVertical
  Stagger: NoStagger | StaggerRows | StaggerColumns, Offset, Repeat, PartialLabels
  HeadTurn: NoHeadTurn | HeadTurnRow | HeadTurnColumn | HeadTurnRowColumn
  FillingSequence: First (LeftToRightAcrossSheet | RightToLeftAcrossSheet)
                   Second (BottomToTopAcrossSheet | TopToBottomAcrossSheet)
```

`FromFile` (`0x180002310`) é o wrapper de arquivo (não detalhado).

### 4.3 Tabela de propriedades do grid no documento (`DocumentLayout.dll`)

`FUN_18002c440` (0x18002c440) monta a tabela de nomes de propriedade; literais na ordem do código:

```
Number of Grids, First grid, Second grid, Third grid,
Number of Rows, Number of Columns,
Horizontal Step (STEPX), Vertical Step (STEPY),
Horizontal Gap, Vertical Gap, Cell Width, Cell Height,
Bleed, OverlapBleed (OVLBLD),
RowWidth, ColumnLeftTop, ColumnRightTop, RowTopLeft, RowBottomLeft,
ColumnHeight
```

Também referenciados nessa tabela: `Width`, `Height`, `Right`, `Bottom`, `Grids`, `GRIDS`.
Leitura/escrita por objeto: `FUN_180041120` (0x180041120, `MarkReader`), `FUN_180040d80` (0x180040d80,
`GADict`), `FUN_180047e40` (0x180047e40, `ContinuousPrintingDirection` Horizontal/Vertical).

> **Nota:** "Number of Rows / Number of Columns / Horizontal Gap / Vertical Gap / Cell Width / Cell Height"
> são os rótulos que o ArtPro+ grava/lê para um grid. Eles **não** formam um diálogo modal — são a
> serialização da tabela de propriedades do objeto Grid.

---

## 5. RTTI e vtables

| Endereço | Símbolo | Classe |
|---|---|---|
| `0x180063e10` | `??_7SheetGenerator@LayoutEngine@@6B@` | `SheetGenerator` (base abstrata) |
| `0x180064620` | `??_7GuillotineSheetGenerator@LayoutEngine@@6B@` | `GuillotineSheetGenerator` |
| `0x180064990` | `??_7NestingSheetGenerator@LayoutEngine@@6B@` | `NestingSheetGenerator` |

Tabela de métodos de `LayoutEngine` (xrefs `DATA` para o corpo de cada função; faixa `0x18007167c`–`0x180071a34`):

| Slot | Função |
|---|---|
| `0x18007167c` | `LayoutEngine::LayoutEngine` (`0x1800094e0`) |
| `0x180071800` | `ApplyStaggerOnGridLayout` (`0x18000b010`) |
| `0x18007181c` | `FetchGridStationLayoutList` (`0x18000b4d0`) |
| `0x1800718a8` | `GetGridBox` (`0x18000baf0`) |
| `0x1800718ac` | `GetGridBoxForPartialLabel` (`0x18000bb40`) |
| `0x1800718b4` | `GetGridStation` (`0x18000bdf0`) |
| `0x1800719dc` | `MakeGridLayout` (`0x18000c1f0`) |
| `0x1800719e4` | `MakeSimpleGridLayout` (`0x18000c410`) |
| `0x180071a34` | `SetGridStation` (`0x18000c7f0`) |

*Inferência (média):* a faixa contígua de ponteiros é uma única vtable/ordinal table de `LayoutEngine`
(a classe não tem destrutor virtual visível e o Ghidra não rotulou o símbolo `??_7LayoutEngine`).
Não há strings de descritor de tipo (`.?AV…`) exportadas para `LayoutEngine`, `GridLayout`, `GridStation`
ou `RunlistItem` — RTTI nominal **não comprovado** para essas classes.

---

## 6. Lacunas declaradas

1. **Comando `Make Grid` e seu predicado de habilitação:** não decompilados. Vivem em `ArtPro+.exe`
   (31,3 MB), que não estava em nenhum projeto Ghidra. Import com análise padrão iniciado em
   `tools/ghidra_projects/ArtProExe_v240` nesta sessão; **não concluído** dentro do limite de passos —
   nenhuma evidência `GHIDRA-ArtProExe-*` é registrada no manifest (regra: export incompleto não gera ID).
2. **Diálogo:** nenhuma evidência de diálogo modal de Make Grid; ausência de chaves `MAKE GRID DIALOG/…`
   é evidência negativa, não prova de inexistência absoluta em outra edição/idioma.
3. **Unidade mm:** inferida do sistema de coordenadas (`MilliPointCoordinateSystem`), não de uma conversão
   observada no engine.
4. **Condição exata da falha observada** em CAP-20261130-03/04 (arte colocada ausente × licença × outro
   predicado) permanece aberta até a decompilação do handler no executável.
5. `FromFile` (`0x180002310`) foi exportado mas não analisado linha a linha.

---

## 7. Rastreabilidade

- Evidência Ghidra desta rodada:
  - `rag/evidence/F-007/ghidra/LayoutEngine__0x*.md` (9 arquivos: ctor, `MakeGridLayout`,
    `MakeSimpleGridLayout`, `GetGridBox`, `GetGridBoxForPartialLabel`, `FetchGridStationLayoutList`,
    `ApplyStaggerOnGridLayout`, `GetGridStation`, `SetGridStation`);
  - `rag/evidence/F-007/ghidra/LayoutParameters__0x*.md` (3: ctor, `FromXml`, `FromFile`);
  - `rag/evidence/F-007/ghidra/layoutparameters/LayoutParameters__0x*.md` (25: 24 getters + leitor XML);
  - `rag/evidence/F-007/ghidra/documentlayout/DocumentLayout__0x*.md` (9: tabela de propriedades do grid
    e leitores/escritores).
- Export bruto reutilizado: `rag/ghidra/exports/LayoutEngine.dll/`, `…/DocumentLayout.dll/`,
  `…/LayoutParameters.dll/`.
- Índice anterior do módulo: `docs/reverse-engineering/LayoutEngine_GHIDRA.md`.
- Comportamento: `rag/evidence/F-007/behavior/CAP-20261130-03.md`, `CAP-20261130-04.md` (CAP negativo).
- Manifesto: `rag/evidence/F-007/manifest.json`.
