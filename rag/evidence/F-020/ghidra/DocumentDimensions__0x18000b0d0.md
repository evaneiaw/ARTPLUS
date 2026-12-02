---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000b0d0
funcao: DocumentDimensions::Box::Factory::AddGridLine
nome: AddGridLine
assinatura: "void AddGridLine(Factory * this, PointBase<YAGL::MilliPointCoordinateSystem> * param_1, PointBase<YAGL::MilliPointCoordinateSystem> * param_2)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024094, 18002e774, Entry, 18000bbac, 18000bddd, 18000c20b, 18000c7a7, 18000ca24, 18000cea0]
strings: []
---

# DocumentDimensions.dll :: AddGridLine @ 0x18000b0d0

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::AddGridLine`  
**Assinatura (Ghidra):** `void AddGridLine(Factory * this, PointBase<YAGL::MilliPointCoordinateSystem> * param_1, PointBase<YAGL::MilliPointCoordinateSystem> * param_2)`  
**Confianca:** alta

## Xrefs de entrada

- 180024094 DATA from <data>
- 18002e774 DATA from <data>
- Entry Point EXTERNAL from <data>
- 18000bbac UNCONDITIONAL_CALL from GetResult@18000b630
- 18000bddd UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c20b UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c7a7 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000ca24 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000cea0 UNCONDITIONAL_CALL from GetResult@18000b630

## Callees

- 180018428  FUN_180018428
- 180019490  memmove
- EXTERNAL:0000002d  SetStrokeDash
- EXTERNAL:0000004f  AddOnTop
- EXTERNAL:00000058  Path
- EXTERNAL:00000059  SetStrokePaint
- EXTERNAL:0000005a  SetStrokeCap
- EXTERNAL:0000005d  SetStrokeWidth
- EXTERNAL:0000005e  SetHalftoneSet
- EXTERNAL:00000062  GetDefaultHalftone
- EXTERNAL:00000063  GetHalftones
- EXTERNAL:00000098  ~SubpathFactory
- EXTERNAL:00000099  SubpathFactory
- EXTERNAL:0000009a  ~CompoundFactory
- EXTERNAL:0000009b  GetResult
- EXTERNAL:0000009c  BeginAt
- EXTERNAL:0000009d  LineTo
- EXTERNAL:0000009e  AddSubpath
- EXTERNAL:0000009f  CompoundFactory
- EXTERNAL:000000a0  End

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* private: void __cdecl DocumentDimensions::Box::Factory::AddGridLine(class YAGL::PointBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64,class YAGL::PointBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64)const __ptr64 */

void __thiscall
DocumentDimensions::Box::Factory::AddGridLine
          (Factory *this,PointBase<YAGL::MilliPointCoordinateSystem> *param_1,
          PointBase<YAGL::MilliPointCoordinateSystem> *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  SubpathFactory *pSVar6;
  undefined8 uVar7;
  Path *this_00;
  void *_Dst;
  Halftones *this_01;
  undefined8 local_178;
  undefined8 uStack_170;
  undefined1 local_168 [24];
  undefined4 uStack_150;
  undefined4 uStack_14c;
  CompoundFactory local_148 [16];
  undefined8 local_138;
  double dStack_130;
  undefined8 local_128;
  undefined8 local_120;
  undefined8 local_118;
  undefined8 local_110;
  undefined8 uStack_108;
  void *local_100;
  longlong local_f8;
  longlong local_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined4 local_c8;
  undefined4 uStack_c4;
  undefined4 uStack_c0;
  undefined4 uStack_bc;
  SubpathFactory local_a8 [128];
  
                    /* 0xb0d0  32
                       ?AddGridLine@Factory@Box@DocumentDimensions@@AEBAXAEBV?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@0@Z
                        */
  if (*(int *)(this + 0xcc) != 0) {
    YAGL::CompoundFactory::CompoundFactory(local_148);
    pSVar6 = (SubpathFactory *)YAGL::SubpathFactory::SubpathFactory(local_a8);
    pSVar6 = YAGL::SubpathFactory::BeginAt(pSVar6,param_1);
    pSVar6 = YAGL::SubpathFactory::LineTo(pSVar6,param_2);
    uVar7 = YAGL::SubpathFactory::End(pSVar6);
    YAGL::CompoundFactory::AddSubpath(local_148,uVar7);
    YAGL::SubpathFactory::~SubpathFactory(local_a8);
    YAGL::CompoundFactory::GetResult(local_148);
    this_00 = (Path *)FUN_180018428(0x488);
    if (this_00 == (Path *)0x0) {
      this_00 = (Path *)0x0;
    }
    else {
      if (CONCAT44(uStack_14c,uStack_150) != 0) {
        LOCK();
        piVar1 = (int *)(CONCAT44(uStack_14c,uStack_150) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      ArtDoc::Path::Path(this_00,local_168);
      *(undefined ***)this_00 = ArtDoc::Path::vftable;
      *(undefined ***)(this_00 + 0x20) = ArtDoc::Path::vftable;
    }
    if (*(longlong *)(this + 0x1c0) != 0) {
      LOCK();
      piVar1 = (int *)(*(longlong *)(this + 0x1c0) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_178 = *(undefined8 *)(this + 0x1b8);
    uStack_170 = *(undefined8 *)(this + 0x1c0);
    ArtDoc::Strokable::SetStrokePaint((Strokable *)this_00,&local_178);
    local_c8 = *(undefined4 *)(this + 0xd0);
    uStack_c4 = *(undefined4 *)(this + 0xd4);
    uStack_c0 = *(undefined4 *)(this + 0xd8);
    uStack_bc = *(undefined4 *)(this + 0xdc);
    ArtDoc::Strokable::SetStrokeWidth((Strokable *)this_00,&local_c8);
    ArtDoc::Strokable::SetStrokeCap((Strokable *)this_00,2);
    if (*(int *)(this + 0xcc) == 1) {
      local_138 = *(undefined8 *)(this + 0xd0);
      dStack_130 = *(double *)(this + 0xd8) * _DAT_18001e048;
      _Dst = (void *)FUN_180018428(0x10);
      memmove(_Dst,&local_138,0x10);
      local_118 = 0;
      local_120 = 0;
      local_128 = 0;
      uStack_108 = 0;
      local_e8 = local_110;
      uStack_e0 = 0;
      local_100 = _Dst;
      local_f8 = (longlong)_Dst + 0x10;
      local_f0 = (longlong)_Dst + 0x10;
      ArtDoc::Strokable::SetStrokeDash((Strokable *)this_00,&local_100);
    }
    this_01 = ArtDoc::Document::GetHalftones(*(Document **)this);
    uVar7 = ArtDoc::Halftones::GetDefaultHalftone(this_01);
    ArtDoc::Fillable::SetHalftoneSet((Fillable *)this_00,uVar7);
    ArtDoc::Group::AddOnTop(*(Group **)(this + 0x1d0),(ContentObject *)this_00);
    plVar4 = (longlong *)CONCAT44(uStack_14c,uStack_150);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar4 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar1 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    YAGL::CompoundFactory::~CompoundFactory(local_148);
  }
  return;
}

```
