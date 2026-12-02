# UI Inventory — ArtPro+ v24 reconstruction

**Branch:** `master`
**Updated:** 2026-11-24
**Scope:** componentes reais do código atual (não aspiracionais)

## Legenda
- `implemented`: existe no código, compila e está ligado à ação real.
- `partial`: visual completo, integração parcial dependente de contrato do motor.
- `disabled-contract`: presente na UI, desabilitado por falta de contrato/evidência.
- `pending`: identificado na referência, ainda não implementado.

## Janela principal

| Componente | Tipo | ObjectName | Status | Arquivo |
|---|---|---|---|---|
| ArtPlusMainWindow | QMainWindow | `ArtProMainWindow` | implemented | `src/ui/main_window.*` |
| MenuBar completa | QMenuBar | — | implemented | `src/ui/main_window.cpp` |
| Toolbar v24 (3 grupos) | QToolBar | `MainToolbar` | implemented | `src/ui/main_window.cpp` |
| Faixa de abas | QTabBar | `ViewTabs` | implemented | `src/ui/main_window.cpp` |
| Context bar | QWidget | `DocumentContextBar` | partial (controles sem contrato desabilitados) | `src/ui/main_window.cpp` |
| Canvas | ArtPlusView (QGraphicsView) | `ArtPlusView` | implemented | `src/ui/main_window.*` |
| Sidebar direita | QWidget | `RightSidebar` | implemented | `src/ui/main_window.cpp` |
| SideDock esquerda | SideDock | `SideDock` | implemented | `src/ui/artpro/ArtProPanels.*` |
| Ícones vetoriais | QPainter | — | implemented | `src/ui/artpro/ArtProIcons.*` |

## Painéis da sidebar direita

| Painel | Status | Dados reais | Observação |
|---|---|---|---|
| Document | implemented | Crosshair e Page Boxes controlam overlays do canvas | 21 px/linha |
| Layers | implemented | `Document::layerOrder()`, visibilidade, lock, printable, rename, add/remove | reordenação indisponível (contrato C-02) |
| Marks | partial | `CutMarkManager`/`BearerBarManager`; adicionar Cut Mark/Bearer Bar, refresh | load/save/delete de mark set dependem de contrato |
| Separations | partial | derivado de cores reais dos objetos; olho filtra preview | perfil do documento só quando presente em metadata |
| Quality Control | partial | TAC máximo calculado das cores CMYK | limite não editável (contrato de QC) |

## Painéis laterais (toggles da toolbar)

| Painel | Status | Conteúdo |
|---|---|---|
| Object Browser | implemented | árvore camada → objetos reais, seleção sincronizada com o canvas |
| Colors | implemented | cores reais do documento (CMYK/spot) |
| Images | implemented | imagens reais do documento (empty state quando não há) |
| Placed Art | implemented (empty state) | sem placed art no motor atual |
| Messages | implemented (empty state) | sem serviço de mensagens |
| Action Lists | partial | empty state; menu File > Action Lists mantém o diálogo existente |
| Share & Approve | implemented (empty state) | requer serviço de colaboração |

## Menus

Estrutura completa File/Edit/Object/Select/Prepress/View/Window/Help reconstruída
com os itens e atalhos capturados da v24. Ações sem contrato/evidência estão
desabilitadas com tooltip. Ações reais incluem: New, Open, Open Recent, Close,
Close All, Save, Save As, Export PDF, Exit, Undo/Redo, Delete, Lock/Unlock All,
Hide/Show All, Select All/Inverse/Next/Previous, Zoom, Fit, Actual Size, Rotate
View, Hide Page Boxes, Hide Crosshair, Go To Page, About.

## Diálogos

| Diálogo | Status | Observação |
|---|---|---|
| Options | implemented (General funcional; demais abas read-only) | `src/ui/dialogs/ArtProDialogs.*`; preferências reais via QSettings |
| Page Boxes Setup | implemented | edita `PageBoxes` reais da página; âncoras, Fit to, margens |
| Document Setup | implemented | fatores de distorção aplicados como transformação desfazível |
| Print | implemented | diálogo nativo via QPrintDialog; renderiza a página no QPrinter |
| About | implemented | layout v24 reconstruído |
| Mark Inspector | implemented | flutuante; Attach to + offset ligados a `CutMarkManager`/`BearerBarManager` |
| Open/Save/Export (nativo) | implemented | filtros v24 |
| Step & Repeat / Imposition | implemented | QInputDialog existente |

## Testes

14/14 testes CTest passando em 2026-11-24 (Release/MinGW).
