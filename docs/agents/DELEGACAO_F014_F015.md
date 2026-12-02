# Delegação para correção - F-014 e F-015

## Status Atual
- F-014: REPROVADO (precisa correções)
- F-015: APROVADO (precisa de documentação e testes)

## Problemas Identificados
1. main_window.cpp foi sobrescrito - precisa de recuperação
2. F-014 precisa:
   - Color Management menu items funcionais
   - Recolor dialog integrado
   - Status bar Color Management
3. F-015 precisa:
   - Action List menus no Prepress
   - Action List Editor panel
   - Integração Automation Engine

## Tarefas
1. [ ] Recuperar main_window.cpp original
2. [ ] Implementar setupColorManagement()
3. [ ] Adicionar m_statusColorInfo ao header
4. [ ] Implementar setupActionListIntegration()
5. [ ] Build e testar
6. [ ] Atualizar checkpoints com resultados

## Arquivos a Modificar
- src/ui/main_window.cpp (já modificado parcialmente)
- src/ui/main_window.h (precisa de m_actionsSection e m_statusColorInfo)
- docs/audit/F-015-audit.md (verificar resultados)
- src/ui/main_window.h (precisa de m_actionsSection e m_statusColorInfo)
- docs/audit/F-015-audit.md (verificar resultados)