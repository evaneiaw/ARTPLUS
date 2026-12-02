---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800011b0
nome: GetContinuousPrintingDirection
assinatura: "ContinuousPrintingDirection GetContinuousPrintingDirection(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800011b0"
---

# LayoutParameters :: GetContinuousPrintingDirection @ 0x1800011b0

## Xrefs de entrada

- 18000cf08  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180005e6a  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: enum LayoutParameters::ContinuousPrintingDirection __cdecl
   LayoutParameters::GridParameters::GetContinuousPrintingDirection(void)const __ptr64 */

ContinuousPrintingDirection __thiscall
LayoutParameters::GridParameters::GetContinuousPrintingDirection(GridParameters *this)

{
                    /* 0x11b0  17
                       ?GetContinuousPrintingDirection@GridParameters@LayoutParameters@@QEBA?AW4ContinuousPrintingDirection@2@XZ
                        */
  return *(ContinuousPrintingDirection *)(this + 0x48);
}

```
