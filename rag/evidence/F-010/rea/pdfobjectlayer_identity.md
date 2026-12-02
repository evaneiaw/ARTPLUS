# PDFObjectLayer.dll — Identity (F-010)

- **Binary path**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\PDFObjectLayer.dll`
- **SHA-256**: `AF0C0638EF445010BA2771091F0925DBA9A371A60D92128E6B67A445F43AD8E0`
- **File size**: 2354096 bytes
- **Architecture**: x64 PE64
- **Compiler**: Microsoft Visual C/C++ 19.38.33134 (MSVC 2022 17.8)
- **Linker**: Microsoft Linker 14.38.33134
- **Debug data**: POGO records present
- **Authenticode signing**: Windows Authenticode (PKCS #7), signed by Sectigo/Ltd. (timestamp from 2024)
- **Imported DLLs** (20 modules, total 6512 functions across all):
  - FontLayer.dll (247 funcs)
  - PDFAccessLayer.dll (340 funcs)
  - XMPLibCore.dll (65 funcs)
  - EncryptionLayer.dll (15 funcs)
  - JPXSupportLayer.dll (5 funcs)
  - JPEGSupportLayer.dll (3 funcs)
  - libxmlSupportLayer.dll (24 funcs)
  - MD5SupportLayer.dll (2 funcs)
  - ImageSupportLayer.dll (5 funcs)
  - BasicFrameworkCoreLayer.dll (377 funcs)
  - libxml.dll (17 funcs)
  - MSVCP140.dll (2 funcs)
  - VCRUNTIME140.dll (14 funcs)
  - VCRUNTIME140_1.dll (1 func)
  - api-ms-win-crt-runtime-l1-1-0.dll (12 funcs)
  - api-ms-win-crt-utility-l1-1-0.dll (1 func)
  - api-ms-win-crt-math-l1-1-0.dll (11 funcs)
  - api-ms-win-crt-stdio-l1-1-0.dll (1 func)
  - api-ms-win-crt-heap-l1-1-0.dll (3 funcs)
  - KERNEL32.dll (19 funcs)

- **Exported symbols**: 6024 entry points (C++ mangled names exported for internal/integration use).
- **Sections**:
  - .text: VA=0x1000, VSize=0x12D238B, RawSize=0x12D2400, entropy=6.335
  - .rdata: VA=0x15D000, VSize=0x6EE7A8, RawSize=0x6EE800, entropy=6.084
  - .data: VA=0x1A6B000, VSize=0x4E9AF8, RawSize=0x234000, entropy=4.632
  - .pdata: VA=0x1F55000, VSize=0xA2FD8, RawSize=0xA3000, entropy=6.068
  - .rsrc: VA=0x1FFA000, VSize=0x3DD98, RawSize=0x3DE00, entropy=4.725
  - .reloc: VA=0x2038000, VSize=0x53730, RawSize=0x53800, entropy=5.443
  - .textidx: VA=0x12D4000, VSize=0xA7903, RawSize=0xA7A00 (index section)
  - .fnp_dir / .fnp_mar: small metadata files

## Discrepância com a triagem automática anterior

**Fato**: `docs/reverse-engineering/PDFObjectLayer_AUTO_TRIAGE.md` (gerado em 2026-11-19) registra:
- SHA-256 `ba6f1eeecdf5b9bb5aa587b35821ed6b3118d133075fe425ac5a7a5988aa4a7d`
- tamanho 2335784 bytes
- DIE: Microsoft Linker 14.41.34435 / Compiler 19.41.34435 (VS 2022 17.11)
- seções: `.text` 0x1000/0x15B000, `.rdata` 0x15D000, `.data` 0x21C000, `.pdata` 0x227000, `.rsrc` 0x23A000, `.reloc` 0x23B000

**Fato**: o binário v24.03.10017 medido agora em `bg_prog_artpro+_v240` tem:
- SHA-256 `AF0C0638EF445010BA2771091F0925DBA9A371A60D92128E6B67A445F43AD8E0`
- tamanho 2354096 bytes
- DIE: Microsoft Linker 14.38.33134 / Compiler 19.38.33134 (VS 2022 17.8)
- seções adicionais `.textidx`, `.fnp_dir`, `.fnp_mar`, endereços de seção diferentes

> Hipótese: a triagem automática anterior foi gerada contra o binário da v25.03.116 (que usa VS 17.11) mas rotulada como v240 — o mesmo erro de versão já documentado em `AGENTS.md` §0 e `docs/agents/REFERENCE_VERSION.md`. Teste que confirmaria: recomputar SHA-256 do `PDFObjectLayer.dll` da instalação v250 quando essa instalação estiver disponível (atualmente `C:\Esko\bg_prog_artpro+_v250\...\PDFObjectLayer.dll` não existe nesta máquina). **Não usar o hash/sections do AUTO_TRIAGE como evidência v24.**

## RTTI / Classes observadas (strings mangled)

As seguintes classes/objetos aparecem nos símbolos exportados e strings de tipo RTTI (demangled onde possível, mantendo forma original para rastreabilidade):

- `GODeviceNSpace` — espaço de cores DeviceN
- `GOSeparationSpace` — espaço de separação (single separation)
- `GOAnnotTrapNet` — anotação de rede de trap
- `GOSharedObject` template instanciado com `VGOSeparationSpace`, `VGOSeparationSpace`, etc.
- `GOColorSpaceResource`, `GOColorState`, `GOColoredTilingColorSpace`, `GOUncoloredTilingColorSpace`
- `GOCMYKValue`, `GOColorValue`, `GOColorNValue`, `GOColorPalette`
- `GOXObject`, `GOForm`, `GOPath`, `GOImage`, `GOText`, `GOAnnotTrapNet`, `GOAnnotMarkup`, etc.
- `GADoc`, `GADict`, `GAArray`, `GAString`, `GAName`, `GANumber`, `GAStream`, `GAObject`, `GAObjectProxy`
- `GAGlyphArrayItem`, `GAGlyphW2Item`, `GAGlyphWItem`
- `GAGlyphArrayItem`, `GAGlyphW2Item`, `GAGlyphWItem`
- `GACloneStrategy`, `GAShallowCloneStrategy`, `GADeepCloneStrategy`, `GACloneKeepStrategy`, `GAPartialCloneStrategy`
- `GAMixingHints`, `GAColorSpec`, `GAColorantName`, `GAColorSpace`
- `GAFilter`, `GADCTFilter`, `GAFlateFilter`, `GALZWFilter`, `GAJPXFilter`, `GAJPEGFilter`
- `GAOCDigSignatureMessage`, `GAOCDidChangeMessage`, `GAOCInsertPagesMessage`, `GAOCDeletePagesMessage`, `GAOCMovePagesMessage`, `GAOCReplacePagesMessage`, `GAOCWillSaveMessage`, `GAOCDidSaveMessage`

> **Observação**: os nomes acima são obtidos de strings mangled (C++ name mangling) presentes no binário; confirmação de classe completa requer desserialização do Ghidra, mas a existência destes símbolos é evidência estática direta de que o módulo define/usa estas classes.

## Export symbols (resumo)

Os 6024 símbolos exportados abrangem as principais funcionalidades do módulo PDFObjectLayer, entre elas:

- Criação e gestão de espaços de cores DeviceN (`??0GODeviceNSpace@@...`, `?CreateSeparationSpace@GOObjectFactory@@...`)
- Operações de separação (`?Get@GOSeparationSpace@@...`, `?GetNrComponents@GOSeparationSpace@@...`, `?GetColorantNames@GOSeparationSpace@@...`)
- Anotações de trap (`??0GOAnnotTrapNet@@...`, `??1GOAnnotTrapNet@@...`)
- Gerenciamento de documentos e recursos (`?Get@?$GSharedObject@VGOSeparationSpace@@@@QEBAPEAVGOSeparationSpace@@XZ`, `?CreateTrueColorSpec@GODeviceNSpace@@...`)
- Funções de conversão e remap (`?RemapCMYKProcessColorComponents@GODeviceNSpace@@...`, `?RemapProcessColors@GODeviceNSpace@@...`)

Esses símbolos servem de ponto de partida para a identificação de funcionalidades candidatas a F-010.