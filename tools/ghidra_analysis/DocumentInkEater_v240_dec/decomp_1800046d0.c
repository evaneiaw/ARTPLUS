// address: 1800046d0
// name: FUN_1800046d0
// namespace: Global
// signature: ulonglong __fastcall FUN_1800046d0(longlong param_1, longlong param_2, undefined8 param_3, double param_4)
// body_size: 532
// --- callers ---
// --- callees ---
//   180003260 FUN_180003260
//   1800039b0 FUN_1800039b0
//   180002240 FUN_180002240
//   EXTERNAL:00000078 Spread
//   18000d050 __security_check_cookie
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   18000f530  "00015c96"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_1800046d0(longlong param_1,longlong param_2,undefined8 param_3,double param_4)

{
  longlong *plVar1;
  int *piVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  undefined8 *puVar6;
  longlong lVar7;
  longlong *plVar8;
  longlong *plVar9;
  vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_>
  *pvVar10;
  undefined1 auStackY_f8 [32];
  CoordinateBase<YAGL::MilliPointCoordinateSystem> *local_b8;
  longlong *plStack_b0;
  CoordinateBase<YAGL::MilliPointCoordinateSystem> *local_a8;
  longlong *plStack_a0;
  vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_>
  local_90 [8];
  longlong *local_88;
  char local_78;
  ulonglong local_28;
  
  local_28 = DAT_1800170c0 ^ (ulonglong)auStackY_f8;
  plVar9 = FUN_1800039b0(&local_b8,param_2,*(int *)(param_1 + 8));
  if (local_b8 != (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)0x0) {
    if (*(char *)(param_1 + 0x20) != '\0') {
      pvVar10 = FUN_180003260(local_90,&local_b8);
      plVar8 = plStack_b0;
      local_b8 = *(CoordinateBase<YAGL::MilliPointCoordinateSystem> **)pvVar10;
      plVar9 = *(longlong **)(pvVar10 + 8);
      *(undefined8 *)pvVar10 = 0;
      *(undefined8 *)(pvVar10 + 8) = 0;
      if (plStack_b0 != (longlong *)0x0) {
        LOCK();
        plVar1 = plStack_b0 + 1;
        lVar7 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          puVar6 = (undefined8 *)*plStack_b0;
          plStack_b0 = plVar9;
          (*(code *)*puVar6)(plVar8);
          LOCK();
          piVar2 = (int *)((longlong)plVar8 + 0xc);
          iVar4 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          plVar9 = plStack_b0;
          if (iVar4 == 1) {
            (**(code **)(*plVar8 + 8))(plVar8);
            plVar9 = plStack_b0;
          }
        }
      }
      plStack_b0 = plVar9;
      if (local_88 != (longlong *)0x0) {
        LOCK();
        plVar9 = local_88 + 1;
        lVar7 = *plVar9;
        *(int *)plVar9 = (int)*plVar9 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*local_88)(local_88);
          LOCK();
          piVar2 = (int *)((longlong)local_88 + 0xc);
          iVar4 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*local_88 + 8))(local_88);
          }
        }
      }
    }
    if ((local_b8 == (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)0x0) ||
       (*(double *)(param_1 + 0x18) == 0.0)) {
      if (plStack_b0 != (longlong *)0x0) {
        LOCK();
        *(int *)(plStack_b0 + 1) = (int)plStack_b0[1] + 1;
        UNLOCK();
      }
      local_a8 = local_b8;
      plStack_a0 = plStack_b0;
    }
    else {
      local_78 = '\0';
      YAGL::Spread((Compound *)&local_a8,local_b8,(int)param_1 + 0x10,param_4,1.42,
                   (optional<YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem>_> *)
                   0x3ff0000000000000);
      if (local_78 != '\0') {
        local_78 = '\0';
      }
    }
    plVar9 = plStack_a0;
    puVar6 = *(undefined8 **)(param_1 + 0x30);
    if (puVar6 == *(undefined8 **)(param_1 + 0x38)) {
      plVar9 = FUN_180002240((longlong *)(param_1 + 0x28),(longlong)puVar6,&local_a8);
    }
    else {
      *puVar6 = 0;
      puVar6[1] = 0;
      *puVar6 = local_a8;
      puVar6[1] = plStack_a0;
      local_a8 = (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)0x0;
      plStack_a0 = (longlong *)0x0;
      *(longlong *)(param_1 + 0x30) = *(longlong *)(param_1 + 0x30) + 0x10;
    }
    plVar8 = plStack_a0;
    if (plStack_a0 != (longlong *)0x0) {
      LOCK();
      puVar3 = (uint *)(plStack_a0 + 1);
      uVar5 = *puVar3;
      plVar9 = (longlong *)(ulonglong)uVar5;
      *puVar3 = *puVar3 - 1;
      UNLOCK();
      if (uVar5 == 1) {
        (**(code **)*plStack_a0)(plStack_a0);
        LOCK();
        puVar3 = (uint *)((longlong)plVar8 + 0xc);
        uVar5 = *puVar3;
        plVar9 = (longlong *)(ulonglong)uVar5;
        *puVar3 = *puVar3 - 1;
        UNLOCK();
        if (uVar5 == 1) {
          plVar9 = (longlong *)(**(code **)(*plVar8 + 8))(plVar8);
        }
      }
    }
  }
  plVar8 = plStack_b0;
  if (plStack_b0 != (longlong *)0x0) {
    LOCK();
    puVar3 = (uint *)(plStack_b0 + 1);
    uVar5 = *puVar3;
    plVar9 = (longlong *)(ulonglong)uVar5;
    *puVar3 = *puVar3 - 1;
    UNLOCK();
    if (uVar5 == 1) {
      plVar9 = (longlong *)(**(code **)*plStack_b0)(plStack_b0);
      LOCK();
      piVar2 = (int *)((longlong)plVar8 + 0xc);
      iVar4 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        plVar9 = (longlong *)(**(code **)(*plVar8 + 8))(plVar8);
      }
    }
  }
  return (ulonglong)plVar9 & 0xffffffffffffff00;
}


