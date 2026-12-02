---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180001270
nome: GetHeadTurn
assinatura: "HeadTurn GetHeadTurn(GridParameters * this)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180001270"
---

# LayoutParameters :: GetHeadTurn @ 0x180001270

## Xrefs de entrada

- 18000cf18  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 180006626  UNCONDITIONAL_CALL  from ToXml @ 180003f40

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: enum LayoutParameters::HeadTurn __cdecl
   LayoutParameters::GridParameters::GetHeadTurn(void)const __ptr64 */

HeadTurn __thiscall LayoutParameters::GridParameters::GetHeadTurn(GridParameters *this)

{
                    /* 0x1270  21
                       ?GetHeadTurn@GridParameters@LayoutParameters@@QEBA?AW4HeadTurn@2@XZ */
  return *(HeadTurn *)(this + 0x4c);
}

```
