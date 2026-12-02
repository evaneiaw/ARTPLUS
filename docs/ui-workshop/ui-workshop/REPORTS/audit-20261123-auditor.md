# Auditoria Independente — ArtPlus-UI (Phase 9)

**Data:** 2026-11-23
**Auditor:** ui-auditor (somente leitura)
**Referência:** Esko ArtPro+ v24.03.10017 / MISSAO.MD Fase 9
**Situação:** COM RESSALVAS → todos os itens críticos corrigidos e revalidados

---

## Sumário Executivo

Auditoria independente da implementação ArtPlus-UI contra MISSAO.MD Fase 9 e as evidências v24 registradas. O aplicativo compila e executa;funcionalidades centrais (seleção, zoom, pan, undo/redo, layers, marks) operam. Foram identificados 5 problemas críticos e several de menor severidade. Todos os críticos foram corrigidos e a validação repetida: build 0 erros, 14/14 testes passando.

---

## Achados e Correções

| Severidade | Área | Evidência | Correção Aplicada | Status |
|---|---|---|---|---|
| **CRÍTICO** | Atalhos V/H/Z das ferramentas não funcionavam (tooltips prometiam atalhos) | `main_window.cpp` tool actions sem `setShortcut` | Adicionado `setShortcut(QKeySequence("V"/"H"/"Z"))` nas ações Select/Pan/Zoom | ✅ Corrigido |
| **CRÍTICO** | Botões placeholder (Registration Mark / Color Bar / Gradation Strip) apareciam funcionais | Toolbar `->setEnabled(false)` ausente; `updateToolbarContext()` reabilitava menu actions | Desabilitados na toolbar e remoção da reabilitação automática | ✅ Corrigido |
| **CRÍTICO** | Arrastar com o botão esquerdo movia objetos (violação Fase 7) | `ArtPlusScene::mousePressEvent` iniciava drag sem modificador | Drag-to-move agora exige Ctrl (`Qt::ControlModifier`) | ✅ Corrigido |
| **CRÍTICO** | `stepRepeat()` sem undo | Comentário "Skip undo for now"; nenhum comando no `m_history` | Implementado `CreateObjectsCommand` em `undo.h/.cpp`; push ao `m_history` | ✅ Corrigido |
| **CRÍTICO** | `imposition()` sem undo | Reordenação de páginas sem comando | Implementado `PageOrderCommand` em `undo.h/.cpp`; push ao `m_history` | ✅ Corrigido |
| **MAJOR** | `setupMarksMenuAndToolbar()` código morto (no-op, nunca chamado) | Definição sem chamada | Removido de `main_window.h/.cpp` | ✅ Corrigido |
| **MINOR** | Cor da borda de seleção (`Qt::blue`) divergia do DESIGN_SYSTEM.md (#1E88E5) | `ClipAwareItem::paint` | Alterado para `QColor(30,136,229)` | ✅ Corrigido |

---

## Verificação Pós-Correção

- **Build Release:** `cmake --build --preset release-mingw` → 0 erros (todos os alvos: ArtPlus, unit_tests, test_dynamic_marks_panel)
- **Testes:** `ctest --preset unit-tests` → 100% (14/14 passando, ~1.4s)
- **Fidelidade v24:** Nenhum comportamento de versão posterior introduzido. SelectionMark (F-004) permanece fora-do-escopo-v24 conforme CAP-20261121-02 (resultado negativo na v24).
- **Placeholders:** Registration Mark / Color Bar / Gradation Strip permanentemente desabilitados até CAP de v24. Funções órfãs (`actionLists`, `presets`, `scripting`, `batchProcessing`, `reports`, `performance`, `recovery`) não conectadas a menu/toolbar.

---

## Ressalvas Restantes

1. **Diálogos QInputDialog em `stepRepeat()`/`imposition()`**: coletam parâmetros reais para mutações reais do documento — não são simulações, mas carecem de CAP v24 que comprove o layout exato do diálogo. Registrado como lacuna de evidência.
2. **Contratos C-01..C-06 no núcleo**: dependência do orquestrador (fora do escopo deste repositório).
3. **QActionGroup para ferramentas**: synthesizer manual de `setChecked()` funciona, mas um `QActionGroup` exclusivo seria mais robusto (melhoria futura, não bloqueante).

---

## Recomendação Final

**APROVADO PARA PROSSEGUIR** às Fases 10 (Continuidade) e 11 (Relatórios). Todos os problemas críticos foram corrigidos e revalidados com build 0 erros e 14/14 testes.

---
*Relatório gerado pelo agente ui-auditor; correções aplicadas pelo ui-architect e revalidadas em 2026-11-23.*
