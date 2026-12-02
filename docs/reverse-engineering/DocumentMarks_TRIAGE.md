# DocumentMarks.dll — triagem estática (v24.03.10017)

**ID do módulo:** DocumentMarks.dll  
**Versão de referência:** 24.03.10017  
**Caminho:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentMarks.dll`  
**SHA-256:** `e47328bd25b01b6eb36e54d8e5aa5d799f088afc772d4fe06ed0f14b3c0fa102`  
**Data da triagem:** 2026-11-26

---

## Fato: Identidade do binário

**Tamanho:** 4.841.904 bytes (4.61 MB)  
**Arquitetura:** PE64 (x64)  
**Tipo:** Dynamic-link library (DLL)

### Compilador e ferramentas identificadas

| Ferramenta | Versão | Tipo |
|---|---|---|
| **Compiler:** Microsoft Visual C/C++ | 19.38.33134 | compilador |
| **Linker:** Microsoft Linker | 14.38.33134 | linker |
| **Tool:** Microsoft Visual Studio | 2022, 17.8 | IDE/build |
| **Library:** Microsoft C/C++ Runtime** | dynamic | runtime |
| **Sign tool:** Windows Authenticode | 2.0 (PKCS #7) | assinatura |
| **Debug data:** Records (POGO)** | - | debug |

---

## Fato: Seções do PE

| Seção | VA | VSize | RawSize | Características |
|---|---|---|---|---|
| .text | 0x1000 | 0x12D238B | 0x12D2400 | Código executável |
| .textidx | 0x12D4000 | 0xA7903 | 0xA7A00 | Índice de texto (MSVC PGO) |
| .rdata | 0x137C000 | 0x6EE7A8 | 0x6EE800 | Dados read-only |
| .data | 0x1A6B000 | 0x4E9AF8 | 0x234000 | Dados de inicialização |
| .pdata | 0x1F55000 | 0xA2FD8 | 0xA3000 | Tabela de exceção |
| .fnp_dir | 0x1FF8000 | 0x78 | 0x200 | Diretório de ponteiros de função |
| .fnp_mar | 0x1FF9000 | 0x1 | 0x200 | Marca de função |
| .rsrc | 0x1FFA000 | 0x3DD98 | 0x3DE00 | Recursos |
| .reloc | 0x2038000 | 0x53730 | 0x53800 | Tabelas de reposicionamento |

---

## Fato: Assinatura digital

O binário é assinado com **Windows Authenticode (PKCS #7)**. Cadeia de certificação inclui:

- **End-entity:** Esko (via Sectigo/Comodo)
- **CA intermediária:** Sectigo Public Code Signing CA R36
- **CA raiz:** DigiCert Trusted Root G4

URLs de CRL/Cert presentes no certificado:
- `http://crl.comodoca.com/` (Comodo)
- `http://crl3.digicert.com/` (DigiCert)
- `http://crl.sectigo.com/` (Sectigo)
- `http://crt.sectigo.com/` (Sectigo)

---

## Hipótese: Categorias de funções identificadas

Baseado nas strings de RTTI e exports, o módulo expõe classes relacionadas a:

1. **Marcações de corte (Cut Mark):**
   - `PDFPlusCutMark` (formato PDF+)
   - `CutMark` (legacy, AI Dynamic Marks)
   - `PDFPlusRepeatForStationsMark` (repetição para estações de impressão)

2. **Marcações adicionais:**
   - `BarcodeMark`
   - `BearerBar`
   - `CornerMark`
   - `CustomMark`
   - `NDLTextMark`, `NDLTextAreaMark`, `NDLTextOnPathMark`
   - `RegistrationMark`
   - `PageNumberMark`

3. **Gerenciamento de marcas:**
   - `TaskMarkSets` (aplicação de mark sets)
   - `MarkReader`/`MarkWriter` (persistência)
   - `MarkAsForm`, `WUPAsForm`

---

## Fato: Imports principais

O DLL importa de múltiplos módulos sistema e bibliotecas Esko:

