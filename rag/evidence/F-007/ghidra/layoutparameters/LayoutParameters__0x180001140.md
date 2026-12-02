---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001140
nome: GetCellGapY
assinatura: "double GetCellGapY(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001140"
---

# LayoutParameters :: GetCellGapY @ 0x180001140

## Xrefs de entrada

- 18000ceec  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 1800054d4  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetCellGapY(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetCellGapY(GridParameters *this)

{
                    /* 0x1140  10  ?GetCellGapY@GridParameters@LayoutParameters@@QEBANXZ */
  return *(double *)(this + 0x20);
}

```
