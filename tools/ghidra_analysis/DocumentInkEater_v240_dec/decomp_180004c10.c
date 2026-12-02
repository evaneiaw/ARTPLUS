// address: 180004c10
// name: FUN_180004c10
// namespace: Global
// signature: ulonglong __fastcall FUN_180004c10(longlong param_1, int * param_2, int param_3)
// body_size: 129
// --- callers ---
// --- callees ---
//   180005890 FUN_180005890
// --- strings referenced ---
//   (none)
// --- decompiled ---

ulonglong FUN_180004c10(longlong param_1,int *param_2,int param_3)

{
  longlong lVar1;
  int iVar2;
  ulonglong uVar3;
  undefined4 extraout_var;
  bool bVar4;
  
  uVar3 = *(ulonglong *)(param_2 + 4);
  if (uVar3 == 0) {
    if ((param_3 == 0) &&
       (uVar3 = 0xb2ab117a257edfd1, *(longlong *)(param_1 + 8) == -0x4d54ee85da81202f)) {
LAB_180004c89:
      return CONCAT71((int7)(uVar3 >> 8),1);
    }
  }
  else if (uVar3 == 1) {
    uVar3 = 0xb2ab117a257edfd2;
    if (*(longlong *)(param_1 + 8) == -0x4d54ee85da81202e) {
      iVar2 = FUN_180005890(param_2);
      uVar3 = CONCAT44(extraout_var,iVar2);
      if (param_3 == iVar2) {
        return CONCAT71((int7)(uVar3 >> 8),1);
      }
    }
  }
  else if (param_3 == *param_2) {
    lVar1 = *(longlong *)(*(longlong *)(param_2 + 2) + 8);
    if (lVar1 == 0) {
      bVar4 = param_1 == *(longlong *)(param_2 + 2);
    }
    else {
      bVar4 = *(longlong *)(param_1 + 8) == lVar1;
    }
    uVar3 = CONCAT71((int7)((ulonglong)lVar1 >> 8),bVar4);
    if (bVar4 != false) goto LAB_180004c89;
  }
  return uVar3 & 0xffffffffffffff00;
}


