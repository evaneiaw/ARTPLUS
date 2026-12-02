---
feature: [F-001, F-013]
versao_ref: 24.03.10017
data: 2026-11-30
capturas: [CAP-20261130-01, CAP-20261130-02]
sessoes_gui: 1
---

## Marcas — caminho real na UI (v24.03.10017)

- Versão: 24.03.10017 (`ArtPro+.exe`, `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows`)
- Caminho na UI (observado): **painel `Marks` no dock direito** — NÃO existe menu de topo `Marks`.
  A barra de menus medida é literalmente `File  Edit  Object  Select  Prepress  View  Window  Help`.
- Entrada: `test_input.pdf` (sha256 `ADFD91B4E95BCE3708DB37055885C355880068EE53A1472AB1DC82E0820640D7`),
  Media Box `210,00 x 297,00 mm`, zoom `97,52%`, Document Profile `ISO Coated v2 300% (ECI)`,
  separações `Cyan / Magenta / Yellow / Black / PANTONE 485 C`, sem marca alguma no documento.
- Licença ativa no arranque (`ArtPro+ License Info` → `Continue`): Essentials 24, **Layout 24**,
  Digital 24, Advanced 24, Plate Cut, GMG OpenColorConnector, Equinox, Variable Data Expansion,
  Studio Designer 20, Studio Toolkit for Labels 20, Studio Toolkit for Shrink Sleeves 20.
  Ou seja, Step & Repeat / marcas estão licenciados — falha de UI não é licença.

### Onde o painel está

Dock direito, ordem vertical dos painéis (medida por UIA):

```
Document      (itens: Crosshair, Page Boxes)
Layers        (tabela Name / Type)
Marks         (vazio antes de criar marca)
Separations   (Document Profile + Cyan/Magenta/Yellow/Black/PANTONE 485 C)
Quality Control
```

O painel `Marks` tem uma barra de ícones própria (widgets Qt, **sem nome acessível** por UIA —
por isso foram localizados por captura + clique por coordenada):

```
[importar/abrir] [pasta] [recarregar]   |   [⊞▾]   [+ ▾]   [−]   [⚙ ▾]
 ≈1676            1703      1729           1803   1840   1878   1901     (x, y≈291)
```

### Passos (o clique real)

1. `File > Open` (`Ctrl+O`) → `H:\Desktop\ArtPlus\tools\reference_capture\F-007\input\test_input.pdf`
   → título `test_input.pdf @ 97,52% – ArtPro+`.
2. Painel `Marks` vazio (nenhuma linha de lista).
3. Clique no ícone `+ ▾` da barra do painel `Marks`, em `(1840, 291)`.
4. Abre menu popup (captura `marks/shots/shot-01-marks-panel-plus-menu.png`).

### Itens literais do menu `+ ▾` (transcritos da captura)

```
Add Repeat for Grid Mark      (cinza / desabilitado)
Add Cut Mark
Add Bearer Bar Mark
Add Dimensions Mark
Add External File Mark
Add Position Mark
Add Input File Mark           (cinza / desabilitado)
```

**Não existem** neste menu itens chamados `Registration Mark`, `Color Bar`, `Gradation Strip`,
`Crop` ou `Cut/Crease`. Quem procurar esses rótulos na v24.03.10017 não os encontra aqui.

### Saída observada — `Add Cut Mark` (CAP-20261130-02)

5. Clique em `Add Cut Mark` → **executa direto, sem diálogo nenhum**.
6. Efeitos observados na mesma sessão, imediatamente após o clique:
   - título passa a `test_input.pdf @ 97,52%* – ArtPro+` (documento modificado);
   - painel `Marks` ganha a linha `Cut Mark 1` (coluna `Type` presente, valor truncado na coluna);
   - painel `Layers` ganha a camada `Dynamic Marks` com `Type = Legend`;
   - aparece uma barra nova sob a toolbar principal: `Dynamic Marks ▾` + botão `Cut Mark 1`;
     na linha seguinte: `Normal` | `100% ▾` | `Registration ▾` | `Trim Box ▾` … `Expand` | `No Tags ▾` | `None ▾`;
   - canvas: marcas de corte desenhadas **fora** da `Media Box` — dois traços no bordo inferior
     (≈ y 1025) e no bordo direito (≈ x 1125–1145, y 915) da página.
   - Captura: `marks/shots/shot-02-cut-mark-added.png`.

### Erros e limites

| Condição | Resultado |
|---|---|
| Clique em `(1803, 291)` — ícone `⊞▾` | nenhum menu abre (ícone não é "add mark"); nada muda |
| Clique em `(1827, 295)` (entre os dois dropdowns) | nada acontece |
| Botão direito no corpo do painel `Marks` em `(1790, 296)` | nenhum menu de contexto (área ainda sem marcas) |
| `Window` menu | só `Synchronize Views Ctrl+Alt+1`, `My Workspace Activity` (desabilitado), `Arrange ▸`, `test_input.pdf *` — **não** lista painéis |
| Menu `Object` | `Arrange, Transform…, Transform Again, Group, Ungroup, Lock, Unlock All, Hide, Show All, Path, Compound, Clipping Mask, Opacity Mask, Image, Text, Placed Art, Remove Color Profile, Recolor…, Shaper…, Spread/Choke…, Expand, Rasterize…, Clean, Clip, Fit, Convert to Placeholder…` — **sem marcas** |
| Menu `Prepress` | mesmos 20 itens já registrados em `docs/behavior/F-007.md` — sem itens de marca além de `Add Barcode`, `Add Dimensions`, `Add Bleed…`, `White Underprint…` |

### Lacunas (não capturadas)

1. Diálogo/propriedades de `Cut Mark 1` (como se edita offset, comprimento, box de referência).
2. Origem de marcas clássicas (Registration / Color Bar / Gradation / Crop) na v24 — provavelmente
   por outro caminho (marcas por camada de saída, mark set, ou outra build), **não encontrado** aqui.
3. Campos do menu `⚙ ▾` do painel `Marks`.

### Capturas

`tools/reference_capture/marks/shots/`

- `shot-01-marks-panel-plus-menu.png` (sha256 `062C4DF0297FDDEA80020FD0F9177C99F66A818DE994E3014A0DC728CE27253B`)
- `shot-02-cut-mark-added.png` (sha256 `B051CBB76C7DD01195C567EE022BAC057DB070303C650ACA60320BDFF78B785F`)

Cópia de evidência: `rag/evidence/F-001/behavior/` (F-001 = Trim Marks / Cut Mark).
