---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001180
nome: GetCellSizeX
assinatura: "double GetCellSizeX(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001180"
---

# LayoutParameters :: GetCellSizeX @ 0x180001180

## Xrefs de entrada

- 18000cefc  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180004dd8  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetCellSizeX(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetCellSizeX(GridParameters *this)

{
                    /* 0x1180  14  ?GetCellSizeX@GridParameters@LayoutParameters@@QEBANXZ */
  return *(double *)this;
}

```
