// address: 18000c8d0
// name: FUN_18000c8d0
// namespace: Global
// signature: undefined __fastcall FUN_18000c8d0(longlong * param_1)
// body_size: 137
// --- callers ---
//   180009a80 FUN_180009a80
//   18000aca0 FUN_18000aca0
// --- callees ---
//   1800085a0 FUN_1800085a0
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

void FUN_18000c8d0(longlong *param_1)

{
  void *pvVar1;
  void *_Memory;
  
  if ((ulonglong *)*param_1 != (ulonglong *)0x0) {
    FUN_1800085a0((ulonglong *)*param_1,(ulonglong *)param_1[1]);
    pvVar1 = (void *)*param_1;
    _Memory = pvVar1;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar1) / 0x30) * 0x30)) &&
       (_Memory = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    *param_1 = 0;
    param_1[1] = 0;
    param_1[2] = 0;
  }
  return;
}


