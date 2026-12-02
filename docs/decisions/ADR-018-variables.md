# ADR-018 — Variáveis (F-018)

## Contexto

A spec `docs/features/F-018.md` (status `tested`, confiança `baixa`, versao_ref 24.03.10017) descreve o subsistema de variáveis (Gvv*) do ArtPro+ v24.03.10017: 27 funções exportadas identificadas no módulo VariablesViewLayer.dll via Ghidra 12.2, tratando expressões, gráficos, controles de interface e dados de variáveis. A evidência comportamental `CAP-20261129-01` foi declarada **inválida** no laudo `docs/audit/F-018-audit-20261201-r1.md` (capturas de terceiros) e substituída por `CAP-20261201-06`, **aceito** no laudo `docs/audit/F-018-audit-20261201-r2.md`: **12 capturas reais** da janela do ArtPro+ v24.03.10017 (`shot-01`…`shot-12`, título/menus do app visíveis) cuja conclusão é que **não há UI de `Variables` (`Gvv*`, `VariablesViewLayer.dll`) nos caminhos varridos**; o que a v24 expõe com nome próximo é `Variable Data`, que pertence a **F-016** e não conta para F-018.

Esta ADR decide onde o **backend** das 27 funções vive e qual é o contrato-alvo, sem criar painéis/menus/buttons na UI principal do ArtPlus (EXISTENCE-FIRST: `CAP-20261201-06` não encontrou UI de `Variables`/`Gvv*` nos caminhos varridos da v24.03.10017; `Variable Data` é F-016). Ela **não** declara as 27 funções implementadas: a v1 entrega um backend parcial (ver D1, D3, D4, D6 e a tabela de estado em Consequências), com persistência e undo explicitamente fora de escopo. O laudo `docs/audit/F-018-audit-20261201-r1.md` (itens 6–14) é a fonte das correções abaixo.

## Evidência estática que sustenta esta ADR

| Evidência | O que fixa |
|---|---|
| `GHIDRA-VariablesViewLayer-0x1800065a0` | GetExpressionFromVariableName; subsistema de variáveis |
| `GHIDRA-VariablesViewLayer-0x1800070d0` | ParseExpression; análise de expressão booleana |
| `GHIDRA-VariablesViewLayer-0x1800082d0` | UpdateGraph; atualização gráfica de variável |
| `GHIDRA-VariablesViewLayer-0x1800085a0` | UpdateGraphIncludingSaveImpossible; gráfico com save impossível |
| `GHIDRA-VariablesViewLayer-0x18000ce00` | GvvCheckBoxWithVariable; checkbox com variável |
| `GHIDRA-VariablesViewLayer-0x18000cf20` | GvvVariableChooser; seletor de variável |
| `GHIDRA-VariablesViewLayer-0x18000cf40` | GvvVariablesEnablerClient; cliente enable/disable |
| `GHIDRA-VariablesViewLayer-0x18000d1a0` | ChangeVariableClicked; clique em variável |
| `GHIDRA-VariablesViewLayer-0x18000d710` | GetVariableName; recupera nome da variável |
| `GHIDRA-VariablesViewLayer-0x18000da40` | SetVariableName; define nome da variável |
| `GHIDRA-VariablesViewLayer-0x18000dd20` | VariablesAreEnabled; verifica se variáveis estão habilitadas |
| `GHIDRA-VariablesViewLayer-0x1800121e0` | GvvLineEditWithVariable; linha de edição com variável |
| `GHIDRA-VariablesViewLayer-0x180012ab0` | GvvMultilinedCheckBoxWithVariable; checkbox multilinha |
| `GHIDRA-VariablesViewLayer-0x180031c20` | ShowVariableSelectionWindow; janela de seleção de variáveis |
| `GHIDRA-VariablesViewLayer-0x1800374e0` | GvvVariablePlugin; plugin do subsistema de variáveis |
| `GHIDRA-VariablesViewLayer-0x180038340` | GvvVariableResultPane; painel de resultado da variável |
| `GHIDRA-VariablesViewLayer-0x1800387a0` | CleanupErrors; limpeza de erros do subsistema |
| `GHIDRA-VariablesViewLayer-0x1800395a0` | FormatForDisplay; formatação para exibição |
| `GHIDRA-VariablesViewLayer-0x180039f50` | GetValue; recuperação de valor da variável |
| `GHIDRA-VariablesViewLayer-0x18003a590` | SetValue; definição de valor da variável |
| `GHIDRA-VariablesViewLayer-0x18003abe0` | UpdateErrorState; atualização de estado de erro |
| `GHIDRA-VariablesViewLayer-0x180049360` | GvvVariableValuePane; painel de valor da variável |
| `GHIDRA-VariablesViewLayer-0x18004a280` | GvvVariablesEnabler; enabler do subsistema de variáveis |
| `GHIDRA-VariablesViewLayer-0x18004bca0` | Finalize; finalização do módulo VariablesViewLayer |
| `GHIDRA-VariablesViewLayer-0x18004bd20` | Initialize; inicialização do módulo VariablesViewLayer |
| `GHIDRA-VariablesViewLayer-0x18004c340` | SetShowVariableNames; controle de exibição de nomes |
| `GHIDRA-VariablesViewLayer-0x18004c2a0` | Register; registro do subsistema de variáveis |
| `CAP-20261201-06` | **aceito** (laudo r2): 12 capturas reais do ArtPro+ v24.03.10017; conclusão — sem UI de `Variables` (`Gvv*`) nos caminhos varridos (nível 1 dos 8 menus de topo, `Prepress > Variable Data`, abas, dock, `Options`, busca UIA); `Variable Data` é F-016 |
| CAP-20261129-01 | **inválido** — os PNGs não mostram o ArtPro+ (laudo r1 §Divergências 1–4); mantido apenas como rastreio histórico, não conta como evidência |

