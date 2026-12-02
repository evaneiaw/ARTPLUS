// address: 180002aa0
// name: FUN_180002aa0
// namespace: Global
// signature: double * __fastcall FUN_180002aa0(double * param_1, double * param_2, double * param_3)
// body_size: 308
// --- callers ---
//   1800039b0 FUN_1800039b0
// --- callees ---
// --- strings referenced ---
//   (none)
// --- decompiled ---

double * FUN_180002aa0(double *param_1,double *param_2,double *param_3)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  undefined4 local_58;
  undefined4 uStack_54;
  
  dVar5 = *param_2;
  dVar6 = param_2[1];
  dVar1 = param_3[1];
  dVar2 = *param_3;
  dVar7 = param_2[2];
  dVar8 = param_2[3];
  *param_1 = dVar2 * dVar5 + dVar1 * dVar7;
  dVar3 = param_3[3];
  dVar4 = param_3[7];
  param_1[1] = dVar2 * dVar6 + dVar1 * dVar8;
  dVar1 = param_3[2];
  dVar9 = param_3[4];
  dVar10 = param_3[5];
  param_1[3] = dVar1 * dVar6 + dVar3 * dVar8;
  dVar2 = param_3[7];
  local_58 = SUB84(dVar9,0);
  uStack_54 = (undefined4)((ulonglong)dVar9 >> 0x20);
  dVar9 = param_3[4];
  dVar11 = param_3[5];
  param_1[2] = dVar1 * dVar5 + dVar3 * dVar7;
  dVar1 = param_2[5];
  *(undefined4 *)(param_1 + 4) = local_58;
  *(undefined4 *)((longlong)param_1 + 0x24) = uStack_54;
  param_1[5] = dVar7 * dVar4 + dVar10 * dVar5 + dVar1;
  local_58 = SUB84(dVar9,0);
  uStack_54 = (undefined4)((ulonglong)dVar9 >> 0x20);
  dVar1 = param_2[7];
  *(undefined4 *)(param_1 + 6) = local_58;
  *(undefined4 *)((longlong)param_1 + 0x34) = uStack_54;
  param_1[7] = dVar2 * dVar8 + dVar11 * dVar6 + dVar1;
  return param_1;
}


