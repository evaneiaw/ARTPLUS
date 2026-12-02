// address: 18000ae60
// name: FUN_18000ae60
// namespace: Global
// signature: undefined8 __fastcall FUN_18000ae60(undefined8 param_1, undefined8 * param_2, undefined4 param_3, undefined1 param_4, undefined8 param_5)
// body_size: 444
// --- callers ---
//   18000a6f0 FUN_18000a6f0
// --- callees ---
//   1800097a0 FUN_1800097a0
//   180006970 FUN_180006970
//   18000db60 memcmp
//   180009600 FUN_180009600
//   1800081d0 FUN_1800081d0
//   180006440 FUN_180006440
//   EXTERNAL:0000003b GetFlatPaint
//   180007eb0 FUN_180007eb0
//   180008820 FUN_180008820
// --- strings referenced ---
//   18000f0b0  "00015480"
// --- decompiled ---

undefined8
FUN_18000ae60(undefined8 param_1,undefined8 *param_2,undefined4 param_3,undefined1 param_4,
             undefined8 param_5)

{
  undefined8 *puVar1;
  ulonglong uVar2;
  size_t sVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  int iVar6;
  longlong lVar7;
  undefined8 *puVar8;
  longlong lVar9;
  undefined8 *_Buf1;
  undefined8 *_Buf2;
  undefined8 *puVar10;
  longlong local_1e0;
  undefined8 uStack_1d8;
  undefined8 local_1d0;
  undefined1 local_1b8 [8];
  longlong local_1b0;
  undefined8 *local_1a8;
  undefined8 *local_1a0;
  undefined1 local_198 [160];
  undefined1 local_f8 [208];
  
  local_1e0 = 0;
  uStack_1d8 = 0;
  local_1d0 = 0;
  FUN_1800097a0((longlong)local_1b8,param_4,&local_1e0);
  puVar1 = (undefined8 *)param_2[1];
  lVar9 = local_1b0;
  puVar5 = local_1a8;
  for (puVar10 = (undefined8 *)*param_2; local_1a8 = puVar5, puVar10 != puVar1;
      puVar10 = puVar10 + 4) {
    local_1b0 = lVar9;
    lVar7 = FUN_180007eb0((longlong)local_198);
    puVar8 = (undefined8 *)(lVar9 + lVar7 * 0x28);
    if (puVar8 != puVar5) {
      uVar2 = puVar10[3];
      sVar3 = puVar10[2];
      do {
        _Buf2 = puVar10;
        if (0xf < uVar2) {
          _Buf2 = (undefined8 *)*puVar10;
        }
        _Buf1 = puVar8 + 1;
        if (0xf < (ulonglong)puVar8[4]) {
          _Buf1 = (undefined8 *)*_Buf1;
        }
      } while (((puVar8[3] != sVar3) || (iVar6 = memcmp(_Buf1,_Buf2,puVar8[3]), iVar6 != 0)) &&
              (puVar8 = puVar8 + 5, puVar8 != puVar5));
    }
    puVar5 = local_1a8;
    if (puVar8 == local_1a8) {
      if (local_1a8 == local_1a0) {
        FUN_180008820(&local_1b0,local_1a8,puVar10);
      }
      else {
        puVar8 = FUN_180006440(&local_1e0,puVar10);
        *(undefined4 *)puVar5 = 0;
        puVar5[1] = 0;
        puVar5[2] = 0;
        puVar5[3] = 0;
        puVar5[4] = 0;
        uVar4 = puVar8[1];
        puVar5[1] = *puVar8;
        puVar5[2] = uVar4;
        uVar4 = puVar8[3];
        puVar5[3] = puVar8[2];
        puVar5[4] = uVar4;
        puVar8[3] = 0xf;
        *(undefined1 *)puVar8 = 0;
        puVar8[2] = 0;
        puVar8[3] = 0xf;
        *(undefined1 *)puVar8 = 0;
        local_1a8 = local_1a8 + 5;
      }
      puVar8 = local_1a8 + -5;
    }
    *(undefined4 *)puVar8 = param_3;
    lVar9 = local_1b0;
    puVar5 = local_1a8;
  }
  lVar9 = FUN_180009600((longlong)local_f8,(longlong)local_1b8);
  ArtPaint::GetFlatPaint(param_1,lVar9,param_5);
  FUN_180006970((longlong)local_198);
  FUN_1800081d0(&local_1b0);
  return param_1;
}


