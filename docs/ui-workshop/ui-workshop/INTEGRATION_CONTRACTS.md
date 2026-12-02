# Contratos de Integração — UI ↔ Lógica do ArtPlus

Documentação viva dos contratos entre componentes UI e lógica de negócio. Atualizado em Fase 5 (repositório de UI, branch `master`).

## Princípios

1. **QAction** para ações de interface (menu, toolbar, atalho)
2. **Signals e Slots** para comunicação UI ↔ Lógica
3. **Model/View** quando apropriado (camadas, objetos, propriedades)
4. **Interfaces C++** para serviços existentes
5. **Adaptadores** separando apresentação de lógica
6. **Estado UI** separado do **Estado do Documento**
7. **Nomenclatura inequívoca** das operações chamadas

## Estados

| Estado | Definição |
|---|---|
| Implementado | Conectado a operação real, compilado e testado |
| Implementado com integração pendente | Código pronto, aguardando conexão/contrato do núcleo |
| Protótipo | Demonstração visual sem operação real |
| Bloqueado por evidência | Sem evidência v24 suficiente |
| Não aplicável | Puramente visual |

---

## Contratos Implementados / Preparados (Fase 5)

### LayersPanel ↔ Document
- **Componente UI**: `src/ui/panels/LayersPanel.h/.cpp`
- **API núcleo usada**: `Document::layerOrder()`, `Document::layer(LayerId)`, `Layer::name()`, `Layer::visible()`, `Layer::locked()`, `Layer::setVisible()`, `Layer::setLocked()`, `Layer::setName()`
- **Sinais UI**: `layerVisibilityToggled(LayerId,bool)`, `layerLockToggled(LayerId,bool)`, `layerRenamed(LayerId,QString)`, `layerActivated(LayerId)`
- **Integração MainWindow**: `ArtPlusMainWindow::onLayerVisibilityToggled/LockToggled/Renamed` aplica mudança no `Document`, marca `modified`, faz `scene->refresh()` e atualiza status/título.
- **Atualização**: `LayersPanel::setDocument(Document*)` recarrega da ordem de camadas do documento; chamado em `rebuildScene()`, `onPageChanged()`, após rename.
- **Limitação conhecida**: `Document` não emite sinais Qt de mutação de camadas/objetos. A atualização é pull-based por chamadas explícitas do MainWindow. Contrato necessário no núcleo: observer/sinal de mutação (`layerAdded/Removed/Reordered/Changed`, `objectChanged`) ou `QAbstractItemModel` canônico.
- **Estado**: Implementado com integração pendente (contrato de notificação do núcleo).

### ObjectsPanel ↔ Seleção/Document
- **Componente UI**: `src/ui/panels/ObjectsPanel.h/.cpp`
- **API núcleo usada**: `Document::object(ObjectId)`, `DocumentObject::id/name/type`
- **Sinal de origem**: `ArtPlusScene::selectionChangedObjects(const std::vector<ObjectId>&)`
- **Integração**: `ArtPlusMainWindow::onSelectionChanged` chama `ObjectsPanel::setSelectedObjects(ids, m_document)`.
- **Limitação conhecida**: painel mostra seleção atual, não árvore completa do documento/página. Contrato necessário no núcleo: modelo hierárquico de objetos por página/layer (`QAbstractItemModel` ou API de enumeração estável).
- **Estado**: Implementado (seleção) / pendente (árvore completa).

### DynamicMarksPanel ↔ CutMarkManager/BearerBarManager
- **Componente UI**: `src/ui/panels/DynamicMarksPanel.h/.cpp`
- **API núcleo usada**: `CutMarkManager::cutMarks()`, `CutMark::objectId()/displayName()`, `BearerBarManager::bearerBars()`, `BearerBar::objectId()/displayName()`
- **Integração**: `MainWindow::refreshDynamicMarksDock()` chama `DynamicMarksPanel::refresh(m_cutMarkManager, m_bearerBarManager)` após mutações de marcas, abertura e rebuild.
- **Sinal UI**: `markSelectionChanged()` conectado a `MainWindow::refreshInspector()`.
- **Estado**: Implementado.

