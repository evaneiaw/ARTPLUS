---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800012b0
nome: GetStagger
assinatura: "Stagger GetStagger(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800012b0"
---

# LayoutParameters :: GetStagger @ 0x1800012b0

## Xrefs de entrada

- 18000cf28  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180006131  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: enum LayoutParameters::Stagger __cdecl
   LayoutParameters::GridParameters::GetStagger(void)const __ptr64 */

Stagger __thiscall LayoutParameters::GridParameters::GetStagger(GridParameters *this)

{
                    /* 0x12b0  25  ?GetStagger@GridParameters@LayoutParameters@@QEBA?AW4Stagger@2@XZ
                        */
  return *(Stagger *)(this + 0x50);
}

```
