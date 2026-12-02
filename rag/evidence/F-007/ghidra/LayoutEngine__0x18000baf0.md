---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x18000baf0
nome: GetGridBox
assinatura: "void GetGridBox(LayoutEngine * this, TBox<double> * param_1)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x18000baf0"
---

# LayoutEngine :: GetGridBox @ 0x18000baf0

## Xrefs de entrada

- 1800718a8  DATA  from <data>
- 18007e924  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- EXTERNAL:0000000f  GetGridSizeY
- EXTERNAL:00000010  GetGridSizeX

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* private: void __cdecl LayoutEngine::LayoutEngine::GetGridBox(class ADT::TBox<double> & __ptr64)
   __ptr64 */

void __thiscall LayoutEngine::LayoutEngine::GetGridBox(LayoutEngine *this,TBox<double> *param_1)

{
  double dVar1;
  
                    /* 0xbaf0  157  ?GetGridBox@LayoutEngine@1@AEAAXAEAV?$TBox@N@ADT@@@Z */
  *(undefined8 *)param_1 = 0;
  dVar1 = LayoutParameters::GridParameters::GetGridSizeX((GridParameters *)(this + 0x18));
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(double *)(param_1 + 8) = dVar1;
  dVar1 = LayoutParameters::GridParameters::GetGridSizeY((GridParameters *)(this + 0x18));
  *(double *)(param_1 + 0x18) = dVar1;
  return;
}

```
