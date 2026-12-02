---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001280
nome: GetOverlapDistance
assinatura: "double GetOverlapDistance(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001280"
---

# LayoutParameters :: GetOverlapDistance @ 0x180001280

## Xrefs de entrada

- 18000cf1c  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180005cb5  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: double __cdecl LayoutParameters::GridParameters::GetOverlapDistance(void)const __ptr64 */

double __thiscall LayoutParameters::GridParameters::GetOverlapDistance(GridParameters *this)

{
                    /* 0x1280  22  ?GetOverlapDistance@GridParameters@LayoutParameters@@QEBANXZ */
  return *(double *)(this + 0x40);
}

```
