# ADR-017 — Action List Integration (Módulo 17)

## Contexto

O ROADMAP define o **Módulo 17 — Automação e Processamento em Lote** com o item **17.01 — Sistema de Action Lists**. O código existente em `src/automation/action_list.h/.cpp` implementa `ActionListEngine` com metadados de gravação, serialização e catálogo de tipos; reprodução, validação e processamento em lote **não** estão implementados na v1 (ver D2/D6/D8 e a tabela de estado). A skill `.opencode/skills/action-lists-automation/SKILL.md` documenta o modelo atual e as regras de integração.

Esta ADR formaliza a arquitetura de integração da Action List no ArtPlus, sem editar `src/` nem `tests/`.

> **Revisão 2026-12-01 (r2).** Alinha o corpo da ADR ao código atual e à auditoria
> `docs/audit/F-015-audit-20261201-r2.md`: a serialização **não** grava `format_version` (grava
> `version`), `validate()` é stub, `batchProcess()` é inerte, e R2/R3/UI não existem na v1. A
> revisão r1 afirmava no cabeçalho que `playAction()` devolvia `error` vazio e que `ActionImpl`
> marcava `success=true`; isso descrevia o código **antigo** e foi retirado do corpo. Hoje
> `play()`, `playAction()` e os 57 handlers de `ActionImpl` devolvem `success=false` com `error`
> **não vazio** — nenhum caminho reporta sucesso sem efeito. `Estado: aprovado` refere-se a **este
> desenho**, não à implementação completa: os itens pendentes estão declarados abaixo por escrito,
> com arquivo e linha.

## Decisão

### D1 — Modelo de domínio: `ActionListEngine` como componente independente

`ActionListEngine` (já em `src/automation/action_list.h/.cpp`) é o ponto de entrada único para toda funcionalidade de Action List. Ele não depende de UI e opera exclusivamente sobre `Document`/`Page`/`ObjectId`.

**Tipos fundamentais:**

```cpp
struct Action {
    ActionType type = ActionType::Custom;
    QString name;
    QString description;
    QJsonObject parameters;
    bool enabled = true;
    bool continueOnError = false;
    int repeatCount = 1;
    int delayMs = 0;

    QJsonObject toJson() const;
    static Action fromJson(const QJsonObject& obj);
};

struct ActionList {
    QString name;
    QString description;
    QString author;
    QDateTime created;
    QDateTime modified;
    QString version;
    QVector<Action> actions;
    QStringList tags;

    QJsonDocument toJson() const;
    static ActionList fromJson(const QJsonDocument& doc);
    bool isValid() const;
    QString validationError() const;
};

struct ExecutionContext {
    Document* document = nullptr;
    QVector<ObjectId> selection;
    QMap<QString, QVariant> variables;
    bool stopRequested = false;
    std::function<void(int progress, const QString& message)> progressCallback;
    std::function<bool()> shouldStop;
};
```

### D2 — Contrato de execução: replay determinístico

A execução segue regras estritas:

1. **Replay determinístico**: mesma lista + mesmo documento = mesmo resultado. Nada de estado global escondido.
2. **Contexto explícito**: documento, página e seleção viajam em `ExecutionContext`; não leia estado da UI.
3. **Falha não é silêncio**: `Result` informa ação, índice e motivo. Falha no meio para ou continua conforme política declarada.
4. **IDs estáveis durante o replay**: ação referencia objeto por ID; se o objeto não existe, erro explícito.
5. **Undo**: uma execução de lista é uma transação; agrupe comandos para um único undo quando a spec exigir.
6. **Batch**: processar N documentos não pode vazar memória nem reter `Document` após o item.

**Estado v1:** as regras acima são o contrato alvo; a execução não existe. `play()`
(`src/automation/action_list.cpp:54-65`) devolve `success=false` com `error` descritivo —
`"Action list playback is not implemented in v1; no action was executed (Automation Engine not
connected)"` — antes de qualquer verificação. `playAction()` (`:67-92`) também devolve
`success=false` com `error` **não vazio**, específico por tipo: `AutomationConnect/Sync/Workflow`
→ `"Automation Engine not connected: '<nome>' action was not executed"`; os demais tipos →
`"Action '<nome>' is not implemented in v1; nothing was executed"`. Nenhum dos dois devolve
`success=true` nem deixa `error` vazio; `actionsExecuted` permanece `0`. `progressCallback` e
`shouldStop` existem em `ExecutionContext` (`action_list.h:150-151`) mas nada os invoca, porque
nada executa.

