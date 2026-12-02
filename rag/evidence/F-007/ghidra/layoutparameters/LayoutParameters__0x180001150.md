---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001150
nome: GetCellNumbersX
assinatura: "int GetCellNumbersX(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001150"
---

# LayoutParameters :: GetCellNumbersX @ 0x180001150

## Xrefs de entrada

- 18000cef0  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180005190  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: int __cdecl LayoutParameters::GridParameters::GetCellNumbersX(void)const __ptr64 */

int __thiscall LayoutParameters::GridParameters::GetCellNumbersX(GridParameters *this)

{
                    /* 0x1150  11  ?GetCellNumbersX@GridParameters@LayoutParameters@@QEBAHXZ */
  return *(int *)(this + 0x10);
}

```
