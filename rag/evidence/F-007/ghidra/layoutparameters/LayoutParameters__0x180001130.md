---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001130
nome: GetCellGapX
assinatura: "double GetCellGapX(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001130"
---

# LayoutParameters :: GetCellGapX @ 0x180001130

## Xrefs de entrada

- 18000cee8  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 1800053f5  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetCellGapX(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetCellGapX(GridParameters *this)

{
                    /* 0x1130  9  ?GetCellGapX@GridParameters@LayoutParameters@@QEBANXZ */
  return *(double *)(this + 0x18);
}

```
