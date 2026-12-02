// 18006f1e0  WarpedArt
// undefined WarpedArt(WarpedArt * this, shared_ptr<DocumentWarp::GridInfo_const_> param_1, TransformationBase<YAGL::MilliPointCoordinateSystem> * param_2, WarpInfo * param_3)

/* public: __cdecl DocumentWarp::WarpedArt::WarpedArt(class std::shared_ptr<class
   DocumentWarp::GridInfo const >,class YAGL::TransformationBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64,struct DocumentWarp::WarpInfo const & __ptr64)
   __ptr64 */

WarpedArt * __thiscall
DocumentWarp::WarpedArt::WarpedArt
          (WarpedArt *this,undefined8 *param_2,undefined8 *param_3,undefined4 *param_4)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  undefined4 uVar5;
  undefined4 uVar6;
  undefined4 uVar7;
  undefined8 uVar8;
  longlong lVar9;
  
                    /* 0x6f1e0  40
                       ??0WarpedArt@DocumentWarp@@QEAA@V?$shared_ptr@$$CBVGridInfo@DocumentWarp@@@std@@AEBV?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@AEBUWarpInfo@1@@Z
                        */
  ArtDoc::Group::Group((Group *)this,0x1fe);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(undefined8 *)(this + 0x370) = 0;
  *(undefined8 *)(this + 0x378) = 0;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *(undefined8 *)(this + 0x370) = *param_2;
  *(undefined8 *)(this + 0x378) = param_2[1];
  uVar8 = param_3[1];
  *(undefined8 *)(this + 0x380) = *param_3;
  *(undefined8 *)(this + 0x388) = uVar8;
  uVar8 = param_3[3];
  *(undefined8 *)(this + 0x390) = param_3[2];
  *(undefined8 *)(this + 0x398) = uVar8;
  uVar8 = param_3[5];
  *(undefined8 *)(this + 0x3a0) = param_3[4];
  *(undefined8 *)(this + 0x3a8) = uVar8;
  uVar5 = *(undefined4 *)((longlong)param_3 + 0x34);
  uVar6 = *(undefined4 *)(param_3 + 7);
  uVar7 = *(undefined4 *)((longlong)param_3 + 0x3c);
  *(undefined4 *)(this + 0x3b0) = *(undefined4 *)(param_3 + 6);
  *(undefined4 *)(this + 0x3b4) = uVar5;
  *(undefined4 *)(this + 0x3b8) = uVar6;
  *(undefined4 *)(this + 0x3bc) = uVar7;
  uVar5 = param_4[1];
  uVar6 = param_4[2];
  uVar7 = param_4[3];
  *(undefined4 *)(this + 0x3c0) = *param_4;
  *(undefined4 *)(this + 0x3c4) = uVar5;
  *(undefined4 *)(this + 0x3c8) = uVar6;
  *(undefined4 *)(this + 0x3cc) = uVar7;
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar9 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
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
  return this;
}

