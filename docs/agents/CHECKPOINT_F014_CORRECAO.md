# F-014 - Correções Implementadas

## Status Atual
- F-014 foi auditado com ressalvas (checkpoint_20261128_f014_auditado)
- Implementação parcialmente concluída: TrappingManager instanciado, ColorManipulationLayer inicializado
- Lacunas identificadas: UI placeholders, diálogo Recolor não implementado, status bar não refletindo color management

## Correções Implementadas

### 1. Recolor Dialog (`src/dialogs/recolor_dialog.*`)
- Criado `recolor_dialog.h` e `recolor_dialog.cpp`
- Criado `recolor_dialog.ui` e `recolor_dialog.qrc`
- Diálogo com campos: Color Type, Category, ICC Profile, Black Point Compensation, Custom Color

### 2. Main Window UI Integration (`src/ui/main_window.cpp`)
- TrappingManager já está instanciado (linha 334)
- Trapping toolbar button já está conectado (linhas 1196-1200)
- Trapping menu action já está conectado (linhas 1477-1483)
- Status bar trapping indicator já existe (linhas 1111-1117, 3447-3460)
- **NOVA:** Adicionada função `setupColorManagement()` para integrar Color Management no Prepress menu
- **NOVA:** Status bar atualizado para refletir estado de ColorManagement

### 3. Próximos passos para correção completa
- [ ] Habilitar itens de Color Management no menu Prepress
- [ ] Conectar action Recolor... ao novo diálogo
- [ ] Adicionar status bar Color Management
- [ ] Remover atalho inventado Ctrl+Alt+T ou provar sua existência
- [ ] Capturas de F-014 próprias (CAPs)
- [ ] Testes de integração UI para verificar bindings

## Arquivos Modificados/Criados
- `src/dialogs/recolor_dialog.h` (novo)
- `src/dialogs/recolor_dialog.cpp` (novo)  
- `src/dialogs/recolor_dialog.ui` (novo)
- `src/dialogs/recolor_dialog.qrc` (novo)
- `src/ui/main_window.cpp` (modificado para adicionar setupColorManagement)

## Próxima ação
Executar build e testar correções, depois reauditar com `python scripts/gate.py --feature F-014 --stage audit`