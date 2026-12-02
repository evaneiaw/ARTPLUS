// address: 18000bca0
// name: GetInkEaterPaint
// namespace: DocumentInkEater
// signature: shared_ptr<ArtPaint::AxialShadingPaint_const_> __cdecl GetInkEaterPaint(Content * param_1, function<bool___cdecl(std::shared_ptr<ArtDoc::LayerProperties>_const&___ptr64)> * param_2, bool param_3, function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)> * param_4, vector<ArtDoc::Path*___ptr64,std::allocator<ArtDoc::Path*___ptr64>_> * param_5, PaintOptions * param_6)
// body_size: 999
// --- callers ---
// --- callees ---
//   EXTERNAL:00000082 RotatedRectangle
//   180009d10 FUN_180009d10
//   180008090 FUN_180008090
//   EXTERNAL:00000071 GetBoundingBox
//   180001650 FUN_180001650
//   18000c810 FUN_18000c810
//   18000db84 cos
//   18000ba90 FUN_18000ba90
//   EXTERNAL:00000019 ApplyPaintToRotatedBoundingBox
//   18000db8a sin
//   18000a6f0 FUN_18000a6f0
//   180006da0 FUN_180006da0
//   EXTERNAL:00000072 ~RotatedRectangle
//   18000aca0 FUN_18000aca0
// --- strings referenced ---
//   18000f580  "00015ef6"
//   18000f4f8  "00015f54"
//   180010348  "0x3ff921fb54442d18"
//   1800102b0  "-0x8000000000000000"
//   180010358  "-0x4006de04abbbd2e8"
//   18000f500  "00015fbc"
//   18000f270  "00013cba"
// --- decompiled ---

/* class std::shared_ptr<class ArtPaint::AxialShadingPaint const > __cdecl
   DocumentInkEater::GetInkEaterPaint(class ArtDoc::Content const & __ptr64,class std::function<bool
   __cdecl(class std::shared_ptr<class ArtDoc::LayerProperties> const & __ptr64)> const &
   __ptr64,bool,class std::function<bool __cdecl(class ArtDoc::ContentObject const & __ptr64)> const
   & __ptr64,class std::vector<class ArtDoc::Path * __ptr64,class std::allocator<class ArtDoc::Path
   * __ptr64> > const & __ptr64,struct DocumentInkEater::PaintOptions const & __ptr64) */

Content * __cdecl
DocumentInkEater::GetInkEaterPaint
          (Content *param_1,
          function<bool___cdecl(std::shared_ptr<ArtDoc::LayerProperties>_const&___ptr64)> *param_2,
          bool param_3,function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)> *param_4,
          vector<ArtDoc::Path*___ptr64,std::allocator<ArtDoc::Path*___ptr64>_> *param_5,
          PaintOptions *param_6)

