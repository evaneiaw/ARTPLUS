---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
id_evidencia: GHIDRA-DocumentAutomationEngine-identity
confianca: alta
---

# Identidade — DocumentAutomationEngine.dll (v24.03.10017)

## Arquivo e hash

- Caminho: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentAutomationEngine.dll`
- SHA-256: `1B2EE5A2D239089B61B277A4BD60C0CD3BB3EC485B8605D42DCC8493C6E5579C`
- Tamanho: 816560 bytes
- Arquitetura: PE64 x64, MSVC 19.41 (VS 2022 17.11), runtime dinâmico
- ImageBase: `0x180000000`
- EntryPoint (RVA): `0x79b9c` → VA `0x180079b9c`
- DIE/PE: ver `rag/sources/DocumentAutomationEngine_die_v240.json`, `..._inspect_pe_v240.txt`, `..._pefile_v240.txt`
- Triagem prévia: `docs/reverse-engineering/DocumentAutomationEngine_AUTO_TRIAGE.md` (gerada 2026-11-19; **SHA antigo `cff9a8cd...` e tamanho 827432 divergem da v24 atual** — triagem histórica, não usar como evidência da versão-alvo).

> Observação de rastreabilidade: a triagem automática registrou hash/tamanho diferentes do binário atual. Toda evidência Ghidra abaixo foi revalidada contra o binário real em `bg_prog_artpro+_v240` com o hash acima. O projeto Ghidra `F011_DAE` foi criado por importação direta desse arquivo.

## Seções (PE real v24)

| Seção | VA (RVA) | VSize | RawSize | Entropia |
|---|---|---|---|---|
| .text | 0x1000 | 0x8334B | 0x83400 | 6.148 |
| .rdata | 0x85000 | 0x2D90C | 0x2DA00 | 5.444 |
| .data | 0xB3000 | 0x10551 | 0xBE00 | 4.897 |
| .pdata | 0xC4000 | 0x5964 | 0x5A00 | 5.816 |
| .rsrc | 0xCA000 | 0x1E0 | 0x200 | 4.725 |
| .reloc | 0xCB000 | 0x1D94 | 0x1E00 | 5.431 |

Sem sinais de packer/ofuscação: seções normais de MSVC, entropia moderada, RTTI MSVC presente, 73 exports nomeados, import table íntegra. Não houve bloqueio estático.

## Análise Ghidra

- Versão: Ghidra 12.2 PUBLIC, JDK 25 (`C:\Program Files\Eclipse Adoptium\jdk-25.0.5.8-hotspot`)
- Projeto: `H:\Desktop\ArtPlus\tools\ghidra_projects\F011_DAE`
- Programa: `/DocumentAutomationEngine.dll`
- Import + auto-analysis: `INFO REPORT: Analysis succeeded` (55 s), log `tools/ghidra_analysis/f011_import.log`
- Export: script `tools/ghidra_analysis/ExportF011.java`, log `tools/ghidra_analysis/f011_export.log`
- Decompile: script `tools/ghidra_analysis/DecompileF011.java`, log `tools/ghidra_analysis/f011_decompile.log`
- Dados brutos: `rag/evidence/F-011/ghidra/raw/` (functions.csv, imports.csv, rtti.csv, xrefs.csv, strings.csv, callgraph.csv, decompiled/*.md)
- Contagens: 2036 funções, 550 símbolos de import, 1362 símbolos RTTI/vtable/classe, 5784 xrefs de dados, 1264 strings definidas, 6360 arestas de call graph.

## Imports (por DLL, contagem de símbolos)

Fonte: `rag/sources/DocumentAutomationEngine_pefile_v240.txt` (revalidado com o hash acima) e `raw/imports.csv` (Ghidra: 550 símbolos externos).

| DLL | Símbolos | Papel inferido (do namespace dos nomes) |
|---|---|---|
| BGTypes.dll | 149 | tipos base BG (BG_TString, BG_TList, BG_TDict, BG_TURL, BG_EException) |
| MSVCP140.dll | 91 | STL MSVC |
| Document.dll | 53 | ArtDoc::Document, Module, ChangesDispatcher, Content/Field/Category, URI mapping |
| KERNEL32.dll | 44 | sync primitives, completion port, threads, timers |
| aaserver_c.dll | 23 | A_TProxy (login, permissions, GetServerVersionInfo) |
| WS2_32.dll | 22 | sockets/asio |
| boost_filesystem.dll | 10 | boost::filesystem::path |
| ExtraBoostFilesystem.dll | 20 | FolderMapping, URI↔path |
| VariableEngine.dll | 13 | CDataCategory, ExpandVariables, RegisterCategory |
| BGMWare.dll | 13 | BGM_TClient (connection address, user agent, tunneling) |
| aesynclib.dll | 11 | AESyncer (sync, IsUpToDate, SyncResource(Ex)) |
| EventBrokerLib.dll | 14 | EB_TSender/EB_TListener |
| SmartNames.dll | 25 | TName, SmartNameUtils, TNameProxyProvider |
| Ticket.dll | 5 | AT_TTicket, GetWorkflowParameters |
| Logging.dll | 3 | Logging::Guard, HasLevel |
| VCRUNTIME140.dll / VCRUNTIME140_1.dll | 17+1 | CRT / RTTI MSVC |
| API-MS-WIN-CRT-* | 42 aprox. | CRT UCRT |

**Leitura de domínio (inferência fundada nos nomes importados):** o módulo é a ponte entre o ArtPro+ e o Esko Automation Engine / DataCenter — conexão e autenticação, sync de recursos, consulta de jobs/produtos/ink/parâmetros, dot gain/dot shapes, CMS database flags, smart names e **workflows** (`GetWorkflows`, `GetWorkflowParameters`, `LoadWorkflowVariables`, `RegisterWorkflowCategory`). Não há import de `NDLModelActionList.dll`: a gravação/replay de Action List **não** está implementada neste módulo.

## Exports (73, ordenados por ordinal)

Fonte: tabela de exports PE (`rag/sources/..._pefile_v240.txt`) cruzada com `raw/functions.csv` do Ghidra. Endereços abaixo são VAs (ImageBase 0x180000000 + RVA).

| Ord | VA | Nome demangled (abreviado) |
|---|---|---|
| 1 | 0x18000a8b0 | `AutomationEngineModule::AutomationEngineModule` |
| 2 | 0x18000b2e0 | `AutomationEngineModule::~AutomationEngineModule` |
| 3 | 0x18008a090 | `??_7AutomationEngineModule...6B@` (vftable) |
| 4 | 0x18008a0a0 | `??_8AutomationEngineModule...7B@` (vbtable) |
| 5 | 0x18000b5c0 | `AutomationEngineModule::`vbase destructor` |
| 6 | 0x180053f00 | `AESyncDirectory()` |
| 7 | 0x1800618a0 | `AddPrintingMethod(string const&)` |
| 8 | 0x180065910 | `CanUserChangeCMSDatabaseFlag()` |
| 9 | 0x180053f80 | `CancelAllSyncing()` |
| 10 | 0x180014300 | `CancelServerAuthentication()` |
| 11 | 0x180065c30 | `ClearJobAndProductCache()` |
| 12 | 0x180014310 | `Connect(string, ProxyProvider)` |
| 13 | 0x1800143c0 | `Connect(string, IdentityProvider variant, string, optional<ConnectionType>)` |
| 14 | 0x18000b880 | `AutomationEngineModule::Create() -> unique_ptr<ArtDoc::Module>` |
| 15 | 0x180053fa0 | `DataCenterLinkExists(uri const&)` |
| 16 | 0x1800143f0 | `Disconnect()` |
| 17 | 0x180014400 | `GetAuthenticationMethods(string, optional<ConnectionType>)` |
| 18 | 0x180065b90 | `GetDotGainCurves()` |
| 19 | 0x180065be0 | `GetDotShapes()` |
| 20 | 0x18005f7c0 | `GetFilteredJobInfo(uint64)` |
| 21 | 0x18005f990 | `GetFilteredJobs(string)` |
| 22 | 0x180061970 | `GetFilteredProductInfo(uint64)` |
| 23 | 0x1800619d0 | `GetFilteredProducts(string)` |
| 24 | 0x180012c80 | `GetJobBarcodeProperties(path const&)` |
| 25 | 0x18005f9f0 | `GetJobContainers()` |
| 26 | 0x18005fa40 | `GetJobInfo(path const&)` |
| 27 | 0x18005fc10 | `GetJobInks(path const&)` |
| 28 | 0x18005fc70 | `GetJobParameters(path const&, string)` |
| 29 | 0x180014420 | `GetMyWorkspaceSettings()` |
| 30 | 0x18000bb30 | `AutomationEngineModule::GetName() const` |
| 31 | 0x1800618d0 | `GetPrintingMethods()` |
| 32 | 0x180012ca0 | `GetProductBarcodeProperties(path const&)` |
| 33 | 0x180061a30 | `GetProductInfo(path const&)` |
| 34 | 0x180061c20 | `GetProductParameters(path const&, string)` |
| 35 | 0x180061c80 | `GetProductPartInks(path const&)` |
| 36 | 0x180061ce0 | `GetProductPartParameters(path const&, string)` |
| 37 | 0x18005fcd0 | `GetRecentJobs()` |
| 38 | 0x180061d40 | `GetRecentProducts()` |
| 39 | 0x180065950 | `GetResourcePathFromServer(string, string)` |
| 40 | 0x1800659b0 | `GetResourceServerLocation(string)` |
| 41 | 0x18005fd20 | `GetServerURIForPath(path const&)` |
| 42 | 0x180014460 | `GetServerVersion()` |
| 43 | 0x1800666a0 | `GetWorkflowParameters(string)` |
| 44 | 0x180066700 | `GetWorkflows()` |
| 45 | 0x18005fdf0 | `HasServerURIMapping()` |
| 46 | 0x18005fe00 | `InJobContainer(uri const&)` |
| 47 | 0x180065a00 | `IsCMSDatabaseBeingEdited()` |
| 48 | 0x180054210 | `IsLinkUpToDate(uri, optional, optional, optional, optional)` |
| 49 | 0x180065a40 | `IsResourceUpToDate(string)` |
| 50 | 0x180054280 | `LinkExists(uri const&)` |
| 51 | 0x180065c50 | `LoadWorkflowVariables(string const&)` |
| 52 | 0x1800542b0 | `MapDataCenterURIToPath(Document const*, uri, bool)` |
| 53 | 0x1800545e0 | `MapLocalURIToDataCenterURI(uri)` |
| 54 | 0x1800546f0 | `MapPathToDataCenterURI(path)` |
| 55 | 0x180054730 | `OnFileSyncing()` → boost::signals2::signal |
| 56 | 0x180057be0 | `OverrideInputFileInfo(optional<path>)` |
| 57 | 0x180061350 | `OverrideInputFilePathInfo(optional<path>)` |
| 58 | 0x180065c70 | `OverrideInputFileProductInfo(optional<path>)` |
| 59 | 0x180061920 | `RefreshPrintingMethods()` |
| 60 | 0x180065ce0 | `RefreshSmartNames(int, optional<path>)` |
| 61 | 0x18000bbb0 | `AutomationEngineModule::RegisterWorkflowCategory()` |
| 62 | 0x180065a90 | `RemoveCMSDatabaseFlag(CMSDataFlagType)` |
| 63 | 0x180061940 | `RemovePrintingMethod(string)` |
| 64 | 0x180065ae0 | `SetCMSDatabaseFlag(CMSDataFlagType)` |
| 65 | 0x1800144a0 | `SetCallbackOnConnectionLost(function<void()>)` |
| 66 | 0x18005fe40 | `SetCallbackOnNotification(path, function<void()>)` |
| 67 | 0x180065d60 | `SetJobID(optional<string>)` |
| 68 | 0x180065dd0 | `SetTaskID(optional<string>)` |
| 69 | 0x180065b30 | `SyncResources(string, string, SyncDirection)` |
| 70 | 0x180054de0 | `SyncURIFromServer(uri)` |
| 71 | 0x180014530 | `TouchServer()` |
| 72 | 0x180089ff8 | `AutomationEngineModule::kModuleID` (dado) |
| 73 | 0x1800097e0 | `__BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__` |

