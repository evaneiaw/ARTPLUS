// address: 18000b820
// name: FUN_18000b820
// namespace: Global
// signature: longlong __fastcall FUN_18000b820(longlong param_1, longlong * param_2)
// body_size: 440
// --- callers ---
//   18000aca0 FUN_18000aca0
// --- callees ---
//   18000db60 memcmp
//   180008ad0 FUN_180008ad0
//   180007eb0 FUN_180007eb0
//   180006440 FUN_180006440
// --- strings referenced ---
//   (none)
// --- decompiled ---

longlong FUN_18000b820(longlong param_1,longlong *param_2)

{
  longlong lVar1;
  longlong *plVar2;
  ulonglong uVar3;
  size_t sVar4;
  undefined8 uVar5;
  int iVar6;
  longlong lVar7;
  longlong lVar8;
  undefined8 *puVar9;
  longlong *_Buf1;
  undefined8 *puVar10;
  longlong *plVar11;
  longlong lVar12;
  undefined8 *puVar13;
  longlong local_res18;
  undefined8 local_60 [5];
  
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined1 *)(param_1 + 0xb0) = 0;
  *(undefined2 *)(param_1 + 0xb8) = 0x201;
  lVar1 = *param_2;
  if (lVar1 != param_2[1]) {
    local_res18 = 0;
    lVar12 = *(longlong *)(lVar1 + 8);
    lVar7 = FUN_180007eb0(lVar1 + 0x20);
    lVar12 = lVar12 + lVar7 * 0x28;
    lVar1 = *(longlong *)(lVar1 + 0x10);
    if (lVar12 != lVar1) {
      puVar13 = (undefined8 *)(lVar12 + 8);
      do {
        plVar2 = *(longlong **)(param_1 + 0x10);
        lVar7 = *(longlong *)(param_1 + 8);
        lVar8 = FUN_180007eb0(param_1 + 0x20);
        plVar11 = (longlong *)(lVar8 * 0x30 + lVar7);
        if (plVar11 != plVar2) {
          uVar3 = puVar13[3];
          sVar4 = puVar13[2];
          do {
            puVar10 = puVar13;
            if (0xf < uVar3) {
              puVar10 = (undefined8 *)*puVar13;
            }
            _Buf1 = plVar11 + 2;
            if (0xf < (ulonglong)plVar11[5]) {
              _Buf1 = (longlong *)*_Buf1;
            }
          } while (((plVar11[4] != sVar4) || (iVar6 = memcmp(_Buf1,puVar10,plVar11[4]), iVar6 != 0))
                  && (plVar11 = plVar11 + 6, plVar11 != plVar2));
        }
        if (plVar11 == *(longlong **)(param_1 + 0x10)) {
          puVar10 = *(undefined8 **)(param_1 + 0x10);
          if (puVar10 == *(undefined8 **)(param_1 + 0x18)) {
            FUN_180008ad0((longlong *)(param_1 + 8),puVar10,puVar13);
          }
          else {
            puVar9 = FUN_180006440(local_60,puVar13);
            *puVar10 = 0xffffffffffffffff;
            puVar10[2] = 0;
            puVar10[3] = 0;
            puVar10[4] = 0;
            puVar10[5] = 0;
            uVar5 = puVar9[1];
            puVar10[2] = *puVar9;
            puVar10[3] = uVar5;
            uVar5 = puVar9[3];
            puVar10[4] = puVar9[2];
            puVar10[5] = uVar5;
            puVar9[3] = 0xf;
            puVar9[2] = 0;
            puVar9[3] = 0xf;
            *(undefined1 *)puVar9 = 0;
            *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + 0x30;
          }
          plVar11 = (longlong *)(*(longlong *)(param_1 + 0x10) + -0x30);
        }
        *plVar11 = local_res18;
        lVar12 = lVar12 + 0x28;
        puVar13 = puVar13 + 5;
        local_res18 = local_res18 + 1;
      } while (lVar12 != lVar1);
    }
  }
  return param_1;
}


