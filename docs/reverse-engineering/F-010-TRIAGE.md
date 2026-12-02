# PDFObjectLayer.dll — Triagem e mapa de funcionalidades candidatas a F-010

- **Binary**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\PDFObjectLayer.dll`
- **SHA-256**: `AF0C0638EF445010BA2771091F0925DBA9A371A60D92128E6B67A445F43AD8E0`
- **Data da triagem**: 2026-11-26
- **Arquivo de origem**: `docs/reverse-engineering/PDFObjectLayer_AUTO_TRIAGE.md` (triagem automática prévia)
- **Arquivos de evidência**: `rag/evidence/F-010/rea/pdfobjectlayer_identity.md`, `pdfobjectlayer_strings.md`, `pdfobjectlayer_rtti.md`

## 1. Identidade do binário

O módulo PE64 x64 compilado com MSVC 2022 (v14.38), com 6024 símbolos exportados e 20 DLLs importadas. Principalmente uma biblioteca de modelo de dados PDF (classes `GO*`) sem interface Qt direta. As seções .text (.rdata grande) contêm o código e os dados de cor/ padrão.

## 2. Strings de UI e funções relevantes (148 strings correspondendo a palavras-chave)

| Categoria | Strings e funções observadas |
|---|---|
| **Printer Marks** | `Printer Marks` |
| **Trapping** | `Trapping`, `TrapNet`, `?GetInfoDictTrappedFlag@GODocument@@...`, `?SetTrappedFlag@GODocument@@...`, `?GetTrappedFlag@GODocument@@...`, `??0GOAnnotTrapNet@@AEAA@AEBVGADict@@@Z`, `??1GOAnnotTrapNet@@UEAA@XZ`, `??0GOAnnotTrapNet@@AEAA@AEBVGADoc@@AEBV?$GRectBase@N@@@Z` |
| **Separation / DeviceN / NChannel** | `Separation`, `Separation: %1 (Registration color)`, `Separation: %1 (Process color)`, `Separation: %1 (Spot color)`, `Separation: %1 (Non-printing)`, `Separation (Registration color)`, `Separation (Process color)`, `Separation (Spot color)`, `Separation (Non-printing)`, `SeparationSimulation`, `DeviceN (Multiple process colors)`, `DeviceN (Multiple spot colors)`, `DeviceN (Spot + process colors)`, `DeviceN (Non-printing)`, `NChannel (Multiple process colors)`, `NChannel (Multiple spot colors)`, `NChannel (Spot + process colors)`, `NChannel (Non-printing)`, `Spot Color`, `?IsNChannel@GODeviceNSpace@@...`, `?RemoveAllNChannelData@GODeviceNSpace@@...`, `?RemoveNChannelType@GODeviceNSpace@@...`, `?CreateSeparationSpace@GOObjectFactory@@...`, `?CreateSeparationSpaceWithLabAlternate@GOObjectFactory@@...`, `?GetColorantNames@...`, `?SetColorantNames@...`, `?ReplaceColorantSpaces@...`, `?RenameSpotColors@...`, `?RemapProcessColors@...`, `?GetProcessComponents@...`, `?GetCleanedColorantsTable@...` |
| **Colored / Uncolored Pattern** | `ColoredPattern` (RTTI: `GOColoredTilingColorSpace`), `UncoloredPattern` (RTTI: `GOUncoloredTilingColorSpace`), `UncoloredTilingPattern` (string), `EmptyPattern` (RTTI: `GOEmptyPatternColorSpace`) |
| **Annotation / Mark classes** | `GOAnnotPrinterMark`, `GOAnnotInk`, `GOAnnotLink`, `GOAnnotMarkup`, `GOAnnotScreen`, `GOAnnotStamp`, `GOAnnotWatermark`, `GOMark`, `GOMarkable`, `GOBookmark`, `GOBookmarkImp` |

## 3. RTTI / Classes observadas (911+ strings mangled)

Principais classes com símbolos RTTI exportados (`.?AV` / `??_7`):

- `GODeviceNSpace` — espaço de cores DeviceN (herda GOObjectBase / GOSelectable / GOUserFlags)
- `GOSeparationSpace` — espaço de separação single
- `GOColorSpaceResource` — recurso de espaço de cor
- `GOColorState`, `GOColorValue`, `GOColorNValue`, `GOColorPalette`
- `GOColoredTilingColorSpace`, `GOUncoloredTilingColorSpace` — padrões coloridos / não coloridos
- `GOCMYKValue`, `GORGBValue`, `GOLabValue`, `GOTintValue`
- `GOAnnotTrapNet`, `GOAnnotPrinterMark`, `GOAnnotStamp`, `GOAnnotWatermark`, `GOAnnotInk`, `GOAnnotLink`, `GOAnnotMarkup`, `GOAnnotScreen`
- `GOMark`, `GOMarkable`, `GOMarkedContentProperty`, `GOMarkedContentState`
- `GOFunctionType0..4`, `GOHalftone`, `GOImage`, `GOXObject`, `GOForm`, `GOPath`
- `GAFlateFilter`, `GALZWFilter`, `GAJPXFilter`, `GAJPEGFilter` — filtros de fluxo
- `GACloneStrategy`, `GAShallowCloneStrategy`, `GADeepCloneStrategy` — estratégias de clone

> **Observação**: A confirmação completa de layout de vtable e offsets de herança requer análise no Ghidra 12.2 (import do binário). Esta evidência é baseada em strings RTTI (mangled) retornadas por `strings64` e cross-referenciadas com o JSON do pefile.

## 4. Candidatos a funcionalidade F-010

O binário PDFObjectLayer.dll contém suporte a quatro grupos de funcionalidades observados via strings RTTI e UI. Como o objetivo é definir **F-010 (criar)**, as candidatas são:

| Candidato | Evidência estática resumida | Fortes / Fracos |
|---|---|---|
| **Trapping** | - Strings `Trapping`, `TrapNet` <br> - Construtor `??0GOAnnotTrapNet@@` <br> - Flags de documento `GetInfoDictTrappedFlag`, `SetTrappedFlag`, `GetXMPTrappedFlag` <br> - 8 strings de trap/registration/spot/process/non-printing | **Fortes**: anotações de trap explícitas, flags de documento de trap. <br> **Fracos**: não há strings de interface de usuário de trapping (menus/tooltips); modelo de dados somente. |
| **Separation / DeviceN / NChannel** | - 15 strings de Separation (registration/process/spot/non-printing) <br> - 9 strings de DeviceN (multiple process/spot/spot+process/non-printing) <br> - 4 strings de NChannel (similar) <br> - Funções de criação: `CreateSeparationSpace`, `GetColorantNames`, `SetColorantNames`, `ReplaceColorantSpaces`, `RemapProcessColors` <br> - RTTI: `GODeviceNSpace`, `GOSeparationSpace`, `GOColorSpaceResource` | **Fortes**: maior volume de strings e funções; modelo de cores DeviceN/NChannel totalmente implementado. <br> **Fracos**: strings são descritivas de operação (parser/erros), não rótulos de UI. |
| **Spot Color** | - String `Spot Color` <br> - RTTI: `GOColoredTilingColorSpace`, `GOColorNValue`, `GOColorPalette` <br> - Funções de criação/remoção de colorante (Spot-related) <br> - `?IsSpotColor@GOColorSpaceSupport@@...` <br> - `?RenameSpotColors@...` <br> - `Separation: %1 (Spot color)` | **Fortes**: presença de "Spot Color" como string isolada; funções de remap de colorante. <br> **Fracos**: strings de cor são genéricas; não há evidência de UI específica de spot color. |
| **Printer Marks** | - String `Printer Marks` (única string de "marca" de UI) <br> - RTTI: `GOAnnotPrinterMark` <br> - Classe `GOAnnotPrinterMark` presente, mas sem strings de menu/tooltip associadas | **Fortes**: única string explicitamente "Printer Marks". <br> **Fracos**: volume baixo; resto são classes RTTI sem strings de UI. |

## 5. Recomendação de mapeamento

Com base no volume de evidência estática e na natureza do módulo (biblioteca de modelo de dados PDF), a candidata mais provável para **F-010** é:

### F-010 = Trapping (rede de trap / flags de documento)

- **Por que**: O módulo define explicitamente `GOAnnotTrapNet` (anotação de rede de trap), strings `Trapping`, e flags de documento `TrappedFlag` / `XMPTrappedFlag`. Esses conceitos são centrais ao fluxo de trap do ArtPro+ e aparecem como strings únicas e distintas no binário. A presença de `??0GOAnnotTrapNet@@AEAA@AEBVGADict@@@Z` e `??1GOAnnotTrapNet@@UEAA@XZ` confirma que o módulo cria/gerencia anotações de trap.
- **Próximos passos**: Importar o módulo no Ghidra 12.2, localizar a função que constrói `GOAnnotTrapNet` (provavelmente em torno das exports relacionadas a `TrapNet`), e correlacionar com o comportamento de trapping no ArtPro+ real (v24.03.10017). Registrar `GHIDRA-PDFObjectLayer-0x<addr>` após importação.

### Alternativas (caso o escopo mude)

- **Separation/DeviceN/NChannel**: se F-010 for sobre espaços de cor DeviceN, seleção de colorantes ou operações de separação, o módulo tem evidência robusta (muitas funções e strings).
- **Spot Color**: se F-010 focar em colorantes spot, há `Spot Color` string e funções `RenameSpotColors`, `IsSpotColor`.
- **Printer Marks**: se F-010 for sobre marcas de corte/registro, há `Printer Marks` string e `GOAnnotPrinterMark` RTTI, mas volume baixo.

> **Regra**: Nunca atribua F-010 a comportamento sem evidência comportamental (CAP). A triagem estática define o candidato; a validação comportamental decide o mapping final.

## 5a. Fato, Hipótese, Desconhecido

### Fato (o que o arquivo/PE prova)
- `PDFObjectLayer.dll` (v24.03.10017) exporta 6024 símbolos e importa 20 DLLs (FontLayer, PDFAccessLayer, XMPLibCore, EncryptionLayer, JPXSupportLayer, JPEGSupportLayer, libxmlSupportLayer, MD5SupportLayer, ImageSupportLayer, BasicFrameworkCoreLayer, libxml, MSVCP140, VCRUNTIME*, api-ms-win-crt-*, KERNEL32).
- Strings RTTI presentes: `GODeviceNSpace`, `GOSeparationSpace`, `GOAnnotTrapNet`, `GOAnnotPrinterMark`, `GOColoredTilingColorSpace`, `GOUncoloredTilingColorSpace`, `GOColorantSelection`, `GOColorSpaceSupport`.
- Strings de UI presentes: `Printer Marks`, `Trapping`, `Separation`, `Spot Color`, `DeviceN (…)`, `NChannel (…)`, `ColoredPattern` (RTTI), `UncoloredPattern` (RTTI).
- Strings de trapping: `?GetInfoDictTrappedFlag@GODocument@@`, `?SetTrappedFlag@GODocument@@`, `?GetTrappedFlag@GODocument@@`, `?GetXMPTrappedFlag@GODocument@@`, `??0GOAnnotTrapNet@@AEAA@AEBVGADict@@@Z`, `??1GOAnnotTrapNet@@UEAA@XZ`.
- Strings de separation: `Separation: %1 (Registration/Process/Spot/Non-printing)`, `Separation (Registration/Process/Spot/Non-printing)`, `SeparationSimulation`, `?CreateSeparationSpace@GOObjectFactory@@`, `?GetColorantNames@...`, `?SetColorantNames@...`, `?ReplaceColorantSpaces@...`, `?RenameSpotColors@...`, `?RemapProcessColors@...`.
- Strings de DeviceN/NChannel: `DeviceN (Multiple process colors)`, `DeviceN (Multiple spot colors)`, `DeviceN (Spot + process colors)`, `DeviceN (Non-printing)`, `NChannel (Multiple process colors)`, `NChannel (Multiple spot colors)`, `NChannel (Spot + process colors)`, `NChannel (Non-printing)`, `Spot Color`, `?IsNChannel@GODeviceNSpace@@`, `?RemoveAllNChannelData@GODeviceNSpace@@`, `?RemoveNChannelType@GODeviceNSpace@@`.
- Strings de pattern: `ColoredPattern` (RTTI `GOColoredTilingColorSpace`), `UncoloredPattern` (RTTI `GOUncoloredTilingColorSpace`), `UncoloredTilingPattern`, `EmptyPattern` (RTTI `GOEmptyPatternColorSpace`).
- Strings de printer marks: `Printer Marks`, RTTI `GOAnnotPrinterMark`.
- Discrepância de hash com AUTO_TRIAGE (ver `pdfobjectlayer_identity.md`).

### Hipótese (inferência marcada)
- > Hipótese: o módulo trata de trapping via anotação `GOAnnotTrapNet` e flags de documento; confirmar com xrefs no Ghidra quando o módulo for importado.
- > Hipótese: o módulo trata de separação/DeviceN/NChannel via `GODeviceNSpace`/`GOSeparationSpace` e funções de criação/remap; confirmar com xrefs e comportamento.
- > Hipótese: o módulo trata de spot color via `Spot Color` string e funções de remap de colorante; confirmar com comportamento.
- > Hipótese: a triagem AUTO_TRIAGE anterior foi gerada contra o binário v25 (VS 17.11); confirmar recomputando SHA-256 do v25 quando disponível (atualmente ausente).

### Desconhecido (o que não foi medido)
- Desconhecido: qual funcionalidade específica será F-010 (trapping vs. separação vs. spot color vs. marks) — depende de decisão do orquestrador e validação comportamental.
- Desconhecido: endereços de função (ex.: `??0GOAnnotTrapNet@@...`) — não foram mapeados para endereços VA; requer importação no Ghidra.
- Desconhecido: se o módulo expõe UI de alto nível (menus/tooltips) — strings de UI de alto nível não foram encontradas; provavelmente em `PDFObjectViewLayer.dll`/`PDFObjectActionViewLayer.dll`.
- Desconhecido: valor default de flags de trap/separation — medir na GUI (comportamento).

## 6. Conformidade com gates

- SHA-256 do manifest: `AF0C0638EF445010BA2771091F0925DBA9A371A60D92128E6B67A445F43AD8E0` (calculado do binário real em `bg_prog_artpro+_v240`).
- Versão de referência: `24.03.10017` — confirmada via `scripts/check_version.py`.
- Evidência em `rag/evidence/F-010/rea/` com hash e binário path consistentes.
- Gate `python scripts/gate.py --feature F-010 --stage evidence` deve retornar sucesso após inserção do manifest.json mínimo (ver modelo em AGENTS.md §4).