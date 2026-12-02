---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001160
nome: GetCellNumbersY
assinatura: "int GetCellNumbersY(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001160"
---

# LayoutParameters :: GetCellNumbersY @ 0x180001160

## Xrefs de entrada

- 18000cef4  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180005264  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: int __cdecl LayoutParameters::GridParameters::GetCellNumbersY(void)const __ptr64 */

int __thiscall LayoutParameters::GridParameters::GetCellNumbersY(GridParameters *this)

{
                    /* 0x1160  12  ?GetCellNumbersY@GridParameters@LayoutParameters@@QEBAHXZ */
  return *(int *)(this + 0x14);
}

```
