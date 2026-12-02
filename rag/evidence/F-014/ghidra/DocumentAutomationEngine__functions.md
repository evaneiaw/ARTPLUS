---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
id_evidencia: GHIDRA-DocumentAutomationEngine-functions
confianca: alta
---

# Funções — DocumentAutomationEngine.dll (v24.03.10017)

- Total de funções Ghidra: 2036 (incluindo `FUN_*` não nomeados).
- 73 funções exportadas pela tabela PE (ver `DocumentAutomationEngine__identity.md`).
- Dados brutos: `rag/evidence/F-011/ghidra/raw/functions.csv` (Address,Name,Signature,ReturnType,ParameterCount) e `raw/callgraph.csv` (6360 arestas).
- Todas as endereços são VAs com ImageBase `0x180000000`.

## Funções exportadas (73) — índice navegável

| VA | Nome Ghidra (demangled) | Params | Retorno |
|---|---|---|---|
| 0x18000a8b0 | `AutomationEngineModule::AutomationEngineModule` | 1 | undefined |
| 0x18000b2e0 | `AutomationEngineModule::~AutomationEngineModule` | 1 | void |
| 0x18000b5c0 | `AutomationEngineModule::`vbase destructor` | 1 | void |
| 0x18000b610 | `FUN_18000b610` (ctor helper?) | 2 | AutomationEngineModule* |
| 0x18000b880 | `AutomationEngineModule::Create` | 0 | unique_ptr<ArtDoc::Module> |
| 0x18000bb30 | `AutomationEngineModule::GetName` | 1 | basic_string |
| 0x18000bbb0 | `AutomationEngineModule::RegisterWorkflowCategory` | 1 | void |
| 0x1800097e0 | `__BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__` | 0 | undefined |
| 0x180053f00 | `AESyncDirectory` | 0 | path |
| 0x180053f80 | `CancelAllSyncing` | 0 | void |
| 0x180053fa0 | `DataCenterLinkExists(uri)` | 1 | bool |
| 0x180054210 | `IsLinkUpToDate` | 5 | optional<bool> |
| 0x180054280 | `LinkExists(uri)` | 1 | bool |
| 0x1800542b0 | `MapDataCenterURIToPath` | 3 | optional<path> |
| 0x1800545e0 | `MapLocalURIToDataCenterURI` | 1 | optional<uri> |
| 0x1800546f0 | `MapPathToDataCenterURI` | 1 | optional<uri> |
| 0x180054730 | `OnFileSyncing` | 0 | signal |
| 0x180054de0 | `SyncURIFromServer` | 1 | bool |
| 0x180057be0 | `OverrideInputFileInfo` | 1 | void |
| 0x18005f7c0 | `GetFilteredJobInfo` | 1 | JobInfo |
| 0x18005f990 | `GetFilteredJobs` | 1 | vector<JobInfo> |
| 0x18005f9f0 | `GetJobContainers` | 0 | vector<pair<string,uri>> |
| 0x18005fa40 | `GetJobInfo` | 1 | JobInfo |
| 0x18005fc10 | `GetJobInks` | 1 | vector<Ink> |
| 0x18005fc70 | `GetJobParameters` | 2 | vector<pair<string,string>> |
| 0x18005fcd0 | `GetRecentJobs` | 0 | vector<Job> |
| 0x18005fd20 | `GetServerURIForPath` | 1 | optional<uri> |
| 0x18005fdf0 | `HasServerURIMapping` | 0 | bool |
| 0x18005fe00 | `InJobContainer` | 1 | bool |
| 0x18005fe40 | `SetCallbackOnNotification` | 2 | void |
| 0x180061350 | `OverrideInputFilePathInfo` | 1 | void |
| 0x1800618a0 | `AddPrintingMethod` | 1 | void |
| 0x1800618d0 | `GetPrintingMethods` | 0 | vector<string> |
| 0x180061920 | `RefreshPrintingMethods` | 0 | void |
| 0x180061940 | `RemovePrintingMethod` | 1 | void |
| 0x180061970 | `GetFilteredProductInfo` | 1 | ProductInfo |
| 0x1800619d0 | `GetFilteredProducts` | 1 | vector<ProductInfo> |
| 0x180061a30 | `GetProductInfo` | 1 | ProductInfo |
| 0x180061c20 | `GetProductParameters` | 2 | vector<pair<string,string>> |
| 0x180061c80 | `GetProductPartInks` | 1 | vector<Ink> |
| 0x180061ce0 | `GetProductPartParameters` | 2 | vector<pair<string,string>> |
| 0x180061d40 | `GetRecentProducts` | 0 | vector<Product> |
| 0x180065910 | `CanUserChangeCMSDatabaseFlag` | 0 | optional<bool> |
| 0x180065950 | `GetResourcePathFromServer` | 2 | optional<uri> |
| 0x1800659b0 | `GetResourceServerLocation` | 1 | optional<uri> |
| 0x180065a00 | `IsCMSDatabaseBeingEdited` | 0 | optional<CMSDatabaseFlagInfo> |
| 0x180065a40 | `IsResourceUpToDate` | 1 | optional<bool> |
| 0x180065a90 | `RemoveCMSDatabaseFlag` | 1 | optional<CMSDatabaseFlagResult> |
| 0x180065ae0 | `SetCMSDatabaseFlag` | 1 | optional<CMSDatabaseFlagResult> |
| 0x180065b30 | `SyncResources` | 3 | optional<bool> |
| 0x180065b90 | `GetDotGainCurves` | 0 | vector<string> |
| 0x180065be0 | `GetDotShapes` | 0 | vector<DotShape> |
| 0x180065c30 | `ClearJobAndProductCache` | 0 | void |
| 0x180065c50 | `LoadWorkflowVariables` | 1 | void |
| 0x180065c70 | `OverrideInputFileProductInfo` | 1 | void |
| 0x180065ce0 | `RefreshSmartNames` | 2 | void |
| 0x180065d60 | `SetJobID` | 1 | void |
| 0x180065dd0 | `SetTaskID` | 1 | void |
| 0x1800666a0 | `GetWorkflowParameters` | 1 | vector<pair<string,string>> |
| 0x180066700 | `GetWorkflows` | 0 | vector<string> |
| 0x180012c80 | `GetJobBarcodeProperties` | 1 | vector<BarcodeProperties> |
| 0x180012ca0 | `GetProductBarcodeProperties` | 1 | vector<BarcodeProperties> |
| 0x180014300 | `CancelServerAuthentication` | 0 | void |
| 0x180014310 | `Connect(string, ProxyProvider)` | 2 | ConnectionProperties |
| 0x1800143c0 | `Connect(string, IdentityProvider variant, string, optional<ConnectionType>)` | 4 | ConnectionProperties |
| 0x1800143f0 | `Disconnect` | 0 | void |
| 0x180014400 | `GetAuthenticationMethods` | 2 | vector<AuthenticationMethodProperties> |
| 0x180014420 | `GetMyWorkspaceSettings` | 0 | optional<pair<uri,string>> |
| 0x180014460 | `GetServerVersion` | 0 | optional<ServerVersion> |
| 0x1800144a0 | `SetCallbackOnConnectionLost` | 1 | void |
| 0x180014530 | `TouchServer` | 0 | void |
| 0x180089ff8 | `AutomationEngineModule::kModuleID` | — | int (dado) |
| 0x18008a090 | `??_7AutomationEngineModule...6B@` | — | vftable |
| 0x18008a0a0 | `??_8AutomationEngineModule...7B@` | — | vbtable |

## Funções internas relevantes (não exportadas) — candidatas a F-011

Identificadas por call graph / nome no Ghidra (`raw/functions.csv`):

- `FUN_18000b610` (0x18000b610) — helper de construção do AutomationEngineModule.
- `FUN_18000bc80`, `FUN_1800099e0`, `FUN_1800097e0` — chamadas do ctor (inicialização + segurança).
- `FUN_18005bfe0`, `FUN_180058ab0`, `FUN_180058570`, `FUN_180056d90`, `FUN_18005fef0`, `FUN_1800607d0`, `FUN_180062600`, `FUN_1800647f0`, `FUN_180066fa0`, `FUN_1800671d0`, `FUN_180067d20`, `FUN_180067ec0` — helpers chamados pelo ctor (registro de categorias, URI mapping, document listener).
- `FUN_180054730` (`OnFileSyncing` body) — signal de sincronização de arquivos.
- `FUN_1800795b0` (`__security_check_cookie`), `FUN_18007911c` (`free`), `FUN_1800790e0` — infraestrutura (CRT).

## Mapeamento de funções candidatas a F-011

A spec F-011 (Action List / automação) ainda não existe; abaixo, o mapeamento candidato derivado deste binário. Marcações de inferência explícitas.

| VA | Função | Papel inferido (inferência) | Fonte |
|---|---|---|---|
| 0x18000a8b0 | `AutomationEngineModule` ctor | Construtor do módulo Automation Engine (herança virtual de `ArtDoc::Module`). | export 1 + decompilado |
| 0x18000b880 | `Create` | Factory do módulo (retorna `unique_ptr<ArtDoc::Module>`); ponto de entrada para o framework carregar o módulo. | export 14 + decompilado |
| 0x18000bb30 | `GetName` | Nome do módulo para o framework (`AutomationEngineModule`). | export 30 + decompilado |
| 0x18000bbb0 | `RegisterWorkflowCategory` | Registra a categoria de variáveis de workflow no `ArtDoc`/`VariableEngine`. | export 61 + decompilado |
| 0x1800097e0 | `__BG_INITIALIZATION_FUNCTION_...` | Inicializador estático do módulo (chamado pelo loader BG). | export 73 + decompilado |
| 0x180014310 / 0x1800143c0 | `Connect` (2/4 params) | Conexão ao servidor Automation Engine (proxy/identity provider, tipo de conexão). | exports 12/13 + decompilado |
| 0x1800143f0 | `Disconnect` | Desconexão. | export 16 |
| 0x180014400 | `GetAuthenticationMethods` | Métodos de autenticação do servidor. | export 17 |
| 0x180014460 | `GetServerVersion` | Versão do servidor. | export 42 |
| 0x180066700 | `GetWorkflows` | Lista de workflows disponíveis no servidor. | export 44 + decompilado |
| 0x1800666a0 | `GetWorkflowParameters` | Parâmetros de um workflow. | export 43 + decompilado |
| 0x180065c50 | `LoadWorkflowVariables` | Carrega variáveis de workflow em um documento. | export 51 + decompilado |
| 0x180065d60 | `SetJobID` / 0x180065dd0 `SetTaskID` | Associa job/task IDs ao contexto de execução. | exports 67/68 + decompilado |
| 0x180065b30 | `SyncResources` | Sincroniza recursos (jobs/produtos) entre servidor e cache local. | export 69 + decompilado |
| 0x180053f00 | `AESyncDirectory` | Diretório de sincronização (aesynclib). | export 6 |
| 0x180054de0 | `SyncURIFromServer` | Sync URI do servidor para o documento. | export 70 |
| 0x1800542b0/545e0/546f0 | `Map*URI*` | Mapeamento URI↔path (DataCenter/local). | exports 52-54 |
| 0x18005f7c0..0x180061d40 | `GetFiltered*`/`GetRecent*`/`Get*Info`/`Get*Parameters`/`Get*Inks`/`Get*BarcodeProperties` | Consulta de jobs/produtos, inks, parâmetros, barcodes. | exports 20-38 |
| 0x180065910/65a00/65a90/65ae0 | CMS database flags | Edição de CMS database no servidor. | exports 8/47/62/64 |
| 0x180065b90/65be0 | `GetDotGainCurves`/`GetDotShapes` | Curvas de ganho de ponto / formas de ponto. | exports 18/19 |
| 0x1800618a0/618d0/61920/61940 | `Add/Get/Refresh/RemovePrintingMethod` | Métodos de impressão. | exports 7/31/59/63 |
| 0x180012c80/12ca0 | `GetJob/ProductBarcodeProperties` | Propriedades de barcode de job/produto. | exports 24/32 |
| 0x180065950/659b0 | `GetResourcePathFromServer`/`GetResourceServerLocation` | Localização de recursos no servidor. | exports 39/40 |

## Limites de cobertura

- 2036 funções incluem muitas `FUN_*` não nomeadas; apenas as 73 exportadas e as auxiliares do ctor foram mapeadas.
- Funções de **Action List (gravar/replay)**, **recording** de ações e **step & repeat de ações** **não existem** neste módulo: a busca por `record`/`action` no nome de função retornou 0 ocorrências (ver `raw/functions.csv` filtrado). A gravação de Action List provavelmente vive em `NDLModelActionList.dll` / `NDLModelActionListTypes.dll` (módulos separados, não analisados nesta etapa).
- Portanto, F-011 como "Action List + automação de documento" é **parcialmente** coberto por este módulo: a parte "automação de documento" (conexão/sync/jobs/produtos/workflows) está aqui; a parte "Action List (gravar/replay)" **não** está. Recomendação ao orquestrador: abrir uma análise separada de `NDLModelActionList.dll` para a gravação/replay, ou redefinir F-011 para o escopo "Document Automation Engine".
- Confiança das inferências de papel: `media` (nomes de exports + assinaturas + call graph; sem CAP comportamental de F-011 ainda).

## Confiança

`alta` para a listagem de funções/export/RTTI (dados Ghidra diretos + PE cruzado). `media` para o mapeamento candidato a F-011 (inferência sem spec/CAP).
