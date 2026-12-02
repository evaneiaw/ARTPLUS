// address: 180002090
// name: FUN_180002090
// namespace: Global
// signature: undefined8 * __fastcall FUN_180002090(longlong * param_1, longlong param_2, undefined8 * param_3)
// body_size: 418
// --- callers ---
//   180003530 GetInkEaterArea
// --- callees ---
//   1800048f0 FUN_1800048f0
//   180002570 FUN_180002570
//   180004a80 FUN_180004a80
//   18000cb88 FUN_18000cb88
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   180004b30 FUN_180004b30
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

undefined8 * FUN_180002090(longlong *param_1,longlong param_2,undefined8 *param_3)

{
  ulonglong uVar1;
  int *piVar2;
  longlong lVar3;
  ulonglong uVar4;
  size_t sVar5;
  longlong lVar6;
  undefined8 *puVar7;
  ulonglong uVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  
  lVar6 = *param_1;
  lVar3 = param_1[1] - lVar6 >> 4;
  if (lVar3 == 0xfffffffffffffff) {
                    /* WARNING: Subroutine does not return */
    FUN_180004b30();
  }
  uVar1 = lVar3 + 1;
  uVar4 = param_1[2] - lVar6 >> 4;
  if (uVar4 <= 0xfffffffffffffff - (uVar4 >> 1)) {
    uVar4 = (uVar4 >> 1) + uVar4;
    uVar8 = uVar1;
    if (uVar1 <= uVar4) {
      uVar8 = uVar4;
    }
    if (uVar8 < 0x1000000000000000) {
      sVar5 = uVar8 * 0x10;
      if (sVar5 < 0x1000) {
        if (sVar5 == 0) {
          puVar7 = (undefined8 *)0x0;
        }
        else {
          puVar7 = (undefined8 *)FUN_18000cb88(sVar5);
        }
      }
      else {
        if (sVar5 + 0x27 <= sVar5) goto LAB_180002229;
        lVar3 = FUN_18000cb88(sVar5 + 0x27);
        if (lVar3 == 0) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        puVar7 = (undefined8 *)(lVar3 + 0x27U & 0xffffffffffffffe0);
        puVar7[-1] = lVar3;
      }
      puVar9 = (undefined8 *)((param_2 - lVar6 & 0xfffffffffffffff0U) + (longlong)puVar7);
      puVar10 = puVar9 + 2;
      *puVar9 = 0;
      puVar9[1] = 0;
      if (param_3[1] != 0) {
        LOCK();
        piVar2 = (int *)(param_3[1] + 8);
        *piVar2 = *piVar2 + 1;
        UNLOCK();
      }
      *puVar9 = *param_3;
      puVar9[1] = param_3[1];
      lVar6 = param_1[1];
      if (param_2 == lVar6) {
        param_2 = *param_1;
        puVar10 = puVar7;
      }
      else {
        FUN_180002570(*param_1,param_2,puVar7);
        lVar6 = param_1[1];
      }
      FUN_180002570(param_2,lVar6,puVar10);
      FUN_1800048f0(param_1,(longlong)puVar7,uVar1,uVar8);
      return puVar9;
    }
  }
LAB_180002229:
                    /* WARNING: Subroutine does not return */
  FUN_180004a80();
}


