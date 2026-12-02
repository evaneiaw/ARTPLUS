---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800012a0
nome: GetSecondFillingSequence
assinatura: "FillingSequence GetSecondFillingSequence(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800012a0"
---

# LayoutParameters :: GetSecondFillingSequence @ 0x1800012a0

## Xrefs de entrada

- 18000cf24  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180006c95  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: enum LayoutParameters::FillingSequence __cdecl
   LayoutParameters::GridParameters::GetSecondFillingSequence(void)const __ptr64 */

FillingSequence __thiscall
LayoutParameters::GridParameters::GetSecondFillingSequence(GridParameters *this)

{
                    /* 0x12a0  24
                       ?GetSecondFillingSequence@GridParameters@LayoutParameters@@QEBA?AW4FillingSequence@2@XZ
                        */
  return *(FillingSequence *)(this + 0x6c);
}

```
