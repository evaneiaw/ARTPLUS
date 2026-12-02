---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001220
nome: GetGridSizeY
assinatura: "double GetGridSizeY(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001220"
---

# LayoutParameters :: GetGridSizeY @ 0x180001220

## Xrefs de entrada

- 18000cf14  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetGridSizeY(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetGridSizeY(GridParameters *this)

{
  int iVar1;
  double dVar2;
  
                    /* 0x1220  20  ?GetGridSizeY@GridParameters@LayoutParameters@@QEBANXZ */
  iVar1 = *(int *)(this + 0x28);
  if ((iVar1 == 0) || ((iVar1 != 0x5a && ((iVar1 == 0xb4 || (iVar1 != 0x10e)))))) {
    dVar2 = *(double *)(this + 8);
  }
  else {
    dVar2 = *(double *)this;
  }
  return (double)(*(int *)(this + 0x14) + -1) * *(double *)(this + 0x20) +
         (double)*(int *)(this + 0x14) * dVar2;
}

```