## Decisão

### D1 — Onde a funcionalidade vive: módulo `Variables` em `src/prepress/variables.h/.cpp`

Novos arquivos `src/prepress/variables.h/.cpp` com as classes de backend que mapeiam as 27 funções Ghidra, sem qualquer dependência de Qt Widgets:

- `struct VariablesParams` — parâmetros unificados para o subsistema;
- `class VariablesPlugin` — ponto de entrada do subsistema (mapping para GvvVariablePlugin);
- `class VariablesManager` — dono da lista de variáveis ativas de um `Document`, criação, enable/disable, limpeza;
- `class Variable` — representação de uma variável individual (nome, valor, estado);
- `class VariableChooser` — seletor de variável (mapping para GvvVariableChooser);
- `class VariableLineEdit` — linha de edição com variável (mapping para GvvLineEditWithVariable);
- `class VariableCheckBox` — checkbox com variável (mapping para GvvCheckBoxWithVariable);
- `class VariableMultilineCheckBox` — checkbox multilinha com variável (mapping para GvvMultilinedCheckBoxWithVariable);
- `class VariableValuePane` — painel de valor da variável (mapping para GvvVariableValuePane);
- `class VariableResultPane` — painel de resultado da variável (mapping para GvvVariableResultPane);
- Funções auxiliares: `GetExpressionFromVariableName`, `ParseExpression`, `FormatForDisplay`, `GetValue`, `SetValue`, `UpdateErrorState`, `VariablesAreEnabled`, `ChangeVariableClicked`, `ShowVariableSelectionWindow`, `CleanupErrors`;
- `VariablesEnabler` — enabler do sistema (mapping para GvvVariablesEnabler);
- `VariablesEnablerClient` — cliente enable/disable (mapping para GvvVariablesEnablerClient).

**Não** se cria nenhum `QWidget`, `QDialog`, `QMenu`, `QAction` ou integração no `main_window`. O backend expõe API pura C++/QtCore para consumo futuro por UI.

O que é reutilizado do existente: `src/document/document_model.h` (`Document`, `Page`, `Layer`, `GroupObject`), `src/document/undo.h` (`Command`, `UndoStack`), `src/prepress/marks.h` (`MarksUtils::mmToPoints` / `pointsToMm`), Qt 6.8.3 Core/Gui (`QVector`, `QString`, `QRectF`, `QJsonObject`), `src/pdf/` (para future roundtrip), `src/color/` (proibido neste módulo — decisão isolada).

### D2 — Modelo de parâmetros unificados

```cpp
struct VariablesParams {
    bool          enabled         = false;     // VariablesAreEnabled
    QString       name            = "";        // GetVariableName / SetVariableName
    QString       expression      = "";        // GetExpressionFromVariableName
    GvVariant     value           = GvVariant(); // GetValue / SetValue
    QString       formatted       = "";        // FormatForDisplay
    bool          showNames       = false;     // SetShowVariableNames
    bool          saveImpossible  = false;     // UpdateGraphIncludingSaveImpossible

    // Geometria/gráfico
    bool          graphUpdated    = false;     // UpdateGraph
    QVector<QLineF> graphSegments;             // retorno implícito de UpdateGraph

    // Controles de interface (mapping Gvv*)
    bool          isCheckbox      = false;     // GvvCheckBoxWithVariable
    bool          isMultiline     = false;     // GvvMultilinedCheckBoxWithVariable
    bool          isLineEdit      = false;     // GvvLineEditWithVariable
    bool          isVariableChooser=false;     // GvvVariableChooser
    bool          isResultPane    = false;     // GvvVariableResultPane
    bool          isValuePane     = false;     // GvvVariableValuePane
    bool          isPlugin        = false;     // GvvVariablePlugin

    // Referência de página (inferência): PageBoxType::TrimBox no código atual
    PageBoxType   referenceBox    = PageBoxType::TrimBox;

    // Ações
    void          (*onClicked)(const QString&); // ChangeVariableClicked
    void          (*onSelection)();              // ShowVariableSelectionWindow
};
```

