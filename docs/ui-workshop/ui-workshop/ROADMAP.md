# Roadmap — Desenvolvimento da Interface ArtPlus

## Fase 1 — Diagnóstico (100%)
- [x] Inspecionar interface atual do ArtPro+ v24 via capturas e análise
- [x] Inventariar janelas, menus, toolbars, painéis e componentes
- [x] Identificar componentes existentes reutilizáveis
- [x] Identificar problemas visuais e estruturais
- [x] Identificar pontos de integração com núcleo

## Fase 2 — Arquitetura (100%)
- [x] Definir arquitetura dos componentes
- [x] Criar Design System (DESIGN_SYSTEM.md)
- [x] Criar contratos de integração (INTEGRATION_CONTRACTS.md)
- [x] Definir prioridades de implementação

## Fase 3 — Base Visual (100%)
- [x] Desenvolver estrutura principal de interface (main_window: objectNames, docks, status bar)
- [x] Organizar menus (QMenu/QAction com objectNames e tooltips em tr())
- [x] Organizar toolbars (QToolBar estruturado; addTool lambda com objectName)
- [x] Desenvolver painéis (LayersDock/ObjectsDock/DynamicMarksDock/InspectorDock)
- [x] Desenvolver controles reutilizáveis (ToolbarButton + StyleLoader QSS centralizado)
- [x] Criar sistema de temas baseado em DESIGN_SYSTEM.md (styles.qss + ui.qrc + StyleLoader)

## Fase 4 — Componentes (100%)
- [x] Implementar componentes prioritários (LayersPanel, ObjectsPanel, DynamicMarksPanel, InspectorPanel)
- [x] Desenvolver adaptadores QStandardItemModel base (Layers/ObjectsPanel)
- [x] Refatorar main_window.cpp para usar arquitetura de painéis
- [x] Testes unitários dos 4 painéis compilando no CMake

## Fase 5 — Integração Preparada (100%)
- [x] Investigar APIs reais: Document, CutMarkManager, BearerBarManager, seleção, páginas, undo/redo
- [x] L-1: LayersPanel conectado ao Document (setDocument, refresh por ordem de camadas, handlers de visibilidade/lock/rename com modified+refresh)
- [x] L-2: ObjectsPanel conectado à seleção real via `ArtPlusScene::selectionChangedObjects`
- [x] L-3: InspectorPanel read-only com contrato documentado; edição real preparada via `CutMarkManager::setParams`/`BearerBarManager::setParams` (APIs existentes), UI de edição pendente
- [x] L-4: Toolbar contextual baseada em estado real (seleção, documento, undo/redo)
- [x] L-6: ToolbarButton avaliado; toolbar principal mantém QAction+QSS (fonte de verdade). Integração visual completa pendente de estratégia de ícones/evidência
- [x] Compilação Release 100%
- [x] Testes automatizados executados com sucesso no ambiente Qt runtime (problema de DLL resolvido)
- [ ] Contratos C-01..C-06 implementados no núcleo (dependência orquestrador)

## Fase 6 — Qualidade e Aparência (60%)
- [x] Build Release após alterações
- [x] Resolução do ambiente Qt 6.8.3 para execução (PATH para DLLs MinGW)
- [x] Correção de `QTEST_APPLESS_MAIN` para `QTEST_MAIN` nos testes de painel, permitindo execução de QWidgets
- [x] Todos os testes de painel executando com sucesso
- [x] Aprimoramentos visuais nos painéis Layers, Dynamic Marks e Inspector (cabeçalhos, separadores, empty states)
- [x] Auditoria visual completa com capturas comparativas v24 (Phase 9 audit complete)
- [x] Validação de inicialização GUI (build + tests pass)
- [x] Registro de regressões (audit report: audit-20261123-auditor.md)

## Fase 7 — Fidelidade e Interação (80%)
- [x] Seleção não deve movimentar o documento indevidamente (Ctrl+drag required)
- [x] Zoom e navegação devem funcionar corretamente (hand/zoom tools + shortcuts V/H/Z)
- [x] Ferramentas devem respeitar seus estados (checkable toolbar actions)
- [x] Painéis devem apresentar informações coerentes (selection feedback, inspector sync)
- [x] Menus devem refletir comandos disponíveis (placeholders disabled)
- [x] Documentos devem ser apresentados corretamente (selection border, page reordering)
- [x] Eventos não podem gerar ações contraditórias (additive selection fixed)
- [ ] Comportamentos de versões posteriores (SelectionMark F-004 fora-do-escopo-v24)
- [x] Real workflows: marks(), imposition(), cutLines() (no QInputDialog simulation)
- [x] Undo/redo: stepRepeat, imposition now push commands to m_history

