---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800011d0
nome: GetGridSizeX
assinatura: "double GetGridSizeX(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800011d0"
---

# LayoutParameters :: GetGridSizeX @ 0x1800011d0

## Xrefs de entrada

- 18000cf10  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetGridSizeX(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetGridSizeX(GridParameters *this)

{
  int iVar1;
  GridParameters *pGVar2;
  
                    /* 0x11d0  19  ?GetGridSizeX@GridParameters@LayoutParameters@@QEBANXZ */
  iVar1 = *(int *)(this + 0x28);
  if ((iVar1 == 0) || ((iVar1 != 0x5a && ((iVar1 == 0xb4 || (iVar1 != 0x10e)))))) {
    pGVar2 = this;
  }
  else {
    pGVar2 = this + 8;
  }
  return (double)(*(int *)(this + 0x10) + -1) * *(double *)(this + 0x18) +
         (double)*(int *)(this + 0x10) * *(double *)pGVar2;
}

```