Regras do modelo:

- **Unidades explícitas**: campos em `QString` para nomes; `GvVariant` para valores; conversão `mm ↔ pt` fica na borda de UI futura (mesmo fator de `MarksUtils`).
- **Booleans como estado**: `enabled`, `showNames`, `saveImpossible` são flags de estado; callers validam antes de usar em UI.
- **GvVariant** é um tipo simples contendo `double`, `int`, `QString`, definido no próprio módulo em `src/prepress/variables.h:33-55` (a redação anterior dizia `src/document/`; o código real é `prepress`).
- **None/empty** retornado quando função não tem significado (ex.: `GetVariableName` em documento sem camada de variáveis devolve `QString()`).
- **Parâmetros mutáveis**: `setParams(const VariablesParams&)` grava apenas; não regenera (análogo a `BearerBar::setParams` / `CutMark::setParams`).

### D3 — Geometria e gráfico

- `UpdateGraph(const QRectF& referenceBox)` → `bool`: atualiza display gráfico da variável no documento. Retorna `true` se gráficos atualizados, `false` se variáveis desabilitadas ou escopo fora da faixa de exibição (`VariablesAreEnabled` deve ser checado antes).
- `UpdateGraphIncludingSaveImpossible(const QRectF& referenceBox)` → `void`: atualiza gráfico mesmo quando salvamento é impossível (ex.: imagens de baixa resolução, cor fora de gamut).
- `FormatForDisplay(const GvVariant& value)` → `QString`: formata valor para exibição.
- `GetValue(const QString& varName)` → `GvVariant`: recupera valor da variável. Retorna `GvVariant()` (vazio/nulo) se nome inválido.
- `SetValue(const QString& varName, const GvVariant& val)` → `void`: define valor da variável. Se nome inválido, operação silenciosa.
- `CleanupErrors()` → `void`: limpa erros do sistema de variáveis.

**Estado real v1 (medido em 2026-12-01):** só `ParseExpression` e `FormatForDisplay` têm efeito
próprio; `GetVariableName`/`SetVariableName`/`GetValue`/`SetValue` operam em mapas estáticos em
memória. `UpdateGraph` **retorna sempre `false`** (não há gráfico; `variables.cpp:73-80`),
`UpdateGraphIncludingSaveImpossible` não produz gráfico (`:82-86`) e `GetExpressionFromVariableName`
é `TODO` sem efeito (`:43-47`). Os "retornos" descritos acima são o contrato-alvo, não a entrega.

### D4 — Persistência: **não implementada na v1** (desenho-alvo para F-018a)

**Estado real (medido em 2026-12-01):** persistência em metadata **não existe**.
`VariablesManager::loadFromMetadata()` (`src/prepress/variables.cpp:282-287`) e
`saveToMetadata() const` (`:289-294`) devolvem `false` e carregam `TODO(F-018)`; nada é lido nem
gravado em `metadata.DocumentMarks.variables`. É falha honesta, não stub de sucesso.
`VariablesManager::toMetadata()` (`:296-311`) monta um `QJsonObject` em memória, mas não é chamado
por ninguém e não escreve no `Document`. Nenhum teste atual exercita persistência.

**Desenho-alvo (contrato futuro de F-018a — não é entrega desta v1).** Quando implementado, o
registro entra no objeto já existente `metadata.DocumentMarks` (array novo por tipo, análogo a
cutMarks/bearerBars):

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

Regras-alvo para a implementação futura (hoje não há leitor nem escritor que as aplique):

- A geometria já é persistida via `GroupObject` + `PathObject` (pipeline normal).
- `format`/`version` do `.artplus` **não mudam**; `DocumentMarks.version` continua `1`: nenhum leitor ramifica por esse campo e o array novo é opcional. Bump só quando houver mudança incompatível de layout.
- Carga: `groupId` inexistente ⇒ registro descartado; chave `variables` ausente ⇒ documento carrega com zero variáveis; `kind` presente e diferente de `DynamicObject_PDFPlusVariable` ⇒ descartado (F-018a).

Esse esquema é **decisão de projeto do ArtPlus**, não observação do original (spec §Saída:
"Gravado no PDF/PDF+: não determinado"). Nenhuma promessa de formato v1 é feita aqui.

**Fica para F-018a — persistência, roundtrip PDF+ e UI painel** (spec §8 itens 1–12):

