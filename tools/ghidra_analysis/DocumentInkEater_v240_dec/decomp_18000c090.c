// address: 18000c090
// name: FUN_18000c090
// namespace: Global
// signature: undefined __fastcall FUN_18000c090(longlong * param_1)
// body_size: 805
// --- callers ---
//   180009d10 FUN_180009d10
// --- callees ---
//   18000db60 memcmp
//   180006d10 FUN_180006d10
//   180008640 FUN_180008640
//   180008510 FUN_180008510
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   180007eb0 FUN_180007eb0
//   180006440 FUN_180006440
//   18000cbc4 free
// --- strings referenced ---
//   180010328  "0x3727c5ac"
//   18000f5f0  "000161c6"
// --- decompiled ---

void FUN_18000c090(longlong *param_1)

{
  float *pfVar1;
  longlong lVar2;
  ulonglong uVar3;
  size_t sVar4;
  undefined4 *puVar5;
  undefined4 *puVar6;
  longlong *plVar7;
  int iVar8;
  longlong lVar9;
  longlong lVar10;
  longlong lVar11;
  longlong *plVar12;
  float *_Buf1;
  undefined8 *_Buf1_00;
  void *_Memory;
  void *pvVar13;
  float *pfVar14;
  longlong lVar15;
  longlong lVar16;
  undefined4 *puVar17;
  longlong *plVar18;
  longlong *local_res18;
  longlong *local_68;
  longlong *plStack_60;
  longlong *local_58;
  
  lVar15 = *param_1;
  if (lVar15 != param_1[1]) {
    local_68 = (longlong *)0x0;
    plStack_60 = (longlong *)0x0;
    local_res18 = (longlong *)0x0;
    local_58 = (longlong *)0x0;
    lVar16 = *(longlong *)(lVar15 + 8);
    lVar9 = FUN_180007eb0(lVar15 + 0x20);
    lVar15 = *(longlong *)(lVar15 + 0x10);
    lVar16 = lVar16 + lVar9 * 0x28;
    plVar7 = local_68;
    plVar12 = plStack_60;
    while( true ) {
      local_68 = plVar7;
      plStack_60 = plVar12;
      if (lVar16 == lVar15) break;
      lVar9 = *param_1;
      lVar11 = param_1[1];
      if (lVar9 != lVar11) {
        do {
          pfVar1 = *(float **)(lVar9 + 0x10);
          lVar2 = *(longlong *)(lVar9 + 8);
          lVar10 = FUN_180007eb0(lVar9 + 0x20);
          pfVar14 = (float *)(lVar2 + lVar10 * 0x28);
          if (pfVar14 != pfVar1) {
            uVar3 = *(ulonglong *)(lVar16 + 0x20);
            sVar4 = *(size_t *)(lVar16 + 0x18);
            do {
              pvVar13 = (void *)(lVar16 + 8);
              if (0xf < uVar3) {
                pvVar13 = *(void **)(lVar16 + 8);
              }
              _Buf1 = pfVar14 + 2;
              if (0xf < *(ulonglong *)(pfVar14 + 8)) {
                _Buf1 = *(float **)_Buf1;
              }
            } while (((*(size_t *)(pfVar14 + 6) != sVar4) ||
                     (iVar8 = memcmp(_Buf1,pvVar13,*(size_t *)(pfVar14 + 6)), iVar8 != 0)) &&
                    (pfVar14 = pfVar14 + 10, pfVar14 != pfVar1));
          }
          plVar7 = plStack_60;
          if ((pfVar14 != *(float **)(lVar9 + 0x10)) && (1e-05 < *pfVar14 || *pfVar14 == 1e-05))
          goto LAB_18000c1f2;
          lVar9 = lVar9 + 0xc0;
        } while (lVar9 != lVar11);
        if (plStack_60 == local_res18) {
          FUN_180008640((longlong *)&local_68,plStack_60,(undefined8 *)(lVar16 + 8));
          local_res18 = local_58;
        }
        else {
          FUN_180006440(plStack_60,(undefined8 *)(lVar16 + 8));
          plStack_60 = plVar7 + 4;
        }
      }
LAB_18000c1f2:
      lVar16 = lVar16 + 0x28;
      plVar7 = local_68;
      plVar12 = plStack_60;
    }
    plVar18 = plVar7;
    if (plVar7 != plVar12) {
      do {
        lVar15 = *param_1;
        lVar16 = param_1[1];
        if (lVar15 != lVar16) {
          do {
            puVar5 = *(undefined4 **)(lVar15 + 0x10);
            lVar9 = *(longlong *)(lVar15 + 8);
            lVar11 = FUN_180007eb0(lVar15 + 0x20);
            puVar17 = (undefined4 *)(lVar9 + lVar11 * 0x28);
            if (puVar17 != puVar5) {
              uVar3 = plVar18[3];
              sVar4 = plVar18[2];
              do {
                plVar12 = plVar18;
                if (0xf < uVar3) {
                  plVar12 = (longlong *)*plVar18;
                }
                _Buf1_00 = (undefined8 *)(puVar17 + 2);
                if (0xf < *(ulonglong *)(puVar17 + 8)) {
                  _Buf1_00 = (undefined8 *)*_Buf1_00;
                }
              } while (((*(size_t *)(puVar17 + 6) != sVar4) ||
                       (iVar8 = memcmp(_Buf1_00,plVar12,*(size_t *)(puVar17 + 6)), iVar8 != 0)) &&
                      (puVar17 = puVar17 + 10, puVar17 != puVar5));
            }
            puVar5 = *(undefined4 **)(lVar15 + 0x10);
            while (puVar6 = puVar17 + 10, puVar6 != puVar5) {
              *puVar17 = *puVar6;
              FUN_180006d10((longlong *)(puVar17 + 2),(longlong *)(puVar17 + 0xc));
              puVar17 = puVar6;
            }
            lVar9 = *(longlong *)(lVar15 + 0x10);
            if (0xf < *(ulonglong *)(lVar9 + -8)) {
              pvVar13 = *(void **)(lVar9 + -0x20);
              _Memory = pvVar13;
              if ((0xfff < *(ulonglong *)(lVar9 + -8) + 1) &&
                 (_Memory = *(void **)((longlong)pvVar13 + -8),
                 0x1f < (ulonglong)((longlong)pvVar13 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
              }
              free(_Memory);
            }
            *(undefined8 *)(lVar9 + -0x10) = 0;
            *(undefined8 *)(lVar9 + -8) = 0xf;
            *(undefined1 *)(lVar9 + -0x20) = 0;
            *(longlong *)(lVar15 + 0x10) = *(longlong *)(lVar15 + 0x10) + -0x28;
            lVar15 = lVar15 + 0xc0;
          } while (lVar15 != lVar16);
          plVar12 = plStack_60;
        }
        plVar18 = plVar18 + 4;
      } while (plVar18 != plVar12);
    }
    if (plVar7 != (longlong *)0x0) {
      FUN_180008510(plVar7,plVar12);
      plVar12 = plVar7;
      if ((0xfff < ((longlong)local_res18 - (longlong)plVar7 & 0xffffffffffffffe0U)) &&
         (plVar12 = (longlong *)plVar7[-1],
         0x1f < (ulonglong)((longlong)plVar7 + (-8 - (longlong)plVar12)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(plVar12);
    }
  }
  return;
}


