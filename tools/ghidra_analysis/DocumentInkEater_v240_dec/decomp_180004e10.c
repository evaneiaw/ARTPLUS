// address: 180004e10
// name: FUN_180004e10
// namespace: Global
// signature: undefined8 * __fastcall FUN_180004e10(undefined8 param_1, undefined8 * param_2, int param_3)
// body_size: 408
// --- callers ---
// --- callees ---
//   18000cb88 FUN_18000cb88
// --- strings referenced ---
//   18000fe58  "Already open"
//   18000fe68  "End of file"
//   18000fe78  "Element not found"
//   18000fe90  "The descriptor does not fit into the select call's fd_set"
//   18000fed0  "asio.misc error"
// --- decompiled ---

undefined8 * FUN_180004e10(undefined8 param_1,undefined8 *param_2,int param_3)

{
  char *pcVar1;
  
  *param_2 = 0;
  param_2[1] = 0;
  if (param_3 == 1) {
    param_2[2] = 0xc;
    param_2[3] = 0xf;
    *param_2 = 0x2079646165726c41;
    *(undefined4 *)(param_2 + 1) = 0x6e65706f;
    *(undefined1 *)((longlong)param_2 + 0xc) = 0;
    return param_2;
  }
  if (param_3 == 2) {
    param_2[2] = 0xb;
    param_2[3] = 0xf;
    *param_2 = 0x6620666f20646e45;
    *(undefined2 *)(param_2 + 1) = 0x6c69;
    *(undefined1 *)((longlong)param_2 + 10) = 0x65;
    *(undefined1 *)((longlong)param_2 + 0xb) = 0;
    return param_2;
  }
  if (param_3 == 3) {
    param_2[2] = 0;
    param_2[3] = 0xf;
    pcVar1 = (char *)FUN_18000cb88(0x20);
    *param_2 = pcVar1;
    param_2[2] = 0x11;
    param_2[3] = 0x1f;
    builtin_strncpy(pcVar1,"Element not found",0x12);
    return param_2;
  }
  if (param_3 == 4) {
    param_2[2] = 0;
    param_2[3] = 0xf;
    pcVar1 = (char *)FUN_18000cb88(0x40);
    *param_2 = pcVar1;
    param_2[2] = 0x39;
    param_2[3] = 0x3f;
    builtin_strncpy(pcVar1,"The descriptor does not fit into the select call\'s fd_set",0x3a);
    return param_2;
  }
  param_2[2] = 0xf;
  param_2[3] = 0xf;
  *param_2 = 0x73696d2e6f697361;
  *(undefined4 *)(param_2 + 1) = 0x72652063;
  *(undefined2 *)((longlong)param_2 + 0xc) = 0x6f72;
  *(undefined1 *)((longlong)param_2 + 0xe) = 0x72;
  *(undefined1 *)((longlong)param_2 + 0xf) = 0;
  return param_2;
}


