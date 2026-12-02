// address: 180004210
// name: FUN_180004210
// namespace: Global
// signature: ulonglong __fastcall FUN_180004210(longlong param_1, longlong * param_2, undefined8 param_3, double param_4)
// body_size: 669
// --- callers ---
// --- callees ---
//   180002240 FUN_180002240
//   EXTERNAL:00000078 Spread
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
//   EXTERNAL:0000007a GetRectangleCompound
//   18000d050 __security_check_cookie
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   180010250  "0x3ff0000000000000"
//   180010258  "0x3ff6b851eb851eb8"
//   18000f540  "00015bc6"
//   18000f530  "00015c96"
//   18000f5f0  "000161c6"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_180004210(longlong param_1,longlong *param_2,undefined8 param_3,double param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  undefined8 *extraout_RAX;
  undefined8 *puVar7;
  undefined1 auStackY_188 [32];
  CoordinateBase<YAGL::MilliPointCoordinateSystem> *local_148;
  longlong *plStack_140;
  CoordinateBase<YAGL::MilliPointCoordinateSystem> *local_138;
  longlong *plStack_130;
  undefined8 *local_120;
  undefined8 *local_118;
  longlong local_110;
  undefined8 local_100;
  undefined8 uStack_f8;
  undefined8 local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  undefined8 uStack_d8;
  undefined8 local_d0;
  undefined8 uStack_c8;
  undefined1 local_c0;
  char local_b8;
  undefined8 *local_68;
  
  puVar6 = (undefined8 *)(DAT_1800170c0 ^ (ulonglong)auStackY_188);
  if (*(char *)(param_1 + 0x29) != '\0') {
    local_68 = puVar6;
    puVar6 = (undefined8 *)(**(code **)(*param_2 + 0x158))(param_2,&local_120);
    if (local_120 != local_118) {
      puVar7 = local_120 + 1;
      do {
        local_100 = *puVar7;
        uStack_f8 = puVar7[1];
        local_f0 = puVar7[2];
        uStack_e8 = puVar7[3];
        local_e0 = puVar7[4];
        uStack_d8 = puVar7[5];
        local_d0 = puVar7[6];
        uStack_c8 = puVar7[7];
        local_c0 = *(undefined1 *)(puVar7 + 8);
        YAGL::GetRectangleCompound((RectangleBase<YAGL::MilliPointCoordinateSystem> *)&local_138);
        if ((local_138 == (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)0x0) ||
           (*(double *)(param_1 + 0x20) == 0.0)) {
          if (plStack_130 != (longlong *)0x0) {
            LOCK();
            *(int *)(plStack_130 + 1) = (int)plStack_130[1] + 1;
            UNLOCK();
          }
          local_148 = local_138;
          plStack_140 = plStack_130;
        }
        else {
          local_b8 = '\0';
          YAGL::Spread((Compound *)&local_148,local_138,(int)param_1 + 0x18,param_4,1.42,
                       (optional<YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem>_> *)
                       0x3ff0000000000000);
          if (local_b8 != '\0') {
            local_b8 = '\0';
          }
        }
        puVar6 = *(undefined8 **)(param_1 + 0x38);
        if (puVar6 == *(undefined8 **)(param_1 + 0x40)) {
          FUN_180002240((longlong *)(param_1 + 0x30),(longlong)puVar6,&local_148);
        }
        else {
          *puVar6 = 0;
          puVar6[1] = 0;
          *puVar6 = local_148;
          puVar6[1] = plStack_140;
          local_148 = (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)0x0;
          plStack_140 = (longlong *)0x0;
          *(longlong *)(param_1 + 0x38) = *(longlong *)(param_1 + 0x38) + 0x10;
        }
        plVar5 = plStack_140;
        if (plStack_140 != (longlong *)0x0) {
          LOCK();
          plVar1 = plStack_140 + 1;
          lVar4 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar4 == 1) {
            (**(code **)*plStack_140)(plStack_140);
            LOCK();
            piVar2 = (int *)((longlong)plVar5 + 0xc);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar5 + 8))(plVar5);
            }
          }
        }
        plVar5 = plStack_130;
        if (plStack_130 != (longlong *)0x0) {
          LOCK();
          plVar1 = plStack_130 + 1;
          lVar4 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar4 == 1) {
            (**(code **)*plStack_130)(plStack_130);
            LOCK();
            piVar2 = (int *)((longlong)plVar5 + 0xc);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*plVar5 + 8))(plVar5);
            }
          }
        }
        puVar6 = puVar7 + 9;
        puVar7 = puVar7 + 10;
      } while (puVar6 != local_118);
    }
    if (local_120 != (undefined8 *)0x0) {
      puVar6 = local_120;
      if ((0xfff < (ulonglong)(((local_110 - (longlong)local_120) / 0x50) * 0x50)) &&
         (puVar6 = (undefined8 *)local_120[-1],
         0x1f < (ulonglong)((longlong)local_120 + (-8 - (longlong)puVar6)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar6);
      puVar6 = extraout_RAX;
    }
  }
  return (ulonglong)puVar6 & 0xffffffffffffff00;
}


