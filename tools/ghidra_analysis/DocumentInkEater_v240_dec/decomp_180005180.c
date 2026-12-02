// address: 180005180
// name: FUN_180005180
// namespace: Global
// signature: undefined __fastcall FUN_180005180(undefined8 param_1, undefined8 param_2, undefined8 param_3, undefined8 param_4)
// body_size: 82
// --- callers ---
//   180004fd0 FUN_180004fd0
//   18000ddd0 FUN_18000ddd0
//   180005800 FUN_180005800
// --- callees ---
//   180005900 FUN_180005900
//   EXTERNAL:000000b6 __stdio_common_vsprintf
// --- strings referenced ---
//   18000f650  "000161ec"
// --- decompiled ---

void FUN_180005180(undefined8 param_1,undefined8 param_2,undefined8 param_3,undefined8 param_4)

{
  ulonglong *puVar1;
  undefined8 local_res20;
  
  local_res20 = param_4;
  puVar1 = (ulonglong *)FUN_180005900();
  __stdio_common_vsprintf(*puVar1 | 2,param_1,param_2,param_3,0,&local_res20);
  return;
}


