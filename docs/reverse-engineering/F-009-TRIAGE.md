# F-009 — Gerenciamento de Objetos: Triagem Estática Leve (Document.dll v240)

**Versão de referência:** ArtPro+ v24.03.10017  
**Binário alvo:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\Document.dll`  
**SHA-256:** `DA91E28574C877D392D3E6BEF9CCBB7C4DCF3117EBD03655DE89834FC8FA9E21`  
**Data da triagem:** 2026-11-25  
**Agente:** rea  

---

## 1. Identidade do binário

| Campo | Valor |
|---|---|
| Tipo | PE64 (DLL) |
| Compilador | Microsoft Visual C/C++ 19.38.33134 (MSVC 2022 17.8) |
| Linker | Microsoft Linker 14.38.33134 |
| Runtime | Microsoft C/C++ Runtime [dynamic] |
| Ferramentas detectadas | libpng, Visual Studio 2022 |
| Assinatura | Windows Authenticode (PKCS #7) |
| Dados de depuração | Records [POGO] |

Fonte: `diec -j` (saída em `rag/evidence/F-009/rea/document_die.json`).

---

## 2. Estrutura PE (inspect_pe.py)

9 seções: `.text`, `.textidx`, `.rdata`, `.data`, `.pdata`, `.fnp_dir`, `.fnp_mar`, `.rsrc`, `.reloc`.  
`.text` com 0x12D238B bytes — corpo de código substancial, consistente com um módulo de modelo de documento.  
`.rsrc` presente (0x3DD98 bytes) — recursos embutidos (pode conter strings/UI).

Fonte: `python scripts/inspect_pe.py` (saída em `rag/evidence/F-009/rea/document_inspect_pe.md`).

---

## 3. Strings de UI — Gerenciamento de Objetos (strings64, -n 8)

O `strings64` extraiu **11.428 strings** do `Document.dll`.  
Abordagem: filtro por rótulos ligados a objetos/camadas/propriedades/seleção.

### 3.1 Rótulos de objeto/camada/propriedade encontrados (evidência estática)

| Rótulo | Contexto no binário | Tipo |
|---|---|---|
| `document.documentlayer` | string de referência | classe/modelo |
| `inpd:Group` | string interna | tipo de objeto |
| `Esko:Group` | string interna | tipo de objeto |
| `Esko_Group` | símbolo/string | tipo de objeto |
| `Esko_Object` | símbolo/string | tipo de objeto |
| `Start DocumentLayer (0/7)` | mensagem de ciclo de vida | camada |
| `Group colorspace:` | string de propriedade | cor de grupo |
| `NON GROUP OBJECT WITHOUT TRANSPARENCY PTR` | mensagem de erro/invariante | objeto |
| `properties` / `Properties(` | palavra-chave | propriedades |
| `Default layer configuration:` | string de configuração | camada |
| `(unknown GAObject)` | símbolo | objeto gráfico |
| `GOObject(0)` | símbolo | objeto gráfico |
| `GTS_ProcStepsGroup` | símbolo | grupo de passos |
| `Selection` | string de UI/modelo | seleção |
| `IsGroup` | propriedade booleana | grupo |
| `TextGroup` | classe de grupo de texto | grupo |
| `(Selection)` | sufixo de seleção | seleção |

### 3.2 Rótulos de UI de "gerenciamento de objetos" procurados e NÃO encontrados

Os seguintes rótulos clássicos de menu/UI de gerenciamento de objetos **não aparecem** como strings no `Document.dll`:

- `Bring to Front` / `Send to Back` / `Bring to front` / `Send to back`
- `Arrange`, `Align`, `Distribute`
- `Delete` / `Remove` (apenas como parte de strings internas, não como rótulo de ação de UI)
- `Ungroup`
- `Duplicate`, `Copy`, `Paste`, `Cut`
- `Lock` / `Unlock`
- `Hide` / `Show` / `Visible` (apenas `IsVisible` como propriedade, não como rótulo de UI)
- `Name` / `Rename` (apenas `name=` em strings internas)

> **Nota:** `Document.dll` é a camada de **modelo de documento** (classes `ContentObject`, `Layer`, `Group`, `Properties`, `Selection`, `DynamicObjects`), não a camada de UI/menus. A ausência de rótulos de menu neste binário **não refuta** a existência da funcionalidade no aplicativo; apenas indica que os rótulos de UI residem em outro módulo (provavelmente `ArtPro+.exe` ou uma DLL de interface).

### 3.3 Conclusão sobre rótulos de UI

Os rótulos de UI de "gerenciamento de objetos" dedicados (ex.: "Bring to Front", "Send to Back", "Delete") **não existem no `Document.dll`**. O binário contém nomes de classe RTTI e strings internas de modelo (Objeto, Camada, Propriedades, Seleção, Grupo), mas **não** strings de menu/diálogo/ação de usuário para gerenciamento de objetos.

> Hipótese: a funcionalidade de gerenciamento de objetos (reordenação, exclusão, agrupamento) existe no ArtPro+ como ações de UI, mas seus rótulos estão fora de `Document.dll`. Não é possível confirmar ou refutar F-009 como "feature de usuário dedicada" com estática apenas deste módulo.

---

## 4. Exports Ghidra já existentes

7 GHIDRA-Document-0x... já documentados em `rag/evidence/F-009/ghidra/`:

| # | Arquivo | Endereço | Nome da função | Confiança |
|---|---|---|---|---|
| 1 | `Document__0x18003BB50.md` | 0x18003BB50 | — | — |
| 2 | `Document__0x18003A7F0.md` | 0x18003A7F0 | — | — |
| 3 | `Document__0x18001A2B0.md` | 0x18001A2B0 | `CreateGroupAttribute@OpaqueAttributeCreator@DocumentGraph` | alta |
| 4 | `Document__0x180019900.md` | 0x180019900 | — | — |
| 5 | `Document__0x1800197E0.md` | 0x1800197E0 | — | — |
| 6 | `Document__0x1800196B0.md` | 0x1800196B0 | — | — |
| 7 | `Document__0x180017220.md` | 0x180017220 | — | — |

Exemplo (0x18001A2B0): `CreateGroupAttribute@OpaqueAttributeCreator@DocumentGraph`, xrefs em 0x180377d94, 0x180377d98, 0x180377db0, 0x180378544, sem strings associadas.

Diretório: `rag/evidence/F-009/ghidra/`

---

## 5. Dependências (RTTI/símbolos)

Classes RTTI ligadas a objetos/camadas encontradas nos símbolos:

- `ArtDoc::ContentObject`, `ArtDoc::Group`, `ArtDoc::Layer`, `ArtDoc::LayerProperties`, `ArtDoc::Layers`, `ArtDoc::LayerConfiguration`, `ArtDoc::LayerOrderVisitor`
- `ArtDoc::Properties`, `ArtDoc::PropertiesWithNotification`
- `ArtDoc::DynamicObjects`, `ArtDoc::DynamicObjectController`
- `ArtDoc::ActionGroup`, `ArtDoc::ActionGroupCreator`, `ArtDoc::ActionIterator`
- `ArtDoc::GOObject`, `ArtDoc::GAObject`
- `GeoMapper::TGroupAttribute`, `DocumentGraph::GroupAttribute`

Fonte: strings mangled C++ do `Document.dll`.

---

## 6. Avaliação F-009

| Item | Resultado |
|---|---|
| Spec F-009 existe | Sim (`docs/features/F-009.md`) |
| manifest.json | Não criado (por design, não solicitado) |
| UI confirmada | Não (rótulos de UI não estão em Document.dll) |
| Gerenciamento de objetos (modelo) | Sim — classes Layer, Group, Properties, Selection, ContentObject presentes |
| Rótulos de UI dedicados | Não encontrados neste binário |
| Exports Ghidra existentes | 7 (linkados acima) |

> Desconhecido: se F-009 é exposto como menu/diálogo dedicado no ArtPro+ v24.03.10017. A funcionalidade de modelo (camadas, grupos, seleção, propriedades) está claramente presente em `Document.dll`, mas os rótulos de UI requerem inspeção de `ArtPro+.exe` ou outra DLL de interface.

---

## 7. Comandos reproduzíveis

```powershell
# SHA-256
Get-FileHash "C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\Document.dll" -Algorithm SHA256

# DIE
diec -j "C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\Document.dll"

# Strings
strings64 -n 8 "C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\Document.dll"

# Inspect PE
python scripts/inspect_pe.py "C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\Document.dll"
```

Caminhos das ferramentas:
- `strings64.exe`: `C:\Users\Evanei\AppData\Local\Microsoft\WinGet\Packages\Microsoft.Sysinternals.Suite_Microsoft.Winget.Source_8wekyb3d8bbwe\strings64.exe`
- `diec`: no PATH (Resolved via cmd)

---

**Evidências produzidas:** `rag/evidence/F-009/rea/document_die.json`, `rag/evidence/F-009/rea/document_inspect_pe.md`, `rag/evidence/F-009/rea/document_strings.md`  
**Exports Ghidra:** `rag/evidence/F-009/ghidra/` (7 arquivos)  
**NÃO criado:** `manifest.json` (por design do alvo)  
**NÃO usado:** `rea analyze` / `rea decompile` com Ghidra (por design do alvo)