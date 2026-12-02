---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800011c0
nome: GetFirstFillingSequence
assinatura: "FillingSequence GetFirstFillingSequence(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800011c0"
---

# LayoutParameters :: GetFirstFillingSequence @ 0x1800011c0

## Xrefs de entrada

- 18000cf0c  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 1800069a0  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: enum LayoutParameters::FillingSequence __cdecl
   LayoutParameters::GridParameters::GetFirstFillingSequence(void)const __ptr64 */

FillingSequence __thiscall
LayoutParameters::GridParameters::GetFirstFillingSequence(GridParameters *this)

{
                    /* 0x11c0  18
                       ?GetFirstFillingSequence@GridParameters@LayoutParameters@@QEBA?AW4FillingSequence@2@XZ
                        */
  return *(FillingSequence *)(this + 0x68);
}

```
