# Delegação para correção - F-014

## Tarefa
Corrigir feature F-014 (REPROVADO) - Trim Marks & UI Integration

## Status dos Correções
As correções iniciais já foram implementadas:
- [x] Criado recolor_dialog.h/cpp/ui/qrc
- [x] Adicionado setupColorManagement() em main_window.cpp

## Tarefas Restantes
1. Build do projeto
2. Testar funcionalidade Recolor dialog
3. Habilitar itens de Color Management no menu Prepress
4. Conectar action Recolor... ao novo diálogo
5. Adicionar status bar Color Management
6. Remover/analisar atalho inventado Ctrl+Alt+T
7. Gerar novas CAPs de comportamento
8. Executar reauditoria com gate.py --stage audit

## Arquivos a Modificar
- src/ui/main_window.cpp (já modificado parcialmente)
- CMakeLists.txt (verificar se recolor_dialog está incluído)
- docs/audit/F-014-audit.md (atualizar com resultados)

## Comando para iniciar
`python scripts/fix_f014.py`