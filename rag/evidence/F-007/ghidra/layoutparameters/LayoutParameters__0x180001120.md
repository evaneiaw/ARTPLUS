---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001120
nome: GetBleed
assinatura: "double GetBleed(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001120"
---

# LayoutParameters :: GetBleed @ 0x180001120

## Xrefs de entrada

- 18000cee4  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180005810  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetBleed(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetBleed(GridParameters *this)

{
                    /* 0x1120  8  ?GetBleed@GridParameters@LayoutParameters@@QEBANXZ */
  return *(double *)(this + 0x30);
}

```
