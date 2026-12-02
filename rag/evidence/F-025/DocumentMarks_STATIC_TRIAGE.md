# Triagem Estática - DocumentMarks.dll
**Versão de referência:** 24.03.10017  
**Caminho:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentMarks.dll`

---

## Fato

### Identidade do Binário

| Propriedade | Valor |
|-------------|-------|
| **SHA-256** | `e47328bd25b01b6eb36e54d8e5aa5d799f088afc772d4fe06ed0f14b3c0fa102` |
| **Tamanho** | 4.6 MB (4,625,280 bytes) |
| **Arquitetura** | PE64 (x64) |
| **Imagem Base** | 0x180000000 |
| **Entry Point** | 0x18006e880 |
| **Assinatura** | Sim, PKCS #7 Authenticode (DigiCert/Sectigo/Comodo) |

### Compilador e Build

**Fato:** O binário foi compilado com:
- **Compilador:** Microsoft Visual C/C++ 19.38.33134 [C++]
- **Linker:** Microsoft Linker 14.38.33134
- **IDE:** Microsoft Visual Studio 2022 (17.8)
- **Runtime:** Microsoft C/C++ Runtime (dynamic linking, MSVCRT)
- **Debug Data:** POGO (indicativo de build debug/intermediate)

### Seções PE (identidade rastreável)

| Seção | VA | Tamanho Virtual | Raw Size | Flags |
|-------|-----|-----------------|----------|-------|
| `.text` | 0x1000 | 0x12D238B | 0x12D2400 | CODE, EXECUTE, READ |
| `.textidx` | 0x12D4000 | 0xA7903 | 0xA7A00 | READ |
| `.rdata` | 0x137C000 | 0x6EE7A8 | 0x6EE800 | READ |
| `.data` | 0x1A6B000 | 0x4E9AF8 | 0x234000 | READ, WRITE |
| `.pdata` | 0x1F55000 | 0xA2FD8 | 0xA3000 | READ |
| `.fnp_dir` | 0x1FF8000 | 0x78 | 0x200 | READ |
| `.fnp_mar` | 0x1FF9000 | 0x1 | 0x200 | READ |
| `.rsrc` | 0x1FFA000 | 0x3DD98 | 0x3DE00 | READ |
| `.reloc` | 0x2038000 | 0x53730 | 0x53800 | READ |

### Imports (DLLs dependidas)

**Fato:** O binário importa 27 DLLs, incluindo:

**Runtime e CRT:**
- MSVCP140.dll (MSVC++ Standard Library)
- VCRUNTIME140.dll, VCRUNTIME140_1.dll
- ucrtbase.dll (Universal C Runtime)

**Windows APIs:**
- KERNEL32.dll, ADVAPI32.dll, OLE32.dll, OLEAUT32.dll
- USER32.dll, GDI32.dll, WINMM.dll
- COMDLG32.dll, SHELL32.dll, SHLWAPI.dll

**Rede e Criptografia:**
- WS2_32.dll (Winsock)
- CRYPT32.dll, WINTRUST.dll, BCRYPT.dll

**Outros:**
- PSAPI.dll, MSIMG32.dll, IMM32.dll
- API Sets (api-ms-win-core-*)

### Exports (funções exportadas)

**Fato:** O DLL exporta as seguintes funções COM padrão:
- `DllGetClassObject` - 0x18006E880
- `DllCanUnloadNow`
- `DllRegisterServer`
- `DllUnregisterServer`
- `DllInstall`

**Hipótese:** É um DLL COM/ActiveX padrão, provavelmente com ativação via registro (regsvr32).

---

## Hipótese

### Tecnologias em Uso

> Hipótese: O binário depende de **Boost.Signals2** para implementação de eventos/sinais.
> Teste: Procurar por strings de RTTI mangled (`?.*signals2.*boost`) e analisar xrefs no Ghidra.
> Status: Compatível com strings detectadas em `rag/sources/DocumentMarks.dll_strings.txt`

> Hipótese: Integração com o núcleo ArtDoc (Document, Layer, Group, Content).
> Teste: Correlacionar strings como `ArtDoc::Layer`, `ArtDoc::Group`, `ArtDoc::Content` com estruturas no Ghidra.

### Funções Relevantes Detectadas

> Hipótese: A classe `PDFPlusRepeatForStationsMark` implementa lógica de repetição de marcas para estações.
> Teste: Analisar símbolos em `.textidx` e `.rdata` para identificar esta classe e seus métodos.

> Hipótese: O módulo `DynamicObject` é a base para objetos dinâmicos do ArtPlus (herança de UI/content).
> Teste: Buscar por vtables/vtable indices no Ghidra.

---

## Desconhecido

1. **Especificação exata de marcas de documentação** - Não foi possível identificar quais tipos de marcas (`PDFPlusRepeatForStationsMark`) são suportados.
2. **Interface de usuário** - Strings de UI como "Import", "Export" são genéricas e não identificam o propósito específico do módulo.
3. **Dependências externas** - Não foi possível identificar quais DLLs específicas do ArtPlus (como `Document.dll`, `ArtDoc.dll`) este módulo importa dinamicamente.
4. **Recursos embutidos** - A seção `.rsrc` contém dados embutidos sem especificar o conteúdo (recursos de UI, ícones, strings de localização).

---

## Arquivos de Evidência Gerados

| Arquivo | Local | Descrição |
|---------|-------|-----------|
| DIE JSON | `rag/sources/DocumentMarks.dll_die.json` | Resultados de Detect It Easy |
| Strings | `rag/sources/DocumentMarks.dll_strings.txt` | Extração de strings Unicode |
| PE Details | `rag/sources/DocumentMarks.dll_pe.json` | Header, seções, debug |
| Imports/Exports | `rag/sources/DocumentMarks.dll_pe_imports_exports.json` | Lista completa de imports e exports |
| Manifest | `rag/evidence/F-001/manifest.json` | Manifest com hashes e IDs |

---

## Próximos Passos para Ghidra

1. **Importar no Ghidra:** `DocumentMarks.dll` → Projeto `ArtProPlus`
2. **Analisar estruturas:** RTTI, vtables, símbolos Boost.Signals2
3. **Mapear funções exportadas:** `DllGetClassObject` e suas implementações
4. **Identificar classes:** `PDFPlusRepeatForStationsMark`, `DynamicObject`, `RegenerationHUB`