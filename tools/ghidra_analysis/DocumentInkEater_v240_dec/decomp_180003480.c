// address: 180003480
// name: FUN_180003480
// namespace: Global
// signature: RectangleBase<YAGL::MilliPointCoordinateSystem> * __fastcall FUN_180003480(RectangleBase<YAGL::MilliPointCoordinateSystem> * param_1, longlong param_2, PageBox param_3)
// body_size: 162
// --- callers ---
//   180002be0 FUN_180002be0
// --- callees ---
//   EXTERNAL:00000008 GetFormInstance
//   EXTERNAL:00000054 GetFillPaint
//   EXTERNAL:00000018 GetPageBox
//   EXTERNAL:0000007a GetRectangleCompound
// --- strings referenced ---
//   18000f2c0  "0001363e"
//   18000f178  "0001424e"
//   18000f268  "00013c32"
//   18000f540  "00015bc6"
// --- decompiled ---

RectangleBase<YAGL::MilliPointCoordinateSystem> *
FUN_180003480(RectangleBase<YAGL::MilliPointCoordinateSystem> *param_1,longlong param_2,
             PageBox param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  FormPaint *pFVar4;
  longlong *plVar5;
  longlong lVar6;
  Path *this;
  shared_ptr<ArtPaint::Paint_const_> *psVar7;
  
  this = DocumentLayout::Station::GetFormInstance((Station *)(param_2 + 0x370));
  psVar7 = ArtDoc::Fillable::GetFillPaint((Fillable *)this);
  pFVar4 = *(FormPaint **)psVar7;
  if (*(longlong *)(psVar7 + 8) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(psVar7 + 8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  plVar5 = *(longlong **)(psVar7 + 8);
  DocumentEdit::GetPageBox(pFVar4,param_3);
  YAGL::GetRectangleCompound(param_1);
  if (plVar5 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar5 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar5)(plVar5);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return param_1;
}


