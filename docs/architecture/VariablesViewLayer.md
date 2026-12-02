# VariablesViewLayer — subsistema de variáveis (F-018)

Módulo: `VariablesViewLayer.dll` (original) → `src/prepress/variables.h/.cpp` (ArtPlus, v1; módulo nomeado `Variables`, arquivos batizados pela funcionalidade — ver ADR-018).

Escopo desta visão: o subsistema de **variáveis** — 27 funções exportadas identificadas no binário VariablesViewLayer.dll via Ghidra 12.2, tratando expressões, gráficos, controles de interface e dados de variáveis. Implementação backend-only: sem painéis/menus/buttons na UI principal do ArtPlus (EXISTENCE-FIRST: CAP-20261129-01 NEGATIVO para UI de Variables/Variable Data na v24.03.10017). v1 expõe API C++/QtCore pura para consumo futuro por UI.

Documentos relacionados:

- Spec: `docs/features/F-018.md`
- ADR: `docs/decisions/ADR-018-variables.md`
- Evidência: `rag/evidence/F-018/` (`ghidra/`, `behavior/`, `manifest.json`)

---

## 1. Por que o módulo existe

O ArtPro+ possui um subsistema de variáveis (Gvv*) identificado staticamente em `VariablesViewLayer.dll`, com 27 funções exportadas que tratam expressões booleanas, gráficos, controles de interface (checkbox, linha de edição, seletor) e dados de variáveis. Essas funções formam o "backend" do sistema de variáveis/Variable Data, mas a interface de usuário (painéis, menus, dialogs) **não foi localizada** na versão v24.03.10017 após exploração exaustiva de menus Window/Object/Prepress/View, painéis laterais e árvore UIA completa (CAP-20261129-01).

Este módulo decide a primeira implementação (v1) do backend no ArtPlus, reusando padrões já aprovados em `ADR-001-cut-mark.md`, `ADR-002-bearer-bar.md` e `docs/architecture/DocumentMarks.md`. A UI futura (painel Variables, menus, Inspector) é decidida em fases posteriores (F-018a).

---

## 2. Responsabilidades

| Responsabilidade | Onde |
|---|---|
| Gerenciar ciclo de vida do subsistema de variáveis (Initialize/Finalize/Register) | `VariablesPlugin` / `VariablesManager` |
| Manipular nome de variável (GetVariableName, SetVariableName) | `VariablesPlugin::GetVariableName/SetVariableName` / `Variable` |
| Manipular valor da variável (GetValue, SetValue) | `VariablesPlugin::GetValue/SetValue` / `Variable` |
| Formatar valor para exibição (FormatForDisplay) | `VariablesPlugin::FormatForDisplay` |
| Atualizar exibição gráfica da variável (UpdateGraph) | `VariablesPlugin::UpdateGraph` |
| Atualizar gráfico mesmo quando salvamento é impossível (UpdateGraphIncludingSaveImpossible) | `VariablesPlugin::UpdateGraphIncludingSaveImpossible` |
| Verificar se variáveis estão habilitadas (VariablesAreEnabled) | `VariablesPlugin::VariablesAreEnabled` |
| Limpar erros do subsistema (CleanupErrors) | `VariablesPlugin::CleanupErrors` |
| Checkbox com variável (GvvCheckBoxWithVariable) | `VariablesPlugin::GvvCheckBoxWithVariable` |
| Seletor de variável (GvvVariableChooser) | `VariablesPlugin::GvvVariableChooser` |
| Linha de edição com variável (GvvLineEditWithVariable) | `VariablesPlugin::GvvLineEditWithVariable` |
| Checkbox multilinha com variável (GvvMultilinedCheckBoxWithVariable) | `VariablesPlugin::GvvMultilinedCheckBoxWithVariable` |
| Plugin do sistema de variáveis (GvvVariablePlugin) | `VariablesPlugin::GvvVariablePlugin` |
| Painel de resultado da variável (GvvVariableResultPane) | `VariablesPlugin::GvvVariableResultPane` |
| Painel de valor da variável (GvvVariableValuePane) | `VariablesPlugin::GvvVariableValuePane` |
| Habilitar/desabilitar cliente (GvvVariablesEnablerClient) | `VariablesPlugin::GvvVariablesEnablerClient` |
| Enabler do sistema (GvvVariablesEnabler) | `VariablesPlugin::GvvVariablesEnabler` |
| Mostrar janela de seleção de variáveis (ShowVariableSelectionWindow) | `VariablesPlugin::ShowVariableSelectionWindow` |
| Processar expressão a partir do nome da variável (GetExpressionFromVariableName) | `VariablesPlugin::GetExpressionFromVariableName` |
| Analisar expressão booleana (ParseExpression) | `VariablesPlugin::ParseExpression` |