- **Persistência `metadata.DocumentMarks.variables`** (leitura/escrita + teste de roundtrip), hoje `false` + `TODO(F-018)`.
- Escrita das chaves `DynamicObject_PDFPlusVariable`, `Position`, `Reference`, `Expression`, `Value`, `Formula` (`0x180...` IDs ainda a medir).
- Parser `Position` e `Extends` (`0x180...`).
- Revalidação contra v24.03.10017 (`regenerate`, parser).
- Painel `Variables`, barra `Dynamic Variables`, dropdown `Attach to:`, Inspector com edição numérica (E10).

### D5 — Escopo de arquivos para `implementacao`

Novos:

- `src/prepress/variables.h`
- `src/prepress/variables.cpp`

Editados (lista fechada):

- `src/prepress/marks.h` e `src/prepress/marks.cpp` — **somente comentário** em estruturas existentes indicando `TODO(F-018)` / "superseded by Variables (ADR-018)". Nenhuma mudança de assinatura.
- `src/document/document_model.h` / `src/document/document_model.cpp` — `metadata()` + `setMetadata()` (já existentes em `document_model.h:472-473`); nada mais nesta feature.
- `src/ui/main_window.h` / `src/ui/main_window.cpp` — **nenhum**. Esta ADR declara escopo backend-only; integração UI fica para fases futuras.
- `CMakeLists.txt` — **somente** `src/prepress/variables.h` e `src/prepress/variables.cpp` na lista de fontes. O alvo de teste `VariablesF018Tests` existe em `CMakeLists.txt:406-411` (segunda passada já executada, com `tests/unit/test_variables.cpp`).

Proibido nesta fase: `src/ui/**`, `src/pdf/**`, `src/color/**`, `src/prepress/marks.*` (além do comentário), `ObjectType`, `PageBoxType`, `DocumentSerializer` além de `metadata`, `tests/`, `docs/`, `rag/`, qualquer spec/teste/evidência.

### D6 — Contrato C++17/Qt

```cpp
#pragma once
#include "../document/document_model.h"
#include "../document/undo.h"
#include <QJsonObject>
#include <QRectF>
#include <QVector>
#include <optional>

namespace ArtPlus {

// D2 — parâmetros unificados. Unidades de UI/persistência em QString / GvVariant no nome do campo;
// geometria/gráfico em pontos de documento (mesma unidade de PageBoxes).
struct VariablesParams { /* D2 */ };

class VariablesManager;

class VariablesPlugin {
public:
    VariablesPlugin();
    explicit VariablesPlugin(const VariablesParams& params);

    const VariablesParams& params() const;
    void setParams(const VariablesParams& params); // só grava; não regenera

    // Funções estáticas de backend (mapping para 27 funções Ghidra)
    static void   GetExpressionFromVariableName(const QString& varName, int mode);
    static bool   ParseExpression(const QString& expr, int& outFlags);
    static bool   UpdateGraph(const QRectF& referenceBox);
    static void   UpdateGraphIncludingSaveImpossible(const QRectF& referenceBox);
    static QString GetVariableName(const QString& varName); // retorna QString (pode ser vazio)
    static void   SetVariableName(const QString& varName, const QString& newName);
    static bool   VariablesAreEnabled();
    static QString GvvLineEditWithVariable(const QString& varName, int mode);
    static QString GvvMultilinedCheckBoxWithVariable(const QString& varName, int mode);
    static bool   GvvCheckBoxWithVariable(const QString& varName, int mode);
    static QString GvvVariableChooser(const QString& varName, int mode);
    static void   ShowVariableSelectionWindow(const QString& filter, int mode);
    static void   GvvVariablePlugin(int mode);
    static QString GvvVariableResultPane(const QString& varName, int mode);
    static QString GvvVariableValuePane(const QString& varName, int mode);
    static void   CleanupErrors();
    static bool   GvvVariablesEnablerClient(const QString& varName, int mode);
    static bool   GvvVariablesEnabler(int mode);
    static void   Finalize();
    static void   Initialize();
    static void   SetShowVariableNames(bool show);
    static void   Register();

private:
    VariablesParams m_params;
};

class Variable {
public:
    Variable();
    explicit Variable(const QString& name, const GvVariant& value);

    QString  name() const;
    GvVariant value() const;
    bool     enabled() const;
    void     setName(const QString& n);
    void     setValue(const GvVariant& v);
    void     setEnabled(bool e);

    QString  displayName() const; // "Var N"
    int      displayIndex() const;

private:
    QString  m_name;
    GvVariant m_value;
    bool     m_enabled = false;
    int      m_displayIndex = 0;
};

class VariableChooser {
public:
    static QString selectVariable(const QString& filter, QWidget* parent = nullptr);
    // Mapping para GvvVariableChooser; pai QtWidget fica por conta da UI futura.
};

class VariableLineEdit {
public:
    static QString editVariable(const QString& varName, QWidget* parent = nullptr);
    // Mapping para GvvLineEditWithVariable; pai QtWidget fica por conta da UI futura.
};

class VariableCheckBox {
public:
    static bool checkVariable(const QString& varName, int mode = 0);
    // Mapping para GvvCheckBoxWithVariable.
};

class VariableMultilineCheckBox {
public:
    static bool checkVariable(const QString& varName, int mode = 0);
    // Mapping para GvvMultilinedCheckBoxWithVariable.
};

class VariableValuePane {
public:
    static QString valuePane(const QString& varName, int mode = 0);
    // Mapping para GvvVariableValuePane.
};

class VariableResultPane {
public:
    static QString resultPane(const QString& varName, int mode = 0);
    // Mapping para GvvVariableResultPane.
};

class VariablesEnabler {
public:
    explicit VariablesEnabler(Document& document);
    void setUndoStack(UndoStack* stack);

    bool addVariable(PageId page);           // defaults TrimBox / enabled
    Variable*  find(const QString& name);
    const QVector<Variable>& variables() const;

    bool setParams(ObjectId groupId, const VariablesParams& params); // v1: só grava; NÃO undoable
    bool loadFromMetadata();                  // v1: false + TODO(F-018); sem leitura
    bool saveToMetadata() const;              // v1: false + TODO(F-018); sem escrita
    QJsonObject toMetadata() const;          // só a fatia "variables"
private:
    Document*           m_document = nullptr;
    UndoStack*          m_undoStack = nullptr;
    QVector<Variable>   m_variables;
};

} // namespace ArtPlus
```

