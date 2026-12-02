// address: 180004120
// name: FUN_180004120
// namespace: Global
// signature: undefined __fastcall FUN_180004120(longlong param_1, undefined8 * param_2, undefined8 * param_3, undefined8 * param_4, undefined8 * param_5)
// body_size: 194
// --- callers ---
//   180001650 FUN_180001650
//   1800025e0 FUN_1800025e0
// --- callees ---
// --- strings referenced ---
//   (none)
// --- decompiled ---

void FUN_180004120(longlong param_1,undefined8 *param_2,undefined8 *param_3,undefined8 *param_4,
                  undefined8 *param_5)

{
  double dVar1;
  undefined1 uVar2;
  double dVar3;
  undefined8 uVar4;
  undefined4 local_18;
  undefined4 uStack_14;
  
  uVar2 = *(undefined1 *)(param_1 + 0x48);
  dVar1 = (double)param_2[1];
  local_18 = (undefined4)*(undefined8 *)(param_1 + 8);
  uStack_14 = (undefined4)((ulonglong)*(undefined8 *)(param_1 + 8) >> 0x20);
  *(undefined4 *)(param_1 + 0x28) = local_18;
  *(undefined4 *)(param_1 + 0x2c) = uStack_14;
  *(double *)(param_1 + 0x30) = (*(double *)(param_1 + 0x10) + *(double *)(param_1 + 0x30)) - dVar1;
  uVar4 = param_2[1];
  *(undefined8 *)(param_1 + 8) = *param_2;
  *(undefined8 *)(param_1 + 0x10) = uVar4;
  *(undefined1 *)(param_1 + 0x48) = 0;
  dVar1 = (double)param_4[1];
  local_18 = (undefined4)*param_4;
  uStack_14 = (undefined4)((ulonglong)*param_4 >> 0x20);
  *(undefined4 *)(param_1 + 0x28) = local_18;
  *(undefined4 *)(param_1 + 0x2c) = uStack_14;
  *(double *)(param_1 + 0x30) = dVar1 - *(double *)(param_1 + 0x10);
  dVar1 = (double)param_5[1];
  local_18 = (undefined4)*(undefined8 *)(param_1 + 0x18);
  uStack_14 = (undefined4)((ulonglong)*(undefined8 *)(param_1 + 0x18) >> 0x20);
  *(undefined4 *)(param_1 + 0x38) = local_18;
  *(undefined4 *)(param_1 + 0x3c) = uStack_14;
  *(double *)(param_1 + 0x40) = (*(double *)(param_1 + 0x20) + *(double *)(param_1 + 0x40)) - dVar1;
  dVar1 = (double)param_5[1];
  *(undefined8 *)(param_1 + 0x18) = *param_5;
  *(double *)(param_1 + 0x20) = dVar1;
  dVar3 = (double)param_3[1];
  local_18 = (undefined4)*param_3;
  uStack_14 = (undefined4)((ulonglong)*param_3 >> 0x20);
  *(undefined4 *)(param_1 + 0x38) = local_18;
  *(undefined4 *)(param_1 + 0x3c) = uStack_14;
  *(double *)(param_1 + 0x40) = dVar3 - dVar1;
  *(undefined1 *)(param_1 + 0x48) = uVar2;
  return;
}


