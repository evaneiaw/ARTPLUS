---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800010f0
nome: GetActualCellSizeY
assinatura: "double GetActualCellSizeY(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800010f0"
---

# LayoutParameters :: GetActualCellSizeY @ 0x1800010f0

## Xrefs de entrada

- 18000cee0  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetActualCellSizeY(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetActualCellSizeY(GridParameters *this)

{
  int iVar1;
  
                    /* 0x10f0  7  ?GetActualCellSizeY@GridParameters@LayoutParameters@@QEBANXZ */
  iVar1 = *(int *)(this + 0x28);
  if ((iVar1 == 0) || ((iVar1 != 0x5a && ((iVar1 == 0xb4 || (iVar1 != 0x10e)))))) {
    return *(double *)(this + 8);
  }
  return *(double *)this;
}

```
