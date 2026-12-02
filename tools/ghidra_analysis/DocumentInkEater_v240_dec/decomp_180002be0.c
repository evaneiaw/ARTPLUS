// address: 180002be0
// name: FUN_180002be0
// namespace: Global
// signature: ulonglong __fastcall FUN_180002be0(longlong * param_1, longlong param_2, undefined8 param_3, double param_4)
// body_size: 903
// --- callers ---
//   180004a50 FUN_180004a50
// --- callees ---
//   180003260 FUN_180003260
//   180003480 FUN_180003480
//   180002240 FUN_180002240
//   EXTERNAL:0000007b operator*
//   EXTERNAL:00000079 Intersect
//   EXTERNAL:00000078 Spread
//   EXTERNAL:00000007 GetStationMask
//   EXTERNAL:00000006 GetAbsoluteTransformation
//   18000d050 __security_check_cookie
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   18000f2b8  "00013682"
//   18000f2b0  "000136de"
//   18000f548  "00015b4a"
//   18000f538  "00015c4c"
//   18000f530  "00015c96"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_180002be0(longlong *param_1,longlong param_2,undefined8 param_3,double param_4)

{
  longlong *plVar1;
  int *piVar2;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRVar3;
  uint *puVar4;
  uint uVar5;
  int iVar6;
  longlong *plVar7;
  longlong lVar8;
  longlong *plVar9;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRVar10;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRVar11;
  vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_>
  *pvVar12;
  undefined8 uVar13;
  undefined8 *puVar14;
  undefined1 auStackY_178 [32];
  longlong local_138;
  longlong *plStack_130;
  CoordinateBase<YAGL::MilliPointCoordinateSystem> *local_128;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRStack_120;
  CoordinateBase<YAGL::MilliPointCoordinateSystem> *local_118;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRStack_110;
  longlong *local_108;
  longlong local_f8;
  longlong *plStack_f0;
  vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_>
  local_e8 [8];
  longlong *local_e0;
  shared_ptr<class_YAGL::Compound_const_> local_d8 [8];
  longlong *local_d0;
  char local_88;
  ulonglong local_38;
  
  local_38 = DAT_1800170c0 ^ (ulonglong)auStackY_178;
  iVar6 = *(int *)(*param_1 + 0x28);
  if (iVar6 == 0) {
    pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
              DocumentLayout::Station::GetStationMask((Station *)(param_2 + 0x370));
  }
  else if ((iVar6 == 1) || (iVar6 != 2)) {
    pRVar11 = FUN_180003480((RectangleBase<YAGL::MilliPointCoordinateSystem> *)&local_138,param_2,3)
    ;
  }
  else {
    pRVar11 = FUN_180003480((RectangleBase<YAGL::MilliPointCoordinateSystem> *)&local_138,param_2,0)
    ;
  }
  if (local_138 != 0) {
    if (*(char *)(*param_1 + 0x40) != '\0') {
      pvVar12 = FUN_180003260(local_e8,&local_138);
      plVar9 = plStack_130;
      local_138 = *(longlong *)pvVar12;
      plVar7 = *(longlong **)(pvVar12 + 8);
      *(undefined8 *)pvVar12 = 0;
      *(undefined8 *)(pvVar12 + 8) = 0;
      if (plStack_130 != (longlong *)0x0) {
        LOCK();
        plVar1 = plStack_130 + 1;
        lVar8 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          puVar14 = (undefined8 *)*plStack_130;
          plStack_130 = plVar7;
          (*(code *)*puVar14)(plVar9);
          LOCK();
          piVar2 = (int *)((longlong)plVar9 + 0xc);
          iVar6 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          plVar7 = plStack_130;
          if (iVar6 == 1) {
            (**(code **)(*plVar9 + 8))(plVar9);
            plVar7 = plStack_130;
          }
        }
      }
      plStack_130 = plVar7;
      if (local_e0 != (longlong *)0x0) {
        LOCK();
        plVar7 = local_e0 + 1;
        lVar8 = *plVar7;
        *(int *)plVar7 = (int)*plVar7 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_e0)(local_e0);
          LOCK();
          piVar2 = (int *)((longlong)local_e0 + 0xc);
          iVar6 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar6 == 1) {
            (**(code **)(*local_e0 + 8))(local_e0);
          }
        }
      }
    }
    local_108 = &local_f8;
    if (plStack_130 != (longlong *)0x0) {
      LOCK();
      *(int *)(plStack_130 + 1) = (int)plStack_130[1] + 1;
      UNLOCK();
    }
    local_f8 = local_138;
    plStack_f0 = plStack_130;
    uVar13 = DocumentLayout::Station::GetAbsoluteTransformation((Station *)(param_2 + 0x370));
    YAGL::operator*(&local_128,uVar13,&local_f8);
    if (param_1[1] != 0) {
      puVar14 = (undefined8 *)
                YAGL::Intersect(local_d8,(shared_ptr<class_YAGL::Compound_const_> *)&local_128);
      pRVar10 = pRStack_120;
      local_128 = (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)*puVar14;
      pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)puVar14[1];
      *puVar14 = 0;
      puVar14[1] = 0;
      if (pRStack_120 != (RectangleBase<YAGL::MilliPointCoordinateSystem> *)0x0) {
        LOCK();
        pRVar3 = pRStack_120 + 8;
        iVar6 = *(int *)pRVar3;
        *(int *)pRVar3 = *(int *)pRVar3 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          puVar14 = *(undefined8 **)pRStack_120;
          pRStack_120 = pRVar11;
          (*(code *)*puVar14)(pRVar10);
          LOCK();
          pRVar11 = pRVar10 + 0xc;
          iVar6 = *(int *)pRVar11;
          *(int *)pRVar11 = *(int *)pRVar11 + -1;
          UNLOCK();
          pRVar11 = pRStack_120;
          if (iVar6 == 1) {
            (**(code **)(*(longlong *)pRVar10 + 8))(pRVar10);
            pRVar11 = pRStack_120;
          }
        }
      }
      pRStack_120 = pRVar11;
      if (local_d0 != (longlong *)0x0) {
        LOCK();
        plVar7 = local_d0 + 1;
        lVar8 = *plVar7;
        *(int *)plVar7 = (int)*plVar7 + -1;
        UNLOCK();
        if ((int)lVar8 == 1) {
          (**(code **)*local_d0)(local_d0);
          LOCK();
          piVar2 = (int *)((longlong)local_d0 + 0xc);
          iVar6 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar6 == 1) {
            (**(code **)(*local_d0 + 8))(local_d0);
          }
        }
      }
    }
    lVar8 = *param_1;
    if ((local_128 == (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)0x0) ||
       (*(double *)(lVar8 + 0x38) == 0.0)) {
      if (pRStack_120 != (RectangleBase<YAGL::MilliPointCoordinateSystem> *)0x0) {
        LOCK();
        *(int *)(pRStack_120 + 8) = *(int *)(pRStack_120 + 8) + 1;
        UNLOCK();
      }
      local_118 = local_128;
      pRStack_110 = pRStack_120;
    }
    else {
      local_88 = '\0';
      YAGL::Spread((Compound *)&local_118,local_128,(int)lVar8 + 0x30,param_4,1.42,
                   (optional<YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem>_> *)
                   0x3ff0000000000000);
      if (local_88 != '\0') {
        local_88 = '\0';
      }
    }
    pRVar11 = pRStack_110;
    puVar14 = *(undefined8 **)(lVar8 + 0x50);
    if (puVar14 == *(undefined8 **)(lVar8 + 0x58)) {
      pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
                FUN_180002240((longlong *)(lVar8 + 0x48),(longlong)puVar14,&local_118);
    }
    else {
      *puVar14 = 0;
      puVar14[1] = 0;
      *puVar14 = local_118;
      puVar14[1] = pRStack_110;
      local_118 = (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)0x0;
      pRStack_110 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)0x0;
      *(longlong *)(lVar8 + 0x50) = *(longlong *)(lVar8 + 0x50) + 0x10;
    }
    pRVar10 = pRStack_110;
    if (pRStack_110 != (RectangleBase<YAGL::MilliPointCoordinateSystem> *)0x0) {
      LOCK();
      pRVar3 = pRStack_110 + 8;
      uVar5 = *(uint *)pRVar3;
      pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)(ulonglong)uVar5;
      *(uint *)pRVar3 = *(uint *)pRVar3 - 1;
      UNLOCK();
      if (uVar5 == 1) {
        (*(code *)**(undefined8 **)pRStack_110)(pRStack_110);
        LOCK();
        pRVar3 = pRVar10 + 0xc;
        uVar5 = *(uint *)pRVar3;
        pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)(ulonglong)uVar5;
        *(uint *)pRVar3 = *(uint *)pRVar3 - 1;
        UNLOCK();
        if (uVar5 == 1) {
          pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
                    (**(code **)(*(longlong *)pRVar10 + 8))(pRVar10);
        }
      }
    }
    pRVar10 = pRStack_120;
    if (pRStack_120 != (RectangleBase<YAGL::MilliPointCoordinateSystem> *)0x0) {
      LOCK();
      pRVar3 = pRStack_120 + 8;
      uVar5 = *(uint *)pRVar3;
      pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)(ulonglong)uVar5;
      *(uint *)pRVar3 = *(uint *)pRVar3 - 1;
      UNLOCK();
      if (uVar5 == 1) {
        (*(code *)**(undefined8 **)pRStack_120)(pRStack_120);
        LOCK();
        pRVar3 = pRVar10 + 0xc;
        uVar5 = *(uint *)pRVar3;
        pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)(ulonglong)uVar5;
        *(uint *)pRVar3 = *(uint *)pRVar3 - 1;
        UNLOCK();
        if (uVar5 == 1) {
          pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
                    (**(code **)(*(longlong *)pRVar10 + 8))(pRVar10);
        }
      }
    }
  }
  plVar7 = plStack_130;
  if (plStack_130 != (longlong *)0x0) {
    LOCK();
    puVar4 = (uint *)(plStack_130 + 1);
    uVar5 = *puVar4;
    pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)(ulonglong)uVar5;
    *puVar4 = *puVar4 - 1;
    UNLOCK();
    if (uVar5 == 1) {
      pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
                (**(code **)*plStack_130)(plStack_130);
      LOCK();
      piVar2 = (int *)((longlong)plVar7 + 0xc);
      iVar6 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        pRVar11 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
                  (**(code **)(*plVar7 + 8))(plVar7);
      }
    }
  }
  return (ulonglong)pRVar11 & 0xffffffffffffff00;
}


