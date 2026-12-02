---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001290
nome: GetRollover
assinatura: "RolloverType GetRollover(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001290"
---

# LayoutParameters :: GetRollover @ 0x180001290

## Xrefs de entrada

- 18000cf20  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 1800059bc  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: enum LayoutParameters::RolloverType __cdecl
   LayoutParameters::GridParameters::GetRollover(void)const __ptr64 */

RolloverType __thiscall LayoutParameters::GridParameters::GetRollover(GridParameters *this)

{
                    /* 0x1290  23
                       ?GetRollover@GridParameters@LayoutParameters@@QEBA?AW4RolloverType@2@XZ */
  return *(RolloverType *)(this + 0x38);
}

```
