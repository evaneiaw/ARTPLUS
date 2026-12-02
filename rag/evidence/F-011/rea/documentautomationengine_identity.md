# DocumentAutomationEngine.dll — Identidade (triagem REA v24)

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentAutomationEngine.dll`
- **Versão de referência**: `24.03.10017`
- **SHA-256**: `1B2EE5A2D239089B61B277A4BD60C0CD3BB3EC485B8605D42DCC8493C6E5579C` (calculado do binário real em `bg_prog_artpro+_v240`, 2026-11-26)
- **Tamanho**: 816 560 bytes
- **Arquitetura**: PE64, x64, subsystem 2 (GUI)
- **ImageBase**: `0x180000000`
- **EntryPoint**: `0x180079B9C` (RVA `0x79B9C`)
- **TimeDateStamp**: `0x65F084EE` (12/03/2024 18:41, coerente com v24.03)
- **DllCharacteristics**: `0x160` (ASLR + DEP; sem CFG)
- **DIE**:
  - Filetype: PE64
  - Linker: Microsoft Linker `14.38.33134`
  - Compiler: Microsoft Visual C/C++ `19.38.33134` [C++]
  - Library: Microsoft C/C++ Runtime [dynamic]
  - Tool: Microsoft Visual Studio 2022, 17.8
  - Sign tool: Windows Authenticode (2.0) [PKCS #7] — **binário assinado**
  - Debug data: Records [POGO] (Profile Guided Optimization)
- **Seções** (pefile, 6 seções; entropia por seção):

| Seção | VA | VSize | RawPtr | RawSize | Entropia |
|---|---|---|---|---|---|
| `.text` | `0x1000` | `0x8334B` | `0x400` | `0x83400` | 6.148 |
| `.rdata` | `0x85000` | `0x2D90C` | `0x83800` | `0x2DA00` | 5.444 |
| `.data` | `0xB3000` | `0x10551` | `0xB1200` | `0xBE00` | 4.897 |
| `.pdata` | `0xC4000` | `0x5964` | `0xBD000` | `0x5A00` | 5.816 |
| `.rsrc` | `0xCA000` | `0x1E0` | `0xC2A00` | `0x200` | 4.725 |
| `.reloc` | `0xCB000` | `0x1D94` | `0xC2C00` | `0x1E00` | 5.431 |

- **Exports**: 73 (lista completa em `rag/sources/DocumentAutomationEngine_pefile_v240.txt`)
- **Imports** (26 DLLs: 19 específicas + 7 `api-ms-win-crt-*`): `aesynclib.dll` (11), `DocumentEdit.dll` (3), `EventBrokerLib.dll` (14), `SmartNames.dll` (25), `Ticket.dll` (5), `Document.dll` (53), `VariableEngine.dll` (13), `Logging.dll` (3), `ExtraBoostFilesystem.dll` (20), `WS2_32.dll` (22), `aaserver_c.dll` (23), `BGMWare.dll` (13), `BGTypes.dll` (149), `boost_filesystem.dll` (10), `KERNEL32.dll` (44), `MSVCP140.dll` (91), `VCRUNTIME140.dll` (17), `VCRUNTIME140_1.dll` (1), `api-ms-win-crt-runtime-l1-1-0.dll` (15), `api-ms-win-crt-heap-l1-1-0.dll` (5), `api-ms-win-crt-stdio-l1-1-0.dll` (1), `api-ms-win-crt-string-l1-1-0.dll` (5), `api-ms-win-crt-math-l1-1-0.dll` (4), `api-ms-win-crt-convert-l1-1-0.dll` (1), `api-ms-win-crt-environment-l1-1-0.dll` (1), `api-ms-win-crt-time-l1-1-0.dll` (1). Total de imports resolvidos: 572.
- **Recursos**: 1 recurso (RT_GROUP_ICON? id 24/2/1033 — pequeno, provavelmente ícone de módulo).
- **Segurança**: diretório Security presente (assinatura PKCS#7, tamanho 11184 bytes).

## Observações sobre triagem anterior

- O arquivo `docs/reverse-engineering/DocumentAutomationEngine_AUTO_TRIAGE.md` (gerado 2026-11-19) reportava tamanho 827432 bytes e SHA-256 `cff9a8cd21b199f74e79ce09f15a6ba66d1c72312ecaf77643d465f6c279ae52`. O binário real medido em `bg_prog_artpro+_v240` tem 816560 bytes e SHA-256 `1B2EE5A2...`. A triagem anterior foi, portanto, gerada contra um binário diferente (provavelmente v25 ou outra cópia) e **não** deve ser usada como evidência da v24. Esta triagem recalcula tudo a partir do binário real.
- `scripts/inspect_pe.py` é **hardcoded** para `ArtPro+.exe` (ignora argumento de linha de comando) e não serve para triagem deste DLL; a estrutura acima foi extraída com `pefile` diretamente.

## Desconhecido

- Desconhecido: por que a triagem AUTO_TRIAGE anterior difere em tamanho/hash — provavelmente gerada contra v25; confirmar comparando com `C:\Esko\bg_prog_artpro+_v250` se disponível (fora do fluxo ativo).
- Desconhecido: conteúdo do recurso `.rsrc` (ícone?) — requer extração; não é relevante para F-011.
- Desconhecido: endereços VA de funções internas relevantes (os exports dão 73 entry points, mas a lógica interna exige Ghidra).