Lista completa de nomes mangled: `rag/sources/DocumentAutomationEngine_pefile_v240.txt` seção `=== EXPORTS ===`.

## RTTI / vtable / classes

- 1362 símbolos RTTI/vtable/classe exportados em `raw/rtti.csv`.
- Classe principal: `AutomationEngineModule` (namespace `DocumentAutomationEngine`), vftable em `0x18008a090`, vbtable em `0x18008a0a0`, vftable_meta_ptr em `0x18008a088`. Herança virtual confirmada pela vbtable + `vbase_destructor` exportado (ord 5).
- `ArtDoc::Module` é a classe-base (Create retorna `unique_ptr<ArtDoc::Module>`; `??0Module@ArtDoc` e `??1Module@ArtDoc` importados). Inferência: `AutomationEngineModule : virtual ArtDoc::Module`.
- Outras classes com vtable: `DocumentUsageTracker` (`0x18008a410`), `exception`, `bad_alloc`, `bad_array_new_length`, `runtime_error`, `system_error_category`, `interop_error_category`, `misc_category`, `clone_base`, `system_error` — todas em `raw/rtti.csv`.
- Nomes RTTI demangled não inventados: o padrão `??_7<Cls>@@6B@` (vftable) e `??_8<Cls>@@7B@` (vbtable) é do MSVC; a presença é observada diretamente na tabela de exports e nos símbolos Ghidra.

