---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001190
nome: GetCellSizeY
assinatura: "double GetCellSizeY(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001190"
---

# LayoutParameters :: GetCellSizeY @ 0x180001190

## Xrefs de entrada

- 18000cf00  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180004f42  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetCellSizeY(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetCellSizeY(GridParameters *this)

{
                    /* 0x1190  15  ?GetCellSizeY@GridParameters@LayoutParameters@@QEBANXZ */
  return *(double *)(this + 8);
}

```
