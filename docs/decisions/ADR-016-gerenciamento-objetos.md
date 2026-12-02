# ADR-016 — Gerenciamento de Objetos (F-009)

- **Estado:** aprovado
- **Revisão:** 2 — 2026-11-30 — fecha o contrato de R1 (escopos) e R5 (edição de propriedades)
  exigido pelos laudos `docs/audit/F-009-audit-20261130.md` e `docs/audit/F-009-audit-20261130-r1.md`
  (ambos REPROVADO por R1/R5). Revisão 1 (2026-11-29): aprovação inicial de `ObjectManager`.

## Contexto

Spec F-009 (`docs/features/F-009.md`, `status: spec`, `versao_ref: 24.03.10017`) — gerenciamento
de objetos no documento: seleção por escopo, edição de propriedades, associação a camadas e
operações de transformação (mover, remover, ordem z). O módulo `Document.dll` expõe funções
baseadas em `VisitorPattern`, `ActionGroup` e `ElementAttribute@DocumentGraph`.

Evidência estática (v24.03.10017):

| Tipo | Identificador | Função / Classe | Proveniência |
|---|---|---|---|
| GHIDRA | `GHIDRA-Document-0x180017220` | `EndVisit@VisitorBase@ArtDoc` | Ponto de travessia do objeto (Visitor Pattern) |
| GHIDRA | `GHIDRA-Document-0x1800196B0` | `GetProperties@ActionGroup@ArtDoc` | Recupera propriedades de um grupo de ação (objeto) |
| GHIDRA | `GHIDRA-Document-0x1800197E0` | `Object@ElementAttribute@DocumentGraph` | Referência de objeto em atributo de elemento |
| GHIDRA | `GHIDRA-Document-0x180019900` | `GetObjectIndex@Location@ArtDoc` | Obtém índice de um objeto em sua localização |
| GHIDRA | `GHIDRA-Document-0x18001A2B0` | `CreateGroupAttribute@OpaqueAttributeCreator@DocumentGraph` | Cria um atributo de grupo (agrupar) |
| GHIDRA | `GHIDRA-Document-0x18003A7F0` | `DoSelectStroke@ElementAttribute@DocumentGraph` | Realiza seleção via traçado (selecionar) |
| GHIDRA | `GHIDRA-Document-0x18003BB50` | `ActionGroup` | Ponto de entrada/estrutura para ações de grupo |

Comportamental (CAPs confirmados):

| ID | Veredito |
|---|---|
| CAP-20261125-01 | Menu **Object** aberto; sub-menus de transformação, group/ungroup, lock/unlock, opacity mask, etc. **Não existe** item "Gerenciar Objetos"/"Manage Objects"/"Object Manager". |
| CAP-20261125-02 | Captura parcial do menu **Select**; rótulos literais pending. |
| CAP-20261125-03 | Painel **Layers/Separations/Marks**; sem diálogo único "Gerenciar Objetos" — gerenciamento distribuído entre Object menu, Layers panel, propriedades de objeto. |
| CAP-20261125-04 | **CAP NEGATIVO** — diálogo "Gerenciar Objetos" **NÃO EXISTE** como diálogo dedicado único (`rag/evidence/F-009/behavior/CAP-20261125-04.md:66-83`). |

Binário de referência: `ArtPro+.exe` v24.03.10017,
sha256 `9D33166126305F25C50349BB881F7D9ACDC996F3C0C9181D0BE61295D70B0F03`.

Lacunas que originaram esta revisão (`docs/audit/F-009-audit-20261130-r1.md:26-34,58-63`):

1. `ThisLayer` e `OtherLayers` eram indistinguíveis (`obj->layerId() != 0` nos dois ramos) e
   `Params::targetLayer` não era lido; `move`/`remove`/`setZOrder` forçavam `Scope::AllPage`.
2. Não existia API de escrita de propriedades — só `getProperties` (leitura), portanto R5.2–R5.3
   (`docs/features/F-009.md:104-111`) não eram satisfeitas.

## Decisão

### 1. Onde viver (módulo/camada)

