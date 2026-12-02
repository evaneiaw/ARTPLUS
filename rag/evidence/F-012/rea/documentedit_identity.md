# DocumentEdit.dll — Identidade (REA, triagem leve)

- **Binário**: `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll`
- **Versão de referência**: `24.03.10017` (fonte: `docs/agents/REFERENCE_VERSION.md`)
- **Data da triagem**: 2026-11-26
- **SHA-256 (medido do arquivo v240)**: `BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54`
- **Tamanho**: `1557936` bytes
- **Comando de medição**:
  - `Get-FileHash 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll' -Algorithm SHA256 | Format-List`
  - `Get-Item 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll' | Select-Object Name,Length,FullName`

## Cabeçalho PE (pefile)

| Campo | Valor |
|---|---|
| Machine | `0x8664` (AMD64) |
| NumberOfSections | `6` |
| TimeDateStamp | `0x65f084f0` |
| Characteristics | `0x2022` |
| ImageBase | `0x180000000` |
| SizeOfImage | `0x17b000` |
| Subsystem | `2` (Windows GUI) |
| DllCharacteristics | `0x4160` |

Fonte: `rag/sources/DocumentEdit_pefile_v240.txt` (extraído via `pefile`).

## Seções

| Seção | VA | VSize | RawPtr | RawSize | Entropia | Characteristics |
|---|---:|---:|---:|---:|---:|---:|
| `.text` | 0x1000 | 0xe3e07 | 0x400 | 0xe4000 | 6.338 | 0x60000020 |
| `.rdata` | 0xe5000 | 0x6aaf0 | 0xe4400 | 0x6ac00 | 5.445 | 0x40000040 |
| `.data` | 0x150000 | 0x1b3d0 | 0x14f000 | 0x19600 | 4.395 | 0xc0000040 |
| `.pdata` | 0x16c000 | 0xb970 | 0x168600 | 0xba00 | 6.034 | 0x40000040 |
| `.rsrc` | 0x178000 | 0x1e0 | 0x174000 | 0x200 | 4.708 | 0x40000040 |
| `.reloc` | 0x179000 | 0x3b20 | 0x174200 | 0x3c00 | 5.433 | 0x42000040 |

Fonte: `rag/sources/DocumentEdit_pefile_v240.txt`.

## DIE (Detect It Easy)

- PE64
- Linker: Microsoft Linker (14.38.33134)
- Compiler: Microsoft Visual C/C++ (19.38.33134) [C++]
- Library: Microsoft C/C++ Runtime [dynamic]
- Tool: Microsoft Visual Studio (2022, 17.8)
- Sign tool: Windows Authenticode (2.0) [PKCS #7]
- Debug data: Records [POGO]

Fonte: `rag/sources/DocumentEdit_die_v240.json` (comando: `diec -j <bin>`).

## Observação sobre toolchain

A triagem automática anterior (`docs/reverse-engineering/DocumentEdit_AUTO_TRIAGE.md`, 2026-11-18) registrou hash `c228a1e0bc3c16b06ffc650768fd49a05b7d9fe62dda9f550d238f54dbbee524`, tamanho `1550376` bytes e toolchain `14.41/19.41/17.11`, divergente do binário v240 medido nesta triagem. **Fato**: os hashes/tamanhos/toolchains diferem; a auto-triagem anterior não é evidência do binário v240 atual. Esta triagem usa exclusivamente medições do arquivo em `bg_prog_artpro+_v240`.

## Nota sobre `scripts/inspect_pe.py`

`scripts/inspect_pe.py` tem caminho hardcoded para `ArtPro+.exe` e ignora o argumento; a saída correta de PE foi obtida via `pefile` e gravada em `rag/sources/DocumentEdit_inspect_pe_v240.txt` e `rag/sources/DocumentEdit_pefile_v240.txt`.
