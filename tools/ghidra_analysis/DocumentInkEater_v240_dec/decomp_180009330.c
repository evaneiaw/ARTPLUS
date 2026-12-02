// address: 180009330
// name: FUN_180009330
// namespace: Global
// signature: undefined __fastcall FUN_180009330(longlong * param_1, ulonglong * param_2)
// body_size: 163
// --- callers ---
//   18000b020 FUN_18000b020
// --- callees ---
//   180002010 FUN_180002010
//   1800048f0 FUN_1800048f0
//   180005990 FUN_180005990
// --- strings referenced ---
//   (none)
// --- decompiled ---

void FUN_180009330(longlong *param_1,ulonglong *param_2)

{
  longlong lVar1;
  longlong lVar2;
  undefined8 *puVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  undefined8 *puVar6;
  
  lVar1 = param_1[1];
  lVar2 = *param_1;
  puVar4 = (undefined8 *)FUN_180005990(param_1,param_2);
  puVar3 = (undefined8 *)param_1[1];
  puVar5 = puVar4;
  for (puVar6 = (undefined8 *)*param_1; puVar6 != puVar3; puVar6 = puVar6 + 2) {
    *puVar5 = 0;
    puVar5[1] = 0;
    *puVar5 = *puVar6;
    puVar5[1] = puVar6[1];
    *puVar6 = 0;
    puVar6[1] = 0;
    puVar5 = puVar5 + 2;
  }
  FUN_180002010((longlong)puVar5,(longlong)puVar5);
  FUN_1800048f0(param_1,(longlong)puVar4,lVar1 - lVar2 >> 4,*param_2);
  return;
}