`ObjectManager` permanece em **`src/document/object_manager.h/.cpp`** e usa somente tipos já
existentes em `src/document/document_model.h` (`Document`, `Page`, `Layer`, `DocumentObject`,
`ObjectId`, `LayerId`) e comandos de `src/document/undo.h`. Não há módulo novo, não há dependência
de UI e não há dependência circular. `Document` **não** expõe "camada corrente": por isso a camada
de escopo é sempre explícita (`targetLayer`) e nunca inferida do painel Layers.

### 2. R1 — escopo explícito e predicado único

`Scope` é declarado **antes** de `Params` (necessário para o inicializador do campo):

```cpp
class ObjectManager {
public:
    enum class Scope { AllPage, Selected, ThisLayer, OtherLayers };
    enum class ActionZ { BringFront, SendBack };

    struct Params {
        ObjectId objectId = 0;
        QString action;                       // metadado descritivo; NÃO seleciona a operação
        double dxMm = 0.0;
        double dyMm = 0.0;
        LayerId targetLayer = 0;              // camada de referência do escopo (0 = não informada)
        Scope scope = Scope::AllPage;         // NOVO: escopo aplicado pela operação
        bool undoable = true;
    };
    ...
};
```

`Params::scope` tem default `AllPage`; com `targetLayer == 0` e `scope == AllPage` o comportamento
é exatamente o atual. `Params::action` continua existindo por compatibilidade, mas a operação é
selecionada pelo método (`move`, `remove`, `setZOrder`), não pelo texto de `action`.

Assinaturas normativas:

```cpp
// Sobrecreve a sobrecarga de 2 argumentos, que equivale a (scope, targetLayer = 0).
ObjectId resolveObjectIndex(ObjectId refId, Scope scope, LayerId targetLayer) const;
ObjectId resolveObjectIndex(ObjectId refId, Scope scope) const;

// Enumeração determinística do conjunto do escopo (página corrente, objetos top-level).
std::vector<ObjectId> objectsInScope(Scope scope, LayerId targetLayer) const;

void move(const Params& p);                       // usa p.scope / p.targetLayer
void remove(const Params& p);                     // usa p.scope / p.targetLayer
void setZOrder(const Params& p, ActionZ action);  // usa p.scope / p.targetLayer
```

Semântica de `resolveObjectIndex` (retorna `refId` quando no escopo, `0` quando fora, e espelha em
`lastOperationSucceeded()`):

| `scope` | Condição para pertencer | `targetLayer == 0` |
|---|---|---|
| `AllPage` | objeto existe em `m_doc.object(refId)` e há `currentPage()` | permitido (`targetLayer` ignorado) |
| `Selected` | `refId ∈ m_doc.selectedObjects()` | permitido (`targetLayer` ignorado) |
| `ThisLayer` | exige `targetLayer != 0` **e** `obj->layerId() == targetLayer` | **falha**: retorna `0`, `lastOperationSucceeded()==false` |
| `OtherLayers` | exige `targetLayer != 0` **e** `obj->layerId() != targetLayer` | **falha**: retorna `0`, `lastOperationSucceeded()==false` |

Pré-condições comuns (F-009 §2 e §6 E1/E2): sem página corrente ou com `refId == 0`/objeto
inexistente → retorna `0`, `false`, sem efeito.

**Sem fallback inventado.** `ThisLayer`/`OtherLayers` com `targetLayer == 0` **não** viram
`AllPage`, não usam "camada padrão" e não consultam o painel Layers. O fallback de camada (spec §9
item 5: `Outras camadas` quando a página não tem outras camadas) permanece **lacuna declarada**:
o resultado é conjunto vazio, não uma substituição por outra camada.

`objectsInScope`:

- Sem página corrente → vetor vazio, `false`.
- Conjunto = `m_doc.zOrderTopLevel()` filtrado pelo mesmo predicado da tabela acima, na ordem do
  vetor (fundo → frente, conforme `document_model.h:448`). Objetos não top-level (filhos de grupo,
  máscaras) só são alcançáveis por `objectId` explícito — declarado, não é regra nova.