```cpp
struct Result {
    bool success = false;
    QString error;
    int actionsExecuted = 0;
    int actionsFailed = 0;
};

struct ExecutionResult {
    bool success = false;
    QString error;
    int actionsExecuted = 0;
    int actionsFailed = 0;
    QDateTime startTime;
    QDateTime endTime;
    QVector<QString> log;
    QString summary() const;
};
```

### D3 — Serialização versionada (estado real: chave `version`)

**Contrato alvo:** toda lista salva carrega uma versão de formato que permita migração retrocompatível, com default aplicado quando o campo falta.

**Estado real (v1):** `ActionList::toJson()` grava a chave `"version"` como **string livre**
(`src/automation/action_list.cpp:238`); `ActionList::fromJson()` lê `obj["version"].toString()`
(`:265`); `startRecording()` inicializa o campo com `"1.0"` (`:32`). **Não existe** chave
`format_version`, validação de versão nem caminho de migração. O roundtrip de
`Action`/`ActionList` é implementado e testado
(`tests/unit/test_f015_action_list_integration.cpp`).

```cpp
// Estado real de ActionList::toJson() — action_list.cpp:231-253
// {
//   "name": "...", "description": "...", "author": "...",
//   "created": "ISO8601", "modified": "ISO8601",
//   "version": "1.0",              // chave real; string livre, sem semântica de formato
//   "actions": [ { "type": int, "name": "...", "description": "...", "parameters": {},
//                  "enabled": bool, "continueOnError": bool, "repeatCount": int, "delayMs": int } ],
//   "tags": [ "..." ]
// }
```

Pendente (`TODO(F-015)`, exige edição de `src/`): renomear para `format_version` **ou** declarar
`version` como chave canônica e compará-la em `fromJson` com default `"1.0"`. Até a correção, a
divergência está registrada no próprio teste (`tests/unit/test_f015_action_list_integration.cpp:28-29`)
e não pode ser apresentada como "serialização versionada implementada".

### D4 — Integração com a UI (contrato alvo; **não implementada na v1**)

**Estado v1: desconectado.** `src/ui` **não referencia** `ActionListEngine` em nenhum ponto
(grep por `ActionListEngine|action_list.h` em `src/ui`: 0 ocorrências). Não existe editor de
Action List, painel de propriedades, reordenação, botão de gravação/reprodução nem menu ligado ao
engine. Esta ADR **não** especifica menu, diálogo ou atalho por inferência: a superfície visual do
ArtPro+ v24 para Action Lists não foi capturada (CAP válido pendente — ver §Consequências). A v1
entrega somente modelo, serialização e registro de tipos; a ligação UI↔engine é iteração posterior,
precedida de captura comportamental.

Operações que a integração deverá expor (contrato, sem caminho de menu declarado):

- **Gravação**: `startRecording(name)` / `stopRecording()` (`action_list.cpp:25-40`) — hoje só
  manipulam metadados da lista; não existe gancho que capture ações do usuário.
- **Reprodução**: `play(list, context)` — stub, ver D2.
- **Serialização**: `saveList(list, path)` / `loadList(path)` (`action_list.cpp:94-111`) — implementado.
- **Batch**: `batchProcess(list, files, context)` — não implementado, ver §Estado de implementação.
- **Progresso**: `progressCallback` e `shouldStop` — declarados, nunca invocados.

### D5 — Integração com o sistema de Undo (contrato; **não implementada**)

Contrato alvo:

- `setUndoStack(UndoStack* stack)` conecta o engine ao sistema de undo do documento.
- Todas as ações de uma execução são agrupadas em um único comando de undo.
- A execução pode ser desfeita em uma única ação.

