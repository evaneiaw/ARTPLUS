// address: 18000c3c0
// name: FUN_18000c3c0
// namespace: Global
// signature: longlong * __fastcall FUN_18000c3c0(longlong * param_1, longlong * param_2, longlong * param_3, longlong * param_4)
// body_size: 950
// --- callers ---
//   180009d10 FUN_180009d10
// --- callees ---
//   180008820 FUN_180008820
//   180006970 FUN_180006970
//   1800081d0 FUN_1800081d0
//   18000cb88 FUN_18000cb88
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
//   18000d050 __security_check_cookie
//   180004a80 FUN_180004a80
//   180004b30 FUN_180004b30
//   1800097a0 FUN_1800097a0
//   180009600 FUN_180009600
//   18000b9e0 FUN_18000b9e0
//   180006440 FUN_180006440
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   18000f5f0  "000161c6"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

longlong * FUN_18000c3c0(longlong *param_1,longlong *param_2,longlong *param_3,longlong *param_4)

{
  double dVar1;
  double dVar2;
  float *pfVar3;
  double dVar4;
  undefined8 uVar5;
  longlong lVar6;
  longlong lVar7;
  undefined8 *puVar8;
  void *pvVar9;
  longlong lVar10;
  longlong *plVar11;
  uint uVar12;
  ulonglong uVar13;
  ulonglong uVar14;
  undefined1 auStack_1c8 [32];
  uint local_1a8;
  float *local_1a0;
  longlong *local_198;
  uint local_190;
  longlong *local_188;
  longlong *local_180;
  longlong *local_178;
  longlong *local_170;
  longlong *local_168;
  undefined8 local_160 [4];
  undefined1 local_140 [8];
  longlong local_138 [3];
  undefined1 local_120 [160];
  void *local_80;
  void *pvStack_78;
  longlong *local_70;
  ulonglong local_68;
  ulonglong local_60;
  
  local_60 = DAT_1800170c0 ^ (ulonglong)auStack_1c8;
  local_1a8 = 0;
  uVar14 = *(longlong *)(*param_2 + 0x28) - *(longlong *)(*param_2 + 0x20) >> 3;
  local_80 = (void *)0x0;
  pvStack_78 = (void *)0x0;
  local_70 = (longlong *)0x0;
  local_188 = param_4;
  local_180 = param_2;
  local_178 = param_3;
  local_170 = param_1;
  local_168 = param_1;
  lVar6 = FUN_1800097a0((longlong)local_140,0,(longlong *)&local_80);
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (uVar14 != 0) {
    if (0x155555555555555 < uVar14) {
                    /* WARNING: Subroutine does not return */
      FUN_180004b30();
    }
    uVar13 = uVar14 * 0xc0;
    if (uVar13 < 0x1000) {
      if (uVar13 == 0) {
        local_80 = (void *)0x0;
      }
      else {
        local_80 = (void *)FUN_18000cb88(uVar13);
      }
    }
    else {
      if (uVar13 + 0x27 <= uVar13) {
                    /* WARNING: Subroutine does not return */
        FUN_180004a80();
      }
      lVar7 = FUN_18000cb88(uVar13 + 0x27);
      if (lVar7 == 0) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      local_80 = (void *)(lVar7 + 0x27U & 0xffffffffffffffe0);
      *(longlong *)((longlong)local_80 + -8) = lVar7;
    }
    *param_1 = (longlong)local_80;
    param_1[1] = (longlong)local_80;
    param_1[2] = (longlong)(uVar13 + (longlong)local_80);
    uVar13 = uVar14;
    local_198 = param_1;
    pvStack_78 = local_80;
    local_70 = param_1;
    do {
      pvVar9 = pvStack_78;
      FUN_180009600((longlong)pvStack_78,lVar6);
      pvStack_78 = (void *)((longlong)pvVar9 + 0xc0);
      uVar13 = uVar13 - 1;
    } while (uVar13 != 0);
    param_1[1] = (longlong)pvStack_78;
    param_4 = local_188;
  }
  local_1a8 = 1;
  FUN_180006970((longlong)local_120);
  FUN_1800081d0(local_138);
  local_198 = (longlong *)0x0;
  lVar6 = *param_4;
  lVar7 = param_4[1] - lVar6 >> 0x3f;
  if ((param_4[1] - lVar6) / 0x38 + lVar7 != lVar7) {
    lVar7 = 0;
    uVar12 = 1;
    while( true ) {
      plVar11 = local_198;
      FUN_180006440(&local_80,(undefined8 *)(lVar7 + lVar6));
      local_1a8 = uVar12 | 2;
      uVar13 = 0;
      local_190 = local_1a8;
      if (uVar14 != 0) {
        lVar6 = 0;
        do {
          dVar1 = *(double *)(*(longlong *)(lVar7 + 0x20 + *local_180) + uVar13 * 8);
          dVar2 = *(double *)(*(longlong *)(lVar7 + 0x20 + *local_178) + uVar13 * 8);
          dVar4 = 0.0;
          if (dVar2 != dVar1) {
            dVar4 = (*(double *)(*(longlong *)(lVar7 + 0x20 + *param_4) + uVar13 * 8) - dVar1) /
                    (dVar2 - dVar1);
          }
          lVar10 = *param_1 + lVar6;
          FUN_18000b9e0(lVar10,(longlong *)&local_1a0,&local_80);
          pfVar3 = *(float **)(lVar10 + 0x10);
          if (local_1a0 == pfVar3) {
            if (pfVar3 == *(float **)(lVar10 + 0x18)) {
              FUN_180008820((longlong *)(lVar10 + 8),(undefined8 *)pfVar3,&local_80);
            }
            else {
              puVar8 = FUN_180006440(local_160,&local_80);
              *pfVar3 = 0.0;
              pfVar3[2] = 0.0;
              pfVar3[3] = 0.0;
              pfVar3[4] = 0.0;
              pfVar3[5] = 0.0;
              pfVar3[6] = 0.0;
              pfVar3[7] = 0.0;
              pfVar3[8] = 0.0;
              pfVar3[9] = 0.0;
              uVar5 = puVar8[1];
              *(undefined8 *)(pfVar3 + 2) = *puVar8;
              *(undefined8 *)(pfVar3 + 4) = uVar5;
              uVar5 = puVar8[3];
              *(undefined8 *)(pfVar3 + 6) = puVar8[2];
              *(undefined8 *)(pfVar3 + 8) = uVar5;
              puVar8[3] = 0xf;
              puVar8[2] = 0;
              puVar8[3] = 0xf;
              *(undefined1 *)puVar8 = 0;
              *(longlong *)(lVar10 + 0x10) = *(longlong *)(lVar10 + 0x10) + 0x28;
            }
            local_1a0 = (float *)(*(longlong *)(lVar10 + 0x10) + -0x28);
            param_1 = local_170;
          }
          *local_1a0 = (float)dVar4;
          uVar13 = uVar13 + 1;
          lVar6 = lVar6 + 0xc0;
          param_4 = local_188;
        } while (uVar13 < uVar14);
        plVar11 = local_198;
      }
      if (0xf < local_68) {
        pvVar9 = local_80;
        if ((0xfff < local_68 + 1) &&
           (pvVar9 = *(void **)((longlong)local_80 + -8),
           0x1f < (ulonglong)((longlong)local_80 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar9);
      }
      local_198 = (longlong *)((longlong)plVar11 + 1);
      lVar7 = lVar7 + 0x38;
      lVar6 = *param_4;
      if ((ulonglong)((param_4[1] - lVar6) / 0x38) <= local_198) break;
      uVar12 = local_190;
    }
  }
  return param_1;
}


