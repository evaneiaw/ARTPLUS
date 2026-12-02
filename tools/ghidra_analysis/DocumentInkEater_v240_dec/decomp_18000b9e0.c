// address: 18000b9e0
// name: FUN_18000b9e0
// namespace: Global
// signature: longlong * __fastcall FUN_18000b9e0(longlong param_1, longlong * param_2, undefined8 * param_3)
// body_size: 170
// --- callers ---
//   18000c3c0 FUN_18000c3c0
// --- callees ---
//   18000db60 memcmp
//   180007eb0 FUN_180007eb0
// --- strings referenced ---
//   (none)
// --- decompiled ---

longlong * FUN_18000b9e0(longlong param_1,longlong *param_2,undefined8 *param_3)

{
  longlong lVar1;
  ulonglong uVar2;
  size_t sVar3;
  int iVar4;
  longlong lVar5;
  undefined8 *_Buf1;
  undefined8 *_Buf2;
  longlong lVar6;
  
  lVar1 = *(longlong *)(param_1 + 0x10);
  lVar6 = *(longlong *)(param_1 + 8);
  lVar5 = FUN_180007eb0(param_1 + 0x20);
  lVar6 = lVar6 + lVar5 * 0x28;
  if (lVar6 == lVar1) {
    *param_2 = lVar6;
    return param_2;
  }
  uVar2 = param_3[3];
  sVar3 = param_3[2];
  do {
    _Buf2 = param_3;
    if (0xf < uVar2) {
      _Buf2 = (undefined8 *)*param_3;
    }
    _Buf1 = (undefined8 *)(lVar6 + 8);
    if (0xf < *(ulonglong *)(lVar6 + 0x20)) {
      _Buf1 = (undefined8 *)*_Buf1;
    }
    if (*(size_t *)(lVar6 + 0x18) == sVar3) {
      iVar4 = memcmp(_Buf1,_Buf2,*(size_t *)(lVar6 + 0x18));
      if (iVar4 == 0) break;
    }
    lVar6 = lVar6 + 0x28;
  } while (lVar6 != lVar1);
  *param_2 = lVar6;
  return param_2;
}


