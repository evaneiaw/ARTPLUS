# DocumentAutomationEngine.dll — Strings de UI e dados (v24)

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentAutomationEngine.dll`
- **SHA-256**: `1B2EE5A2D239089B61B277A4BD60C0CD3BB3EC485B8605D42DCC8493C6E5579C`
- **Ferramenta**: `strings64 -n 8` → `rag/sources/DocumentAutomationEngine_strings_v240.txt` (captura integral)
- **Total de strings capturadas**: ~8 000 (inclui mangled names, RTTI e paths de build)

## 1. Identificação do módulo e filas de trabalho

| String | Observação |
|---|---|
| `Automation Engine module` | rótulo do módulo (registrado via `AutomationEngineModule::GetName`?) |
| `Document Automation Engine task queue` | nome de fila de tarefas (TaskEngine/Parallel) |
| `DocumentAutomationEngine.dll` | nome do módulo |
| `debugFlushTag "E:\Develop\1_sources\ArtProPlus_24.03\Depot\Parallel\Private\Source\TaskQueue.cpp" line 12` | path de build aponta para `TaskQueue.cpp` (v24.03) |

## 2. Conexão com Automation Engine / DataCenter (servidor Esko)

| String | Observação |
|---|---|
| `documentautomationengine.connectionproxy` | chave de preferência (proxy de conexão) |
| `documentautomationengine.connection.alwayspublic` | chave de preferência (sempre público) |
| `documentautomationengine.enableMyWorkspace` | chave de preferência (MyWorkspace) |
| `/workspaces/myworkspace` | URI base de workspace |
| `documentautomationengine.barcodeproperties` | chave de preferência (propriedades de código de barras) |
| `BG_SERVER`, `ServerTreeName`, `Containerserver`, `ElemServer`, `FileServer`, `TicketServer`, `TaskManager`, `LogonServer`, `ScreenServer`, `DGCServer` | nomes de serviços/proxies do servidor |
| `https://` | esquema de URI |
| `Could not resolve server name` | mensagem de erro |
| `Unexpected error setting up the connection.` | mensagem de erro |
| `This server does not support tunneled connections, retrying without tunneling.` | mensagem de erro/tunneling |
| `This server does not support AAProxy, switching off tunneling.` | mensagem de erro/tunneling |
| `This server does not support AAProxy, trying Logon_TProxy.` | mensagem de erro/tunneling |
| `Failed to logon :` | mensagem de erro |
| `The login succeeded but the server does not support tunneled connections, switching off tunneling.` | mensagem de erro |
| `Attempting connection with tunneling value: ` | mensagem de diagnóstico |
| `JobParamUpdated`, `JobParamAdded`, `JobParamDeleted`, `JobUpdated`, `ProductModified` | eventos de notificação (EventBrokerLib) |

## 3. Variáveis "Smart Names" por categoria (dados do servidor)

Estas strings não são rótulos de UI de comandos; são **nomes de campos/variáveis** registrados como categorias no VariableEngine. Agrupadas por categoria:

### Global (Automation Engine)
| String | Observação |
|---|---|
| `Global (Automation Engine)` | rótulo da categoria |
| `<smartid/>`, `<joborderid/>`, `<jobsuborderid/>`, `<jobdescription/>`, `<jobduedate format="%m/%d/%y %I:%M %p"/>`, `<jobprojectid/>`, `<joburl/>`, `<jobcategory/>` … `<jobcategory7/>`, `<jobcustomerref/>`, `<jobcsr/>`, `<jobcsremail/>`, `<jobcustomer/>`, `<jobcustomername/>`, `<jobcustomerdesc/>`, `<jobcturl/>`, `<jobfoldernam/>`, `<jobid/>`, `<jobtempurl/>` | marcadores XML de variáveis |
| `Job Due Day`, `jobdueday`, `Job Due Time`, `jobduetime`, `Job CT URL`, `jobcturl`, `Name of Foler or Job`, `jobfoldernam`, `Job Temp URL`, `jobtempurl` | rótulos legíveis + IDs |

### Job (Automation Engine)
| String | Observação |
|---|---|
| `Job (Automation Engine)` | rótulo da categoria |
| `JOBBARCODES`, `Job Barcodes` | categoria de códigos de barras |
| `Barcode Type`, `Barcode Code`, `Barcode Magnification`, `Barcode Device Compensation`, `Barcode Narrow Bar` | campos de código de barras |
| `Number of Inks`, `Number of Technical Inks`, `Ink Names`, `Technical Ink Names`, `Short Ink Names`, `Ink Types`, `Ink Dotshapes`, `Ink Angles`, `Ink Rulings`, `Ink Printing Methods` | campos de tinta |
| `First Barcode`, `Second Barcode`, `Third Barcode`, `First Ink`, `Second Ink`, `Third Ink` | campos derivados |
| `JOBPARAM`, `Misc (Automation Engine)` | parâmetros gerais |

