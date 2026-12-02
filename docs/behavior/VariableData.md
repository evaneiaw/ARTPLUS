## Variable Data
- Versão: 24.03.10017
- Caminho na UI: `File > Convert To Variable Data Template...` → diálogo `Select Variable Data Database File` (`Tipo: CSV files (*.csv)`) → modo `(Variable Data Template)` com aba/painel `Variable Data`
- Entrada: `tools/reference_capture/F-016/input/test_text.pdf` (cópia de `tests/fixtures/test_text.pdf`) + `tools/reference_capture/F-016/input/database.csv` (`Name,Price,Code`; 3 registros)
- Passos:
  1. `ctrl+o` → `Open File` → caminho da cópia → `Enter` (título `test_text.pdf @ 97,52%`, sem `*`)
  2. `File` → menu transcrito; item `Convert To Variable Data Template...` habilitado
  3. clique no item → diálogo `Select Variable Data Database File`: `Name:` vazio, `Tipo:` `CSV files (*.csv)`, botões `Select` / `Cancelar`, lista com "Nenhum item corresponde à pesquisa."
  4. `Name` = `...\input\database.csv` → `Select` → título `test_text.pdf @ 97,52% (Variable Data Template)*`, aba `Variable Data` na barra (x=260), painéis `Variable Data`, `Variable Data Objects`, `Variable Data Messages`
  5. `Object` e `Object > Text`: nenhum item de Variable Data
  6. clique direito no canvas: menu radial de ferramentas (cursor "Crosshair"), não menu de contexto textual
  7. `Export...` com 0 objetos variáveis: sem diálogo e sem mensagem
  8. `ctrl+a` (3 objetos selecionados) + cliques no `+`/`▾` de `Variable Data Objects`: painel permanece vazio
  9. `ctrl+w` → "Do you want to save the changes to "test_text.pdf"? If you don't save, your changes will be lost." → `Don't Save` (documento não salvo)
- Campos do diálogo:
  - `Select Variable Data Database File`: `Name:` texto, default vazio, caminho; `Tipo:` combo, default `CSV files (*.csv)`; `Select` / `Cancelar`
  - Painel `Variable Data`: `Database:` combo (valor `database.csv`); `Record:` spin `1` + `of` + total `3` + 4 botões de navegação; `Preflight`; `Export...`; lista de campos TreeItem nome/valor com CheckBox por linha (`Name`=`Widget A`, `Price`=`10.50`, `Code`=`WA-001`, checkboxes desmarcados)
  - Painéis `Variable Data Objects` e `Variable Data Messages`: listas vazias; rodapé de `Variable Data Objects` com glifos `+`/`▾`
- Saída observada: nenhum arquivo gravado (`Don't Save`); estado do modo template visível nos painéis e no título; nenhum objeto vinculado
- Erros e limites: `Export...` inerte sem objetos; `+` de `Variable Data Objects` sem efeito observado; menus `Edit`/`Select`/`Prepress`/`View`/`Window` no modo Variable Data não transcritos nesta sessão (limite de passos). Vinculação objeto↔campo = lacuna declarada.
- Capturas: `rag/evidence/F-016/behavior/shots/CAP-20261201-03-shot-01-initial-state.png` … `-09-close-without-save-prompt.png` (espelho em `tools/reference_capture/F-016/shots/`)

### Variable Data — segunda captura (vinculação e exportação)

