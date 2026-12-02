---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x1800094e0
nome: LayoutEngine
assinatura: "undefined LayoutEngine(LayoutEngine * this, GridParameters * param_1, vector<LayoutEngine::RunlistItem,std::allocator<LayoutEngine::RunlistItem>_> * param_2)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x1800094e0"
---

# LayoutEngine :: LayoutEngine @ 0x1800094e0

## Xrefs de entrada

- 18007167c  DATA  from <data>
- 18007e7d4  DATA  from <data>
- Entry Point  EXTERNAL  from <data>

## Callees

- 180008f90  FUN_180008f90
- 18005d130  FUN_18005d130

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* public: __cdecl LayoutEngine::LayoutEngine::LayoutEngine(class LayoutParameters::GridParameters
   const & __ptr64,class std::vector<class LayoutEngine::RunlistItem,class std::allocator<class
   LayoutEngine::RunlistItem> > const & __ptr64) __ptr64 */

LayoutEngine * __thiscall
LayoutEngine::LayoutEngine::LayoutEngine
          (LayoutEngine *this,GridParameters *param_1,
          vector<LayoutEngine::RunlistItem,std::allocator<LayoutEngine::RunlistItem>_> *param_2)

{
  undefined8 uVar1;
  longlong lVar2;
  
                    /* 0x94e0  18
                       ??0LayoutEngine@0@QEAA@AEBVGridParameters@LayoutParameters@@AEBV?$vector@VRunlistItem@LayoutEngine@@V?$allocator@VRunlistItem@LayoutEngine@@@std@@@std@@@Z
                        */
  FUN_180008f90((ulonglong *)this,(longlong *)param_2);
  uVar1 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)(this + 0x18) = *(undefined8 *)param_1;
  *(undefined8 *)(this + 0x20) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x28) = *(undefined8 *)(param_1 + 0x10);
  *(undefined8 *)(this + 0x30) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(this + 0x38) = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x40) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x38);
  *(undefined8 *)(this + 0x48) = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(this + 0x50) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x48);
  *(undefined8 *)(this + 0x58) = *(undefined8 *)(param_1 + 0x40);
  *(undefined8 *)(this + 0x60) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x58);
  *(undefined8 *)(this + 0x68) = *(undefined8 *)(param_1 + 0x50);
  *(undefined8 *)(this + 0x70) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x68);
  *(undefined8 *)(this + 0x78) = *(undefined8 *)(param_1 + 0x60);
  *(undefined8 *)(this + 0x80) = uVar1;
  *(undefined8 *)(this + 0x88) = *(undefined8 *)(param_1 + 0x70);
  *(longlong *)(this + 0x90) = 0;
  *(undefined8 *)(this + 0x98) = 0;
  lVar2 = FUN_18005d130(0xf8);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *(longlong *)(this + 0x90) = lVar2;
  *(undefined8 *)(this + 0xa0) = 0;
  *(longlong *)(this + 0xd0) = 0;
  *(undefined8 *)(this + 0xd8) = 0;
  lVar2 = FUN_18005d130(0x70);
  *(longlong *)lVar2 = lVar2;
  *(longlong *)(lVar2 + 8) = lVar2;
  *(longlong *)(lVar2 + 0x10) = lVar2;
  *(undefined2 *)(lVar2 + 0x18) = 0x101;
  *(longlong *)(this + 0xd0) = lVar2;
  *(undefined4 *)(this + 0xe0) = 1;
  *(undefined4 *)(this + 0xe4) = 1;
  return this;
}

```