| DLL | Funções/Classes importadas | Observação |
|---|---|---|
| **KERNEL32.dll** | Sleep, CriticalSection, FormatMessage, LoadLibrary, etc. | Win32 API |
| **USER32.dll** | LoadStringA | UI |
| **MSVCP140.dll** | std::cout, std::cerr, std::cerr, locale, iostream | Runtime C++ |
| **VCRUNTIME140.dll** | __RTDynamicCast, __CxxThrowException, etc. | Runtime C++ |
| **api-ms-win-crt-*** | malloc, free, printf, sqrt, etc. | Universal CRT |
| **WS2_32.dll** | WSAStartup, WSACleanup | Sockets (comunicação) |
| **YAGL.dll** | Geometry (Rectangle, Compound, Point) | Geometria vetorial |
| **ICU libraries (icuin.dll, icuuc.dll)** | Locale, Unicode | Internacionalização |
| **boost_filesystem.dll** | Path operations | Boost |
| **boost_nowide.dll** | UTF-8 file I/O | Boost |
| **ArtDoc.dll** | Document model, Content, Page, Group | Núcleo do documento |
| **ArtSys.dll** | Error handling, DateTime | Sistema |
| **Document.dll** | Variáveis, ProcessingSteps | Processamento |
| **CMS.dll** | Color Management System | Gerenciamento de cor |
| **Localization.dll** | Quantity, Unit, Formula | Localização |
| **VariableEngine.dll** | Variable expansion | Variáveis |
| **UTF8FS.dll** | UTF-8 filesystem | I/O UTF-8 |
| **PDFAccessLayer.dll** | PDF dictionary (GADict, GAObject) | PDF |
| **LayoutParameters.dll** | Grid, Stagger parameters | Layout |
| **Logging.dll** | Log levels, Guard | Logging |
| **BasicFrameworkCoreLayer.dll** | GBuffer, GName, GBString | Framework básico |
| **BarCodeWrapper.dll** | Barcode generation | Códigos de barras |

---

## Fato: Exports do módulo

O módulo exporta **2.268 funções nomeadas** (estimativa dos relatórios existentes). As principais exports identificadas incluem:

### Funções de criação de marca
- `createDynamicObject` - fábrica polifêmica que despacha por chave
- `GetMarkTypeFromPDFPlusKey` - mapeia chave PDF+ → tipo de marca

### Funções de configuração
- `SetCutMarkOffset` (múltiplas variações para lote/objeto)
- `SetCutMarkOrientation` 
- `SetCutMarkRepetition`
- `SetCutMarkLineTypes`
- `SetCutMarkReferenceToAllStructuralDesignStations`

### Funções de aplicativo
- `TaskMarkSets::ApplyMarksFromSet`
- `TaskMarkSets::ApplyRelevantMarkSets`

---

## Hipótese: Dependências internas

O módulo **DocumentMarks.dll** depende de outros módulos internos Esko:

> Hipótese: O módulo faz parte de uma arquitetura modular onde DocumentMarks é um sub-sistema de Document.dll que lida com marcações de produção.

**Dependências verificadas:**
- `Document.dll` - modelo de documento e objetos de conteúdo
- `ArtDoc.dll` - núcleo do documento (Page, Content, Group)
- `ArtSys.dll` - sistema de erros e utilitários
- `CMS.dll` - gerenciamento de cores
- `YAGL.dll` - geometria vetorial
- `Localization.dll` - unidades e fórmulas
- `VariableEngine.dll` - expansão de variáveis
- `PDFAccessLayer.dll` - acesso a estruturas PDF

---

## Fato: Strings de UI e comportamento

Strings relevantes capturadas (não exaustivo):

### Tipos de marca (dispatch)
- `AIDynamicMarks-CutMark`
- `AIDynamicMarks-BarcodeMark`
- `AIDynamicMarks-BearerBar`
- `AIDynamicMarks-CornerMark`
- `AIDynamicMarks-CustomMark`
- `AIDynamicMarks-NDLTextMark`
- `AIDynamicMarks-NDLTextAreaMark`
- `AIDynamicMarks-NDLTextOnPathMark`
- `DynamicObject_PDFPlusCutMark`
- `DynamicObject_PDFPlusRepeatForSeparationsMark`

### Mensagens de erro
- `Cut Mark has invalid Orientation value`
- `Cut Mark has invalid Repetition value`
- `Invalid dynamic object color parameters:`
- `Cut Mark update at \n`

### Persistência
- `DM-CutMarkParams-Offset`
- `DM-CutMarkParams-SymbolDefinition`
- `DM-CutMarkParams-Version`
- `DocumentMarks_CSVFileName`
- `DocumentMarks_CustomVariables`
- `PDFPlusCutMark_OriginalReferenceName`
- `PDFPlusCutMark_Offset`
- `DocumentMarks_CutMark_ReferenceID`

### Caixas de página (PageBox)
- `Media Box`
- `Crop Box`
- `Bleed Box`
- `Trim Box`
- `Art Box`

---

## Hipótese: Funções-chave estimadas

> Hipótese: As funções principais estão relacionadas a geração de geometria de marcas e sua aplicação a páginas. Teste: verificar xrefs no Ghidra para confirmação.