- Versão: 24.03.10017 — captura `CAP-20261201-04` (a seção anterior é `CAP-20261201-03`; o que está lá continua válido)
- Caminho na UI descoberto: `Prepress > Variable Data >` (submenu) e `Object > Convert to Placeholder...`
- Entrada: `tools/reference_capture/F-016/input/test_text.pdf` + `database.csv` (`Name,Price,Code`, 3 registros), mm, zoom `97,52%`
- Passos:
  1. `ctrl+o` → caminho da cópia → `Enter` → `test_text.pdf @ 97,52%` (sem `*`)
  2. `File > Convert To Variable Data Template...` → `Select Variable Data Database File` → `Name` = `database.csv` + `Enter` (o `Enter` é aceito; não é obrigatório clicar `Select`) → modo `(Variable Data Template)*`
  3. painéis: `Database: database.csv` (+ checkbox à direita), `Record: 1 of 3` + `|<`/`<`/`>`/`>|`, `Preflight` habilitado, **`Export...` cinza (desabilitado)** com `Variable Data Objects` vazio
  4. seleciono o título de texto → `Object` → `Convert to Placeholder...` **habilitado**; sem seleção, o mesmo item fica cinza
  5. diálogo `Convert to Placeholder`: `Placeholder Name:` = combo editável, default `StationNumber`, lista `StationNumber`/`TrimmableFlap`/`BleedingFlap`, `OK`/`Cancel` → `OK` → texto some, fica retângulo vazio, objeto renomeado para `StationNumber`; `Variable Data Objects` continua vazio
  6. digito nome livre `Name` em outra conversão → objeto `Name`, também vazio; `Record` 2 of 3 (`Widget B`) não preenche: nome igual à coluna **não** vincula
  7. `mouse_drag` da linha de campo `Name` para o placeholder: nenhum efeito
  8. checkbox à direita da linha de campo → flyout `Problems to Detect` (`Duplicate values`, `Consecutive duplicate values`, ambos desmarcados, fecha com `Esc`)
  9. **`Prepress > Variable Data >`**: `Convert to Variable Data Template...` (cinza no modo template), `Convert to Variable Data Text Object`, `Convert to Variable Data Barcode`, `Convert to Variable Data Image`, `Convert to Variable Data Placed Art`, `Preflight`, `Export...` — **é a rota de vinculação objeto→Variable Data**
  10. `Object Browser` (menu de contexto: `Lock`/`Unlock`/`Show`/`Hide`/`Rename`) e canvas (menu radial) não têm item de Variable Data
  11. `ctrl+w` → "Do you want to save the changes to "test_text.pdf"? If you don't save, your changes will be lost." → `Don't Save` (documento não salvo)
- Menus no modo Variable Data: `Edit` (`Undo Convert to Placeholder` Ctrl+Z, `Redo`, `Cut`/`Copy`/`Paste`/`Paste in Front` Ctrl+F/`Paste in Back` Ctrl+Shift+F/`Paste with Layer Structure` Ctrl+Shift+V/`Paste and Match Style` Ctrl+Alt+Shift+V, `Delete` Backspace, `Options...` Ctrl+K); `Select` (`Select All` Ctrl+A, `Deselect All` Ctrl+Shift+A, `Select Inverse` Ctrl+Alt+A, `Select Next/Previous Object` Ctrl+Tab/Ctrl+Shift+Tab, `Select...` Ctrl+U, `Select Same Fill/Stroke Color`, `✓ Select by Paths (Outline Mode)`) — sem item de VD; `View` (`Zoom`, `Rotate View`, `Hide Page Boxes` Ctrl+B, `Hide Crosshair` Ctrl+R, `Switch to Outline` Ctrl+Y, `Color Managed Preview` Ctrl+Alt+Y, `Open Next/Previous Inspector` Ctrl+I/Ctrl+Shift+I, `Go To`) — **sem toggle `Variable Data`** (o toggle é o CheckBox `Variable Data` da barra, x=260); `Window` (`Synchronize Views` Ctrl+Alt+1, `My Workspace Activity` cinza, `Arrange >`, `✓ test_text.pdf *`)
- Saída observada: nenhum arquivo gravado (`Don't Save`); `Variable Data Objects` vazio, `Export...` cinza, `Variable Data Messages` vazio durante toda a sessão
- Erros e limites: clique via UIA em `Convert to Variable Data Text Object` falhou (`No element matching ... found in 'ArtPro+'`) e o submenu fechou sem converter — efeito da conversão, preenchimento por registro e diálogo de `Export...` seguem **não medidos** (lacuna, não negativo)
- Capturas: `rag/evidence/F-016/behavior/shots/CAP-20261201-04-shot-01-…png` … `-09-close-dont-save-prompt.png` (espelho em `tools/reference_capture/F-016/shots/`)

