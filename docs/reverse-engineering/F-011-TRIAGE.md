# DocumentAutomationEngine.dll — Triagem e mapa de funcionalidades candidatas a F-011

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentAutomationEngine.dll`
- **SHA-256**: `1B2EE5A2D239089B61B277A4BD60C0CD3BB3EC485B8605D42DCC8493C6E5579C`
- **Data da triagem**: 2026-11-26
- **Arquivo de origem (triagem automática prévia)**: `docs/reverse-engineering/DocumentAutomationEngine_AUTO_TRIAGE.md` (gerada 2026-11-19, mas contra binário com hash diferente — ver §1/§5)
- **Arquivos de evidência**: `rag/evidence/F-011/rea/documentautomationengine_identity.md`, `documentautomationengine_strings.md`, `documentautomationengine_rtti.md`
- **Dados brutos**: `rag/sources/DocumentAutomationEngine_die_v240.json`, `..._strings_v240.txt`, `..._rtti_v240.txt`, `..._pefile_v240.txt`

## 1. Identidade do binário

PE64 x64, compilado com MSVC 19.38 (Visual Studio 2022 17.8), assinado (Authenticode PKCS#7), com POGO. 6 seções, 73 exports, 26 DLLs importadas (19 específicas + 7 `api-ms-win-crt-*`), 572 imports resolvidos. ImageBase `0x180000000`. TimeDateStamp `0x65F084EE` (12/03/2024, coerente com v24.03). Detalhes completos em `rag/evidence/F-011/rea/documentautomationengine_identity.md`.

**Discrepância com triagem anterior**: `DocumentAutomationEngine_AUTO_TRIAGE.md` reportava 827432 bytes / SHA-256 `cff9a8cd...`. O binário real em `bg_prog_artpro+_v240` tem 816560 bytes / SHA-256 `1B2EE5A2...`. A triagem anterior foi gerada contra um binário diferente (provavelmente v25) e não deve ser usada como evidência da v24. Esta triagem recalcula tudo a partir do binário real.

**Nota sobre `scripts/inspect_pe.py`**: o script é hardcoded para `ArtPro+.exe` e ignora o argumento; a estrutura PE acima foi extraída com `pefile` diretamente.

## 2. Strings de UI e dados relevantes

O módulo **não contém strings de menu/tooltip/atalho**. É uma biblioteca de backend. As strings relevantes agrupam-se em 4 categorias (detalhes em `rag/evidence/F-011/rea/documentautomationengine_strings.md`):

| Categoria | Evidência estática resumida |
|---|---|
| **Conexão com servidor Automation Engine / DataCenter** | `documentautomationengine.connectionproxy`, `documentautomationengine.connection.alwayspublic`, `Failed to logon :`, `Could not resolve server name`, `Unexpected error setting up the connection.`, `This server does not support tunneled connections…`, `BG_SERVER`, `ServerTreeName`, `Containerserver`, `ElemServer`, `FileServer`, `TicketServer`, `TaskManager`, `LogonServer`, `ScreenServer`, `DGCServer`, `/workspaces/myworkspace` |
| **Sincronização de recursos** | `CancelAllSyncing`, `SyncResources`, `SyncURIFromServer`, `ClearJobAndProductCache`, `IsResourceUpToDate`, `IsLinkUpToDate`, `DataCenterLinkExists`, `MapDataCenterURIToPath`, `MapPathToDataCenterURI`, `OnFileSyncing` |
| **Smart Names (variáveis) por categoria** | `Global (Automation Engine)`, `Job (Automation Engine)`, `Product (Automation Engine)`, `Product Part (Automation Engine)`, `Misc (Automation Engine)`, `Job Barcodes`, `JOBBARCODES`, com campos XML (`<smartid/>`, `<jobid/>`, `<jobduedate…/>`, `<bstpr:productname/>`, `<bstpr:productpartname/>`, etc.) e rótulos legíveis (Job Due Day, Product Name, Ink Names, Barcode Type, etc.) |
| **Impressão, cores, códigos de barras** | `/Site Preferences/Printing Methods`, `PrintingMethod`, `GetDotShapes`, `colorpilot.manage`, `ColorsCMYK`, `ColorsRGB`, `ColorType`, `ColorName`, `ColorBook`, `ColorBookEntry`, `MARKS_AND_SPENCER`, `Marks and Spencer`, `bg_data_marks`, `egBarc:ErrorCorrection`, `AztecErrorCorrection`, `Unexpected value used as Aztec error correction.` |
| **Preferências do módulo** | `documentautomationengine.barcodeproperties`, `documentautomationengine.enableMyWorkspace` |

**Ausências relevantes** (o que NÃO aparece):
- Não há strings `Action List`, `Record`, `Recording`, `Replay`, `Batch`, `Action`, `Workflow Editor`, `Create Action`, `Save Action List`, `Step`, `Loop`.
- A única ocorrência de `WORKFLOW` é a string isolada `WORKFLOWH` (provável fragmento de dados); as funções `GetWorkflows`/`GetWorkflowParameters`/`LoadWorkflowVariables`/`RegisterWorkflowCategory` aparecem como **exports mangled**, não como rótulos de UI.
- Não há rótulos de menu, tooltip ou atalho de teclado.

## 3. RTTI / Classes observadas

Classes/tipos diretamente definidos neste módulo (lista completa em `rag/sources/DocumentAutomationEngine_rtti_v240.txt`, 235 RTTI únicas):

| Tipo (mangled) | Interpretação provável |
|---|---|
| `.?AVAutomationEngineModule@DocumentAutomationEngine@@` | Classe de módulo principal |
| `.?AVModule@ArtDoc@@` | Base genérica de módulo (ArtDoc) |
| `.?AVServerCategory@DocumentAutomationEngine@@` | Categoria Smart Name (servidor) |
| `.?AVJobCategory@DocumentAutomationEngine@@` | Categoria Job |
| `.?AVProductCategory@DocumentAutomationEngine@@` | Categoria Product |
| `.?AVProductPartCategory@DocumentAutomationEngine@@` | Categoria ProductPart |
| `.?AVWorkflowCategory@@` | Categoria Workflow |
| `.?AVJobBarcodesCategory@?A0x...@@` | Categoria JobBarcodes |
| `.?AVDocumentUsageTracker@?A0x...@@` | Tracker de uso de documento |
| `.?AVFileInfoCategory@?A0x...@@` | Categoria FileInfo |
| `.?AVMiscCategory@?A0x...@@` | Categoria Misc |
| `.?AVPathInfoCategory@?A0x...@@` | Categoria PathInfo |
| `.?AVGlobalCategory@?A0x...@@` | Categoria Global |
| `.?AVTaskEngine@Parallel@@`, `.?AVThreadPool@Parallel@@` | Engine e pool de tarefas |
| `.?AVCategory@ArtDoc@@` | Categoria ArtDoc |

Proxies internos (EventBrokerLib, BGMWare, BGTypes, boost): `J_TProxy`, `P_TProxy`, `A_TProxy`, `CFS_TProxy`, `CMS_TProxy`, `CW_TProxy`, `FS_TProxy`, `TM_TProxy`, `VELM_TProxy`, `BGM_TClient`, `BGM_TAuthenticator`, `EB_TSender`, `EB_TListener`, `DB_TFilter`, `DB_TFilterSet`, `BG_TDict`, `BG_TString`, `BG_TList`, `BG_TAny`, `BG_IInterface`, `BG_IThrowable`, `BG_ENoMatchingTreeKey`, `BG_EEntryIsNotASubtree`, `BG_ECouldNotGetFileInfo`, `BG_EException`.

Referências internas (não exportadas, mas visíveis em strings): `AESyncer` (ctor/dtor/cancel/sync/SyncResource/SyncResourceEx/IsResourceUpToDate/GetResourceRoot/IsUpToDate/GetCacheMap), `EB_TListener` (SetConnectionMonitoringEnabled/ConnectionLost/Reconnected), `EB_TSender` (Connect), `TNameProxyProvider` (SetPublicHost), `SmartNameUtils` (SetCFSProxy/SetJobProxy/SetProductProxy/SetContainerProxy/SetFileServerProxy/SetTaskProxy/SetAAProxy/DefineSmartNames/ResetSmartNames), `AT_TTicket` (ctor/GetWorkflowParameters).

## 4. Dependências (imports)

| DLL importada | Papel |
|---|---|
| `Document.dll` (53 símbolos) | Modelo de documento (ArtDoc): Module, Document, Category, Content, ContentTracker, Field, ChangesDispatcher, DocumentListener, URI mapping |
| `VariableEngine.dll` (13) | CDataCategory, ExpandVariables, RegisterCategory, Shutdown, etc. |
| `SmartNames.dll` (25) | TName, TNameProxyProvider, SmartNameUtils (proxy injection) |
| `Ticket.dll` (5) | AT_TTicket (workflow parameters) |
| `EventBrokerLib.dll` (14) | EB_TSender/EB_TListener (broadcast de eventos) |
| `aesynclib.dll` (11) | AESyncer (sync de recursos) |
| `aaserver_c.dll` (23) | A_TProxy (autenticação/login) |
| `BGMWare.dll` (13) | BGM_TClient/BGM_TAuthenticator (backend de conexão) |
| `BGTypes.dll` (149) | Tipos genéricos (BG_TString, BG_TDict, BG_TList, BG_TAny, BG_TObject, exceções) |
| `ExtraBoostFilesystem.dll` (20) | FolderMapping, percent encoding, URI↔path |
| `boost_filesystem.dll` (10) | boost::filesystem::path |
| `Logging.dll` (3) | Guard, HasLevel |
| `WS2_32.dll` (22) | Sockets (boost::asio) |
| `MSVCP140.dll`, `VCRUNTIME140.dll`, `VCRUNTIME140_1.dll`, `api-ms-win-crt-*` | CRT MSVC |
| `KERNEL32.dll` (44) | Threads, eventos, IOCP, SRWLock |

## 5. Candidatos a funcionalidade F-011

O módulo **não** implementa "Action Lists" (isso está em `NDLModelActionList.dll` / `NDLModelActionListTypes.dll`) nem "Batch processing" UI. Ele implementa a **integração do ArtPro+ com o servidor Esko Automation Engine / DataCenter**.

| Candidato | Evidência estática resumida | Força |
|---|---|---|
| **Automation Engine Integration (conexão + Smart Names + sync)** | 73 exports focados em Connect/Disconnect/GetServerVersion/GetAuthenticationMethods/GetMyWorkspaceSettings/GetResourcePathFromServer/GetResourceServerLocation/GetServerURIForPath/HasServerURIMapping/Map*URIToPath/SyncResources/SyncURIFromServer/IsResourceUpToDate/IsLinkUpToDate/DataCenterLinkExists/LinkExists/ClearJobAndProductCache/OnFileSyncing/TouchServer/SetCallbackOnConnectionLost/SetCallbackOnNotification; RTTI `AutomationEngineModule`, `ServerCategory`, `JobCategory`, `ProductCategory`, `ProductPartCategory`, `WorkflowCategory`, `JobBarcodesCategory`, `ConnectionProxy`, `AESyncer`, `SmartNameUtils`, `AT_TTicket`; strings de preferência `documentautomationengine.*`; strings de serviços `BG_SERVER`, `ServerTreeName`, `Containerserver`, `ElemServer`, `FileServer`, `TicketServer`, `TaskManager`, `LogonServer`, `ScreenServer`, `DGCServer`; strings de evento `JobParamUpdated`, `JobParamAdded`, `JobParamDeleted`, `JobUpdated`, `ProductModified` | **Forte**: volume alto e consistente de exports + RTTI + strings de serviço/erro |
| **Smart Names (variáveis de Job/Product/Workflow)** | RTTI `ServerCategory`, `JobCategory`, `ProductCategory`, `ProductPartCategory`, `WorkflowCategory`, `JobBarcodesCategory`, `GlobalCategory`, `FileInfoCategory`, `MiscCategory`, `PathInfoCategory`; funções `RefreshSmartNames`, `GetJobParameters`, `GetProductParameters`, `GetProductPartParameters`, `GetJobBarcodeProperties`, `GetProductBarcodeProperties`, `GetJobInks`, `GetProductPartInks`, `GetWorkflowParameters`, `GetWorkflows`, `LoadWorkflowVariables`, `RegisterWorkflowCategory`; strings de campos XML e rótulos legíveis (Job Due Day, Product Name, Ink Names, Barcode Type, …) | **Forte**: categoria + função + string consistentes |
| **Sincronização de recursos (AESyncer)** | `AESyncDirectory`, `CancelAllSyncing`, `SyncResources`, `SyncURIFromServer`, `IsResourceUpToDate`, `IsLinkUpToDate`, `DataCenterLinkExists`, `LinkExists`, `ClearJobAndProductCache`, `OnFileSyncing`, `OverrideInputFileInfo`, `OverrideInputFilePathInfo`, `OverrideInputFileProductInfo`, `MapDataCenterURIToPath`, `MapLocalURIToDataCenterURI`, `MapPathToDataCenterURI`; RTTI `AESyncer` (ctor/dtor/cancel/sync/SyncResource/SyncResourceEx/IsResourceUpToDate/GetResourceRoot/IsUpToDate/GetCacheMap) | **Forte**: AESyncer é um wrapper completo de sync |
| **Impressão / métodos de impressão** | `AddPrintingMethod`, `RemovePrintingMethod`, `GetPrintingMethods`, `RefreshPrintingMethods`, `GetDotGainCurves`, `GetDotShapes`; string `/Site Preferences/Printing Methods` | **Médio**: subset menor |
| **Códigos de barras / Aztec** | `GetJobBarcodeProperties`, `GetProductBarcodeProperties`; strings `documentautomationengine.barcodeproperties`, `egBarc:ErrorCorrection`, `AztecErrorCorrection`, `Unexpected value used as Aztec error correction.`, `MARKS_AND_SPENCER`, `Marks and Spencer`, `bg_data_marks`, `JOBBARCODES`, `Job Barcodes` | **Médio**: subset de parâmetros de código de barras |
| **CMS database flag** | `CanUserChangeCMSDatabaseFlag`, `IsCMSDatabaseBeingEdited`, `SetCMSDatabaseFlag`, `RemoveCMSDatabaseFlag` | **Baixo**: 4 funções, sem strings de UI |
| **Authentication (login)** | `Connect` (2 overloads), `Disconnect`, `CancelServerAuthentication`, `GetAuthenticationMethods`, `SetCallbackOnConnectionLost`; RTTI `ConnectionProxy`, `A_TProxy`, `BGM_TClient`, `BGM_TAuthenticator`; strings de erro de logon/tunneling | **Médio**: parte do fluxo de conexão |

## 6. Recomendação de mapeamento

Com base no volume e na consistência da evidência estática, a candidata para **F-011** é:

### F-011 = Integração com Automation Engine (conexão, autenticação, sincronização de recursos, Smart Names de Job/Product/Workflow)

**Por quê**: o módulo `DocumentAutomationEngine.dll` é o adaptador de integração do ArtPro+ com o servidor Esko Automation Engine / DataCenter. Ele expõe 73 funções focadas em conectar, autenticar, sincronizar recursos e fornecer metadados (Job, Product, ProductPart, Workflow, JobBarcodes) como Smart Names. A RTTI confirma `AutomationEngineModule`, categorias por tipo de entidade e `ConnectionProxy`/`AESyncer`/`SmartNameUtils`. As strings de preferência `documentautomationengine.*` e de serviços (`BG_SERVER`, `ElemServer`, …) são consistentes com um módulo de integração de servidor, não de UI local.

**Não é**:
- "Action Lists" (gravação/replay de ações) — esse conceito está em `NDLModelActionList.dll` / `NDLModelActionListTypes.dll`, que possuem strings `ACTION/...`, `LayerSelection`, `SeparationSelection`, etc.
- "Batch processing" UI — nenhuma string de batch/replay/loop existe neste binário.
- "Workflow editor" local — `Workflow` aqui refere-se a **workflows do servidor** (Automation Engine), expostos como Smart Names/parâmetros, não a uma UI de edição de workflow.

**Próximos passos**:
1. Importar o módulo no Ghidra 12.2 e localizar vtables de `AutomationEngineModule`, `ConnectionProxy`, `AESyncer`, `ServerCategory`/`JobCategory`/… (endereços VA ainda desconhecidos).
2. Registrar `GHIDRA-DocumentAutomationEngine-0x<addr>` para as funções de `Connect`, `SyncResources`, `RefreshSmartNames`, `RegisterWorkflowCategory`.
3. Captura comportamental (agente `comportamento`) da GUI do ArtPro+ v24: menus "Automation Engine", "Smart Names", "My Workspace", "Printing Methods", sincronização de recursos, login ao servidor — para confirmar quais fluxos são expostos ao usuário e quais parâmetros default.
4. Decisão do orquestrador sobre o escopo final de F-011 (conexão+sync+SmartNames como um bloco, ou sub-features).

## 7. Fato, Hipótese, Desconhecido

### Fato (o que o PE prova)
- `DocumentAutomationEngine.dll` (v24.03.10017, SHA-256 `1B2EE5A2...`) é PE64, MSVC 19.38, assinado (Authenticode), com POGO, 6 seções, 73 exports, 26 DLLs importadas (19 específicas + 7 `api-ms-win-crt-*`).
- Exports incluem `Connect` (2 overloads), `Disconnect`, `CancelServerAuthentication`, `GetAuthenticationMethods`, `GetServerVersion`, `GetMyWorkspaceSettings`, `GetResourcePathFromServer`, `GetResourceServerLocation`, `GetServerURIForPath`, `HasServerURIMapping`, `MapDataCenterURIToPath`, `MapLocalURIToDataCenterURI`, `MapPathToDataCenterURI`, `SyncResources`, `SyncURIFromServer`, `IsResourceUpToDate`, `IsLinkUpToDate`, `DataCenterLinkExists`, `LinkExists`, `ClearJobAndProductCache`, `OnFileSyncing`, `TouchServer`, `SetCallbackOnConnectionLost`, `SetCallbackOnNotification`, `AESyncDirectory`, `CancelAllSyncing`, `RefreshSmartNames`, `LoadWorkflowVariables`, `GetWorkflows`, `GetWorkflowParameters`, `RegisterWorkflowCategory`, `GetJobInfo`, `GetFilteredJobs`, `GetJobParameters`, `GetJobInks`, `GetJobBarcodeProperties`, `GetJobContainers`, `GetProductInfo`, `GetFilteredProducts`, `GetProductParameters`, `GetProductPartInks`, `GetProductPartParameters`, `GetProductBarcodeProperties`, `GetRecentJobs`, `GetRecentProducts`, `GetDotGainCurves`, `GetDotShapes`, `GetPrintingMethods`, `AddPrintingMethod`, `RemovePrintingMethod`, `RefreshPrintingMethods`, `CanUserChangeCMSDatabaseFlag`, `IsCMSDatabaseBeingEdited`, `SetCMSDatabaseFlag`, `RemoveCMSDatabaseFlag`, `SetJobID`, `SetTaskID`, `OverrideInputFileInfo`, `OverrideInputFilePathInfo`, `OverrideInputFileProductInfo`, `GetAuthenticationMethods`.
- RTTI inclui `AutomationEngineModule@DocumentAutomationEngine`, `Module@ArtDoc`, `ServerCategory@DocumentAutomationEngine`, `JobCategory@DocumentAutomationEngine`, `ProductCategory@DocumentAutomationEngine`, `ProductPartCategory@DocumentAutomationEngine`, `WorkflowCategory`, `JobBarcodesCategory`, `DocumentUsageTracker`, `FileInfoCategory`, `MiscCategory`, `PathInfoCategory`, `GlobalCategory`, `TaskEngine@Parallel`, `ThreadPool@Parallel`, `Category@ArtDoc`, `ConnectionProxy` (lambda), `AESyncer`, `J_TProxy`/`P_TProxy`/`A_TProxy`/`CFS_TProxy`/`CMS_TProxy`/`CW_TProxy`/`FS_TProxy`/`TM_TProxy`/`VELM_TProxy`, `BGM_TClient`, `BGM_TAuthenticator`, `EB_TSender`, `EB_TListener`, `DB_TFilter`, `DB_TFilterSet`, `BG_TDict`/`BG_TString`/`BG_TList`/`BG_TAny`, `BG_IInterface`, `BG_IThrowable`, `BG_ENoMatchingTreeKey`, `BG_EEntryIsNotASubtree`, `BG_ECouldNotGetFileInfo`, `BG_EException`.
- Strings de preferência: `documentautomationengine.barcodeproperties`, `documentautomationengine.connectionproxy`, `documentautomationengine.connection.alwayspublic`, `documentautomationengine.enableMyWorkspace`.
- Strings de serviços: `BG_SERVER`, `ServerTreeName`, `Containerserver`, `ElemServer`, `FileServer`, `TicketServer`, `TaskManager`, `LogonServer`, `ScreenServer`, `DGCServer`.
- Strings de evento: `JobParamUpdated`, `JobParamAdded`, `JobParamDeleted`, `JobUpdated`, `ProductModified`.
- Strings de Smart Names: `Global (Automation Engine)`, `Job (Automation Engine)`, `Product (Automation Engine)`, `Product Part (Automation Engine)`, `Misc (Automation Engine)`, `Job Barcodes`, `JOBBARCODES`, com campos XML (`<smartid/>`, `<jobid/>`, `<jobduedate…/>`, `<bstpr:productname/>`, `<bstpr:productpartname/>`, etc.) e rótulos legíveis.
- Strings de código de barras: `egBarc:ErrorCorrection`, `AztecErrorCorrection`, `Unexpected value used as Aztec error correction.`, `MARKS_AND_SPENCER`, `Marks and Spencer`, `bg_data_marks`.
- Strings de impressão: `/Site Preferences/Printing Methods`, `PrintingMethod`, `getDotShapes`, `colorpilot.manage`, `ColorsCMYK`, `ColorsRGB`, `ColorType`, `ColorName`, `ColorBook`, `ColorBookEntry`.
- Strings de erro: `Unknown error (%d)`, `Unknown interop error %d`, `No message text available for error %d`, `asio.misc error`, `throw_on_error`, `Could not resolve server name`, `Unexpected error setting up the connection.`, `Failed to logon :`, `This server does not support tunneled connections…`, `This server does not support AAProxy…`, `Attempting connection with tunneling value: `, `The login succeeded but the server does not support tunneled connections…`.
- Path de build: `E:\Develop\1_sources\ArtProPlus_24.03\Depot\Parallel\Private\Source\TaskQueue.cpp` (confirma v24.03).

### Hipótese (inferência marcada)
- > Hipótese: o módulo é o adaptador de integração do ArtPro+ com o servidor Esko Automation Engine / DataCenter (conexão, autenticação, sync de recursos, Smart Names de Job/Product/Workflow). Confirmar com xrefs no Ghidra e com captura comportamental.
- > Hipótese: `ServerCategory`, `JobCategory`, `ProductCategory`, `ProductPartCategory`, `WorkflowCategory` são os tipos RTTI usados para registrar Smart Names — a integração com workflow/jobs/produtos é central, não um extra. Confirmar com xrefs.
- > Hipótese: `AESyncer` é o wrapper thread-safe de sincronização de recursos (cache map, sync direction, up-to-date check). Confirmar com decompilação.
- > Hipótese: os `Workflow` referidos são **workflows do servidor** (Automation Engine), não uma UI local de edição de workflow. Confirmar com captura comportamental (menus "Automation Engine" / "Smart Names").
- > Hipótese: a triagem AUTO_TRIAGE anterior (827432 bytes / hash `cff9a8cd…`) foi gerada contra v25 ou outra cópia. Confirmar comparando com `C:\Esko\bg_prog_artpro+_v250` se disponível (fora do fluxo ativo).

### Desconhecido (o que não foi medido)
- Desconhecido: endereços VA exatos de cada classe/vtable/export interno — exigem import no Ghidra.
- Desconhecido: quais fluxos de UI do ArtPro+ v24 expõem este módulo (menus "Automation Engine", "Smart Names", "My Workspace", "Printing Methods", login, sync) — nenhuma string de UI de menu foi encontrada; requer captura comportamental (agente `comportamento`).
- Desconhecido: valores default das preferências (`connectionproxy`, `alwayspublic`, `enableMyWorkspace`, `barcodeproperties`) — medir na GUI/config.
- Desconhecido: se o backend real de execução de workflow está neste DLL ou em outro módulo/servidor. A ausência de strings de step/loop aqui não descarta existência.
- Desconhecido: se os caches de sincronização operam apenas em memória ou persistem em disco/servidor.
- Desconhecido: se `MARKS_AND_SPENCER`/`bg_data_marks`/Aztec params correspondem a um cliente específico ou a um perfil genérico de código de barras.

## 8. Conformidade com gates

- SHA-256 do binário real: `1B2EE5A2D239089B61B277A4BD60C0CD3BB3EC485B8605D42DCC8493C6E5579C` (calculado de `bg_prog_artpro+_v240`).
- Versão de referência: `24.03.10017` — confirmada via `scripts/check_version.py` (DIE path de build `ArtProPlus_24.03`).
- Evidência REA em `rag/evidence/F-011/rea/` (3 arquivos) com hash e binário path consistentes.
- **Evidência GHIDRA/CAP pendentes**: este módulo ainda não foi importado no Ghidra (sem `GHIDRA-DocumentAutomationEngine-*`) e não há captura comportamental (sem `CAP-*`). O manifest.json de F-011, portanto, **não foi criado** pelo subagente `rea` (conforme regra: ID `GHIDRA-*` que o `rea` não exportou não entra no manifest). A criação do manifest e a passagem do gate `--stage evidence` dependem dos subagentes `ghidra` e `comportamento`.

### Saída do gate (coletada 2026-11-26)

Comando: `python scripts/gate.py --feature F-011 --stage evidence`

```
HALT ATIVO — escopo bloqueado: F-007 (docs/agents/HALT.md).
(verificação de etapa permitida; avanço só é bloqueado para o escopo acima)
========================================================================
gate.py — verificação factual do pipeline ArtPlus
versão canônica: 24.03.10017
========================================================================
[GATE 0 versão] ok

=== F-011 ===
  estado comprovado: triado
  [GATE 3 evidência] REPROVADO
      - manifest.json ausente
  [GATE 2 spec] REPROVADO
      - spec ausente
  [GATE 2 arquitetura] REPROVADO
      - nenhuma ADR menciona F-011
  [GATE 4 código] REPROVADO
      - spec ausente (não é possível mapear código)
  [GATE 5 testes] REPROVADO
      - nenhum teste cita F-011
  [GATE 6 auditoria] REPROVADO
      - laudo de auditoria ausente (F-011-audit*.md)

HALT ATIVO: verificação registrada; avanço bloqueado só para o escopo.
```

O gate já reconhece o estado `triado` (a triagem está registrada), mas a etapa `evidence` está reprovada por falta de manifest — condição esperada neste ponto do pipeline, já que `GHIDRA-*` e `CAP-*` são de responsabilidade dos subagentes `ghidra` e `comportamento`. Nenhum placeholder foi inserido para "aprovar" o gate.