- `ThisLayer`/`OtherLayers` com `targetLayer == 0` → vetor vazio, `false` (mesma regra).

`move`, `remove` e `setZOrder` passam a resolver com `resolveObjectIndex(p.objectId, p.scope,
p.targetLayer)` — nenhuma delas força mais `Scope::AllPage`. As demais validações existentes
(objeto inexistente, `locked()`, transição z fora dos limites, transform inalterado) permanecem e
produzem `lastOperationSucceeded() == false` sem efeito.

### 3. R5 — `applyProperties` (escrita) ao lado de `getProperties` (leitura)

`getProperties` continua **somente leitura** e inalterado (objeto inexistente → `valid=false`,
`objectId=0`, `false`). A edição entra por uma API nova e explícita:

```cpp
// Aplica propriedades absolutas de posição (mm) e a camada de destino.
// Retorna false (sem efeito) se a validação falhar. Espelha em lastOperationSucceeded().
bool applyProperties(ObjectId id, const ObjectProperties& props);
```

Reaproveita `ObjectProperties` (sem novo tipo):

| Campo | Leitura (`getProperties`) | Escrita (`applyProperties`) |
|---|---|---|
| `objectId` | preenchido | ignorado (prevalece o parâmetro `id`) |
| `name`, `type`, `valid` | preenchidos | **ignorados** (renomear/mudar tipo não é R5) |
| `xMm`, `yMm` | posição atual em mm | posição **absoluta** de destino em mm |
| `layerId` | camada dona atual | camada de destino; **`0` = não alterar camada** |

Validação (toda antes de qualquer mutação; falha → `false`, `lastOperationSucceeded()==false`,
documento não marcado, undo não tocado):

1. `id != 0` e `m_doc.object(id) != nullptr` e `m_doc.currentPage() != nullptr`.
2. `!obj->locked()` (mesma regra de `move`; objeto travado não é editado).
3. Se `props.layerId != 0 && props.layerId != obj->layerId()`:
   `m_doc.layer(props.layerId) != nullptr`. A camada é validada no conjunto de camadas do
   documento (`Document::layerOrder()`); pertencer à lista `Page::layers()` **não** é exigido
   por esta ADR (o conjunto de camadas é do documento — `document_model.h:430-434`).

Aplicação da posição (unidades explícitas, `kMmToPt = 360/127`, mesma constante de F-003 R3):

```
targetDx = props.xMm * (360/127)   // pt
targetDy = props.yMm * (360/127)   // pt
after    = before * QTransform::fromTranslate(targetDx - before.dx(), targetDy - before.dy())
```

Pós-condições testáveis:

- `after.dx() == props.xMm * 360/127` e `after.dy() == props.yMm * 360/127` (tolerância `1e-9` pt).
- `m11`, `m12`, `m21`, `m22` de `before` preservados (só translação muda).
- `getProperties(id)` devolve de volta os mesmos `xMm`/`yMm` (round-trip com `kPtToMm = 127/360`).

Aplicação da camada (quando `props.layerId != 0 && != obj->layerId()`):

- `m_doc.layer(camadaAntiga)->removeObject(id)` (se a camada antiga existir no documento);
- `m_doc.layer(camadaNova)->addObject(id)` (append ao fim da lista de objetos da camada);
- `obj->setLayerId(camadaNova)`.
- Memberships em **outras** camadas não são alteradas (o modelo admite múltiplas — ver
  `DeleteObjectsCommand::layerPerObject`, `undo.h:44-45`). Declarado: "mudar de camada" troca a
  camada dona e a lista da camada antiga/nova, não limpa memberships alheias.

No-op: se o delta de posição for exatamente zero e a camada não mudar → retorna `true`,
`lastOperationSucceeded()==true`, **não** marca `modified()` e **não** empilha comando.

### 4. Transação única (undo/redo) sem tocar na UI

- `applyProperties` é transacional **quando** `m_undoStack != nullptr` (`setUndoStack`): empilha
  **um único** comando composto `ApplyPropertiesCommand` e aplica as mudanças. Sem `UndoStack`,
  aplica direto e marca `modified(true)` (mesma política de `move`/`remove`).
