---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800012d0
nome: GetStaggerPartialLabels
assinatura: "bool GetStaggerPartialLabels(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800012d0"
---

# LayoutParameters :: GetStaggerPartialLabels @ 0x1800012d0

## Xrefs de entrada

- 18000cf30  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 1800064f7  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: bool __cdecl LayoutParameters::GridParameters::GetStaggerPartialLabels(void)const __ptr64
    */

bool __thiscall LayoutParameters::GridParameters::GetStaggerPartialLabels(GridParameters *this)

{
                    /* 0x12d0  27
                       ?GetStaggerPartialLabels@GridParameters@LayoutParameters@@QEBA_NXZ */
  return (bool)this[100];
}

```
