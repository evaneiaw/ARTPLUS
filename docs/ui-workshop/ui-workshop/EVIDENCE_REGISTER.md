# Registro de Evidências — ArtPlus UI

Evidências comportamentais (CAPs) e estáticas (GHIDRA) que fundamentam decisões de UI.

## Formato

```
ID: CAP-YYYYMMDD-nn / GHIDRA-<modulo>-<endereco>
Fonte: ArtPro+ v24.03.10017 / Binário ArtPlus
Componente: <nome do componente UI>
Descrição: <o que foi observado>
Data: YYYY-MM-DD
Arquivo: <caminho da captura ou export>
Status: Confirmado / Hipótese / Ausente na v24 / Diferente na v25
```

## Evidências Registradas

---

### CAP-20261122-01
- **Fonte:** ArtPro+ v24.03.10017 (operação real)
- **Componente:** Toolbar principal
- **Descrição:** Toolbar principal possui ícones: Novo, Abrir, Salvar, Imprimir, Separador, Desfazer, Refazer, Seleção, Zoom, Mão. Estados desabilitados sem documento.
- **Data:** 2026-11-22
- **Arquivo:** `SCREENSHOTS/CAP-20261122-01.png`
- **Status:** Confirmado

### CAP-20261122-02
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Painel de Propriedades
- **Descrição:** Painel lateral direito mostra propriedades do objeto selecionado. Abas: Geometria, Aparência, Cor. Campos editáveis com validação.
- **Data:** 2026-11-22
- **Arquivo:** `SCREENSHOTS/CAP-20261122-02.png`
- **Status:** Confirmado

### GHIDRA-ColorManipulationLayer-0x18001A2C0
- **Fonte:** Binário `ColorManipulationLayer.dll` (v24)
- **Componente:** Operação de cor / separação
- **Descrição:** Função `applyColorConversion(Profile*, Intent)` exportada. Usada em menu Imagem → Converter Cor.
- **Data:** 2026-11-21
- **Arquivo:** `rag/evidence/F-008/ghidra/functions.csv`
- **Status:** Confirmado

### CAP-20261123-01
- **Fonte:** ArtPro+ v24.03.10017 (operação real)
- **Componente:** Diálogo de Licença
- **Descrição:** Diálogo modal com título "ArtPro+ License Info", dimensões (754x548), texto informativo sobre licenças, lista de "Edition License" e "Additional Licenses" com status e tipo, e botões "Continue" e "Quit ArtPro+".
- **Data:** 2026-11-23
- **Arquivo:** `rag/evidence/v24_probe/behavior/license-dialog-uia.txt`, `rag/evidence/v24_probe/behavior/shot-01-license-dialog.png`, `rag/evidence/v24_probe/behavior/shot-02-license-dialog.png`
- **Status:** Confirmado

### CAP-20261123-02
- **Fonte:** ArtPro+ v24.03.10017 (operação real)
- **Componente:** Janela Principal
- **Descrição:** Janela de aplicação desktop com barra de título, botões de controle de janela (minimizar, maximizar, fechar). O diálogo de licença indica um tamanho padrão de 754x548 para a janela.
- **Data:** 2026-11-23
- **Arquivo:** `rag/evidence/v24_probe/behavior/shot-03-file-menu.png`, `rag/evidence/v24_probe/behavior/license-dialog-uia.txt`
- **Status:** Confirmado

### CAP-20261123-03
- **Fonte:** ArtPro+ v24.03.10017 (operação real)
- **Componente:** Menu Principal e Submenus (File)
- **Descrição:** Menu principal com itens de nível superior: File, Edit, Object, Select, Prepress, View, Window, Help. Submenu "File" contém: New..., Open..., Open PDF..., Close, Save, Save As..., Save A Copy As..., Revert, Print..., Export..., Import..., Place..., Links..., Document Setup..., Preferences..., Quit. Separadores agrupam itens e atalhos de teclado são indicados (e.g., ^N para New...).
- **Data:** 2026-11-23
- **Arquivo:** `rag/evidence/v24_probe/behavior/shot-03-file-menu.png`
- **Status:** Confirmado

---

## Evidências da reconstrução — 2026-11-24

