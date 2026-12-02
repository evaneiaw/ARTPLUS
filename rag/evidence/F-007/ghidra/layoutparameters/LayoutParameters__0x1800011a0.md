---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800011a0
nome: GetClipOverlaps
assinatura: "bool GetClipOverlaps(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800011a0"
---

# LayoutParameters :: GetClipOverlaps @ 0x1800011a0

## Xrefs de entrada

- 18000cf04  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180005b49  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: bool __cdecl LayoutParameters::GridParameters::GetClipOverlaps(void)const __ptr64 */

bool __thiscall LayoutParameters::GridParameters::GetClipOverlaps(GridParameters *this)

{
                    /* 0x11a0  16  ?GetClipOverlaps@GridParameters@LayoutParameters@@QEBA_NXZ */
  return (bool)this[0x3c];
}

```