### InspectorPanel ↔ CutMark/BearerBar (read-only) e contrato de edição
- **Componente UI**: `src/ui/panels/InspectorPanel.h/.cpp`
- **API núcleo usada (leitura)**: `CutMark::params()/displayName()`, `BearerBar::params()/displayName()`, `CutMarkManager::find()`, `BearerBarManager::find()`.
- **Edição preparada**: UI tem placeholders `editProperty/commitEdit/propertyChanged`; **não** edita estruturas internas diretamente.
- **Contrato necessário para edição real**:
  - CutMark: `CutMarkManager::setParams(ObjectId, const CutMarkParams&)` já existe e empilha undo via `UndoStack` quando configurado. UI deve coletar parâmetros válidos, chamar manager, depois `refreshDynamicMarksDock/refreshInspector/scene->refresh`.
  - BearerBar: `BearerBarManager::setParams(ObjectId, const BearerBarParams&)` já existe com undo.
  - Validação/unidades: UI deve respeitar unidades dos campos (`mm`, `pt`, mask int). Conversões só via contratos existentes.
- **Estado**: Implementado read-only; edição pendente (controles de edição + binding seguro).

### Toolbar Contextual ↔ Document/Scene/UndoStack
- **Componente UI**: `ArtPlusMainWindow` actions em `src/ui/main_window.h/.cpp`
- **APIs núcleo usadas**: `ArtPlusScene::selectedObjectIds()`, `Document::pageOrder()`, `UndoStack::canUndo()/canRedo()`.
- **Comportamento**: `updateToolbarContext()` habilita/desabilita delete/step-repeat/imposition por seleção; undo/redo por histórico; select-all por documento; deselect por seleção+documento; placeholders de marks por documento.
- **Limitação**: ações são atualizadas em pontos conhecidos (selection/page/status). Contrato ideal: sinais de mudança de histórico/documento.
- **Estado**: Implementado com integração pendente (notificações reativas completas).

### ToolbarButton / QSS
- **Componente UI**: `src/ui/components/ToolbarButton.h/.cpp`
- **Estado atual**: componente existe e compila; toolbar principal usa `QAction` padrão em `QToolBar` estilizado por QSS global. Substituição completa exige migração cuidadosa para preservar atalhos, objectNames e semântica QAction.
- **Contrato**: manter `QAction` como fonte de verdade; `ToolbarButton` pode ser adaptador visual quando necessário (painéis/diálogos), sem duplicar lógica.
- **Estado**: Implementado com integração pendente.

---

## Lacunas / Contratos Requeridos no Núcleo (para Orquestrador)

| ID | Lacuna | API/Contrato necessário | Arquivos candidatos |
|---|---|---|---|
| C-01 | Notificação de mutação de Document | Sinais/observer: layer/object/page added/removed/changed, modified changed | `src/document/document_model.h/.cpp` |
| C-02 | Modelo canônico para Layers/Objects | `QAbstractItemModel` ou adapter oficial read-only com índices estáveis | `src/document/*`, `src/ui/panels/*` |
| C-03 | Edição Inspector de marcas | UI chama `CutMarkManager::setParams`/`BearerBarManager::setParams` com validação; precisa contrato de campos editáveis/limites | `src/prepress/cut_mark.h`, `src/prepress/bearer_bar.h` |
| C-04 | Estado de histórico reativo | Sinal `undoStackChanged`/hook após push/undo/redo | `src/document/undo.h/.cpp`, `MainWindow` |
| C-05 | Habilitação por capacidade de ferramenta | Contrato de tool state/capabilities para toolbar/context menus | `src/ui/main_window.*`, `ArtPlusView/Scene` |
| C-06 | Recursos de ícones | Inventário de ícones reais (SVG/PNG) com licença/evidência; mapeamento QAction->ícone | `resources/`, `src/ui/styles` |

## Regras de Segurança

- UI não modifica diretamente estruturas internas de marks; usar managers.
- Toda mutação de documento deve marcar `modified` e passar por comando/fluxo apropriado.
- Desconectar/ignorar sinais ao trocar documento; usar ponteiros não-proprietários.
- Sem dados fictícios que simulem persistência real.