{
  longlong *plVar1;
  int *piVar2;
  longlong *plVar3;
  int iVar4;
  double dVar5;
  ulonglong uVar6;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRVar7;
  longlong lVar8;
  undefined8 *puVar9;
  undefined7 in_register_00000081;
  PageBox *in_stack_00000038;
  longlong local_2c8;
  longlong *plStack_2c0;
  undefined8 *local_2b8;
  undefined8 *local_2b0;
  undefined8 *local_2a0;
  longlong local_298;
  longlong local_278;
  longlong *plStack_270;
  undefined8 local_268;
  longlong *local_260;
  longlong local_258 [4];
  undefined8 local_238;
  undefined8 uStack_230;
  undefined8 local_228;
  undefined8 uStack_220;
  undefined8 local_218;
  undefined8 uStack_210;
  undefined8 local_208;
  undefined8 uStack_200;
  undefined8 local_1f8;
  undefined8 uStack_1f0;
  undefined8 local_1e8;
  double local_1d8;
  double local_1d0;
  double local_1c8;
  double local_1c0;
  undefined8 local_1b0;
  undefined8 local_1a0;
  RotatedRectangle local_198 [88];
  undefined1 local_140 [160];
  undefined1 local_a0 [120];
  
                    /* 0xbca0  2
                       ?GetInkEaterPaint@DocumentInkEater@@YA?AV?$shared_ptr@$$CBVAxialShadingPaint@ArtPaint@@@std@@AEBVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBV?$shared_ptr@VLayerProperties@ArtDoc@@@std@@@Z@3@_NAEBV?$function@$$A6A_NAEBVContentObject@ArtDoc@@@Z@3@AEBV?$vector@PEAVPath@ArtDoc@@V?$allocator@PEAVPath@ArtDoc@@@std@@@3@AEBUPaintOptions@1@@Z
                        */
  if (((*(longlong *)param_6 == *(longlong *)(param_6 + 8)) ||
      (*(undefined8 *)(in_stack_00000038 + 4) == *(undefined8 *)(in_stack_00000038 + 6))) ||
     ((ulonglong)*(undefined8 *)(in_stack_00000038 + 2) < 2)) {
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
  }
  else {
    FUN_18000a6f0((ulonglong *)&local_2b8,(Content *)param_2,CONCAT71(in_register_00000081,param_3),
                  (char)param_4,(longlong)param_5,(undefined8 *)param_6,in_stack_00000038);
    if (((longlong)local_2b0 - (longlong)local_2b8) / 0x38 ==
        (local_298 - (longlong)local_2a0) / 0x38) {
      for (; local_2b8 != local_2b0; local_2b8 = local_2b8 + 7) {
        uVar6 = FUN_180006da0(local_2b8,local_2a0);
        if ((char)uVar6 == '\0') goto LAB_18000bdd2;
        local_2a0 = local_2a0 + 7;
      }
      *(undefined8 *)param_1 = 0;
      *(undefined8 *)(param_1 + 8) = 0;
      *(undefined8 *)param_1 = 0;
      *(undefined8 *)(param_1 + 8) = 0;
    }
    else {
LAB_18000bdd2:
      FUN_180009d10(local_258,(longlong *)&local_2b8,(longlong *)&local_2a0,
                    (longlong)in_stack_00000038);
      FUN_18000aca0(&local_2c8,local_258);
      if (local_2c8 == 0) {
        if (plStack_2c0 != (longlong *)0x0) {
          LOCK();
          plVar3 = plStack_2c0 + 1;
          lVar8 = *plVar3;
          *(int *)plVar3 = (int)*plVar3 + -1;
          UNLOCK();
          if ((int)lVar8 == 1) {
            (**(code **)*plStack_2c0)(plStack_2c0);
            LOCK();
            piVar2 = (int *)((longlong)plStack_2c0 + 0xc);
            iVar4 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*plStack_2c0 + 8))(plStack_2c0);
            }
          }
        }
        *(undefined8 *)param_1 = 0;
        *(undefined8 *)(param_1 + 8) = 0;
        *(undefined8 *)param_1 = 0;
        *(undefined8 *)(param_1 + 8) = 0;
        FUN_18000c810(local_258);
      }
      else {
        pRVar7 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
                 FUN_18000ba90((longlong)local_140,(Content *)param_2,*in_stack_00000038);
        YAGL::RotatedRectangle::RotatedRectangle((RotatedRectangle *)&local_238,pRVar7,0.0);
        if (in_stack_00000038[1] == 1) {
          lVar8 = YAGL::RotatedRectangle::GetBoundingBox((RotatedRectangle *)&local_238);
          dVar5 = cos(1.5707963267948966);
          local_1d0 = sin(1.5707963267948966);
          local_1c8 = -local_1d0;
          local_1b0 = 0;
          local_1a0 = 0;
          local_1d8 = dVar5;
          local_1c0 = dVar5;
          pRVar7 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
                   FUN_180001650((longlong)local_a0,&local_1d8,lVar8);
          puVar9 = (undefined8 *)
                   YAGL::RotatedRectangle::RotatedRectangle(local_198,pRVar7,-1.5707963267948966);
          local_238 = *puVar9;
          uStack_230 = puVar9[1];
          local_228 = puVar9[2];
          uStack_220 = puVar9[3];
          local_218 = puVar9[4];
          uStack_210 = puVar9[5];
          local_208 = puVar9[6];
          uStack_200 = puVar9[7];
          local_1f8 = puVar9[8];
          uStack_1f0 = puVar9[9];
          local_1e8 = puVar9[10];
          YAGL::RotatedRectangle::~RotatedRectangle(local_198);
        }
        if (plStack_2c0 != (longlong *)0x0) {
          LOCK();
          *(int *)(plStack_2c0 + 1) = (int)plStack_2c0[1] + 1;
          UNLOCK();
        }
        local_278 = local_2c8;
        plStack_270 = plStack_2c0;
        DocumentEdit::ApplyPaintToRotatedBoundingBox
                  ((RotatedRectangle *)&local_268,
                   (shared_ptr<class_ArtPaint::Paint_const_> *)&local_238);
        plVar3 = plStack_270;
        if (plStack_270 != (longlong *)0x0) {
          LOCK();
          plVar1 = plStack_270 + 1;
          lVar8 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar8 == 1) {
            (**(code **)*plStack_270)(plStack_270);
            LOCK();
            piVar2 = (int *)((longlong)plVar3 + 0xc);
            iVar4 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*plVar3 + 8))(plVar3);
            }
          }
        }
        *(undefined8 *)param_1 = 0;
        *(undefined8 *)(param_1 + 8) = 0;
        if (local_260 != (longlong *)0x0) {
          LOCK();
          *(int *)(local_260 + 1) = (int)local_260[1] + 1;
          UNLOCK();
        }
        *(undefined8 *)param_1 = local_268;
        *(longlong **)(param_1 + 8) = local_260;
        if (local_260 != (longlong *)0x0) {
          LOCK();
          plVar3 = local_260 + 1;
          lVar8 = *plVar3;
          *(int *)plVar3 = (int)*plVar3 + -1;
          UNLOCK();
          if ((int)lVar8 == 1) {
            (**(code **)*local_260)(local_260);
            LOCK();
            piVar2 = (int *)((longlong)local_260 + 0xc);
            iVar4 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*local_260 + 8))(local_260);
            }
          }
        }
        YAGL::RotatedRectangle::~RotatedRectangle((RotatedRectangle *)&local_238);
        if (plStack_2c0 != (longlong *)0x0) {
          LOCK();
          plVar3 = plStack_2c0 + 1;
          lVar8 = *plVar3;
          *(int *)plVar3 = (int)*plVar3 + -1;
          UNLOCK();
          if ((int)lVar8 == 1) {
            (**(code **)*plStack_2c0)(plStack_2c0);
            LOCK();
            piVar2 = (int *)((longlong)plStack_2c0 + 0xc);
            iVar4 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar4 == 1) {
              (**(code **)(*plStack_2c0 + 8))(plStack_2c0);
            }
          }
        }
        FUN_18000c810(local_258);
      }
    }
    FUN_180008090((longlong *)&local_2a0);
    FUN_180008090((longlong *)&local_2b8);
  }
  return param_1;
}


