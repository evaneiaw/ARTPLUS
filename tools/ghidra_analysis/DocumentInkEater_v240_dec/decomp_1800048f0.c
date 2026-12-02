// address: 1800048f0
// name: FUN_1800048f0
// namespace: Global
// signature: undefined __fastcall FUN_1800048f0(longlong * param_1, longlong param_2, longlong param_3, longlong param_4)
// body_size: 156
// --- callers ---
//   180002240 FUN_180002240
//   180002090 FUN_180002090
//   180009330 FUN_180009330
// --- callees ---
//   180002010 FUN_180002010
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

void FUN_1800048f0(longlong *param_1,longlong param_2,longlong param_3,longlong param_4)

{
  void *pvVar1;
  void *_Memory;
  
  if (*param_1 != 0) {
    FUN_180002010(*param_1,param_1[1]);
    pvVar1 = (void *)*param_1;
    _Memory = pvVar1;
    if ((0xfff < (param_1[2] - (longlong)pvVar1 & 0xfffffffffffffff0U)) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  *param_1 = param_2;
  param_1[1] = param_3 * 0x10 + param_2;
  param_1[2] = param_4 * 0x10 + param_2;
  return;
}