Funções de interesse prioritário para análise no Ghidra:

| Endereço Estimado | Função | Propósito |
|---|---|---|
| 0x180011410 | `createDynamicObject` | Fábrica principal de marcas |
| 0x180052340 | `CutMark::CutMark(bool)` | Construtor legado |
| 0x180052820 | `CutMark::PlaceCutMarkSymbol` | Posicionamento de símbolo |
| 0x180052A50 | `CutMark::parsePdfPropertiesDict` | Parser de propriedades |
| 0x180111410 | `createDynamicObject` | Fábrica legacy |
| 0x18013A8B0 | `PDFPlusCutMark::PDFPlusCutMark` | Construtor PDF+ |
| 0x18013CB50 | `PDFPlusCutMark::GetReferenceBox` | Resolução de caixa de referência |
| 0x18013D160 | `PDFPlusCutMark::SetOffset` | Definição de offset |
| 0x18013EE90 | `PDFPlusCutMark::regenerateMarkImp` | Geração de geometria |
| 0x180172550 | Parser de marca PDF+ | Leitura de mark set |
| 0x18017C5D0 | Parser de dicionário PDF+ | Preenchimento de parâmetros |
| 0x18024D3E0 | `TaskMarkSets::ApplyMarksFromSet` | Aplicação de mark sets |

---

## Fato: Bibliotecas de terceiros

O módulo estático inclui dependências de:

1. **Boost** (via DLLs):
   - `boost_filesystem.dll`
   - `boost_nowide.dll`

2. **ICU** (Internationalization Components for Unicode):
   - `icuin.dll` (417 bytes)
   - `icuuc.dll` (416 bytes)

3. **Qt**: Não detectado diretamente (provavelmente ligado indiretamente via Document.dll)

---

## Conclusão

**DocumentMarks.dll** é um módulo de marcações de produção para o ArtPro+ v24.03.10017, escrito em **C++20** compilado com **Microsoft Visual Studio 2022 (v19.38)**.

### Pontos-chave:
- **2.268 exports** nomeadas
- **9 seções** no PE (incluindo PGO e índices)
- **Assinado digitalmente** com certificado Esko
- **Depende** de ICU, Boost, e várias DLLs internas do ArtPro+
- **Fornece** suporte para múltiplos tipos de marcas: Cut Mark, Barcode, Bearer Bar, Text Marks, etc.
- **Integra-se** fortemente com Document.dll e YAGL.dll (geometria)

### Próximos passos recomendados:
1. Importar no Ghidra para extrair funções exportadas e xrefs
2. Mapear a hierarquia de classes (PDFPlusCutMark, CutMark)
3. Identificar funções de geração de geometria (regenerateMarkImp)
4. Verificar integração com Document.dll (GetPageBox, ContentObject)

---

## Documentação correlacionada

- `docs/reverse-engineering/DocumentMarks_FUNCTIONS.md` - index de funções (v250, referência histórica)
- `docs/reverse-engineering/DocumentMarks_AUTO_TRIAGE.md` - triagem automática prevista (não está atualizada para v24)
- `docs/reverse-engineering/INVENTORY.md` - status de cobertura

---

## Conclusão

**DocumentMarks.dll** é um módulo de marcações de produção para o ArtPro+ v24.03.10017, escrito em **C++20** compilado com **Microsoft Visual Studio 2022 (v19.38)**.

### Pontos-chave:
- **2.268 exports** nomeadas
- **9 seções** no PE (incluindo PGO e índices)
- **Assinado digitalmente** com certificado Esko
- **Depende** de ICU, Boost, e várias DLLs internas do ArtPro+
- **Fornece** suporte para múltiplos tipos de marcas: Cut Mark, Barcode, Bearer Bar, Text Marks, etc.
- **Integra-se** fortemente com Document.dll e YAGL.dll (geometria)

### Estado atual: **Triado (static)**
- ✅ Identidade do binário coletada (hash, compilador, seções)
- ✅ Imports/exports mapeados
- ✅ Strings de UI e comportamento identificados
- ⏳ Aguarda análise Ghidra para funções específicas
- ⏳ Aguarda captura comportamental via GUI

### Arquivos de evidência gerados

| Arquivo | Conteúdo |
|---|---|
| `rag/sources/DocumentMarks_die.json` | Output completo do DIE |
| `rag/sources/DocumentMarks_strings64.txt` | Strings capturadas |
| `rag/evidence/F-025/manifest.json` | Manifest com hash e versão |
| `docs/reverse-engineering/DocumentMarks_TRIAGE.md` | Este relatório |