### Product / Product Part (Automation Engine)
| String | Observação |
|---|---|
| `Product (Automation Engine)`, `Product Part (Automation Engine)` | rótulos das categorias |
| `<bstpr:productname/>`, `<bstpr:productid/>`, `<bstpr:productcusname/>`, `<bstpr:productcusref/>`, `<bstpr:productdesc/>`, `<bstpr:productcat1/>`…`<bstpr:productcat3/>`, `<bstpr:productamount/>`, `<bstpr:productcusdesc/>`, `<bstpr:productcusid/>` | campos XML do produto |
| `<bstpr:productpartname/>`, `<bstpr:productpartstatus/>`, `<bstpr:productpartcat1/>`…`<bstpr:productpartcat3/>`, `<bstpr:productpartdatazone/>` | campos XML da parte do produto |
| `Product Name`, `Product ID`, `Customer Product Reference`, `Product Description`, `Product Amount`, `Product Customer Description`, `Product Customer ID`, `Product Part Name`, `Product Part Status`, `Product Part Custom Field 1..3`, `Product Part Datazone` | rótulos legíveis |

## 4. Impressão, cores e recursos

| String | Observação |
|---|---|
| `/Site Preferences/Printing Methods` | chave de preferências |
| `PrintingMethod`, `Printing Methods` | método de impressão |
| `p.productusage`, `p.defaultdotshape`, `p.preferredinkbook` | preferências |
| `getDotShapes` | getter de formas de ponto |
| `colorpilot.manage` | Integração ColorPilot |
| `ColorsCMYK`, `ColorsRGB` | listas de cores |
| `ColorType`, `ColorName`, `ColorBook`, `ColorBookEntry` | campos de cor |
| `ColorBook` | livro de cores |
| `MARKS_AND_SPENCER`, `Marks and Spencer`, `bg_data_marks`, `egBarc:ErrorCorrection`, `AztecErrorCorrection` | perfis/parâmetros de código de barras (cliente Marks & Spencer) |
| `Unexpected value used as Aztec error correction.` | mensagem de erro |
| `Unknown error (%d)`, `Unknown interop error %d`, `No message text available for error %d`, `asio.misc error`, `throw_on_error` | mensagens de erro genéricas (boost/asio) |

## 5. O que NÃO aparece nas strings

- Não há strings `Action List`, `Record`, `Recording`, `Workflow Editor`, `Batch`, `Replay`, `Tool Recording`, `Create Action`, `Save Action List` ou similares neste módulo.
- A única ocorrência de `WORKFLOW` é a string isolada `WORKFLOWH` (provavelmente fragmento de dados), mais `Workflow (gem)`? — verificar; as funções `GetWorkflows`, `GetWorkflowParameters`, `LoadWorkflowVariables`, `RegisterWorkflowCategory` aparecem como **exports mangled**, não como strings de UI.
- Não há rótulos de menu/tooltip/atalho de teclado neste binário. Ele é uma biblioteca de backend (integração com servidor), não um módulo de UI.

## Hipótese

> Hipótese: o módulo é o adaptador de integração do ArtPro+ com o **Esko Automation Engine / DataCenter** (servidor), fornecendo (a) conexão/autenticação, (b) sincronização de recursos, (c) metadados de Job/Product/Workflow como Smart Names e (d) parâmetros de impressão/cor. Confirmar com xrefs no Ghidra e com operação do ArtPro+ real (v24.03.10017) — captura de comportamento necessária.

> Hipótese: as funções `GetWorkflows`/`GetWorkflowParameters` fornecem **listas de workflows do servidor** para uso em Smart Names, não uma UI de "Workflow" editável. Confirmar com xrefs.

## Desconhecido

- Desconhecido: se a GUI do ArtPro+ v24 expõe comandos "Action List" ou "Automation" associados a este módulo — nenhuma string de UI foi encontrada; requer captura comportamental (agente `comportamento`).
- Desconhecido: valores default das preferências (`connectionproxy`, `alwayspublic`, `enableMyWorkspace`) — medir na GUI/config.
- Desconhecido: offsets/endereços de strings no `.rdata` — não calculados nesta triagem (strings64 não fornece offsets; usar Ghidra/pefile se necessário).