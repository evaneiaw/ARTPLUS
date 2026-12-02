---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800012c0
nome: GetStaggerOffset
assinatura: "double GetStaggerOffset(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800012c0"
---

# LayoutParameters :: GetStaggerOffset @ 0x1800012c0

## Xrefs de entrada

- 18000cf2c  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180006354  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetStaggerOffset(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetStaggerOffset(GridParameters *this)

{
                    /* 0x12c0  26  ?GetStaggerOffset@GridParameters@LayoutParameters@@QEBANXZ */
  return *(double *)(this + 0x58);
}

```