- `ApplyPropertiesCommand` (privado em `object_manager.cpp`, derivado de `Command` de `undo.h`)
  captura, na construção: `id`, `before`/`after` (`QTransform`), `beforeLayerId`/`afterLayerId`,
  `beforeIndex` = índice de `id` em `beforeLayer->objects()` e `afterIndex` = índice em
  `afterLayer->objects()` (após a inserção), mais `layerChanged`.
  - `undo(doc)`: `setTransform(before)`; se `layerChanged`, `afterLayer->removeObject(id)`,
    `beforeLayer->insertObjectAt(beforeIndex, id)`, `obj->setLayerId(beforeLayerId)`;
    `doc.setModified(true)`.
  - `redo(doc)`: `setTransform(after)`; se `layerChanged`, `beforeLayer->removeObject(id)`,
    `afterLayer->insertObjectAt(afterIndex, id)`, `obj->setLayerId(afterLayerId)`;
    `doc.setModified(true)`.
  - `description()`: `"Object properties"`.
  - Nenhum `Command` novo em `undo.h` é necessário; o comando é local ao módulo e usa
    `Layer::insertObjectAt` / `Layer::removeObject` (`document_model.h:378-380`).
- Um `Ctrl+Z` restaura posição **e** camada (índice incluso); um `Ctrl+Y` reaplica ambas. É esta
  a exigência de R5.3 ("mudanças aplicadas transacionalmente") para a camada de modelo.
- **UI:** esta ADR não cria, renomeia, move nem reestiliza controle algum. Se existir um controle
  já presente em `src/ui/` que edite posição/camada, ele passa a chamar `applyProperties`; se não
  existir, o implementador **reporta bloqueio** em vez de criar diálogo/menu/atalho.

### 5. O que fica fora (explícito e verificável)

| Item | Razão |
|---|---|
| Diálogo/menu "Gerenciar Objetos" (`Objetos:/Ação:/Camada alvo:/Posição X/Y`) | **CAP-20261125-04 é negativo**: não existe na v24.03.10017 (`CAP-20261125-04.md:66-83`). Nada é criado. |
| Qualquer menu, atalho, botão ou painel novo | LEI MÁXIMA da UI + `AGENTS.md` §0/§12: só conectar controle existente; ausência → bloqueio. |
| Fallback de camada em `Outras camadas` sem outras camadas (spec §9 item 5) | Continua **lacuna declarada**; `thisLayer`/`otherLayers` com `targetLayer==0` falham, sem substituição. |
| Renomear objeto / mudar `ObjectType` por R5 | Spec R5.2 cita "Tipo de objeto" como campo exibido; tipo não é editável nesta ADR. |
| Seleção múltipla com tipos mistos (spec §9 item 4) | Não testado contra o original; `objectsInScope` fornece o conjunto, mas a compatibilidade por tipo permanece fora. |
| Mensagens de erro/feedback de UI (E1–E5) | Nenhuma mensagem capturada; API retorna `bool` + `lastOperationSucceeded()`. |
| Unidade configurável (`mm` vs `pt` na UI) | Spec §9 item 7 em aberto; modelo usa mm na API e pt no `QTransform` (constante `360/127`). |

### 6. Alternativas descartadas

1. **Inferir a camada corrente do painel Layers** (usar "camada ativa" implícita). Descartada:
   `Document` não expõe camada corrente (nenhum `currentLayer`/`activeLayer` em `src/document/`) e
   a UI é imutável; inferir criaria estado inexistente e não testável.
2. **`targetLayer` como nome de camada** (`QString`). Descartada: `Layer::id()` é estável e único
   (`document_model.h:360`); nomes podem repetir e a UI não é fonte de verdade.
3. **`ThisLayer`/`OtherLayers` com `targetLayer == 0` caindo em `AllPage`.** Descartada: é
   exatamente o fallback que a spec §9 item 5 deixa em aberto; inventaria regra.