**Estado v1:** `setUndoStack()` apenas armazena o ponteiro (`action_list.cpp:197-199`); nenhum
comando é agrupado porque `play()` não executa nada. A afirmação anterior ("integração com undo é
implementada") era falsa e fica retirada.

### D6 — Validação de lista (**stub na v1; em correção**)

```cpp
struct ValidationResult {
    bool valid = false;
    QStringList errors;
    QStringList warnings;
};

ValidationResult validate(const ActionList& list) const;
```

**Contrato alvo** — a validação verifica:
- Nome não vazio
- Pelo menos uma ação habilitada
- Tipos de ação válidos
- Parâmetros consistentes com o tipo de ação

**Estado real (v1):** `validate()` é **stub** (`src/automation/action_list.cpp:182-186`): devolve
`valid = true` sem ler `list`, sem examinar nome, ações, tipos ou parâmetros. Nenhuma das quatro
verificações existe. O teste `validateListaValidaNaoReportaErro_F015`
(`tests/unit/test_f015_action_list_integration.cpp:577-588`) cobre apenas o caminho válido, por
isso o stub passa; não há teste de lista inválida. Correção pendente com `TODO(F-015)` e teste
negativo — não pode ser declarado "implementado" até lá.

### D7 — Variáveis de contexto

Action Lists suportam variáveis nomeadas que podem ser usadas em parâmetros de ações:

```cpp
void setVariable(const QString& name, const QVariant& value);
QVariant getVariable(const QString& name) const;
void clearVariables();
```

Variáveis são armazenadas em `ExecutionContext::variables` e persistem durante a execução de uma lista.

**Estado v1:** `setVariable`/`getVariable`/`clearVariables` existem (`action_list.cpp:122-132`), mas
são armazenamento puro: nenhuma ação consome variáveis, porque `play()` não executa. Implementado
como API, não como comportamento.

### D8 — Ações built-in

A lista de ações disponíveis é extensível via `Custom` (999), mas os tipos padrão cobrem:

- **Documento**: New, Open, Save, Export PDF
- **Seleção**: Select All, Deselect All, Select Objects, Select By Color/Layer/Type, Invert
- **Transformação**: Move, Scale, Rotate, Skew, Flip H/V
- **Edição**: Delete, Duplicate, Copy, Paste, Cut, Group, Ungroup
- **Produção**: Step Repeat, Imposition, Marks, Cut Crease Lines, Trapping, Separations
- **Cor**: Convert Color, Apply Profile, Simulate
- **Visualização**: Zoom, Pan, Fit Page, Next/Prev Page
- **Automação**: Wait, Message, Condition, Loop, Call Action List
- **Arquivo**: Import, Export, Print

**Estado v1:** `availableActions()` expõe os nomes (`action_list.cpp:134-152`) e `createAction()`
injeta os defaults dos tipos de automação em `parameters` (`:154-180`), ambos testados. A execução
correspondente **não** existe: os **57** handlers de `ActionImpl` (`:290-646`) delegam a
`notImplemented()` (`:296-303`), que devolve `success=false` e `error` **não vazio** —
`"<Ação>: not implemented in v1; nothing was executed"`. Não há `success = true` no arquivo
(grep = 0); nenhum handler finge ter executado. Hoje é código morto — `play`/`playAction` não os
despacham — e ligar um handler a caminho público exige implementar o efeito e o despacho
correspondente (`TODO(F-015)`).

### Mapeamento binário → ArtPlus

Evidência disponível em `rag/evidence/F-015/ghidra/` (v24.03.10017). Ela é **de nível de módulo**;
não há endereço identificado para gravação/reprodução de Action List.

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| `AutomationEngineModule` @ 0x18000a8b0 | — (nenhum) | `GHIDRA-DocumentAutomationEngine-0x18000a8b0`, confiança alta; entrada do módulo, não mapeia `ActionListEngine` |
| `Create` @ 0x18000b880 | — (nenhum) | `GHIDRA-DocumentAutomationEngine-0x18000b880`, confiança média; fábrica do módulo (`unique_ptr<ArtDoc::Module> Create(void)`) |
| — (sem evidência) | `ActionListEngine::startRecording/stopRecording` | sem função correspondente identificada no binário |
| — (sem evidência) | `ActionListEngine::play/playAction` | sem função correspondente identificada no binário |
| — (sem evidência) | `ActionListEngine::ActionList::toJson/fromJson` | formato de arquivo do original não decodificado |

Nenhum mapeamento endereço→método é afirmado sem evidência: a lacuna é declarada, não preenchida
por inferência.

## Estado de implementação da v1 (verificado em 2026-12-01)

Base: `src/automation/action_list.h/.cpp`, suíte `tests/unit/test_f015_action_list_integration.cpp`
(38 slots, verdes) e auditorias `docs/audit/F-015-audit-20261201-r1.md` e
`docs/audit/F-015-audit-20261201-r2.md`.

| Item | Contrato | Estado comprovado | Situação |
|---|---|---|---|
| D1 modelo (`Action`, `ActionList`, `ActionType`, `parameters`) | implementado | `action_list.h:24-152`; roundtrip e tipos testados | implementado |
| D2 execução (`play`/`playAction`) | executa a lista | `play()` devolve `success=false` + `error` descritivo (`:54-65`); `playAction()` devolve `success=false` + `error` não vazio por tipo (`:67-92`) | **não implementado**; falha explícita (sem erro silencioso) |
| D3 serialização | `format_version` versionado | chave real `version` (string, default `"1.0"`; `:238`, `:265`) | implementado sem `format_version`; renomeação/migração pendente |
| D4 UI | editor/menu ligados ao engine | `src/ui` sem referência a `ActionListEngine` | **não implementado** (desconectado) |
| D5 undo | transação única | `setUndoStack()` só guarda o ponteiro (`:197-199`) | **não implementado** |
| D6 `validate()` | valida nome/ações/tipos/parâmetros | stub: `valid = true` sem ler a lista (`:182-186`) | **stub**, em correção |
| D7 variáveis | API de variáveis | `:122-132`, sem consumidor | API presente, sem efeito |
| D8 ações built-in | executa cada tipo | `availableActions`/`createAction` ok (`:134-152`, `:154-180`); 57 handlers de `ActionImpl` devolvem `success=false` + `error` (`:290-646`) | catálogo implementado, execução **stub honesta** (nada executa) |
| Batch | processa N documentos | `batchProcess()` percorre arquivos e não faz nada; devolve `total=N, succeeded=0, failed=0, errors=[]` (`:188-195`) | **não implementado** (não é sucesso) |
| R2 — verificar conexão antes de gravar/playback | regra numerada da spec F-015 §3 | `action_list.cpp` não inclui `automation_engine.h` nem consulta `connectionProperties()` | **não implementado** |
| R3 — erro de conexão notifica e para | regra numerada da spec F-015 §3 | não há notificação nem parada | **não implementado** |

A v1 é, portanto, **modelo + serialização + catálogo de tipos (R1)**, sem execução, sem validação,
sem UI, sem R2/R3 e sem undo.

## Consequências

**Arquivos afetados (apenas documentação/descrição):**
- `src/automation/action_list.h` — contratos existentes (sem alteração)
- `src/automation/action_list.cpp` — implementação existente (sem alteração)
- `docs/decisions/ADR-017-action-list-integration.md` — esta ADR

**Limitações declaradas:**
- A captura comportamental `rag/evidence/F-015/behavior/CAP-20261201-02.md` (163 linhas, 12
  screenshots em `behavior/shots/`) prova a UI de Action Lists na v24.03.10017, mas a referência
  anterior `CAP-20261127-02` está **apagada** e não deve ser citada. A captura cobre os caminhos
  visuais; não decodifica o formato de arquivo nem a semântica interna de gravação/reprodução.
- Os `ActionType` listados são inferência da implementação existente do clone, não comprovação do binário.
- A semântica de gravação/reprodução (UI do ArtPro+) não foi capturada em nível de efeito; nenhum menu,
  painel ou atalho é especificado por esta ADR (UI segue não implementada).
- A serialização grava `version` (string, default `"1.0"`), **não** `format_version`, e não valida
  nem migra versão; o formato de arquivo do original não foi decodificado.
- Execução (`play`/`playAction`) não existe: ambos devolvem `success=false` com `error` **não vazio**
  e `actionsExecuted=0` (`:54-92`). `validate()` é stub, `batchProcess()` é inerte e os 57 handlers de
  `ActionImpl` devolvem `success=false` + `error` — nenhum caminho reporta `success=true` sem efeito.
  Tudo declarado com `TODO(F-015)`, não implementado.
- UI, R2 (verificação de conexão) e R3 (notificação + parada em erro de conexão) **não** estão
  implementados na v1; a v1 é desconectada.
- Undo: `setUndoStack()` só armazena o ponteiro; não há transação única.

## Estado

aprovado — F-015 Action List Integration (desenho aprovado; implementação parcial declarada na
tabela acima). Revisão r2 em 2026-12-01 alinhou D2/D8/limitações ao código atual, conforme
`docs/audit/F-015-audit-20261201-r2.md`.

---
> **Nota:** Esta ADR baseia-se na implementação existente do clone (`src/automation/action_list.h/.cpp`),
> na skill `action-lists-automation` e nas auditorias `docs/audit/F-015-audit-20261201-r1.md` e
> `docs/audit/F-015-audit-20261201-r2.md`. A spec F-015 existe em `docs/features/F-015.md`. A evidência
> comportamental do ArtPro+ v24 é `CAP-20261201-02`; ela autoriza descrever a superfície visual, mas
> esta ADR não especifica menu/painel/atalho como contrato de implementação.