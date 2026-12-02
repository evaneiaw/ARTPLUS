---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x18000c7f0
nome: SetGridStation
assinatura: "bool SetGridStation(LayoutEngine * this, int param_1, int param_2, GridStation * param_3)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x18000c7f0"
---

# LayoutEngine :: SetGridStation @ 0x18000c7f0

## Xrefs de entrada

- 180071a34  DATA  from <data>
- 18007e9a8  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- 180007470  FUN_180007470
- 180009160  GridStation
- 18001c550  ~GridStation

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* private: bool __cdecl LayoutEngine::LayoutEngine::SetGridStation(int,int,class
   LayoutEngine::GridStation & __ptr64) __ptr64 */

bool __thiscall
LayoutEngine::LayoutEngine::SetGridStation
          (LayoutEngine *this,int param_1,int param_2,GridStation *param_3)

{
  undefined8 local_f8 [2];
  int local_e8;
  int local_e4;
  GridStation local_e0 [216];
  
                    /* 0xc7f0  256  ?SetGridStation@LayoutEngine@1@AEAA_NHHAEAVGridStation@1@@Z */
  local_e8 = param_1;
  local_e4 = param_2;
  GridStation::GridStation(local_e0,param_3);
  FUN_180007470((longlong *)(this + 0x90),local_f8,(longlong *)&local_e8);
  GridStation::~GridStation(local_e0);
  return false;
}

```
