// 18003b0b0  FUN_18003b0b0
// ulonglong FUN_18003b0b0(longlong param_1, ulonglong param_2)

ulonglong FUN_18003b0b0(longlong param_1,ulonglong param_2)

{
  longlong *plVar1;
  ulonglong *puVar2;
  undefined8 *puVar3;
  ulonglong local_res8 [4];
  
  plVar1 = *(longlong **)(param_1 + 8);
  puVar2 = (ulonglong *)plVar1[1];
  if (puVar2 == (ulonglong *)plVar1[2]) {
    local_res8[0] = param_2;
    puVar3 = FUN_180016450(plVar1,puVar2,local_res8);
    return (ulonglong)puVar3 & 0xffffffffffffff00;
  }
  *puVar2 = param_2;
  plVar1[1] = plVar1[1] + 8;
  return param_2 & 0xffffffffffffff00;
}

