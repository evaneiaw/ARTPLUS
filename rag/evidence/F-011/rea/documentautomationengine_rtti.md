# DocumentAutomationEngine.dll — RTTI / Símbolos relevantes (v24)

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentAutomationEngine.dll`
- **SHA-256**: `1B2EE5A2D239089B61B277A4BD60C0CD3BB3EC485B8605D42DCC8493C6E5579C`
- **Export total**: 73 símbolos (listados em `DocumentAutomationEngine_pefile_v240.txt`)
- **RTTI (strings `.?A...`) únicas**: 235 (arquivo `DocumentAutomationEngine_rtti_v240.txt`)

## 1. Classes principais (prefixo `?A<Name>@@...`)

| Tipo (mangled) | Interpretação provável |
|---|---|
| `.?AVAutomationEngineModule@DocumentAutomationEngine@@` | Classe `AutomationEngineModule` dentro de `DocumentAutomationEngine` |
| `.?AVModule@ArtDoc@@` | Módulo de documento genérico (base) |
| `.?AVServerCategory@DocumentAutomationEngine@@` | Categoria Smart Name / servidor |
| `.?AVJobCategory@DocumentAutomationEngine@@` | Categoria Job |
| `.?AVProductCategory@DocumentAutomationEngine@@` | Categoria Product |
| `.?AVProductPartCategory@DocumentAutomationEngine@@` | Categoria ProductPart |
| `.?AVWorkflowCategory@@` | Categoria Workflow |
| `.?AVJobBarcodesCategory@?A0x...@@` | Categoria códigos de barras (JobBarcodes) |
| `.?AVDocumentUsageTracker@?A0x...@@` | Tracker de uso de documento |
| `.?AVFileInfoCategory@?A0x...@@` | Categoria FileInfo |
| `.?AVMiscCategory@?A0x...@@` | Categoria Misc |
| `.?AVPathInfoCategory@?A0x...@@` | Categoria PathInfo |
| `.?AVGlobalCategory@?A0x...@@` | Categoria Global |
| `.?AVTaskEngine@Parallel@@`, `.?AVThreadPool@Parallel@@` | Engine e pool de tarefas |
| `.?AVCategory@ArtDoc@@` | Categoria ArtDoc (ArtDoc base) |

## 2. Proxies e tipos backend (exportados por dependências)

| Proxy/Tipo | DLL / Origem |
|---|---|
| `.?AVJ_TProxy@@`, `.?AVP_TProxy@@`, `.?AVA_TProxy@@`, `.?AVCFS_TProxy@@`, `.?AVCMS_TProxy@@`, `.?AVCW_TProxy@@`, `.?AVFS_TProxy@@`, `.?AVTM_TProxy@@`, `.?AVVELM_TProxy@@`, `.?AVBGM_TClient@@`, `.?AVBGM_TAuthenticator@@` | EventBrokerLib / BGMWare |
| `.?AVEB_TSender@@`, `.?AVEB_TListener@@`, `.?AVDB_TFilter@@`, `.?AVDB_TFilterSet@@` | EventBrokerLib |
| `.?AVBG_TDict@@`, `.?AVBG_TString@@`, `.?AVBG_TList@@`, `.?AVBG_TAny@@` | BGTypes.dll |
| `.?AVBG_IInterface@@`, `.?AVBG_IThrowable@@`, `.?AVBG_ENoMatchingTreeKey@@`, `.?AVBG_EEntryIsNotASubtree@@`, `.?AVBG_ECouldNotGetFileInfo@@` | BGTypes.dll |
| `.?AVBG_EException@@`, `.?AVBG_ECouldNotGetFileInfo@@` | BGTypes.dll |

## 3. Exports principais (73 funções — vistas em `DocumentAutomationEngine_pefile_v240.txt`)

| Função | Assinatura resumida | Papel provável |
|---|---|---|
| `?AESyncDirectory@DocumentAutomationEngine@@YA?AVpath@filesystem@boost@@XZ` | path | Sync de recursos |
| `?AddPrintingMethod@DocumentAutomationEngine@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z` | string | Adicionar método de impressão |
| `?CanUserChangeCMSDatabaseFlag@DocumentAutomationEngine@@YA?AV?$optional@_N@std@@XZ` | bool | Flag CMS DB |
| `?CancelAllSyncing@DocumentAutomationEngine@@YAXXZ` | void | Cancel sync |
| `?CancelServerAuthentication@DocumentAutomationEngine@@YAXXZ` | void | Cancel auth |
| `?ClearJobAndProductCache@DocumentAutomationEngine@@YAXXZ` | void | Limpar cache |
| `?Connect@DocumentAutomationEngine@@YA?AUConnectionProperties@1@...` | struct | Conexão |
| `?Create@AutomationEngineModule@DocumentAutomationEngine@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ` | unique_ptr | Factory module |
| `?DataCenterLinkExists@DocumentAutomationEngine@@YA_NAEBVuri@2network@boost@@@Z` | uri | Existe link |
| `?Disconnect@DocumentAutomationEngine@@YAXXZ` | void | Desconectar |
| `?GetAuthenticationMethods@DocumentAutomationEngine@@YA...` | vector<AuthMethod> | Métodos auth |
| `?GetDotGainCurves@...`, `?GetDotShapes@...`, `?GetFilteredJobs@...`, `?GetFilteredProducts@...` | vector | Dados filtrados |
| `?GetJobBarcodeProperties@...`, `?GetJobInks@...`, `?GetJobInfo@...`, `?GetJobParameters@...` | vector | Parâmetros job |
| `?GetMyWorkspaceSettings@...`, `?GetPrintingMethods@...`, `?GetProductInfo@...`, `?GetRecentJobs@...`, `?GetRecentProducts@...` | optional/vector | Configurações |
| `?GetResourcePathFromServer@...`, `?GetResourceServerLocation@...`, `?GetServerURIForPath@...`, `?GetServerVersion@...` | optional | Dados server |
| `?GetWorkflowParameters@...`, `?GetWorkflows@...` | vector/optional | Parâmetros/workflows |
| `?HasServerURIMapping@...`, `?InJobContainer@...`, `?IsCMSDatabaseBeingEdited@...`, `?IsLinkUpToDate@...`, `?IsResourceUpToDate@...`, `?LinkExists@...`, `?LoadWorkflowVariables@...` | bool/optional | Serversync |
| `?MapDataCenterURIToPath@...`, `?MapLocalURIToDataCenterURI@...`, `?MapPathToDataCenterURI@...`, `?OnFileSyncing@...`, `?OverrideInputFileInfo@...`, `?OverrideInputFilePathInfo@...`, `?OverrideInputFileProductInfo@...` | optional/bool | Mapeamento |
| `?RefreshPrintingMethods@...`, `?RefreshSmartNames@...`, `?RegisterWorkflowCategory@...`, `?RemoveCMSDatabaseFlag@...`, `?RemovePrintingMethod@...`, `?SetCMSDatabaseFlag@...` | bool/optional | Workflow/printing |
| `?SetCallbackOnConnectionLost@...`, `?SetCallbackOnNotification@...`, `?SetJobID@...`, `?SetTaskID@...`, `?SyncResources@...`, `?SyncURIFromServer@...`, `?TouchServer@...`, `?kModuleID@...` | mixed | Internos |

## 4. Referências internas (não exportadas, mas visíveis em strings)

- `??0AESyncer@@QEAA@AEBVBG_TString@@0@Z` — AESyncer ctor
- `??1AESyncer@@QEAA@XZ` — AESyncer dtor
- `?cancel@AESyncer@@QEAAXXZ`, `?sync@AESyncer@@QEAA?AVBG_TString@@AEBVBG_TURL@@_N@Z` — ops sincronismo
- `?SetConnectionMonitoringEnabled@EB_TListener@@QEAAX_N@Z`, `?ConnectionLost@EB_TListener@@MEAAXXZ`, `?Reconnected@EB_TListener@@MEAAXXZ` — Listener de conexão
- `?Connect@EB_TSender@@UEAAAEAV1@AEBVBG_TString@@@Z` — Sender de eventos
- `?SetPublicHost@TNameProxyProvider@@QEAAXAEBVBG_TString@@@Z` — Provider Smart Names

## 5. RTTI externo — boost, std, asio

A lista completa inclui:
- Exceções `boost::system`, `boost::asio`
- `std::exception`, `std::runtime_error`, `std::bad_alloc`, `std::bad_cast`
- Lambdas das funções `?1???0AutomationEngineModule@...`, `?FK@??Logon@?A0x...`, `?1???0ConnectionProxy@...`
- Parsers Boost.Spirit (`?AV?$parser_binder...`)

Isso confirma que o módulo depende fortemente de **Boost** (system, filesystem, asio, spirit) e **STL** (exceções, containers, smart pointers).

## Hipótese

> Hipótese: a classe principal do módulo é `AutomationEngineModule<DocumentAutomationEngine>`, com identificador estático `kModuleID` (`?kModuleID@AutomationEngineModule@DocumentAutomationEngine@@2HB`). Exporta `Create` (`?Create@AutomationEngineModule@DocumentAutomationEngine@@SA?AV...`) e `RegisterWorkflowCategory`. O módulo conecta o ArtPro+ ao servidor Automation Engine/DataCenter via `ConnectionProxy` e `Smart Names`.

> Hipótese: `ServerCategory`, `JobCategory`, `ProductCategory`, `ProductPartCategory`, `WorkflowCategory` são os tipos RTTI usados para registrar Smart Names — a integração com workflow/jobs/produtos é central, não um extra. Confirmação necessária com Ghidra xrefs e captura comportamental.

## Desconhecido

- Desconhecido: endereços VA exatos de cada classe/vtable — exigem import Ghidra.
- Desconhecido: qual backend executa o "workflow" real — se está em `DocumentAutomationEngine.dll`, em outro módulo ou no servidor Automation Engine. A ausência de strings de "step/loop" aqui não descarta existência.
- Desconhecido: se os caches de sincronização (`SyncResources`, `SyncURIFromServer`, `ClearJobAndProductCache`) operam apenas com memória ou persistem em disco/server.