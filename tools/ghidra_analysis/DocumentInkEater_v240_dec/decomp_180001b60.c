// address: 180001b60
// name: FUN_180001b60
// namespace: Global
// signature: vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_> * __fastcall FUN_180001b60(vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_> * param_1, longlong param_2, longlong param_3)
// body_size: 457
// --- callers ---
//   180003530 GetInkEaterArea
// --- callees ---
//   EXTERNAL:00000074 FrontMinusBack
//   180004a80 FUN_180004a80
//   18000cb88 FUN_18000cb88
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
//   180004b30 FUN_180004b30
// --- strings referenced ---
//   18000f510  "00015e36"
//   18000f5f0  "000161c6"
// --- decompiled ---

vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_>
* FUN_180001b60(vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_>
                *param_1,longlong param_2,longlong param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong lVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  undefined8 *puVar9;
  undefined8 *local_20;
  undefined8 *puStack_18;
  undefined8 *local_10;
  
  local_20 = (undefined8 *)0x0;
  puStack_18 = (undefined8 *)0x0;
  local_10 = (undefined8 *)0x0;
  uVar7 = param_3 - param_2 >> 4;
  if (uVar7 != 0) {
    if (0xfffffffffffffff < uVar7) {
                    /* WARNING: Subroutine does not return */
      FUN_180004b30();
    }
    uVar8 = uVar7 * 0x10;
    if (uVar8 < 0x1000) {
      if (uVar8 == 0) {
        local_20 = (undefined8 *)0x0;
      }
      else {
        local_20 = (undefined8 *)FUN_18000cb88(uVar8);
      }
    }
    else {
      if (uVar8 + 0x27 <= uVar8) {
                    /* WARNING: Subroutine does not return */
        FUN_180004a80();
      }
      lVar6 = FUN_18000cb88(uVar8 + 0x27);
      if (lVar6 == 0) goto LAB_180001cf3;
      local_20 = (undefined8 *)(lVar6 + 0x27U & 0xffffffffffffffe0);
      local_20[-1] = lVar6;
    }
    local_10 = local_20 + uVar7 * 2;
    puStack_18 = local_20;
    if (param_2 != param_3) {
      lVar6 = param_2 - (longlong)local_20;
      do {
        *puStack_18 = 0;
        puStack_18[1] = 0;
        lVar4 = *(longlong *)((longlong)puStack_18 + lVar6 + 8);
        if (lVar4 != 0) {
          LOCK();
          piVar1 = (int *)(lVar4 + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        *puStack_18 = *(undefined8 *)((longlong)puStack_18 + lVar6);
        puStack_18[1] = *(undefined8 *)((longlong)puStack_18 + lVar6 + 8);
        puStack_18 = puStack_18 + 2;
      } while ((longlong)puStack_18 + lVar6 != param_3);
    }
  }
  YAGL::Private::FrontMinusBack(param_1);
  puVar9 = local_20;
  if (local_20 != (undefined8 *)0x0) {
    for (; puVar9 != puStack_18; puVar9 = puVar9 + 2) {
      plVar5 = (longlong *)puVar9[1];
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        plVar2 = plVar5 + 1;
        lVar6 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)*plVar5)(plVar5);
          LOCK();
          piVar1 = (int *)((longlong)plVar5 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
    }
    puVar9 = local_20;
    if ((0xfff < ((longlong)local_10 - (longlong)local_20 & 0xfffffffffffffff0U)) &&
       (puVar9 = (undefined8 *)local_20[-1],
       0x1f < (ulonglong)((longlong)local_20 + (-8 - (longlong)puVar9)))) {
LAB_180001cf3:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar9);
  }
  return param_1;
}