4. **`applyProperties` só de transformação, deixando a camada para a UI.** Descartada: R5.2 exige
   `Camada`; sem ela a regra continua reprovada.
5. **Dois comandos de undo (transform + membership).** Descartada: R5.3 exige transação única; dois
   comandos produzem `Ctrl+Z` parcial e estado intermediário inconsistente.
6. **Criar um `ObjectPropertiesCommand` público em `undo.h`.** Descartada: ampliaria contrato
   compartilhado (exigiria ADR própria de contrato entre módulos); o comando composto vive em
   `object_manager.cpp`, que já é dono da operação.

### 7. Consequências — arquivos afetados

| Arquivo | Mudança |
|---|---|
| `src/document/object_manager.h` | `Scope` antes de `Params`; `Params::scope = Scope::AllPage`; sobrecarga de `resolveObjectIndex` com `targetLayer`; `objectsInScope`; `applyProperties`. |
| `src/document/object_manager.cpp` | `resolveObjectIndex` com tabela de escopo; `objectsInScope`; `move`/`remove`/`setZOrder` usando `p.scope`/`p.targetLayer`; `applyProperties` + `ApplyPropertiesCommand`. |
| `tests/unit/test_object_manager.cpp` | Casos novos de R1 (4 escopos + propagação às 3 ações) e R5 (posição absoluta, camada, undo único, falhas, no-op). |
| `src/document/undo.h`, `document_model.h/.cpp` | **Não modificados** — `Layer::insertObjectAt`, `removeObject`, `setLayerId`, `zOrderTopLevel`, `selectedObjects` já bastam. |
| `CMakeLists.txt` | Sem mudança (nenhum arquivo novo). |

Risco: médio-baixo. A mudança de escopo altera o caminho de `move`/`remove`/`setZOrder`, mas o
default `AllPage`/`targetLayer = 0` preserva os chamadores e testes atuais. `getProperties`
permanece idêntico; `applyProperties` é aditivo. Sem migração de dados: o modelo e o formato
serializado não mudam.

### 8. Testes exigidos (contrato verificável)

R1 — escopo:

1. `ThisLayer` com `targetLayer = L1`: objeto em `L1` resolve; objeto em `L2` → `0`/`false`.
2. `OtherLayers` com `targetLayer = L1`: objeto em `L2` resolve; objeto em `L1` → `0`/`false`.
3. `ThisLayer` e `OtherLayers` com `targetLayer == 0` → `0`/`false` (sem fallback).
4. `move` com `scope = Selected`: objeto não selecionado → `false` e transform intacto; selecionado
   → transform deslocado.
5. `move`/`remove`/`setZOrder` com `scope = ThisLayer` e camada divergente → `false`, sem efeito
   (transform/objeto/ordem intactos).
6. `objectsInScope`: conteúdo e ordem (fundo→frente) para os quatro escopos; vazio com
   `targetLayer == 0` em `ThisLayer`/`OtherLayers`.

R5 — propriedades:

7. `applyProperties` a partir de transform arbitrário (ex.: `translate(7,-2)` já presente) com
   `xMm = 10`, `yMm = 20` → `dx == 10*360/127`, `dy == 20*360/127`, partes lineares preservadas.
8. `applyProperties` com `layerId` novo → `obj->layerId()` novo, camada antiga não lista mais o id,
   camada nova lista exatamente uma vez; membership em terceira camada preservada.
9. `applyProperties` com `id` inexistente / `layerId` inexistente / objeto `locked()` → `false`,
   `modified()` inalterado, sem comando empilhado.
10. Com `UndoStack`: um único `undo` restaura transform **e** camada (com índice) ; um `redo`
    reaplica ambas. `canUndo()` consumido por uma única operação.
11. Sem `UndoStack`: aplica, retorna `true`, marca `modified()`; `canUndo` não existe/não muda.
12. No-op (mesma posição e mesma camada) → `true`, `modified()` inalterado, undo não cresce.
13. `getProperties` pós-`applyProperties` devolve `xMm`/`yMm`/`layerId` aplicados.

