// address: 1800093e0
// name: FUN_1800093e0
// namespace: Global
// signature: longlong * __fastcall FUN_1800093e0(longlong * param_1, longlong * param_2, longlong * param_3)
// body_size: 116
// --- callers ---
//   180008ef0 FUN_180008ef0
// --- callees ---
//   180008490 FUN_180008490
// --- strings referenced ---
//   (none)
// --- decompiled ---

longlong * FUN_1800093e0(longlong *param_1,longlong *param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  longlong *plVar3;
  longlong lVar4;
  
  if (param_1 != param_2) {
    lVar4 = (longlong)param_3 - (longlong)param_1;
    plVar3 = param_1 + 2;
    do {
      *param_3 = plVar3[-2];
      *(undefined8 *)(lVar4 + -8 + (longlong)plVar3) = 0;
      *(undefined8 *)((longlong)plVar3 + lVar4) = 0;
      if (*plVar3 != 0) {
        LOCK();
        piVar1 = (int *)(*plVar3 + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      param_3 = param_3 + 3;
      *(longlong *)(lVar4 + -8 + (longlong)plVar3) = plVar3[-1];
      *(longlong *)((longlong)plVar3 + lVar4) = *plVar3;
      plVar2 = plVar3 + 1;
      plVar3 = plVar3 + 3;
    } while (plVar2 != param_2);
  }
  FUN_180008490((longlong)param_3,(longlong)param_3);
  return param_3;
}