Contrato de erro: sem documento carregado, sem página corrente, ou variável inexistente ⇒ `applyTo`/`setParams` devolvem `false` ou retornam valores vazios (`QString()`, `GvVariant()`), nada criado e nenhuma mensagem inventada. `Initialize` deve ser chamado antes de qualquer outra função.

Undo: **não existe na v1.** `VariableEditCommand` **não está definido em `src/`** e nenhum
`Command` é empilhado por este módulo. `VariablesManager::setParams`
(`src/prepress/variables.cpp:275-280`) apenas insere em `m_paramsByGroup` após checar
`groupId != 0`; não há `clone()`, não toca o `Document` e a operação **não é undoable**. O
desenho-alvo — capturar a subárvore por `clone()` (já virtual em `DocumentObject`), substituir e
empilhar um único `VariableEditCommand` derivado de `Command`, com criação e edição valendo
**uma** ação cada — permanece como **contrato futuro de F-018a**, não como entrega desta versão.
O `setUndoStack(UndoStack*)` existe na API, mas o ponteiro não é consumido (`variables.cpp:247`).

### D7 — Testes mínimos (para o agente `testes`)

`tests/unit/test_variables.cpp`, alvo `VariablesF018Tests`, tolerância `kVariablesTolPt = 0.03` (a cobertura real de 2026-12-01 é parcial — ver tabela em Consequências):

1. **Defaults (R2)** — `addVariable` ⇒ `enabled == true`, `name == ""`, `showNames == false`, `value == GvVariant()`, `referenceBox == TrimBox`, nome `Var 1`.
2. **Habilitar/desabilitar (R1)** — `VariablesAreEnabled` ⇒ `true` após `Initialize`, `false` após `Finalize`.
3. **Get/Set Name** — `GetVariableName` ⇒ QString vazia antes de definir; `SetVariableName` ⇒ nome definido; `GetVariableName` ⇒ retorna o nome.
4. **Get/Set Value** — `GetValue` ⇒ `GvVariant()` antes de definir; `SetValue` ⇒ valor definido; `GetValue` ⇒ retorna o valor.
5. **Formatar** — `FormatForDisplay` ⇒ QString formatada; input `GvVariant{double: 3.14}` ⇒ `"3,14"` ou similar.
6. **Limpar erros** — `CleanupErrors` ⇒ estado de erro limpo; chamadas subsequentes não geram erro.
7. **Seleção** — `ShowVariableSelectionWindow` ⇒ comportamento dependente de filtro (mock).
8. **Registro** — `Register` / `Initialize` ⇒ subsistema ativo; `Finalize` ⇒ subsistema inativo.

