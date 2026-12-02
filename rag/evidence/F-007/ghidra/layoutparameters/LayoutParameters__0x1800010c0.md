---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800010c0
nome: GetActualCellSizeX
assinatura: "double GetActualCellSizeX(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800010c0"
---

# LayoutParameters :: GetActualCellSizeX @ 0x1800010c0

## Xrefs de entrada

- 18000cedc  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetActualCellSizeX(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetActualCellSizeX(GridParameters *this)

{
  int iVar1;
  
                    /* 0x10c0  6  ?GetActualCellSizeX@GridParameters@LayoutParameters@@QEBANXZ */
  iVar1 = *(int *)(this + 0x28);
  if ((iVar1 == 0) || ((iVar1 != 0x5a && ((iVar1 == 0xb4 || (iVar1 != 0x10e)))))) {
    return *(double *)this;
  }
  return *(double *)(this + 8);
}

```
