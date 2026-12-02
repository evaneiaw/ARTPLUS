// address: 18000c9b0
// name: FUN_18000c9b0
// namespace: Global
// signature: undefined __fastcall FUN_18000c9b0(undefined8 param_1, void * param_2, longlong param_3)
// body_size: 65
// --- callers ---
//   18000e080 FUN_18000e080
// --- callees ---
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

void FUN_18000c9b0(undefined8 param_1,void *param_2,longlong param_3)

{
  void *_Memory;
  
  _Memory = param_2;
  if ((0xfff < (ulonglong)(param_3 << 5)) &&
     (_Memory = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  free(_Memory);
  return;
}