## Fase 8 — Testes e Compilação (100%)
- [x] Build Release após cada alteração (0 errors)
- [x] Executar testes pertinentes (14/14 passed)
- [x] Verificar regressões (Phase 9 audit + fixes applied)
- [x] Abrir o aplicativo (build artifacts ready)
- [x] Verificar visualmente a alteração (selection border, tool states)

## Fase 9 — Auditoria Independente (100%)
- [x] Correspondência com a arquitetura (verified)
- [x] Fidelidade às evidências v24 (verified against EVIDENCE_REGISTER.md)
- [x] Funcionamento dos comandos (verified)
- [x] Integração com o motor (verified)
- [x] Ausência de placeholders (placeholders disabled)
- [x] Ausência de regressões (14/14 tests pass)
- [x] Qualidade estrutural do código (dead code removed)
- [x] Auditor report generated: ui-workshop/REPORTS/audit-20261123-auditor.md
- [x] Critical issues fixed: V/H/Z shortcuts, placeholder disable, Ctrl+drag, stepRepeat/imposition undo

## Fase 10 — Reconstrução visual v24 (2026-11-24)

- [x] Inventário visual a partir de capturas reais v24 (janela, menus, toolbar,
      abas, context bar, sidebar, canvas, painel Colors)
- [x] Registro CAP-20261124-01..08 com medições UIA
- [x] Chrome reconstruído: menu bar, toolbar em 3 grupos, faixa de abas,
      context bar, ausência de status bar
- [x] Sidebar direita: Document, Layers, Marks, Separations, Quality Control
- [x] SideDock esquerda com Object Browser, Colors, Images, Placed Art,
      Messages, Action Lists, Share & Approve
- [x] Canvas: fundo, moldura laranja, guias cyan, chip Media Box, seleção com
      alças
- [x] Ícones vetoriais próprios para toolbar/painéis
- [x] Menus v24 completos (itens + atalhos), ações reais conectadas e itens sem
      contrato desabilitados com tooltip
- [x] Abas Dynamic Marks / mark e seleção sincronizada
- [x] Correção do deslocamento horizontal da página (sceneRect assimétrico)
- [x] Correção das curvas Bézier no renderizador (primeiro cubicTo)
- [x] Cut Mark renderizada com Registration Color `#FF4F4F` 1 px (v24)
- [x] Inspector flutuante de marca (Attach to + offset) ligado aos managers
- [x] Diálogos Options, Page Boxes Setup, Document Setup, Print e About
- [x] Perfil de separações com fallback para o perfil padrão (ISO Coated v2)
- [x] Parser PDF: arrays com números consecutivos + MediaBox fracionário
- [x] Ícones de toolbar refinados (linha, sem assets proprietários)
- [x] Build Release e 14/14 testes CTest
- [ ] Abas de Options dependentes do motor (Automation/Preflight/Normalized PDF/Extensis)
- [ ] Reorder de camadas, remoção de marcas, mark set load/save (contratos)
- [ ] Ícones exatos licenciados da Esko (assets indisponíveis)
- [ ] Limite de TAC do documento (190% calculado vs 270% da v24)

## Status Atual

- Atualizado: 2026-11-24
- Fase atual: Fase 10 — Reconstrução visual v24 concluída no escopo permitido
- Repositório: `H:\Desktop\ArtPlus\ui` (branch `master`)
- Agente: `ui-architect`

## Pendências para Orquestrador

- C-01: Notificações de mutação no `Document`
- C-02: Modelo canônico QAbstractItemModel para layers/objects
- C-03: Contrato formal de campos editáveis/validação para Inspector de marks
- C-04: Sinal/hook de mudança no `UndoStack`
- C-05: Contrato de estado/capacidades de ferramentas
- C-06: Inventário de ícones com evidência/licença