### Limites — o que **não** entra aqui

- **UI de painel/menus/buttons**: `EXISTENCE-FIRST` — CAP-20261129-01 confirmou negativa. NÃO criar QWidget, QDialog, QMenu, QAction ou integração no `main_window`. O backend expõe API pura C++/QtCore.
- **Painel Variables/Variable Data no main_window**: fica para F-018a (spec §8 items 1–12).
- **Roundtrip PDF+ de variáveis**: escrita/leitura das chaves `DynamicObject_PDFPlusVariable` (`0x180...`). Fica para F-018a.
- **Validação de fórmula `fx`**: `0x18013D160` seletor 1, `0x18013ED6E`. Fica para F-018c.
- **Color management da variável**: `src/color` é proibido neste módulo (decisão isolada). Cor provisória cinza `TODO(F-018)`.
- **Atalhos de teclado**: nenhum identificado na v24.03.10017 (F-018 §3 item 3). Fica para F-018b.
- **Referência por objeto (`ObjectID`)**: não modelado em v1; entra em F-018b com `ReferenceKind::Mark`.
- **PageBox = 3 = TrimBox** para variáveis: modelo usa `PageBoxType::TrimBox` por inferência (`PageBox` índice 3 → `TrimBox`); se falso, muda só o default e o mapeamento em F-018a.
- **Registros `SizeReference`/`Direction`**: campos opacos em v1; predicado `VariablesParams::sizeReferenceCoherent` pode ser criado futuramente, análogo a F-003 R5.

---

## 3. Dependências

### Permitidas:

```
src/prepress/variables|marks|step_repeat|imposition|packaging
    ├─► src/document/document_model.h      (Document, Page, PageBoxes, PageBoxType,
    │                                    Layer, GroupObject, PathObject, Color, FillStroke)
    ├─► src/document/undo.h                (Command, UndoStack)
    ├─► src/prepress/marks.h               (MarksUtils::mmToPoints / pointsToMm)
    ├─► Qt 6.8.3 Core/Gui                  (QVector, QRectF, QString, QJsonObject, QColor)
    └─► Optional: src/pdf/                 (apenas para future roundtrip F-018a; direção pdf → prepress)

variables.* não inclui ui.*: as classes de backend são pura QtCore/QtGui, sem Widgets.
```

### Proibidas:

| Dependência | Por quê |
|---|---|
| `src/ui/**` | módulo não conhece janela, painel nem ação de menu (EXISTENCE-FIRST) |
| `src/color/****` | resolução de cor da variável não está decidida (TODO(F-018)) |
| `QtWidgets` neste módulo | Widgets ficam na UI futura; backend usa QtCore/Gui apenas |
| `src/pdf/**` dentro de `variables.*` | direção correta é `pdf → prepress` em F-018a, não inversa |
| `MarksEngine` como estado | nenhum estado de variável em `MarksEngine`; só conversão de unidade |
| Dependência circular `variables ↔ ui` | UI chama o motor; motor não conhece UI |

---

## 4. Fluxo de dados

```
[Backend call]                                    (ex.: Initialize/Finalize/Register
                     ou GetValue/SetValue/UpdateGraph)
         │
         ▼
VariablesPlugin::staticMethod() / VariablesManager::method()
         │
         ├─ valida pré-condições (doc carregado, página existente, variável existente)
         │
         ├─ se for GetValue/SetValue: consulta/atualiza m_variables[groupId]
         │
         ├─ se for UpdateGraph: resolve referenceBox, atualiza display gráfico
         │   │                     via GroupObject/PathObject pipeline normal
         │   │
         │   └─ se VariablesAreEnabled == false ⇒ retorna false; nada criado
         │
         ├─ se for FormatForDisplay: formata GvVariant → QString
         │
         ├─ se for CleanupErrors: zera estado de erro interno
         │
         └─ retorno para chamador (bool, QString, GvVariant, void)
                     ▼
UndoStack::push(VariableEditCommand)  se houver mutação (setParams, addVariable)
                     ▼
VariablesManager::saveToMetadata() → Document::setMetadata(...)
                     ▼
DocumentSerializer::toJson  → root["metadata"]["DocumentMarks"]["variables"]
```