## Mapeamento binário → ArtPlus

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| 0x1800065a0 | `VariablesPlugin::GetExpressionFromVariableName(varName, mode)` | processa expressão a partir do nome da variável; retorno void, parâmetros 2 |
| 0x1800070d0 | `VariablesPlugin::ParseExpression(expr, outFlags)` | analisa expressão booleana; retorno bool, parâmetros 3 |
| 0x1800082d0 | `VariablesPlugin::UpdateGraph(referenceBox)` | atualiza exibição gráfica da variável; retorno bool, parâmetros 2 |
| 0x1800085a0 | `VariablesPlugin::UpdateGraphIncludingSaveImpossible(referenceBox)` | atualiza gráfico mesmo quando salvamento é impossível; retorno void, parâmetros 2 |
| 0x18000ce00 | `VariablesPlugin::GvvCheckBoxWithVariable(varName, mode)` | checkbox associado a variável; retorno undefined, parâmetros 3 |
| 0x18000cf20 | `VariablesPlugin::GvvVariableChooser(varName, mode)` | seletor de variável; retorno undefined, parâmetros 2 |
| 0x18000cf40 | `VariablesPlugin::GvvVariablesEnablerClient(varName, mode)` | cliente enable/disable de variáveis; retorno undefined, parâmetros 2 |
| 0x18000d1a0 | `ChangeVariableClicked(varName)` | acionado quando variável é clicada; retorno void, parâmetro 1 |
| 0x18000d710 | `VariablesPlugin::GetVariableName(varName)` | recupera nome da variável; retorno QString, parâmetro 1 |
| 0x18000da40 | `VariablesPlugin::SetVariableName(varName, newName)` | define nome da variável; retorno void, parâmetros 2 |
| 0x18000dd20 | `VariablesPlugin::VariablesAreEnabled()` | verifica se variáveis estão habilitadas; retorno bool, parâmetro 1 |
| 0x1800121e0 | `VariablesPlugin::GvvLineEditWithVariable(varName, mode)` | linha de edição com variável; retorno undefined, parâmetros 2 |
| 0x180012ab0 | `VariablesPlugin::GvvMultilinedCheckBoxWithVariable(varName, mode)` | checkbox multilinha com variável; retorno undefined, parâmetros 4 |
| 0x180031c20 | `VariablesPlugin::ShowVariableSelectionWindow(filter, mode)` | abre janela de seleção de variáveis; retorno void, parâmetros 2 |
| 0x1800374e0 | `VariablesPlugin::GvvVariablePlugin(mode)` | plugin do sistema de variáveis; retorno undefined, parâmetros 2 |
| 0x180038340 | `VariablesPlugin::GvvVariableResultPane(varName, mode)` | painel de resultado da variável; retorno undefined, parâmetros 2 |
| 0x1800387a0 | `VariablesPlugin::CleanupErrors()` | limpa erros do sistema de variáveis; retorno void, parâmetro 1 |
| 0x1800395a0 | `VariablesPlugin::FormatForDisplay(value)` | formata valor para exibição; retorno QString, parâmetros 2 |
| 0x180039f50 | `VariablesPlugin::GetValue(varName)` | recupera valor da variável; retorno GvVariant, parâmetro 1 |
| 0x18003a590 | `VariablesPlugin::SetValue(varName, val)` | define valor da variável; retorno void, parâmetros 2 |
| 0x18003abe0 | `VariablesPlugin::UpdateErrorState()` | atualiza estado de erro; retorno void, parâmetro 1 |
| 0x180049360 | `VariablesPlugin::GvvVariableValuePane(varName, mode)` | painel de valor da variável; retorno undefined, parâmetros 4 |
| 0x18004a280 | `VariablesPlugin::GvvVariablesEnabler(mode)` | enabler do sistema de variáveis; retorno undefined, parâmetros 2 |
| 0x18004bca0 | `VariablesPlugin::Finalize()` | finaliza o módulo VariablesViewLayer; retorno void, parâmetro 0 |
| 0x18004bd20 | `VariablesPlugin::Initialize()` | inicializa o módulo VariablesViewLayer; retorno void, parâmetro 0 |
| 0x18004c340 | `VariablesPlugin::SetShowVariableNames(show)` | controla exibição de nomes de variáveis; retorno void, parâmetro 1 |
| 0x18004c2a0 | `VariablesPlugin::Register()` | registra o subsistema de variáveis; retorno void, parâmetro 1 |

## Alternativas descartadas