### CAP-20261124-01
- **Fonte:** ArtPro+ v24.03.10017 (execução real, janela maximizada 1920×1032)
- **Componente:** Janela principal / chrome
- **Descrição:** MenuBar `0,23,1920,22`; toolbar `0,45,1920,54`; faixa de abas
  `0,100,1665,26`; sidebar direita `1665,100,255,932`. Sem status bar.
- **Arquivo:** `SCREENSHOTS/v24-main-untitled.png`, `SCREENSHOTS/v24-main-doc-max.png`
- **Status:** Confirmado

### CAP-20261124-02
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Toolbar principal
- **Descrição:** Grupo esquerdo Object Browser/Colors/Images/Placed Art/Messages/
  Action Lists/Share & Approve (2..501 px); grupo central Clean/Select/Recolor/
  Shaper/Barcode/Screening/Trapping/Warp (961..1371 px); grupo direito 3D/Preview
  (1830..1918 px). Botões com ícone 24 px e rótulo inferior.
- **Arquivo:** `SCREENSHOTS/ref-toolbar.png`, UIA em `REPORTS/recon-uia.txt`
- **Status:** Confirmado

### CAP-20261124-03
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Sidebar direita
- **Descrição:** Seções recolhíveis Document (Crosshair/Page Boxes), Layers
  (tabela eye/lock/Name/Type), Marks (toolbar + tabela), Separations (perfil +
  tabela eye/Name/#/Setup) e Quality Control. Cabeçalhos 26 px `#6A6A6A`,
  linhas 20–21 px, seleção azul.
- **Arquivo:** `SCREENSHOTS/ref-sidebar.png`, `SCREENSHOTS/v24-main-doc-max.png`
- **Status:** Confirmado

### CAP-20261124-04
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Menus principais
- **Descrição:** Estrutura completa e atalhos de File, Edit, Object, Select,
  Prepress, View, Window e Help capturados com o menu aberto.
- **Arquivo:** `SCREENSHOTS/v24-file-menu-live.png`, `v24-menu-edit.png`,
  `v24-menu-object.png`, `v24-menu-select.png`, `v24-menu-prepress.png`,
  `v24-menu-view.png`, `v24-menu-window.png`, `v24-menu-help.png`
- **Status:** Confirmado

### CAP-20261124-05
- **Fonte:** ArtPro+ v24.03.10017 (documento aberto + Cut Mark)
- **Componente:** Abas de documento e context bar
- **Descrição:** Aba ativa "Dynamic Marks" branca, aba "Cut Mark 1" cinza; abaixo,
  combo de visualização "Normal", zoom "100%", "Registration", "Trim Box";
  à direita Expand, No Tags, None. Faixa escura `#6A6A6A`.
- **Arquivo:** `SCREENSHOTS/v24-main-doc-max.png`,
  `tools/reference_capture/F-001/shots/shot-07-after-add-cutmark.png`
- **Status:** Confirmado

### CAP-20261124-06
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Painel Colors
- **Descrição:** Painel lateral esquerdo de 277 px com cabeçalho escuro "Colors" e
  tabela swatch/índice/C/M/Y/K; linhas de 26 px; barra inferior de ferramentas.
- **Arquivo:** `SCREENSHOTS/v24-panel-colors.png`
- **Status:** Confirmado

### CAP-20261124-07
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Canvas
- **Descrição:** Fundo `#D6D6D6`; página branca com moldura laranja; guias cyan
  nas bordas superior/esquerda; chip "Media Box 210,00 x 297,00 mm" (20 px) no
  canto superior esquerdo; seleção de objeto em laranja com 8 alças.
- **Arquivo:** `SCREENSHOTS/v24-main-doc-max.png`, `SCREENSHOTS/ref-sidebar.png`
- **Status:** Confirmado

### CAP-20261124-08
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Menu "+" do painel Marks
- **Descrição:** Itens: Add Repeat for Grid Mark, Add Cut Mark, Add Bearer Bar
  Mark, Add Dimensions Mark, Add External File Mark, Add Position Mark,
  Add Input File Mark; ícones coloridos à esquerda.
- **Arquivo:** `tools/reference_capture/F-003/shots/shot-03-marks-dropdown.png`
- **Status:** Confirmado

### CAP-20261124-09
- **Fonte:** ArtPro+ v24.03.10017 (Cut Mark criado em test_vector.pdf)
- **Componente:** Inspector de marcas (Ctrl+I / aba da marca)
- **Descrição:** Painel flutuante "Attach to: Trim Box" + campo de offset
  "0,00 mm" com botão `fx`. Cores: cabeçalho de aba branco, painel branco com
  borda cinza. A Cut Mark é desenhada com Registration Color em vermelho
  `#FF4F4F`, traço de 1 px, segmentos de 5 mm nos quatro cantos, offset 0.
- **Arquivo:** `SCREENSHOTS/artpro-inspector-2.png`, `SCREENSHOTS/artpro-cutmark.png`,
  `SCREENSHOTS/ref-cut-tl.png`
- **Status:** Confirmado

### CAP-20261124-10
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Diálogo Options (Ctrl+K)
- **Descrição:** 794×596; abas com ícone acima do texto: General, Keyboard,
  Automation Engine, Color Management, Printing Methods, Preflight, Action Lists,
  Normalized PDF, Extensis. General: Keyboard Increment 0,35 mm; unidades
  (mm, mm², pt, mm, px/cm); Show additional decimals; Selection Color Light Red;
  Highlight Color Red; Default Structural Design Profile Full; Font Folder
  Use System Fonts Only; Reset All. Color Management: Standard Color Engine,
  Default Document Profile ISO Coated v2 300% (ECI), lista de ink books,
  GMG OpenColor desconectado.
- **Arquivo:** `SCREENSHOTS/artpro-options.png`, `SCREENSHOTS/artpro-options-*.png`
- **Status:** Confirmado

### CAP-20261124-11
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Page Boxes Setup
- **Descrição:** Diálogo 936×556: lista Trim & Media Box (marcado), Crop Box,
  Bleed Box, Art Box; grupos Trim Box e Media Box com grade de 9 âncoras,
  largura/altura em mm, cinco botões "Fit to"; Margens no Trim Box
  (Top/Left/Right/Bottom 0,00 mm, botão de link); OK/Cancel.
- **Arquivo:** `SCREENSHOTS/artpro-pageboxes.png`
- **Status:** Confirmado

### CAP-20261124-12
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Document Setup
- **Descrição:** Diálogo 307×120 com Vertical Distortion Factor 100,000%,
  Horizontal Distortion Factor 100,000%, OK/Cancel.
- **Arquivo:** `SCREENSHOTS/artpro-docsetup.png`
- **Status:** Confirmado

### CAP-20261124-13
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** Print
- **Descrição:** A v24 usa o diálogo nativo de impressão do Windows (lista de
  impressoras, status, intervalo de páginas, cópias, Imprimir/Cancelar/Apply).
- **Arquivo:** `SCREENSHOTS/artpro-print.png`
- **Status:** Confirmado

### CAP-20261124-14
- **Fonte:** ArtPro+ v24.03.10017
- **Componente:** About
- **Descrição:** Diálogo 205×233: logo laranja, "ArtPro+ Advanced",
  "24.03 (10017)", "Copyright © 2024 Esko Software BV", "All rights reserved.",
  link "Legal Notices".
- **Arquivo:** `SCREENSHOTS/artpro-about.png`
- **Status:** Confirmado

## Lacunas Identificadas

| Componente | Evidência Faltando | Ação |
|---|---|---|
| Botão Girar | Comportamento exato (ângulo padrão, rotação ao redor de quê?) | `ui-researcher` capturar CAP |
| Menu Desfazer | Quantidade de níveis, agrupamento de ações | `ui-researcher` capturar CAP |
| Seleção múltipla | Shift/Ctrl comportamento | `ui-researcher` capturar CAP |
| Dialogo Nova Camada | Campos obrigatórios, validação | `ui-researcher` capturar CAP |

## Próximas Capturas Planejadas

- [ ] CAP-20261122-03: Menu principal completo
- [ ] CAP-20261122-04: Painel de Camadas (estrutura, contexto)
- [ ] CAP-20261122-05: Diálogo de propriedades de objeto
- [ ] CAP-20261122-06: Comportamento de seleção com Shift/Ctrl