### Exemplo: GetValue/SetValue flow

```
call: VariablesPlugin::GetValue("myVar")
      │
      ▼
VariablesManager::find("myVar") → ponteiro para Variable*
      │
      ├─ se found ⇒ return variable->value()  (GvVariant)
      │
      └─ se not found ⇒ return GvVariant()  (vazio/nulo)

call: VariablesPlugin::SetValue("myVar", GvVariant{double: 3.14})
      │
      ▼
VariablesManager::find("myVar") → ponteiro para Variable*
      │
      ├─ se found ⇒ variable->setValue(GvVariant{double: 3.14});
      │            │
      │            └─▼ UndoStack::push(VariableEditCommand)  UMA ação
      │
      └─ se not found ⇒ operation silently (variável nova não criada sem Register/Add)
```

### Exemplo: UpdateGraph flow

```
call: VariablesPlugin::UpdateGraph(referenceBox)
      │
      ▼
if (!VariablesAreEnabled()) return false;  // E9-like, sem mensagem

resolveReferenceBox(doc, page) → PageBox → QRectF(0,0,W,H)  // TrimBox por padrão

buildGeometry reference box → QVector<QLineF> segments  // topologia dependente de params

GroupObject("Var N") + N PathObject (linhas) inseridos no topo da camada de topo

UndoStack::push(VariableEditCommand)  UMA ação por criação/regeneração

return true;
```

---

## 5. Modelo de dados e persistência

### 5.1 Em memória

| Objeto | Tipo no documento | Papel |
|---|---|---|
| Variável | `Variable` (valor, vive em `VariablesManager::m_variables`) | nome, valor (GvVariant), estado (enabled/disabled), índice de exibição |
| Grupo de variáveis | `GroupObject` (`Var N`) + `PathObject`s | conteúdo visível, serializado pelo pipeline normal |
| Estado global | `VariablesManager` (por Document) | lista de variáveis, stack de undo, metadado |

Unidades: nome em `QString`; valor em `GvVariant` (contém `double`, `int`, `QString`); geometria em pontos de documento (mesma unidade de `PageBoxes`); conversão `mm ↔ pt` fica na borda de UI futura (mesmo fator de `MarksUtils::mmToPoints`).

### 5.2 `.artplus` v1

```json
"metadata": {
  "DocumentMarks": {
    "version": 1,
    "cutMarks": [ /* inalterado, ADR-001 D4 */ ],
    "bearerBars": [ /* inalterado, ADR-002 D4 */ ],
    "variables": [
      { "groupId": 99, "name": "Var 1", "displayIndex": 1,
        "enabled": true, "showNames": false, "value": { "double": 0.0 } }
    ]
  }
}
```

- A geometria já é persistida sem código novo (`GroupObject` + `PathObject`, incluindo `closed`, `document_serializer.cpp:166/223`).
- `format`/`version` do `.artplus` **não mudam**; `DocumentMarks.version` continua `1`: nenhum leitor ramifica por esse campo e o array novo é opcional. Bump só quando houver mudança incompatível de layout.
- Carga: `groupId` inexistente ⇒ registro descartado; chave `variables` ausente ⇒ documento carrega com zero variáveis; `kind` presente e diferente de `DynamicObject_PDFPlusVariable` ⇒ descartado (F-018a).

**Fica para F-018a — roundtrip PDF+ e UI painel** (spec §8 itens 1–12):

- Escrita das chaves `DynamicObject_PDFPlusVariable`, `Position`, `Reference`, `Expression`, `Value`, `Formula`.
- Parser `Position` e `Extends` (`0x180...` IDs).
- Revalidação contra v24.03.10017 (`regenerate`, parser).

---

## 6. Invariantes