## Mapeamento binário → ArtPlus

| Função (Ghidra) | Classe/método ArtPlus | Observação |
|---|---|---|
| `0x180017220` | `ObjectManager::resolveObjectIndex` / `objectsInScope` (ancoragem do visitor) | `EndVisit@VisitorBase@ArtDoc` — fim de travessia; enumera conjunto do escopo |
| `0x1800196B0` | `ObjectManager::getProperties()` | `GetProperties@ActionGroup@ArtDoc` — leitura; xrefs `0x180378084`, `0x180378090`, `0x180378774` |
| `0x1800197E0` | `ObjectManager` (navegação por ponteiro) | `Object@ElementAttribute@DocumentGraph` |
| `0x180019900` | `ObjectManager::resolveObjectIndex()` | `GetObjectIndex@Location@ArtDoc` — índice/locação usados por R1/R2/R4 |
| `0x18001A2B0` | `CreateGroupAttribute` (via `ObjectManager`) | `CreateGroupAttribute@OpaqueAttributeCreator@DocumentGraph` |
| `0x18003A7F0` | `ObjectManager::doSelectStroke()` (opcional) | `DoSelectStroke@ElementAttribute@DocumentGraph` |
| `0x18003BB50` | `ObjectManager::move/remove` (ActionGroup) | Estrutura de ação em grupo |

> `applyProperties` não tem função binária dedicada mapeada nesta evidência. Ele é o lado de
> escrita do par cuja leitura é `GetProperties@ActionGroup@ArtDoc` (R5) e reutiliza as operações
> de transformação (R2/`SetTransformation`, F-001 R7) e de membership já modeladas. A lacuna de
> evidência está declarada: R5.2–R5.3 descrevem o comportamento, não uma função nomeada.

## Contrato de interface (normativo, revisão 2)

```cpp
class ObjectManager {
public:
    enum class Scope { AllPage, Selected, ThisLayer, OtherLayers };
    enum class ActionZ { BringFront, SendBack };

    struct Params {
        ObjectId objectId = 0;
        QString action;
        double dxMm = 0.0;
        double dyMm = 0.0;
        LayerId targetLayer = 0;
        Scope scope = Scope::AllPage;
        bool undoable = true;
    };

    struct ObjectProperties {
        ObjectId objectId = 0;
        QString name;
        ObjectType type = ObjectType::Path;
        LayerId layerId = 0;
        double xMm = 0.0;
        double yMm = 0.0;
        bool valid = false;
    };

    explicit ObjectManager(ArtPlus::Document& doc);
    void setUndoStack(UndoStack* undoStack);

    ObjectId resolveObjectIndex(ObjectId refId, Scope scope, LayerId targetLayer) const;
    ObjectId resolveObjectIndex(ObjectId refId, Scope scope) const;
    std::vector<ObjectId> objectsInScope(Scope scope, LayerId targetLayer) const;

    void move(const Params& p);
    void remove(const Params& p);
    void setZOrder(const Params& p, ActionZ action);

    ObjectProperties getProperties(ObjectId objId) const;          // leitura
    bool applyProperties(ObjectId id, const ObjectProperties& props); // escrita (R5)

    bool lastOperationSucceeded() const;
private:
    ArtPlus::Document& m_doc;
    UndoStack* m_undoStack = nullptr;
    mutable bool m_lastSuccess = false;
};
```

## Estado

**aprovado** (revisão 2).

Esta ADR fecha o contrato de R1 e R5 sem criar UI e sem inventar fallback: escopo é sempre
explícito (`scope` + `targetLayer`), `ThisLayer`/`OtherLayers` sem camada falham, a escrita de
propriedades é uma API única transacional (transform + membership) e a leitura permanece em
`getProperties`. As lacunas da spec (§9 itens 1, 2, 3, 4, 5, 6, 7, 8, 9) seguem declaradas e não
são pré-requisito para implementar este contrato. Implementação e reauditoria ficam a cargo do
orquestrador, respeitando o HALT vigente para F-009 (`docs/agents/HALT.md`).
