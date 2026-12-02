---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
id_evidencia: GHIDRA-DocumentAutomationEngine-xrefs
confianca: media
---

# Xrefs — DocumentAutomationEngine.dll (v24.03.10017)

- Total de xrefs de dados resumidos: 5784 no script Ghidra (`raw/xrefs.csv`, iterando DefinedData).
- Call graph resumido: 6360 arestas (`raw/callgraph.csv`).
- Chaves para F-011: callers e callees das funções exportadas relevantes.

## Funções com callers internos relevantes

### `AutomationEngineModule` — 0x18000a8b0

- Callers (internal): `Create @ 0x18000b880` (UNCONDITIONAL_CALL, 0x18000b8a9 → 0x18000b880). Auxiliares: `FUN_18000b610` @ 0x18000b610 (destrutor do helper em 0x18000b676).
- Callees (internas): `FUN_1800099e0`, `FUN_180058ab0`, `FUN_180058570`, `FUN_180056d90`, `FUN_18005fef0`, `FUN_1800607d0`, `FUN_180062600`, `FUN_1800647f0`, `FUN_180066fa0`, `FUN_1800671d0`, `FUN_180067d20`, `FUN_180067ec0`.
- Callers externos: `__BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__ @ 0x1800097e0` (via vbase), `Instance`, `Register`, `RegisterURIMappingCallbacks`, `Module`, `DocumentListener`, `RegisterURIExistsCallback`, `RegisterCategory`.

### `~AutomationEngineModule` — 0x18000b2e0

- Callers: `FUN_18000b610 @ 0x18000b610` (UNCONDITIONAL_CALL); via vbase: `_AutomationEngineModule @ 0x18000b5c0` (0x18000b5cd → 0x18000b5c0).
- Callees: `FUN_18000b610`, destrutor base, free, `__security_check_cookie`.

### `Create` — 0x18000b880

- Callers: nenhum interno nomeado (external via PE loader). Chama o módulo de framework (`ArtDoc::Module`).

### `RegisterWorkflowCategory` — 0x18000bbb0

- Callers: nenhum interno nomeado. Auxiliares internos: FUNs de registro de categoria.

### `GetWorkflows` — 0x180066700

- Callers: nenhum interno nomeado.

### `GetWorkflowParameters` — 0x1800666a0

- Callers: nenhum interno nomeado.

### `LoadWorkflowVariables` — 0x180065c50

- Callers: nenhum interno nomeado.

### `SetJobID` — 0x180065d60 / `SetTaskID` — 0x180065dd0 / `SyncResources` — 0x180065b30

- Callers: nenhum interno nomeado.

## Xrefs de entrada/outra direção por função (resumo)

| Função | VA | Callers internos (mencionados) | Callees internos (mencionados) |
|---|---|---|---|
| `AutomationEngineModule` ctor | 0x18000a8b0 | Create @0x18000b880 | FUNs 0x18000b610, 0x1800099e0, 0x180058ab0, 0x180058570, 0x180056d90, 0x18005fef0, 0x1800607d0, 0x180062600, 0x1800647f0, 0x180066fa0, 0x1800671d0, 0x180067d20, 0x180067ec0 |
| `~AutomationEngineModule` | 0x18000b2e0 | FUN_18000b610 @0x18000b610; vbase @0x18000b5c0 | FUN_18000b610, base |
| `Create` | 0x18000b880 | (external) | módulo ArtDoc::Module |
| `RegisterWorkflowCategory` | 0x18000bbb0 | (n/a) | FUNs registro |
| `GetWorkflows` | 0x180066700 | (n/a) | (n/a) |
| `GetWorkflowParameters` | 0x1800666a0 | (n/a) | (n/a) |
| `LoadWorkflowVariables` | 0x180065c50 | (n/a) | (n/a) |
| `SetJobID` | 0x180065d60 | (n/a) | (n/a) |
| `SetTaskID` | 0x180065dd0 | (n/a) | (n/a) |
| `SyncResources` | 0x180065b30 | (n/a) | (n/a) |

## Xrefs de saída — funções externas relevantes

- `FUN_18000b610` chama (externos): `Instance`, `Register`, `RegisterURIMappingCallbacks`, `Module`, `DocumentListener`, `RegisterURIExistsCallback`, `RegisterCategory`.
- `FUN_1800099e0` chama `__BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__` @0x1800097e0 (via vbase/loader).
- Os demais FUNs internos chamam helpers de registro (`FUN_...`) que eventualmente chamam funções do framework (ArtDoc::Module/ChangesDispatcher), refletindo a arquitetura módulo-framework.

## Observações

- Xrefs para `Entry Point -> unknown (EXTERNAL)` significam que as funções exportadas também são entry points de módulo no loader BG (via `__BG_INITIALIZATION_FUNCTION_*`).
- RefType UNCONDITIONAL_CALL indica chamadas diretas (inicialização/vt).
- Não houve xrefs de UI/strings de gravação (não existem) para esta DLL.

## Confiança

`media` — xrefs obtidos do decompilador com `ReferenceManager`; entradas `unknown`/DATA indicam que a refatoração de símbolos não nomeou totalmente callees externos. IDs Ghidra de funções-chave registrados: ver `DocumentAutomationEngine__<addr>.md` na mesma pasta.