1. **Reutilizar `MarksEngine`/`MarksUtils` como base.** Descartada: `MarksEngine` aplica presets estáticos em lote, não possui identidade por variável, referência por objeto, regeneração por chamada de função única nem persistência por variável. O modelo de `VariablesParams`/`VariablesManager` é entidade única, não de preset.
2. **Criar `ObjectType::DynamicVariable` no núcleo do documento.** Adiada com o mesmo argumento de `ADR-001` alternativa 3: atinge `TypeTag`, exportador, seleção e todos os `switch` sobre `ObjectType`. A geometria/variáveis cabem em metadados genéricos (`metadata.DocumentMarks.variables`). Revisitar quando F-018a importar objetos dinâmicos reais.
3. **Persistir parâmetros em `name`/`transform` do grupo.** Descartada: sem esquema, quebra ao renomear, e serializa lixo em campos visíveis. Metadado `metadata.DocumentMarks.variables` é o local-alvo quando D4 for implementado (F-018a); hoje não há persistência.
4. **Criar QWidget/QDialog/QPainter no módulo `variables`.** Descartada por EXISTENCE-FIRST: `CAP-20261201-06` (aceito) não encontrou UI de `Variables` (`Gvv*`) nos caminhos varridos da v24.03.10017 — só `Variable Data`, que é F-016. UI fica para fase futura e exige captura que a comprove.
5. **Avaliar fórmula `fx` v1.** Descartada para v1: inverte a direção de dependência (`src/automation` já conhece prepress via `registerVariablesEngine`) e a semântica de fórmula inválida (E4) não foi lida. Vai para F-018c.
6. **Bump de `DocumentMarks.version` para `2`.** Descartada: nenhum leitor ramifica por versão e a adição é retrocompatível; bump sem necessidade criaria incompatibilidade artificial com `.artplus` já gravados.

## Consequências

Arquivos afetados: ver D5.

### Estado medido da implementação v1 (2026-12-01)

| Item | Estado real | Evidência |
|---|---|---|
| D1/D2 — tipos e parâmetros (`GvVariant`, `VariablesParams`, classes, `setParams` que só grava) | implementado como estrutura de dados; sem regeneração | `src/prepress/variables.h:33-109` |
| Estado em memória — `Initialize`/`Finalize`/`Register`, `VariablesAreEnabled`, `Get/SetVariableName`, `Get/SetValue`, `ParseExpression`, `FormatForDisplay` | funciona em mapas estáticos; `ParseExpression` é validação heurística (literais/`&&`/`\|\|`/`!`/parênteses), não o parser medido no binário | `src/prepress/variables.cpp:49-71,88-119,190-196` |
| 11 funções `gvv*` (regras 5, 6, 7, 8, 12, 13, 14, 16, 17, 22, 23) | **sem efeito de domínio**: devolvem `QString()`/`false` ou são `void` vazio; **stub não é implementação** | laudo r1 §Divergências 12; `variables.cpp:128-188` |
| `UpdateGraph` | retorna `false` honesto; não produz gráfico/segmento | `variables.cpp:73-80` |
| `GetExpressionFromVariableName`, `UpdateGraphIncludingSaveImpossible`, `UpdateErrorState`, `ChangeVariableClicked` | `TODO(F-018)` sem efeito | `variables.cpp:43-47,82-86,121-124,198-201` |
| D4 — persistência `metadata.DocumentMarks.variables` | **não implementada**: `loadFromMetadata`/`saveToMetadata` devolvem `false` + `TODO(F-018)` | `variables.cpp:282-294` |
| D6 — undo / `VariableEditCommand` | **não existe**: `setParams` só insere em `m_paramsByGroup`, não é undoable; `setUndoStack` guarda ponteiro não usado | `variables.cpp:247,275-280` |
| D7 — testes | **22 slots** em `tests/unit/test_variables.cpp` (`VariablesF018Tests`, 1/1 passed): `GvVariant` (default/igualdade/discriminação), `ParseExpression` (sintaxe + bordas), `VariablesAreEnabled`, `FormatForDisplay` (contrato `"3,14"`), get/set name, get/set value, defaults de `addVariable`, `Register`/`Initialize`/`Finalize`, `CleanupErrors`/`UpdateErrorState`, `ShowVariableSelectionWindow`, `SetShowVariableNames`, `toMetadata`, `setParams` (sem undo, D6), `UpdateGraph` honesto (`false`) e persistência honesta (`false`); nenhum `QVERIFY(true)` | laudo r2 §Testes; `tests/unit/test_variables.cpp`; `docs/testing/gates/F-018.test.json` |
| UI (painel/menu/diálogo) | inexistente por decisão (backend-only); `CAP-20261201-06` **aceito** não encontrou `Variables` nos caminhos varridos | `CAP-20261201-06`; spec F-018 §UI |

Impacto:

- **Módulo `prepress`**: passa a ter `variables.h/.cpp` com backend **parcial** das 27 funções. Duplicação declarada de estruturas semelhantes a `marks.h`, mas com responsabilidades distintas (variáveis vs marcas).
- **Núcleo do documento**: `metadata()`/`setMetadata()` já existem em `src/document/document_model.h:472-473`, mas a v1 de variables **não os lê nem grava** (D4). Contrato que atravessa módulos — exige revisão do orquestrador antes de `implementacao` (AGENTS.md §6.8).
- **`src/prepress/marks.*`**: permanece intacto (somente comentário). Não há migração de dados: nenhum documento existente tem variáveis dinâmicas.
- **Sequenciamento de fases**: a primeira passada de `implementacao` entregou o código de produção (`variables.*` + as edições de D5) e as fontes no `CMakeLists.txt`; o alvo `VariablesF018Tests` / `add_test(NAME VariablesF018Tests ...)` foi entregue na segunda passada (`CMakeLists.txt:406-411`, `tests/unit/test_variables.cpp`). Referenciar arquivo de teste inexistente no CMake quebraria o configure — proibido.
- **Risco de fidelidade**: as assinaturas das 27 funções têm confiança estática alta (símbolo MSVC recuperado + xrefs/strings coerentes), mas a semântica é inferida e **11 funções `gvv*` estão sem efeito** (tabela acima). Assinatura correta não é implementação; stub silencioso é proibido (AGENTS.md §6.6) e foi trocado por `false`/`TODO(F-018)` explícito onde não há efeito. O teste valida tipos/retornos parciais, não paridade com o original; `CAP-20261129-01` foi invalidado no laudo r1 e substituído por `CAP-20261201-06` (aceito no laudo r2), cuja negativa de UI cobre os caminhos varridos e **não** os submenus não abertos (limite declarado no CAP §Erros e limites item 2).
- **Lacuna de UI**: sem painel `Variables`, barra `Dynamic Variables`, menus ou buttons. O backend parcial existe para consumo futuro por UI; a spec de painel é decisão de fase F-018a.
- **Numeração**: `Var N` com contador **independente** de marcas (`Cut Mark N`, `Bearer Bar Mark N`), mantido em memória por `m_nextDisplayIndex`; a persistência em `metadata.DocumentMarks.variables` é alvo de F-018a (D4, não implementado). Sequência com 2+ variáveis não observada (lacuna para F-018a).

## Ambiguidades registradas (não decididas em silêncio)

| # | Ambiguidade (spec) | Efeito nesta ADR |
|---|---|---|
| A1 | Caminho exato na UI para acesso de Selection de variáveis na v24.03.10017: `CAP-20261129-01` foi **invalidado** no laudo r1 (capturas de terceiros); `CAP-20261201-06` (aceito) **não encontrou** `Variables`/`Gvv*` nos caminhos varridos, com limite declarado para submenus não abertos. | Escopo restrito ao backend; caminho UI fica para F-018a |
| A2 | Ordem de implementação das 27 funções: funções têm dependências implícitas (chamações cruzadas via xrefs). | Ordem sugerida: Initialize → Register → (Get/Set Name/Value) → UpdateGraph → FormatForDisplay → CleanupErrors → Gvv* helpers → Finalize. Grafo detalhado pendente de análise de xrefs profundos. |
| A3 | Verificação de atalhos de teclado: nenhum atalho identificado para operações de variáveis. | Ausente; pode ser adicionado em F-018b |
| A4 | Efeito de variáveis no PDF exportado: não foi observado comportamento de variáveis na saída PDF da v24.03.10017. | Ausente; pode entrar em F-018a |
| A5 | Tabela `SizeReference`/`Direction` análoga a F-003: não há evidência de layout de variáveis. | Não se aplica; modelo own design |

Se qualquer ambiguidade for resolvida com evidência contrária, o delta fica restrito a `variables.*` (parâmetros/geometria/retorno) — contrato de manager e chave de persistência não mudam.

## Estado

aprovado (arquitetura, 2026-11-29)

**Revisão r1 — 2026-12-01:** D4 e D6 emendados conforme
`docs/audit/F-018-audit-20261201-r1.md` (itens 6–14) e o código medido em
`src/prepress/variables.h/.cpp`: persistência em metadata e `VariableEditCommand`/undo são
**contrato futuro (F-018a)**, não entrega da v1; a contagem foi corrigida para backend parcial
(11 funções `gvv*` sem efeito). Permanece `aprovado` porque a decisão de fronteira — backend em
`src/prepress/variables.*`, UI fora, persistência/undo adiados — é a que o código atual executa.
**Revisão r2 — 2026-12-01:** prosa alinhada ao laudo `docs/audit/F-018-audit-20261201-r2.md`
e aos artefatos medidos: `CAP-20261201-06` passa a **aceito** (12 capturas reais do ArtPro+ v24.03.10017;
conclusão = sem UI de `Variables`/`Gvv*` nos caminhos varridos; `Variable Data` é F-016) e o teste
passa a **22 slots** em `tests/unit/test_variables.cpp`. D4 (persistência) e D6 (undo/
`VariableEditCommand`) permanecem **não implementadas** na v1, como já declarado. Estado mantido
`aprovado`: a fronteira decidida (backend em `src/prepress/variables.*`, UI fora, persistência/undo
adiados) é a que o código atual executa.
Feature: **F-018**.

---

_(Gate da etapa: `python scripts/gate.py --feature F-018 --stage adr` — saída colada no handoff
do agente `arquitetura`.)_