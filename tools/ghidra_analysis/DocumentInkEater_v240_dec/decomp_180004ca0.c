// address: 180004ca0
// name: FUN_180004ca0
// namespace: Global
// signature: ulonglong __fastcall FUN_180004ca0(longlong * param_1, undefined4 param_2, int * param_3)
// body_size: 142
// --- callers ---
// --- callees ---
// --- strings referenced ---
//   (none)
// --- decompiled ---

ulonglong FUN_180004ca0(longlong *param_1,undefined4 param_2,int *param_3)

{
  longlong lVar1;
  longlong lVar2;
  int *piVar3;
  undefined7 uVar4;
  longlong lVar5;
  undefined1 local_18 [16];
  
  piVar3 = (int *)(**(code **)(*param_1 + 8))(param_1,local_18,param_2);
  if (*piVar3 != *param_3) {
    return (ulonglong)piVar3 & 0xffffffffffffff00;
  }
  lVar1 = *(longlong *)(piVar3 + 2);
  lVar2 = *(longlong *)(param_3 + 2);
  uVar4 = (undefined7)((ulonglong)lVar2 >> 8);
  if (lVar1 == 0) {
    if (lVar2 == 0) {
      return 1;
    }
    return CONCAT71(uVar4,*(longlong *)(lVar2 + 8) == -0x4d54ee85da812030);
  }
  if (lVar2 == 0) {
    lVar5 = -0x4d54ee85da812030;
  }
  else {
    lVar5 = *(longlong *)(lVar2 + 8);
    if (lVar5 == 0) {
      return CONCAT71(uVar4,lVar1 == lVar2);
    }
  }
  return CONCAT71(uVar4,*(longlong *)(lVar1 + 8) == lVar5);
}