1. Geometria é função pura de `(params, referenceBox)`; nenhum estado acumulado entre regenerações.
2. Toda edição do usuário gera **uma** entrada de undo (via `VariableEditCommand`).
3. Não existe variável sem grupo: `groupId == 0` significa "nunca aplicada" e não entra em metadados.
4. `PageBox = 3` corresponde a `TrimBox` por inferência (mesma razão de ADR-001 A1 / ADR-002 A1) — um único ponto de verdade por tipo.
5. `enabled`, `showNames` e `value` são carregados/persistidos e **não alteram a geometria v1**, porque o significado gráfico ainda não foi medido (equivale a `orientation`/`repetition` do Cut Mark).
6. Caixa/objeto de referência inválido não produz exceção nem objeto parcial: retorna vazio e `applyTo == 0` (spec E5/E7).
7. Tolerância de teste: comparação de coordenadas em pontos com `±0,03 pt` (≈ `0,01 mm`); topologia comparada exatamente.

---

## 7. Pontos de extensão

- **Novas funções do subsistema de variáveis** (irmãs no backend, spec §3–§8): cada nova função entra como `static` em `VariablesPlugin` ou método em `VariablesManager`, seguindo o contrato `get/set/format/graph/cleanup`. **Decisão vigente (ADR-018 D1):** backend expõe API pura; UI futura (`QWidget`/painel) fica para fases futuras. Gatilho para consolidar: a necessidade real de painel `Variables`; a consolidação extrai `src/prepress/variables_edit_command.h` e possíveis `Gvv*` duplos sob ADR própria, sem mudar a API backend.

- **Novos tipos de variável** (string, cor, image, DeviceN): adicionar variantes em `GvVariant` + `VariablesParams`; nunca em `MarksEngine`.

- **Import/export PDF+**: adaptador em `src/pdf` que converte dicionário ↔ `VariablesParams`, com as validações E1–E3 no lado do importador (F-018a).

---

## 8. Comportamento em falha

| Situação | Resultado |
|---|---|
| Sem documento carregado | `VariablesPlugin::*` ⇒ operação silenciosa; `VariablesManager::*` ⇒ retorna false/valor vazio |
| Sem página corrente | `UpdateGraph` ⇒ retorna `false`; `addVariable` ⇒ retorna `nullptr`; nada criado, nenhuma mensagem inventada (E9-like) |
| Variável inexistente | `GetValue` ⇒ `GvVariant()` (vazio); `SetValue` ⇒ operação silenciosa; `Find` ⇒ retorna `nullptr` |
| `VariablesAreEnabled() == false` | `UpdateGraph` ⇒ retorna `false`; `UpdateGraphIncludingSaveImpossible` ⇒ ainda assim atualiza (ignora flag) |
| `GetVariableName` em documento sem camada de variáveis | ⇒ `QString()` (vazio/nulo); chamadores devem validar antes de usar em UI |
| `CleanupErrors` múltiplas chamadas | ⇒ estado permanece limpo; idempotente |
| `setParams` com groupId desconhecido | ⇒ `false` (estado anterior preservado) |
| `loadFromMetadata` sem a chave `variables` | ⇒ `true` com zero variáveis; documento carrega normalmente |

---

## 9. Aberto neste módulo

- Geometria exata do gráfico da variária (topologia de `UpdateGraph`, relação com `Repetition`/`Orientation`) — spec F-018 §8 itens 1–3; bloqueia paridade visual, não a arquitetura.
- `PageBox = 3 = TrimBox` — inferência para as variáveis; confirmar no Inspector (F-018 §8 item 4, similar a F-001/F-003).
- Cor/registro das variáveis (F-018 §8 item 5, similar a F-001 §8 item 9, F-003 §8 item 5) e uso de `ApplyPDFPlusColor`. `TODO(F-018)`; `src/color` é proibido aqui.
- Painel `Variables`/barra `Dynamic Variables` (F-018 §3, similar a F-001 §3, F-003 §3): sem ele, R1 de F-018 não fecha pela UI, e a ordem de exibição entre tipos segue indefinida.
- Roundtrip PDF+ (F-018a), legado (F-018b), fórmula (F-018c).
- Verificação de atalhos de teclado (F-018 §3 item 3): nenhum atalho identificado.
- Efeito de variáveis no PDF exportado (F-018 §8 item 4): não foi observado na v24.03.10017.
- Ordem de implementação das 27 funções: as funções identificadas têm dependências implícitas (chamações cruzadas via xrefs); a ordem de implementação no ArtPlus deve respeitar o grafo de chamadas para evitar ligações quebradas. Questão 5 de `docs/features/F-018.md` "Em aberto".

---

