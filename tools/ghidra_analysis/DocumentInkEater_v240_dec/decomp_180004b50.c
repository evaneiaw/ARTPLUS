// address: 180004b50
// name: FUN_180004b50
// namespace: Global
// signature: undefined __fastcall FUN_180004b50(undefined8 param_1, void * param_2, longlong param_3)
// body_size: 65
// --- callers ---
//   18000de80 FUN_18000de80
//   18000dc50 FUN_18000dc50
//   18000deb0 FUN_18000deb0
//   18000e1a0 FUN_18000e1a0
// --- callees ---
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

void FUN_180004b50(undefined8 param_1,void *param_2,longlong param_3)

{
  void *_Memory;
  
  _Memory = param_2;
  if ((0xfff < (ulonglong)(param_3 << 4)) &&
     (_Memory = *(void **)((longlong)param_2 + -8),
     0x1f < (ulonglong)((longlong)param_2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
    _invalid_parameter_noinfo_noreturn();
  }
  free(_Memory);
  return;
}