---

## Contratos da reconstrução ArtPro+ v24 (2026-11-24)

### UI-24-01 — Filtro de preview de separações
- **UI**: `SeparationsSection` (olho por separação) → `ArtPlusMainWindow::onSeparationVisibilityToggled`.
- **Implementação**: `ArtPlusScene::setHiddenSeparations(QSet<QString>)`; o scene
  omite objetos cujo fill/stroke usa a tinta oculta. Chaves `process-cyan`,
  `process-magenta`, `process-yellow`, `process-black` e `SPOT:<nome>`.
- **Limitação**: a ocultação é por objeto, não por parte de objeto (o motor não
  expõe separação por operador de pintura). Contrato ideal: árvore de pintura
  com separações resolvidas.

### UI-24-02 — Layers editáveis
- **UI**: `LayersSection` emite `addLayerRequested`, `removeLayerRequested`,
  `layerRenamed`, `layerVisibilityToggled`, `layerLockToggled`,
  `layerPrintableToggled`; MainWindow aplica no `Document`.
- **Limitação**: reordenar camadas e undo de criação/remoção de camada não têm
  comando no núcleo (C-02). Os botões correspondentes ficam desabilitados.

### UI-24-03 — Marcas dinâmicas
- **UI**: `MarksSection` lista `CutMarkManager::cutMarks()` e
  `BearerBarManager::bearerBars()`; adiciona marcas via managers e abre abas.
- **Limitação**: remoção (`minus`), carregar/salvar mark set e marcas de
  registro/dimensão/arquivo/posição não têm contrato/evidência → desabilitados.

### UI-24-04 — Perfil de documento e Quality Control
- **UI**: perfil lido de `Document::metadata()["DocumentProfile"]` (ou
  `OutputIntent`); TAC máximo calculado das cores CMYK do documento.
- **Limitação**: sem perfil no metadata a UI mostra `(none)`; o limite de TAC
  não é editável (contrato de QC necessário).

### UI-24-05 — Context bar
- **UI**: combo de caixa altera o overlay ativo (Media/Crop/Bleed/Trim/Art);
  combo de zoom aplica escala absoluta; Expand/Tags/Preview/Registration
  desabilitados por falta de contrato.
- **Contrato necessário**: modos de visualização (Normal/Outline), preview de
  separação e tags.

### UI-24-06 — Diálogos v24
- **Implementado:** Options (General persiste em QSettings; abas de engine
  read-only com nota), Page Boxes Setup (altera PageBoxes reais), Document Setup
  (distorção aplicada como TransformCommand), Print (QPrintDialog + render no
  QPrinter), About.
- **Pendente:** edição das abas Options ligadas ao motor (Keyboard shortcut
  registry, Automation Engine, Preflight, Normalized PDF, Extensis) e semântica
  exata de distorção do motor.

### UI-24-07 — Inspector de marcas
- **UI**: `MarkInspector` flutuante; campos Attach to (Media/Crop/Bleed/Trim/Art)
  e offset (mm + `fx` desabilitado). Alterações chamam
  `CutMarkManager::setParams`/`BearerBarManager::setParams` (undo).
- **Limitação**: `fx` (fórmula) exige contrato de expressão; largura/comprimento
  da marca não são expostos no inspector v24 capturado.

### UI-24-08 — Page Boxes / geometria do PDF
- **UI**: `PageBoxesSetupDialog` aplica `PageBoxes` e `ArtPlusScene` desenha a
  página a partir de `mediaBox` real.
- **Correção de base**: o parser PDF perdia números consecutivos ao testar
  referências `N G R`; isso truncava arrays (MediaBox, cores). Corrigido em
  `pdf_parser.h`; o exporter passou a gravar MediaBox com 4 casas decimais.
- **Efeito**: chip mostra `210,00 × 297,00 mm` como na v24 e o round-trip
  preserva a geometria.

### UI-24-09 — Impressão
- **UI**: File > Print abre `QPrintDialog` nativo e renderiza a página atual no
  `QPrinter`. Requer `Qt6::PrintSupport` (copiada no pós-build).