## 10. Mapeamento binário → ArtPlus (resumo)

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| 0x1800065a0 | `VariablesPlugin::GetExpressionFromVariableName(varName, mode)` | processa expressão a partir do nome da variável |
| 0x1800070d0 | `VariablesPlugin::ParseExpression(expr, outFlags)` | analisa expressão booleana |
| 0x1800082d0 | `VariablesPlugin::UpdateGraph(referenceBox)` | atualiza exibição gráfica da variável |
| 0x1800085a0 | `VariablesPlugin::UpdateGraphIncludingSaveImpossible(referenceBox)` | atualiza gráfico com save impossível |
| 0x18000ce00 | `VariablesPlugin::GvvCheckBoxWithVariable(varName, mode)` | checkbox com variável |
| 0x18000cf20 | `VariablesPlugin::GvvVariableChooser(varName, mode)` | seletor de variável |
| 0x18000cf40 | `VariablesPlugin::GvvVariablesEnablerClient(varName, mode)` | cliente enable/disable |
| 0x18000d1a0 | `ChangeVariableClicked(varName)` | acionado quando variável é clicada |
| 0x18000d710 | `VariablesPlugin::GetVariableName(varName)` | recupera nome da variável |
| 0x18000da40 | `VariablesPlugin::SetVariableName(varName, newName)` | define nome da variável |
| 0x18000dd20 | `VariablesPlugin::VariablesAreEnabled()` | verifica se variáveis estão habilitadas |
| 0x1800121e0 | `VariablesPlugin::GvvLineEditWithVariable(varName, mode)` | linha de edição com variável |
| 0x180012ab0 | `VariablesPlugin::GvvMultilinedCheckBoxWithVariable(varName, mode)` | checkbox multilinha com variável |
| 0x180031c20 | `VariablesPlugin::ShowVariableSelectionWindow(filter, mode)` | janela de seleção de variáveis |
| 0x1800374e0 | `VariablesPlugin::GvvVariablePlugin(mode)` | plugin do subsistema de variáveis |
| 0x180038340 | `VariablesPlugin::GvvVariableResultPane(varName, mode)` | painel de resultado da variável |
| 0x1800387a0 | `VariablesPlugin::CleanupErrors()` | limpeza de erros do subsistema |
| 0x1800395a0 | `VariablesPlugin::FormatForDisplay(value)` | formatação para exibição |
| 0x180039f50 | `VariablesPlugin::GetValue(varName)` | recuperação de valor da variável |
| 0x18003a590 | `VariablesPlugin::SetValue(varName, val)` | definição de valor da variável |
| 0x18003abe0 | `VariablesPlugin::UpdateErrorState()` | atualização de estado de erro |
| 0x180049360 | `VariablesPlugin::GvvVariableValuePane(varName, mode)` | painel de valor da variável |
| 0x18004a280 | `VariablesPlugin::GvvVariablesEnabler(mode)` | enabler do subsistema de variáveis |
| 0x18004bca0 | `VariablesPlugin::Finalize()` | finalização do módulo VariablesViewLayer |
| 0x18004bd20 | `VariablesPlugin::Initialize()` | inicialização do módulo VariablesViewLayer |
| 0x18004c340 | `VariablesPlugin::SetShowVariableNames(show)` | controle de exibição de nomes |
| 0x18004c2a0 | `VariablesPlugin::Register()` | registro do subsistema de variáveis |

---

## 11. Referências

- `docs/features/F-018.md` — spec F-018
- `docs/decisions/ADR-018-variables.md` — esta ADR
- `docs/architecture/DocumentMarks.md` — módulo marks, padrões reutilizados
- `rag/evidence/F-018/manifest.json` — SHA-256, 27 IDs estáticas, 1 ID comportamental
- `rag/evidence/F-018/behavior/CAP-20261129-01.md` — comportamento: UI negativa
- `rag/evidence/F-018/ghidra/` — 27 arquivos `.md` com evidência estática por função
- `src/prepress/marks.h/.cpp` — `MarksUtils::mmToPoints` / `pointsToMm`, padrão de conversão de unidade
- `src/document/document_model.h` — `Document`, `Page`, `PageBoxes`, `PageBoxType`, `Layer`, `GroupObject`
- `src/document/undo.h` — `Command`, `UndoStack`
- `Qt 6.8.3 Core/Gui` — `QVector`, `QRectF`, `QString`, `QJsonObject`, `QColor`