# Arquitetura da Interface — ArtPlus UI

## Visão Geral

Arquitetura em camadas para a interface gráfica do ArtPlus, separando apresentação, componentes reutilizáveis e integração com o núcleo.

```
┌─────────────────────────────────────────────────────┐
│                   Aplicação                          │
│   MainWindow / ApplicationController                 │
├─────────────────────────────────────────────────────┤
│                Camada de UI                          │
│  Menus │ Toolbars │ Docks │ Diálogos │ Painéis       │
├─────────────────────────────────────────────────────┤
│          Componentes Reutilizáveis                   │
│  Botões │ Controles │ Model/View │ QSS │ Recursos    │
├─────────────────────────────────────────────────────┤
│           Camada de Integração                       │
│  QAction │ Signals/Slots │ Adaptadores │ Contratos   │
├─────────────────────────────────────────────────────┤
│                   Núcleo                             │
│   Document │ History │ Geometry │ PDF │ Color       │
└─────────────────────────────────────────────────────┘
```

## Módulos Principais

| Módulo | Diretório | Responsabilidade |
|---|---|---|
| Main Window | `src/ui/main_window.*` | Janela principal, menus, toolbar, canvas, composição |
| ArtPro Chrome | `src/ui/artpro/` | Seções recolhíveis, tabelas de painel, SideDock, ícones vetoriais |
| Panels (legacy) | `src/ui/panels/` | Painéis anteriores mantidos para testes/contratos |
| Styles | `src/ui/styles/` | QSS centralizado e StyleLoader |
| Dialogs | `src/ui/dialogs/` | (previsto) diálogos modais |

### Módulo `src/ui/artpro`

- `ArtProIcons.*`: fábrica de ícones vetoriais (toolbar e chrome de painéis),
  desenhados em QPainter para manter nitidez em 16/24 px.
- `ArtProPanels.*`: `SectionHeader`, `CollapsibleSection`, `DocumentSection`,
  `LayersSection`, `MarksSection`, `SeparationsSection`, `QualityControlSection`,
  `ObjectBrowserSection`, `ColorsSection`, `EmptySideSection`, `SideDock`.
- Os painéis emitem sinais (ex.: `layerVisibilityToggled`,
  `separationVisibilityToggled`) e o `ArtPlusMainWindow` aplica no `Document`/
  `ArtPlusScene`, mantendo o painel sem acesso direto à lógica de cena.

### Fluxo de dados da sidebar

```
Document ──► LayersSection (setDocument/rebuild)
CutMarkManager / BearerBarManager ──► MarksSection::refresh
Object colors ──► SeparationsSection / ColorsSection / QualityControlSection
ArtPlusScene::selectionChangedObjects ──► ObjectBrowserSection::setSelectedObjects
```


## Padrões de Projeto

### 1. MainWindow como Compositor
- `MainWindow` apenas compõe: `QMenuBar`, `QToolBar`s, `QDockWidget`s
- Não contém lógica de negócio
- Controlador separado (`ApplicationController`) gerencia estado da aplicação

### 2. QAction como Contrato de Ação
- Cada ação de usuário é um `QAction` com `objectName` único
- `QAction` emite signals, não executa lógica
- Ações agrupadas por contexto (menu, toolbar, atalho)

### 3. Adaptadores Model/View
- `LayerModelAdapter : QAbstractItemModel` → expõe modelo real do núcleo
- `ObjectModelAdapter` → expõe objetos selecionados
- `PropertyModelAdapter` → expõe propriedades do objeto ativo

### 4. QSS Centralizado
- `resources/styles.qss` carregado uma vez no `main()`
- Classes QSS nomeadas por semântica: `.toolbar-button`, `.panel-header`, `.dialog-ok`
- Nenhum `setStyleSheet()` inline em componentes

### 5. Ciclo de Vida Qt
- Parent-child ownership em todo lugar
- `deleteLater()` para objetos criados dinamicamente
- Nenhum `new` sem parent ou smart pointer (`std::unique_ptr` quando não-QObject)

## Integração com Núcleo

| UI | Núcleo | Adaptador |
|---|---|---|
| `LayersPanel` | `Document::layers()` | `LayerModelAdapter` |
| `PropertiesPanel` | `Object::properties()` | `PropertyModelAdapter` |
| `RotateAction` | `Transform::rotate()` | `TransformActionAdapter` |
| `SelectionTool` | `Selection::select()` | `SelectionController` |

## Build System

- CMake: `src/ui/CMakeLists.txt` → target `ArtPlusUI`
- Qt: `QT += widgets core gui printsupport`
- Recursos: `resources/ui.qrc` (ícones, QSS)
- Testes: `tests/unit/ui_*_test.cpp` → target `ArtPlusUITests`