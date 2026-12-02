# DocumentAutomationEngine — Ghidra Analysis (F-011)

**Módulo**: `DocumentAutomationEngine.dll`
**Versão de referência**: `24.03.10017` (fonte única válida; `25.03.116` é histórico/outside-of-flow)
**Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentAutomationEngine.dll`
**SHA-256**: `1B2EE5A2D239089B61B277A4BD60C0CD3BB3EC485B8605D42DCC8493C6E5579C`
**Tamanho**: 816,560 bytes
**Engine**: Ghidra 12.2 (headless), JDK 25 (`C:\Program Files\Eclipse Adoptium\jdk-25.0.5.8-hotspot`)

---

## 1. Identidade (Fato — o que o PE prova)

| Campo | Valor |
|---|---|
| Formato | PE64 x64 |
| Compilador | MSVC 19.38 (Visual Studio 2022 17.8) |
| Assinatura | Authenticode PKCS#7 (assinado) |
| Estruturas | POGO |
| Seções | 6 |
| Exports | 73 |
| Imports | 26 DLLs (19 específicas + 7 `api-ms-win-crt-*`) |
| Imports resolvidos | 572 |
| ImageBase | `0x180000000` |
| TimeDateStamp | `0x65F084EE` (12/03/2024) — coerente com v24.03 |
| DWARF/PDB | Ausente (nenhum DWARF/PDB disponível) |
| Origem do código | `E:\Develop\1_sources\ArtProPlus_24.03\Depot\Parallel\Private\Source\TaskQueue.cpp` (confirma v24.03) |

**Descoberta principal (correção de triagem)**: este módulo **não** é Action Lists
(no conceito existe em `NDLModelActionList.dll` / `NDLModelActionListTypes.dll`, que contêm strings como `ACTION/...`, `LayerSelection`, `SeparationSelection`, etc.).
Ele é o **adaptador de integração do ArtPro+ com o servidor Esko Automation Engine / DataCenter**:
conexão/autenticação servidor, sincronização de recursos, mapeamento URI↔path, Smart Names
(Job/Product/ProductPart/Workflow/Barcode), métodos de impressão/cor, DotGain, barcode properties.

---

## 2. Metodologia (Ghidra 12.2 headless, F-011_DAE)

- **Projeto**: `H:\Desktop\ArtPlus\tools\ghidra_projects\F011_DAE`
- **Import**: `analyzeHeadless.bat ... F011_DAE -process DocumentAutomationEngine.dll -noanalysis -scriptPath .../ghidra_analysis -postScript ...`
- **Script de export**: `tools/ghidra_analysis/ExportF011.java` → `rag/evidence/F-011/ghidra/raw/*.csv`
  (`functions.csv`, `imports.csv`, `rtti.csv`, `xrefs.csv`, `strings.csv`, `callgraph.csv`)
- **Scripts de decompilação** (post-scripts):
  - `tools/ghidra_analysis/DecompileF011.java` (15 alvos: init, ctor AutomationEngineModule, dtors, Create, GetName, RegisterWorkflowCategory, Connect@0x180014310, Connect@0x1800143c0, SyncResources, LoadWorkflowVariables, SetJobID, SetTaskID, GetWorkflowParameters, GetWorkflows)
  - `tools/ghidra_analysis/DecompileF011b.java` (alvos adicionais de F-011: GetJobBarcodeProperties, GetProductBarcodeProperties, Disconnect, GetAuthenticationMethods, GetMyWorkspaceSettings, GetServerVersion, SetCallbackOnConnectionLost, AESyncDirectory, DataCenterLinkExists, IsLinkUpToDate, MapDataCenterURIToPath, MapPathToDataCenterURI, SyncURIFromServer, GetJobInks, GetJobParameters, GetServerURIForPath, HasServerURIMapping, AddPrintingMethod, GetPrintingMethods, RefreshPrintingMethods, RemovePrintingMethod, IsResourceUpToDate, GetDotGainCurves, GetDotShapes, RefreshSmartNames)
- **Evidência decompilada**: `rag/evidence/F-011/ghidra/raw/decompiled/<Funcao>__<addr>.md`

## 3. Cobertura estática — tabelas de evidência

### 3.1 Motor/Adaptador `AutomationEngineModule` (Fato)

| Função | VA | RVA | Assinatura | Confiância | Callers (entrada) | Callees (saída) | Strings | Evidência |
|---|---|---|---|---|---|---|---|---|
| `_BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__`, `AutomationEngineModule`, `~AutomationEngineModule`, `vbase_destructor`, `Create`, `GetName` | `0x1800097e0`, `0x18000a8b0`, `0x18000b2e0`, `0x18000b5c0`, `0x18000b880`, `0x18000bb30` | … | — | alta | 4 callers / 26 callees (ctor) | — | — | `rag/evidence/F-011/ghidra/…` |

Foco consolidado (funções registradas no `manifest.json` de F-011 com `GHIDRA-DocumentAutomationEngine-0x…`):

| ID GHIDRA | Função | VA | Confiância | Arquivo evidência |
|---|---|---|---|---|
| `GHIDRA-DocumentAutomationEngine-0x18000a8b0` | AutomationEngineModule (ctor) | `0x18000a8b0` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__18000a8b0.md` |
| `GHIDRA-DocumentAutomationEngine-0x18000b880` | AutomationEngineModule::Create | `0x18000b880` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__18000b880.md` |
| `GHIDRA-DocumentAutomationEngine-0x18000bbb0` | RegisterWorkflowCategory | `0x18000bbb0` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__18000bbb0.md` |
| `GHIDRA-DocumentAutomationEngine-0x180014310` | Connect (2-param) | `0x180014310` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180014310.md` |
| `GHIDRA-DocumentAutomationEngine-0x180065b30` | SyncResources | `0x180065b30` | media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180065b30.md` |
| `GHIDRA-DocumentAutomationEngine-0x180065c50` | LoadWorkflowVariables | `0x180065c50` | alta/media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180065c50.md` |
| `GHIDRA-DocumentAutomationEngine-0x180065d60` | SetJobID | `0x180065d60` | alta/media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180065d60.md` |
| `GHIDRA-DocumentAutomationEngine-0x180065dd0` | SetTaskID | `0x180065dd0` | alta/media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180065dd0.md` |
| `GHIDRA-DocumentAutomationEngine-0x1800666a0` | GetWorkflowParameters | `0x1800666a0` | alta/media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800666a0.md` |
| `GHIDRA-DocumentAutomationEngine-0x180066700` | GetWorkflows | `0x180066700` | alta/media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180066700.md` |
| `GHIDRA-DocumentAutomationEngine-0x180053f00` | AESyncDirectory | `0x180053f00` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180053f00.md` |
| `GHIDRA-DocumentAutomationEngine-0x180065ce0` | RefreshSmartNames | `0x180065ce0` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180065ce0.md` |
| `GHIDRA-DocumentAutomationEngine-0x180012c80` | GetJobBarcodeProperties | `0x180012c80` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180012c80.md` |
| `GHIDRA-DocumentAutomationEngine-0x1800618a0` | AddPrintingMethod | `0x1800618a0` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800618a0.md` |
| `GHIDRA-DocumentAutomationEngine-0x1800618d0` | GetPrintingMethods | `0x1800618d0` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800618d0.md` |
| `GHIDRA-DocumentAutomationEngine-0x180061920` | RefreshPrintingMethods | `0x180061920` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180061920.md` |
| `GHIDRA-DocumentAutomationEngine-0x180061940` | RemovePrintingMethod | `0x180061940` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180061940.md` |
| `GHIDRA-DocumentAutomationEngine-0x180065b90` | GetDotGainCurves | `0x180065b90` | alta | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180065b90.md` |
| `GHIDRA-DocumentAutomationEngine-0x1800143f0` | Disconnect | `0x1800143f0` | media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800143f0.md` |
| `GHIDRA-DocumentAutomationEngine-0x180014400` | GetAuthenticationMethods | `0x180014400` | media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180014400.md` |
| `GHIDRA-DocumentAutomationEngine-0x1800542b0` | MapDataCenterURIToPath | `0x1800542b0` | media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800542b0.md` |
| `GHIDRA-DocumentAutomationEngine-0x1800546f0` | MapPathToDataCenterURI | `0x1800546f0` | media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800546f0.md` |
| `GHIDRA-DocumentAutomationEngine-0x180054de0` | SyncURIFromServer | `0x180054de0` | media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180054de0.md` |
| `GHIDRA-DocumentAutomationEngine-0x180065a40` | IsResourceUpToDate | `0x180065a40` | media | `rag/evidence/F-011/ghidra/DocumentAutomationEngine__180065a40.md` |

### 3.2 Conexão / Autenticação (Fato)

- `Connect` — `0x180014310` (sig `ConnectionProperties Connect(std::string const&, ProxyProvider const&)`, 2 params); `0x1800143c0` (Connect 4-param).
- `Disconnect` — `0x1800143f0`
- `CancelServerAuthentication` — `0x180014300`
- `GetAuthenticationMethods` — `0x180014400`
- `GetMyWorkspaceSettings` — `0x180014420`
- `GetServerVersion` — `0x180014460`
- `SetCallbackOnConnectionLost` — `0x1800144a0`

### 3.3 Sincronização / URI↔Path (Fato)

- `SyncResources` — `0x180065b30` (`optional<bool> SyncResources(std::string, std::string, SyncDirection)`)
- `AESyncDirectory` — `0x180053f00` (`path AESyncDirectory(void)`)
- `SyncURIFromServer` — `0x180054de0` (`bool SyncURIFromServer(uri)`)
- `MapDataCenterURIToPath` — `0x1800542b0` (`optional<boost::filesystem::path> MapDataCenterURIToPath(Document, uri, bool)`)
- `MapPathToDataCenterURI` — `0x1800546f0` (`optional<boost::network::uri::uri> MapPathToDataCenterURI(path)`)
- `DataCenterLinkExists` — `0x180053fa0`
- `IsLinkUpToDate` — `0x180054210`
- `IsResourceUpToDate` — `0x180065a40`
- `GetServerURIForPath` — `0x18005fd20`
- `HasServerURIMapping` — `0x18005fdf0`
- `GetResourcePathFromServer` — `0x180065950`

### 3.3.1 Smart Names / Workflow (Fato + inferência marcada)

- `RegisterWorkflowCategory` — `0x18000bbb0` (`void RegisterWorkflowCategory(AutomationEngineModule *this)`; delegates to `VariableEngine::CCategoryPool::RegisterCategory(pCVar1, true)` via `FUN_180066220`).
- `GetWorkflows` — `0x180066700`
- `GetWorkflowParameters` — `0x1800666a0`
- `LoadWorkflowVariables` — `0x180065c50`
- `SetJobID` — `0x180065d60`
- `SetTaskID` — `0x180065dd0`
- `GetJobParameters` — `0x18005fc70`
- `GetJobInks` — `0x18005fc10`
- `RefreshSmartNames` — `0x180065ce0` (`void RefreshSmartNames(int, optional<boost::filesystem::path>)`)

### 3.4 Impressão / cor / barcode (Fato)

- `AddPrintingMethod` — `0x1800618a0`; `GetPrintingMethods` — `0x1800618d0`; `RefreshPrintingMethods` — `0x180061920`; `RemovePrintingMethod` — `0x180061940`.
- `GetDotGainCurves` — `0x180065b90`; `GetDotShapes` — `0x180065be0`.
- `GetJobBarcodeProperties` — `0x180012c80`; `GetProductBarcodeProperties` — `0x180012ca0`.

### 3.5 RTTI / Classes Smart Name e proxies

| Classe | RTTI/vftable (VA) | Notas |
|---|---|---|
| `AutomationEngineModule@DocumentAutomationEngine` | vftable `0x18008a090` | vtable + vbtable em `0x18008a090`/`0x18008a0a0` |
| `ConnectionProxy` | lambda vftable `0x18008dfa8` (RTTI loc `0x1800987e8`, HDesc `0x180098810`, base-arr `0x180098828`) | proxy de conexão interno (não exportado como função separada) |
| `ServerCategory` | vftable `0x180090408` | |
| `JobCategory` | vftable `0x180090550` | vtable/lambdas `0x180090d10..0x180090e30` |
| `ProductCategory` | vftable `0x180092498` | vtable/lambdas `0x1800927e8..0x180092828` |
| `ProductPartCategory` | vftable `0x180092b90` | vtable/lambdas `0x180092e88..0x180092ec0` |
| `WorkflowCategory` | vftable `0x180093548` | vtable/lambdas `0x180093658..0x180093660` |
| `JobBarcodesCategory` | vftable `0x18008fa10` | |
| `GlobalCategory` | vftable `0x18008f578` | vtable/lambda `0x18008f6a0` |
| `FileInfoCategory` | vftable `0x18008eff8` | |
| `MiscCategory` | vftable `0x1800917c8` | |
| `PathInfoCategory` | vftable `0x180091c78` | |
| `AESyncer` | **externo** (`aesynclib.dll`, imports `AESyncer`, `sync`, `cancel`, `IsUpToDate`, `GetResourceRoot`, `~AESyncer`, `IsResourceUpToDate`, `SyncResourceEx`, `SyncResource`, `GetCacheMap` em `0x18000000xx`) | wrapper externo, sem corpo no módulo |
| `SmartNameUtils` | interno (`FUN_18001e4c0` etc.) | |
| `AT_TTicket` | externo (Ticket.dll) | |
| `EB_TSender` / `EB_TListener` (EventBrokerLib.dll) | externo | connect/broadcast eventos |

## 4. Evidências rastreáveis (arquivo ↔ ID)

- Evidências estáticas geradas: `rag/evidence/F-011/ghidra/<Modulo>__<addr>.md` e `rag/evidence/F-011/ghidra/raw/*.csv` + `raw/decompiled/*.md`.
- Referências: `rag/evidence/F-011/ghidra/raw/functions.csv`, `imports.csv`, `rtti.csv`, `xrefs.csv`, `strings.csv`, `callgraph.csv`.
- Evidência comportamental (outra etapa): `rag/evidence/F-011/behavior/CAP-20261126-01.md`, `rag/evidence/F-011/rea/*`.
- Manifest: `rag/evidence/F-011/manifest.json`.

## 5. Fato / Hipótese / Desconhecido

### Fato (o que o PE prova)
- O binário é o adaptador de integração com o servidor Esko Automation Engine / DataCenter (F-011).
- Exports focados em Connect/SyncResources/RefreshSmartNames/RegisterWorkflowCategory/PrintingMethods/GetDotGainCurves/BarcodeProperties/SmartNames são consistentes com o perfil de integração.
- RTTI confirma categorias server-based (Server/Job/Product/ProductPart/Workflow/JobBarcodes/Global/FileInfo/Misc/PathInfo) dentro do mesmo módulo.
- Strings de erro e serviço (`BG_SERVER`, `ServerTreeName`, `Containerserver`, `ElemServer`, `FileServer`, `TicketServer`, `TaskManager`, `LogonServer`, `ScreenServer`, `DGCServer`, `Failed to logon :`, `Could not resolve server name`, `Unexpected error setting up the connection.`, `This server does not support tunneled connections…`) apontam para backend de servidor.

### Hipótese (inferência marcada — precisa de confirmação)
- `AutomationEngineModule` é a fábrica das categorias server-based.
- `AESyncer` (externo em `aesynclib.dll`) é o wrapper de sincronização; o módulo o invoca via proxy.
- Os `Workflow`s/IDs referenciados são do servidor Automation Engine, não da UI local.

### Desconhecido (o que não foi medido)
- Fluxos de UI do ArtPro+ v24 expostos (menus "Automation Engine", "Smart Names", "My Workspace", "Printing Methods", login, sync) — ausência de strings de menu local; requer captura comportamental.
- Valores default das preferências (`documentautomationengine.*`).

## 6. Saída do gate (F-011, etapa evidence — executado na sessão atual)

```
HALT ATIVO — escopo bloqueado: F-007 (docs/agents/HALT.md).
(verificação de etapa permitida; avanço só é bloqueado para o escopo acima)
========================================================================
gate.py — verificação factual do pipeline ArtPlus
versão canônica: 24.03.10017
========================================================================
[GATE 0 versão] ok

=== F-011 ===
  estado comprovado: analisado  | declarado: triado
  [GATE 3 evidência] ok
  [GATE 2 spec] REPROVADO
      - spec ausente
  ...
Exit code: 1
```

**Conclusão local**: `[GATE 3 evidência] ok` — todas as evidências estáticas registradas
resolvem (`estatico` com 24 IDs, confere `versao: 24.03.10017`, arquivo presente, sem placeholder).
O gate voltou a reprovar em etapas superiores (spec/código/teste/auditoria ausentes) — **não** é falha de origem Ghidra.

---

**HANDOFF** (subagente ghidra)
- **HANDOFF**: análise Ghidra F-011 (DocumentAutomationEngine.dll v24) concluída para o escopo estático solicitado; gate evidence ok; restante: spec F-011, ADR, implementação, testes, auditoria.
- **ARQUIVOS TOCADOS**:
  - `tools/ghidra_analysis/DecompileF011b.java` (novo)
  - `tools/ghidra_analysis/f011_decompile_b.cmd` (novo)
  - `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800{53f00,65ce0,12c80,618a0,618d0,61920,61940,65b90}.md` + os demais `__0x….md` gerados por `tools/ghidra_analysis/gen_evidence.py`
  - `rag/evidence/F-011/ghidra/DocumentAutomationEngine__1800{143f0,14400,542b0,546f0,54de0,65a40}.md`
  - `rag/evidence/F-011/manifest.json` (estatico += 14 IDs novos; comportamento preservado)
  - `docs/reverse-engineering/DocumentAutomationEngine_GHIDRA.md` (novo, este)
- **ULTIMO COMANDO** -> `python scripts/gate.py --feature F-011 --stage evidence` (exit 1 esperado por spec/auditoria ausentes; evidência estática ok)
- **PENDENTE**: `docs/features/F-011.md` (spec) com `evidencia:` apontando os IDs GHIDRA; depois ADR → código → testes → auditoria. Comportamento ainda aguardando instruções futuras (captura F-011).
- **PROXIMO COMANDO**: gerar/escrever a spec F-011 e rodar o gate `--stage spec` para F-011.