## Strings de domínio observadas

De `rag/sources/DocumentAutomationEngine_strings_v240.txt` e `raw/strings.csv` (1264 strings definidas no Ghidra):

- `Document Automation Engine task queue` — fila de tarefas do motor (válido como nome interno).
- `documentautomationengine.barcodeproperties`, `documentautomationengine.connectionproxy`, `documentautomationengine.connection.alwayspublic`, `documentautomationengine.enableMyWorkspace` — chaves de configuração.
- `Unexpected error setting up the connection.`, `Failed to logon :`, `Unknown interop error %d`, `No message text available for error %d` — mensagens de erro de conexão/interop.
- `AztecErrorCorrection`, `Unexpected value used as Aztec error correction.`, `egBarc:ErrorCorrection`, `MARKS_AND_SPENCER`, `Marks and Spencer`, `bg_data_marks`, `ColorType`, `ColorName`, `ColorBook`, `ColorBookEntry`, `ColorsCMYK`, `ColorsRGB`, `colorpilot.manage` — domínio de barcodes/marcas/cores do fluxo Automation Engine.
- `https://` — URI de servidor.
- `__BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__` — inicializador do módulo (export 73).

**Não** há strings de UI de gravação/replay de Action List (`Record`, `Play`, `Save List`, diálogo de actions) neste binário. Ver `DocumentAutomationEngine_GHIDRA.md` para o limite de escopo.

## Confiança

`alta` — hash revalidado contra o binário da versão-alvo, PE íntegro (não ofuscado), análise Ghidra completa com logs, exports PE cruzados com nomes/funções Ghidra, RTTI MSVC presente. Inferências de domínio estão marcadas como tal e apoiadas em namespaces de imports/exports.
