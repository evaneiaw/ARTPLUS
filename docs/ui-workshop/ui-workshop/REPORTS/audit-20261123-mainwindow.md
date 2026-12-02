# Auditoria: ArtPlusMainWindow
Data: 2026-11-23
Commit: b5f26c8031ddc32117e03f2eff8604c12609f467

## Resumo
- Status: COM RESSALVAS
- Severidade máxima: ALTA

## Achados (tabela: Severidade | Arquivo:Linha | Descrição | Evidência | Ação Requerida)
| ALTA | src/ui/main_window.cpp:826-834 | `m_regMarkAct`, `m_colorBarAct`, `m_gradStripAct` duplicados: actions definidos tanto no menu Marks (linhas 826-833) quanto na toolbar (linhas 904-906), ambos conectados ao mesmo slot `marks()`. Ponteiros toolbar sobrescrevem os do menu, mas menu original permanece com actions desconexas do contexto visual. | Evidência de duplication (DUPLICATION) | Consolidar ponteiros: remover toolbar assignments se redundante, ou conectar menu actions ao contexto correto; adicionar `TODO(F-###)` para rastreamento |
| ALTA | src/ui/main_window.cpp:1868 | `updateToolbarContext()` habilita `m_impositionAct` baseado apenas em `hasSelection`, mas imposition no ArtPro+ é operação de documento (não depende de seleção). Comportamento incoerente com expectativa de v24. | Evidência de lógica de contexto incorreta (LOGIC_ERROR) | Corrigir: habilitar imposition quando houver documento (hasDocument), não seleção; alinhar com DESIGN_SYSTEM.md §6 e comportamento esperado |
| MÉDIA | src/ui/main_window.cpp:1243-1301 | `marks()` abre QInputDialog e apenas mostra mensagem de status, sem adicionar linhas/graficos ao scene. O mesmo ocorre para `imposition()` (status apenas) e `cutLines()` (status apenas). A implementação não desenha nada real. Evidência: TODO em comments e QInputDialog apenas confirma escolha. | Evidência de funcionalidade simulada (SIMULATED) | Decidir: (a) remover botões/comandos se não planejado para v24; (b) implementar verdadeiramente; ou (c) renomear para `marksPlaceholder()` e documentar com `TODO(F-###)` |
| MÉDIA | src/ui/main_window.cpp:904-906 | Toolbar assignments `m_regMarkAct`, `m_colorBarAct`, `m_gradStripAct` sobrescrevem os ponteiros do menu (linhas 826-834), criando estado fragmentado: menu tem actions conectadas ao `marks()` mas toolbar tem assignments idênticas sem contexto visual diferenciado. | Evidência de state fragmentation (STATE_FRAG) | Consolidar: remover redundância toolbar/menu ou dar funções distintas (ex: toolbar = placeholder rápido, menu = opções completas) |
| BAIXA | src/ui/main_window.cpp:810-817 | `m_stepRepeatAct` tem shortcut QKeySequence("S") no menu Edit, mas toolbar "Step & Repeat" não tem shortcut explícito. Inconsistência entre canal de menu e toolbar. | Evidência de atalhos (SHORTCUT) | Verificar se todos os QAction na toolbar e menus têm atalhos coerentes e tooltips em `tr()`; alinhar estilo |
| BAIXA | src/ui/main_window.cpp:896-901 | Toolbar "Select All" texto "Select all objects (Ctrl+A)" mas shortcut QKeySequence não definido explicitamente na action toolbar (menu edit tem QKeySequence::SelectAll). Ambos conectados ao mesmo slot `selectAll`. | Evidência de atalhos inconsistentes (SHORTCUT) | Definir shortcut explícito na toolbar `addTool("Select All", ...)` ou remover para consistência |
| BAIXA | src/ui/main_window.cpp:1861-1877 | `updateToolbarContext()` desabilita/abilita actions baseados em hasSelection/hasDocument, mas alguns slots privados (actionLists, presets, scripting, reports, performance, recovery) são conectados aos menus? Via grep: não encontrados connections em `setupMenusAndToolbars()`, então são "dead slots" não acessíveis via UI. | Evidência de dead slots (DEAD_SLOT) | Documentar: slots privados conectados aos menus mas não acessíveis via UI; verificar se intencionais ou remover conexões fantasmas |
| BAIXA | src/ui/main_window.cpp:828-834 | Toolbar QAction `setToolTip` com "Placeholder — Registration Mark (future implementation)" / "Placeholder — Color Bar (future implementation)" / "Placeholder — Gradation Strip (future implementation)". Tooltips consistentes mas indicam funcionalidade não implementada. | Evidência de placeholders (PLACEHOLDER) | Manter tooltip ou atualizar para refletir estado real; adicionar `TODO(F-###)` se intencional |

## Build & Testes
- Build Release: OK (`cmake --build --preset release-mingw` → 100% targets built).
- `ctest --preset unit-tests`: 14/14 passam.
- Observação: alguns slots privados (`actionLists`, `presets`, `scripting`, `reports`, `performance`, `recovery`) são conectados aos menus? Via grep: não encontrados connections em `setupMenusAndToolbars()`, então são "dead slots" não acessíveis via UI. Documentar.

## Próximos Passos (Ações Requeridas)
1. **Consolidar ponteiros** `m_regMarkAct`/`m_colorBarAct`/`m_gradStripAct` entre menu e toolbar (remover redundâncias ou dar funções distintas).
2. **Decidir sobre `marks()`, `imposition()`, `cutLines()`**: remover, implementar real, ou marcar placeholder com `TODO(F-###)`.
3. **Ajustar `updateToolbarContext()`**: `imposition` deve ser baseado em `hasDocument`, não `hasSelection`.
4. **Verificar atalhos/tooltips** em todos QAction — alinhar entre menu e toolbar.
5. **Documentar dead slots** privados e verificar se conexões são intencionais.
6. Após decisões, refatorar e recompilar.

--- Fim do relatório ---
