---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x1800012f0
nome: GetVersion
assinatura: "int GetVersion(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x1800012f0"
---

# LayoutParameters :: GetVersion @ 0x1800012f0

## Xrefs de entrada

- 18000cf38  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180004678  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: int __cdecl LayoutParameters::GridParameters::GetVersion(void)const __ptr64 */

int __thiscall LayoutParameters::GridParameters::GetVersion(GridParameters *this)

{
                    /* 0x12f0  29  ?GetVersion@GridParameters@LayoutParameters@@QEBAHXZ */
  return *(int *)(this + 0x70);
}

```
