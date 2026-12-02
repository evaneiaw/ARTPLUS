---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800012e0
nome: GetStaggerRepeat
assinatura: "int GetStaggerRepeat(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800012e0"
---

# LayoutParameters :: GetStaggerRepeat @ 0x1800012e0

## Xrefs de entrada

- 18000cf34  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180006426  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: int __cdecl LayoutParameters::GridParameters::GetStaggerRepeat(void)const __ptr64 */

int __thiscall LayoutParameters::GridParameters::GetStaggerRepeat(GridParameters *this)

{
                    /* 0x12e0  28  ?GetStaggerRepeat@GridParameters@LayoutParameters@@QEBAHXZ */
  return *(int *)(this + 0x60);
}

```
