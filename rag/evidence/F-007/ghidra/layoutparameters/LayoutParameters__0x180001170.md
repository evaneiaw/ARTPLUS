---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001170
nome: GetCellRotation
assinatura: "Rotation GetCellRotation(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001170"
---

# LayoutParameters :: GetCellRotation @ 0x180001170

## Xrefs de entrada

- 18000cef8  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180005670  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: enum LayoutParameters::Rotation __cdecl
   LayoutParameters::GridParameters::GetCellRotation(void)const __ptr64 */

Rotation __thiscall LayoutParameters::GridParameters::GetCellRotation(GridParameters *this)

{
                    /* 0x1170  13
                       ?GetCellRotation@GridParameters@LayoutParameters@@QEBA?AW4Rotation@2@XZ */
  return *(Rotation *)(this + 0x28);
}

```
