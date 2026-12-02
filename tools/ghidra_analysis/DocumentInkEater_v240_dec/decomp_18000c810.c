// address: 18000c810
// name: FUN_18000c810
// namespace: Global
// signature: undefined __fastcall FUN_18000c810(longlong * param_1)
// body_size: 190
// --- callers ---
//   18000bca0 GetInkEaterPaint
// --- callees ---
//   180006970 FUN_180006970
//   1800081d0 FUN_1800081d0
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
// --- strings referenced ---
//   18000f5f0  "000161c6"
// --- decompiled ---

void FUN_18000c810(longlong *param_1)

{
  longlong lVar1;
  void *pvVar2;
  longlong lVar3;
  void *_Memory;
  
  lVar3 = *param_1;
  if (lVar3 != 0) {
    lVar1 = param_1[1];
    for (; lVar3 != lVar1; lVar3 = lVar3 + 0xc0) {
      FUN_180006970(lVar3 + 0x20);
      FUN_1800081d0((longlong *)(lVar3 + 8));
    }
    pvVar2 = (void *)*param_1;
    _Memory = pvVar2;
    if ((0xfff < (ulonglong)(((param_1[2] - (longlong)pvVar2) / 0xc0) * 0xc0)) &&
       (_Memory = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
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


