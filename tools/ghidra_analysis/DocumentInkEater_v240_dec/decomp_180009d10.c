// address: 180009d10
// name: FUN_180009d10
// namespace: Global
// signature: longlong * __fastcall FUN_180009d10(longlong * param_1, longlong * param_2, longlong * param_3, longlong param_4)
// body_size: 2518
// --- callers ---
//   18000bca0 GetInkEaterPaint
// --- callees ---
//   EXTERNAL:000000b9 round
//   180004a80 FUN_180004a80
//   18000db5a memset
//   180007eb0 FUN_180007eb0
//   180005a00 FUN_180005a00
//   18000cb88 FUN_18000cb88
//   18000c090 FUN_18000c090
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000cbc4 free
//   18000c3c0 FUN_18000c3c0
//   180008310 FUN_180008310
//   180004b30 FUN_180004b30
// --- strings referenced ---
//   18000f5b8  "00016224"
//   180010350  "0x43e0000000000000"
//   18000f5f0  "000161c6"
// --- decompiled ---

longlong * FUN_180009d10(longlong *param_1,longlong *param_2,longlong *param_3,longlong param_4)

{
  float fVar1;
  int iVar2;
  float *pfVar3;
  longlong lVar4;
  void *pvVar5;
  longlong lVar6;
  float *pfVar7;
  longlong lVar8;
  longlong lVar9;
  double *pdVar10;
  void *_Memory;
  double *pdVar11;
  ulonglong uVar12;
  longlong *plVar13;
  ulonglong uVar14;
  longlong lVar15;
  ulonglong uVar16;
  ulonglong uVar17;
  double dVar18;
  ulonglong uVar19;
  void *pvVar20;
  undefined4 uVar21;
  double dVar22;
  double dVar23;
  double dVar24;
  double dVar25;
  float local_res10;
  void *local_128;
  double local_120;
  double local_118;
  longlong *local_110;
  longlong *plStack_108;
  longlong local_100;
  undefined4 local_f8;
  void *local_f0;
  void *local_e8;
  ulonglong local_e0;
  longlong local_d8;
  longlong local_d0;
  longlong local_c8;
  longlong local_c0;
  double local_b8;
  longlong local_b0;
  longlong local_a8;
  undefined8 uStack_a0;
  
  local_f8 = 0;
  uVar19 = *(longlong *)(*param_2 + 0x28) - *(longlong *)(*param_2 + 0x20) >> 3;
  uVar14 = 0;
  iVar2 = *(int *)(param_4 + 0x2c);
  if (iVar2 == 0) {
    uVar21 = SUB84((double)*(ulonglong *)(param_4 + 8) * 0.05,0);
  }
  else if (iVar2 == 1) {
    uVar14 = *(ulonglong *)(param_4 + 8);
    if ((longlong)uVar14 < 0) {
      uVar21 = SUB84((double)uVar14 * 0.15,0);
    }
    else {
      uVar21 = SUB84((double)(longlong)uVar14 * 0.15,0);
    }
  }
  else {
    if (iVar2 != 2) goto LAB_180009e6a;
    uVar14 = *(ulonglong *)(param_4 + 8);
    if ((longlong)uVar14 < 0) {
      uVar21 = SUB84((double)uVar14 * 0.4,0);
    }
    else {
      uVar21 = SUB84((double)(longlong)uVar14 * 0.4,0);
    }
  }
  dVar22 = (double)round(uVar21);
  lVar9 = 0;
  if ((9.223372036854776e+18 <= dVar22) &&
     (dVar22 = dVar22 - 9.223372036854776e+18, dVar22 < 9.223372036854776e+18)) {
    lVar9 = -0x8000000000000000;
  }
  uVar14 = (longlong)dVar22 + lVar9;
LAB_180009e6a:
  lVar9 = 0;
  iVar2 = *(int *)(param_4 + 0x28);
  if (iVar2 == 0) {
    lVar9 = 1;
  }
  else if (iVar2 == 1) {
    lVar9 = 2;
  }
  else if (iVar2 == 2) {
    lVar9 = 5;
  }
  local_110 = (longlong *)0x0;
  plStack_108 = (longlong *)0x0;
  local_100 = 0;
  FUN_180008310((ulonglong *)&local_110,(param_2[1] - *param_2) / 0x38,param_2,param_2 + 1);
  do {
    do {
      if (lVar9 == 0) {
        FUN_18000c3c0(param_1,param_2,param_3,(longlong *)&local_110);
        local_f8 = 1;
        fVar1 = *(float *)(param_4 + 0x30);
        if (fVar1 != 0.0) {
          lVar9 = param_1[1];
          for (lVar4 = *param_1; lVar4 != lVar9; lVar4 = lVar4 + 0xc0) {
            lVar15 = *(longlong *)(lVar4 + 8);
            lVar6 = FUN_180007eb0(lVar4 + 0x20);
            pfVar3 = *(float **)(lVar4 + 0x10);
            for (pfVar7 = (float *)(lVar15 + lVar6 * 0x28); pfVar7 != pfVar3; pfVar7 = pfVar7 + 10)
            {
              if (*pfVar7 <= fVar1 && fVar1 != *pfVar7) {
                *pfVar7 = fVar1;
              }
            }
          }
        }
        if (((char)((ulonglong)*(undefined8 *)(param_4 + 0x34) >> 0x20) != '\0') &&
           (local_res10 = (float)*(undefined8 *)(param_4 + 0x34), local_res10 != 0.0)) {
          lVar9 = param_1[1];
          lVar4 = *param_1;
          if (lVar4 != lVar9) {
            lVar15 = lVar4 + 0x20;
            do {
              fVar1 = 0.0;
              lVar6 = *(longlong *)(lVar15 + -0x18);
              lVar8 = FUN_180007eb0(lVar15);
              for (pfVar7 = (float *)(lVar6 + lVar8 * 0x28); pfVar7 != *(float **)(lVar15 + -0x10);
                  pfVar7 = pfVar7 + 10) {
                fVar1 = fVar1 + *pfVar7;
              }
              if (local_res10 < fVar1) {
                lVar6 = *(longlong *)(lVar15 + -0x18);
                lVar8 = FUN_180007eb0(lVar15);
                pfVar3 = *(float **)(lVar15 + -0x10);
                for (pfVar7 = (float *)(lVar6 + lVar8 * 0x28); pfVar7 != pfVar3;
                    pfVar7 = pfVar7 + 10) {
                  *pfVar7 = (local_res10 * *pfVar7) / fVar1;
                }
              }
              lVar4 = lVar4 + 0xc0;
              lVar15 = lVar15 + 0xc0;
            } while (lVar4 != lVar9);
          }
        }
        FUN_18000c090(param_1);
        if (local_110 != (longlong *)0x0) {
          FUN_180005a00(local_110,plStack_108);
          plVar13 = local_110;
          if ((0xfff < (ulonglong)(((local_100 - (longlong)local_110) / 0x38) * 0x38)) &&
             (plVar13 = (longlong *)local_110[-1],
             0x1f < (ulonglong)((longlong)local_110 + (-8 - (longlong)plVar13)))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(plVar13);
        }
        return param_1;
      }
      local_b0 = lVar9 + -1;
      local_e0 = 0;
      lVar4 = (longlong)plStack_108 - (longlong)local_110 >> 0x3f;
      lVar9 = local_b0;
    } while (((longlong)plStack_108 - (longlong)local_110) / 0x38 + lVar4 == lVar4);
    local_d0 = 0;
    local_d8 = 0;
    do {
      lVar9 = local_d8;
      plVar13 = (longlong *)((longlong)local_110 + local_d8 + 0x20);
      local_a8 = 0;
      uStack_a0 = 0;
      local_e8 = (void *)0x0;
      if (uVar19 == 0) {
        pvVar5 = (void *)0x0;
        local_128 = (void *)0x0;
      }
      else {
        if (0x1fffffffffffffff < uVar19) {
                    /* WARNING: Subroutine does not return */
          FUN_180004b30();
        }
        uVar12 = uVar19 * 8;
        if (uVar12 < 0x1000) {
          if (uVar12 == 0) {
            local_128 = (void *)0x0;
          }
          else {
            local_128 = (void *)FUN_18000cb88(uVar12);
          }
        }
        else {
          if (uVar12 + 0x27 <= uVar12) {
                    /* WARNING: Subroutine does not return */
            FUN_180004a80();
          }
          lVar4 = FUN_18000cb88(uVar12 + 0x27);
          if (lVar4 == 0) goto LAB_18000a6a0;
          local_128 = (void *)(lVar4 + 0x27U & 0xffffffffffffffe0);
          *(longlong *)((longlong)local_128 - 8) = lVar4;
        }
        pvVar5 = (void *)(uVar12 + (longlong)local_128);
        local_e8 = pvVar5;
        if (local_d0 == 0) {
          memset(local_128,0,uVar12);
        }
        else {
          memset(local_128,0,uVar19 << 3);
        }
      }
      local_f0 = pvVar5;
      uVar12 = 0;
      if (uVar19 != 0) {
        local_c8 = *(longlong *)(*param_3 + 0x20 + lVar9);
        local_c0 = *(longlong *)(*param_2 + 0x20 + lVar9);
        local_120 = -NAN;
        do {
          dVar22 = local_120;
          local_b8 = 0.0;
          dVar24 = 0.0;
          uVar16 = 1;
          if (uVar14 != 0) {
            if (3 < uVar14) {
              dVar25 = (double)uVar14;
              lVar9 = (longlong)local_120 + 0x10;
              uVar17 = uVar12 + 3;
              dVar18 = local_120;
              do {
                dVar23 = (double)((uVar14 - uVar16) + 1) / dVar25;
                if (uVar16 <= uVar12) {
                  local_b8 = local_b8 + dVar23 * *(double *)((longlong)dVar18 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                if (uVar17 - 2 < uVar19) {
                  local_b8 = local_b8 + dVar23 * *(double *)(lVar9 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                dVar23 = (double)(uVar14 - uVar16) / dVar25;
                if (~uVar12 + uVar17 <= uVar12) {
                  local_b8 = local_b8 + dVar23 * *(double *)((longlong)dVar18 + -8 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                if (uVar17 - 1 < uVar19) {
                  local_b8 = local_b8 + dVar23 * *(double *)(lVar9 + 8 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                dVar23 = (double)((uVar14 - uVar16) - 1) / dVar25;
                if (uVar17 - uVar12 <= uVar12) {
                  local_b8 = local_b8 + dVar23 * *(double *)((longlong)dVar18 + -0x10 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                if (uVar17 < uVar19) {
                  local_b8 = local_b8 + dVar23 * *(double *)(lVar9 + 0x10 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                dVar23 = (double)((uVar14 - uVar16) - 2) / dVar25;
                if ((1 - uVar12) + uVar17 <= uVar12) {
                  local_b8 = local_b8 + dVar23 * *(double *)((longlong)dVar18 + -0x18 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                if (uVar17 + 1 < uVar19) {
                  local_b8 = local_b8 + dVar23 * *(double *)(lVar9 + 0x18 + *plVar13);
                  dVar24 = dVar24 + dVar23;
                }
                uVar16 = uVar16 + 4;
                lVar9 = lVar9 + 0x20;
                dVar18 = (double)((longlong)dVar18 + -0x20);
                uVar17 = uVar17 + 4;
              } while (uVar16 <= uVar14 - 3);
              if (uVar14 < uVar16) goto LAB_18000a334;
            }
            lVar4 = (uVar16 + uVar12) * 8;
            lVar9 = (uVar12 - uVar16) * 8;
            do {
              dVar18 = (double)((uVar14 - uVar16) + 1) / (double)uVar14;
              if (uVar16 <= uVar12) {
                local_b8 = local_b8 + dVar18 * *(double *)(lVar9 + *plVar13);
                dVar24 = dVar24 + dVar18;
              }
              if (uVar16 + uVar12 < uVar19) {
                local_b8 = local_b8 + dVar18 * *(double *)(lVar4 + *plVar13);
                dVar24 = dVar24 + dVar18;
              }
              uVar16 = uVar16 + 1;
              lVar4 = lVar4 + 8;
              lVar9 = lVar9 + -8;
            } while (uVar16 <= uVar14);
          }
LAB_18000a334:
          local_b8 = local_b8 / dVar24;
          local_118 = *(double *)((longlong)local_120 + 8 + local_c8);
          local_120 = *(double *)((longlong)local_120 + 8 + local_c0);
          pdVar11 = &local_120;
          if (local_120 <= local_b8) {
            pdVar11 = &local_b8;
          }
          pdVar10 = &local_118;
          if (local_b8 <= local_118) {
            pdVar10 = pdVar11;
          }
          *(double *)((longlong)local_128 + (longlong)dVar22 + 8) = *pdVar10;
          uVar12 = uVar12 + 1;
          local_120 = (double)((longlong)dVar22 + 8);
        } while (uVar12 < uVar19);
        lVar9 = local_d8;
      }
      if (plVar13 == &local_a8) {
        pvVar5 = local_e8;
      }
      else {
        pvVar20 = (void *)*plVar13;
        if (pvVar20 != (void *)0x0) {
          _Memory = pvVar20;
          if ((0xfff < (ulonglong)((plVar13[2] - (longlong)pvVar20 >> 3) * 8)) &&
             (_Memory = *(void **)((longlong)pvVar20 + -8),
             0x1f < (ulonglong)((longlong)pvVar20 + (-8 - (longlong)_Memory)))) goto LAB_18000a6a0;
          free(_Memory);
        }
        *plVar13 = (longlong)local_128;
        plVar13[1] = (longlong)pvVar5;
        plVar13[2] = (longlong)local_e8;
        local_128 = (void *)0x0;
        pvVar5 = (void *)0x0;
      }
      if (local_128 != (void *)0x0) {
        pvVar20 = local_128;
        if ((0xfff < (ulonglong)(((longlong)pvVar5 - (longlong)local_128 >> 3) * 8)) &&
           (pvVar20 = *(void **)((longlong)local_128 + -8),
           0x1f < (ulonglong)((longlong)local_128 + (-8 - (longlong)pvVar20)))) {
LAB_18000a6a0:
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar20);
      }
      local_e0 = local_e0 + 1;
      local_d8 = lVar9 + 0x38;
      lVar9 = local_b0;
    } while (local_e0 < (ulonglong)(((longlong)plStack_108 - (longlong)local_110) / 0x38));
  } while( true );
}