### CAP-20261201-05 — conversão e export

- Versão: 24.03.10017 — captura `CAP-20261201-05` (a anterior é `CAP-20261201-04`; o que está lá continua válido)
- Caminho na UI: `Prepress > Variable Data > Convert to Variable Data Text Object`; painel `Variable Data > Export...`
- Entrada: `tools/reference_capture/F-016/input/test_text.pdf` + `database.csv` (`Name,Price,Code`, 3 registros), mm, zoom `97,52%`
- Passos:
  1. `ctrl+o` → caminho da cópia → `Enter` → `test_text.pdf @ 97,52%` (sem `*`)
  2. `File > Convert To Variable Data Template...` (145,327) → `Select Variable Data Database File` → `database.csv` + `Enter` → título `(Variable Data Template)*`, painéis `Variable Data` / `Variable Data Objects` / `Variable Data Messages`
  3. antes da conversão: `Export...` **cinza (desabilitado)** com `Variable Data Objects` vazio
  4. clico no título "ArtPlus Text Test" (844,246) → `<Text Box>`, `Enfocus Sans Bold | 24,00 pt`, `71,32 × 10,16 mm`
  5. `Prepress` (198,32) → `Variable Data` (317,482) → submenu: **só `Convert to Variable Data Text Object` e `Preflight` em preto**; `Convert to Variable Data Template...`, `…Barcode`, `…Image`, `…Placed Art` e `Export...` **cinza** (contraste com CAP-04, que viu todos habilitados — depende da seleção)
  6. clique por coordenada em `Convert to Variable Data Text Object` (585,513) → **conversão executada, sem diálogo**:
     - `Variable Data Objects` ganha a linha `Variable Data Text Object 1` (checkbox + miniatura do texto)
     - `Variable Data Messages` ganha `Static Objects Above Variable Data Obj…` (ícone de aviso, texto truncado)
     - barra de propriedades: badge `Variable Data Text Object 1`, `No Stroke`, `Normal | 100%`, combo de conteúdo `ArtPlus Text Test`, `Checks`, `Enfocus Sans Bold | 24,00 pt`, `Trim Box`, `Expand`, `No Tags`, `None`
     - `Export...` passa de **cinza para preto (habilitado)**
  7. canvas **inalterado**: continua `ArtPlus Text Test` vermelho, sem placeholder
  8. `Edit` → `Undo Create Variable Data Text Object` (`Ctrl+Z`), `Redo` cinza
  9. `Record` 1→2→3 pelo botão `>` (204,168): campos mudam (`Widget B/12.00/WB-002`, `Widget C/9.75/WC-003`); canvas e `Variable Data Objects` **não mudam**
  10. `Export...` (177,208) → diálogo `Export` (678×406 em 613,313): lista `Export to PDF`, `Export to Gravure TIFF`, `Export to 3D` (cinza), `Export Structural Design` (cinza), **`Export Variable Data`** (selecionado), `Export to JDF Layout`, `Export to CIP3`; `Export Format:` = `Expand Variable Data` (opções `Expand Variable Data` / `Expand Variable Data and Step & Repeat`); botões `Export PDF...` / `Cancel` → `Cancel` (1236,689)
  11. `ctrl+w` → "Do you want to save the changes to "test_text.pdf"?" → `Don't Save` (1017,551) → documento não salvo
- Saída observada: nenhum arquivo gravado (`output/` vazio); export não executado
- Erros e limites: `Variable Data Messages` não foi provocado (mensagem só a espontânea da conversão, texto truncado); `Export PDF...` não foi acionado (formato/destino não medidos); vínculo campo↔objeto continua **não observado** (texto literal preservado e canvas igual em 1/2/3); `get_elements` não expõe elementos do diálogo `Export` (coordenadas só por zoom)
- Capturas: `rag/evidence/F-016/behavior/shots/CAP-20261201-05-shot-01-initial-state.png` … `-18-after-dont-save.png` (espelho em `tools/reference_capture/F-016/shots/`)
