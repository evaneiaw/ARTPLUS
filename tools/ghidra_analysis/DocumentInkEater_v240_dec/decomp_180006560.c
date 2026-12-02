// address: 180006560
// name: FUN_180006560
// namespace: Global
// signature: undefined8 * __fastcall FUN_180006560(undefined8 * param_1, ulonglong param_2, undefined8 * param_3)
// body_size: 360
// --- callers ---
//   180007160 FUN_180007160
// --- callees ---
//   180007f40 FUN_180007f40
//   18000db54 memmove
//   18000cb88 FUN_18000cb88
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   180006440 FUN_180006440
//   180004a80 FUN_180004a80
//   180004b30 FUN_180004b30
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

undefined8 * FUN_180006560(undefined8 *param_1,ulonglong param_2,undefined8 *param_3)

{
  void *_Dst;
  longlong lVar1;
  ulonglong uVar2;
  size_t _Size;
  undefined8 *puVar3;
  
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  if (param_2 != 0) {
    if (0x492492492492492 < param_2) {
                    /* WARNING: Subroutine does not return */
      FUN_180004b30();
    }
    uVar2 = param_2 * 0x38;
    if (uVar2 < 0x1000) {
      if (uVar2 == 0) {
        puVar3 = (undefined8 *)0x0;
      }
      else {
        puVar3 = (undefined8 *)FUN_18000cb88(uVar2);
      }
    }
    else {
      if (uVar2 + 0x27 <= uVar2) {
                    /* WARNING: Subroutine does not return */
        FUN_180004a80();
      }
      lVar1 = FUN_18000cb88(uVar2 + 0x27);
      if (lVar1 == 0) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      puVar3 = (undefined8 *)(lVar1 + 0x27U & 0xffffffffffffffe0);
      puVar3[-1] = lVar1;
    }
    *param_1 = puVar3;
    param_1[1] = puVar3;
    param_1[2] = puVar3 + param_2 * 7;
    for (; param_2 != 0; param_2 = param_2 - 1) {
      FUN_180006440(puVar3,param_3);
      puVar3[4] = 0;
      puVar3[5] = 0;
      puVar3[6] = 0;
      uVar2 = (longlong)(param_3[5] - param_3[4]) >> 3;
      if (uVar2 != 0) {
        FUN_180007f40(puVar3 + 4,uVar2);
        _Dst = (void *)puVar3[4];
        _Size = param_3[5] - (longlong)param_3[4];
        memmove(_Dst,(void *)param_3[4],_Size);
        puVar3[5] = (void *)((longlong)_Dst + ((longlong)_Size >> 3) * 8);
      }
      puVar3 = puVar3 + 7;
    }
    param_1[1] = puVar3;
  }
  return param_1;
}


