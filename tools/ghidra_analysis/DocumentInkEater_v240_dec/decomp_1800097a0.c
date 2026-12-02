// address: 1800097a0
// name: FUN_1800097a0
// namespace: Global
// signature: longlong __fastcall FUN_1800097a0(longlong param_1, undefined1 param_2, longlong * param_3)
// body_size: 327
// --- callers ---
//   18000c3c0 FUN_18000c3c0
//   18000ae60 FUN_18000ae60
// --- callees ---
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

longlong FUN_1800097a0(longlong param_1,undefined1 param_2,longlong *param_3)

{
  longlong lVar1;
  longlong lVar2;
  void *pvVar3;
  void *pvVar4;
  ulonglong *puVar5;
  longlong lVar6;
  
  lVar6 = param_3[2];
  param_3[2] = 0;
  lVar1 = param_3[1];
  param_3[1] = 0;
  lVar2 = *param_3;
  *param_3 = 0;
  *(longlong *)(param_1 + 8) = lVar2;
  *(longlong *)(param_1 + 0x10) = lVar1;
  *(longlong *)(param_1 + 0x18) = lVar6;
  *(undefined1 *)(param_1 + 0xb0) = 0;
  *(undefined1 *)(param_1 + 0xb8) = param_2;
  *(undefined1 *)(param_1 + 0xb9) = 2;
  lVar6 = *param_3;
  if (lVar6 != 0) {
    lVar1 = param_3[1];
    if (lVar6 != lVar1) {
      puVar5 = (ulonglong *)(lVar6 + 0x20);
      do {
        if (0xf < *puVar5) {
          pvVar3 = (void *)puVar5[-3];
          pvVar4 = pvVar3;
          if ((0xfff < *puVar5 + 1) &&
             (pvVar4 = *(void **)((longlong)pvVar3 - 8),
             0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar4)))) goto LAB_1800098e1;
          free(pvVar4);
        }
        puVar5[-1] = 0;
        lVar6 = lVar6 + 0x28;
        *puVar5 = 0xf;
        *(undefined1 *)(puVar5 + -3) = 0;
        puVar5 = puVar5 + 5;
      } while (lVar6 != lVar1);
    }
    pvVar3 = (void *)*param_3;
    pvVar4 = pvVar3;
    if ((0xfff < (ulonglong)(((param_3[2] - (longlong)pvVar3) / 0x28) * 0x28)) &&
       (pvVar4 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar4)))) {
LAB_1800098e1:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar4);
    *param_3 = 0;
    param_3[1] = 0;
    param_3[2] = 0;
  }
  return param_1;
}


