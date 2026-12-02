// address: 180006e40
// name: FUN_180006e40
// namespace: Global
// signature: longlong __fastcall FUN_180006e40(longlong param_1, Content * param_2, longlong * param_3)
// body_size: 790
// --- callers ---
//   180007160 FUN_180007160
// --- callees ---
//   18000db60 memcmp
//   EXTERNAL:0000002c GetSeparations
//   EXTERNAL:0000002b OrderSeparations
//   EXTERNAL:0000002d GetDocument
//   EXTERNAL:0000002a GetSeparationInfo
//   EXTERNAL:0000002e GetList
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   180007eb0 FUN_180007eb0
//   180006440 FUN_180006440
//   18000cbc4 free
//   180005b80 FUN_180005b80
//   18000d050 __security_check_cookie
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   18000f038  "00014bd2"
//   18000f048  "00014b68"
//   18000f040  "00014b9c"
//   18000f028  "00014cf8"
//   18000f030  "00014c0e"
//   18000f5f0  "000161c6"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

longlong FUN_180006e40(longlong param_1,Content *param_2,longlong *param_3)

{
  ulonglong uVar1;
  size_t sVar2;
  longlong lVar3;
  void *pvVar4;
  undefined8 uVar5;
  int iVar6;
  Separations *this;
  Document *this_00;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar7;
  longlong lVar8;
  undefined8 *puVar9;
  undefined8 *puVar10;
  void *_Memory;
  longlong *plVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  longlong *plVar14;
  longlong *plVar15;
  undefined1 auStack_c8 [32];
  undefined4 local_a8;
  longlong local_a0;
  longlong local_90;
  undefined8 local_88 [4];
  undefined1 local_68 [16];
  longlong *local_58;
  longlong *local_50;
  longlong local_48;
  ulonglong local_40;
  
  local_40 = DAT_1800170c0 ^ (ulonglong)auStack_c8;
  local_a8 = 0;
  local_a0 = param_1;
  local_90 = param_1;
  this = ArtDoc::Content::GetSeparations(param_2);
  ArtDoc::Separations::GetList(this,SUB81(local_68,0));
  this_00 = ArtDoc::Content::GetDocument(param_2);
  pvVar7 = ArtDoc::Document::GetSeparationInfo(this_00);
  ArtDoc::Separation::OrderSeparations
            (pvVar7,(vector<ArtDoc::Separations::List::Entry,std::allocator<ArtDoc::Separations::List::Entry>_>
                     *)&local_58);
  plVar15 = local_50;
  plVar14 = (longlong *)(param_1 + 8);
  *plVar14 = 0;
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(undefined8 *)(param_1 + 0x18) = 0;
  *(undefined1 *)(param_1 + 0xb0) = 0;
  *(undefined2 *)(param_1 + 0xb8) = 0x200;
  local_a8 = 1;
  plVar13 = local_58;
  if (local_58 != local_50) {
    do {
      puVar9 = (undefined8 *)param_3[1];
      puVar12 = (undefined8 *)*param_3;
      if (puVar12 != puVar9) {
        uVar1 = plVar13[3];
        sVar2 = plVar13[2];
        do {
          plVar11 = plVar13;
          if (0xf < uVar1) {
            plVar11 = (longlong *)*plVar13;
          }
          puVar10 = puVar12;
          if (0xf < (ulonglong)puVar12[3]) {
            puVar10 = (undefined8 *)*puVar12;
          }
          if ((puVar12[2] == sVar2) && (iVar6 = memcmp(puVar10,plVar11,puVar12[2]), iVar6 == 0)) {
            if (puVar12 != puVar9) {
              puVar12 = *(undefined8 **)(param_1 + 0x10);
              lVar3 = *plVar14;
              lVar8 = FUN_180007eb0(local_a0 + 0x20);
              puVar9 = (undefined8 *)(lVar3 + lVar8 * 0x28);
              if (puVar9 != puVar12) {
                uVar1 = plVar13[3];
                sVar2 = plVar13[2];
                do {
                  plVar11 = plVar13;
                  if (0xf < uVar1) {
                    plVar11 = (longlong *)*plVar13;
                  }
                  puVar10 = puVar9 + 1;
                  if (0xf < (ulonglong)puVar9[4]) {
                    puVar10 = (undefined8 *)*puVar10;
                  }
                } while (((puVar9[3] != sVar2) ||
                         (iVar6 = memcmp(puVar10,plVar11,puVar9[3]), iVar6 != 0)) &&
                        (puVar9 = puVar9 + 5, puVar9 != puVar12));
              }
              puVar12 = *(undefined8 **)(param_1 + 0x10);
              if (puVar9 == puVar12) {
                if (puVar12 == *(undefined8 **)(param_1 + 0x18)) {
                  FUN_180005b80(plVar14,puVar12,plVar13);
                }
                else {
                  puVar9 = FUN_180006440(local_88,plVar13);
                  puVar12[1] = 0;
                  puVar12[2] = 0;
                  puVar12[3] = 0;
                  puVar12[4] = 0;
                  uVar5 = puVar9[1];
                  puVar12[1] = *puVar9;
                  puVar12[2] = uVar5;
                  uVar5 = puVar9[3];
                  puVar12[3] = puVar9[2];
                  puVar12[4] = uVar5;
                  puVar9[2] = 0;
                  puVar9[3] = 0xf;
                  *(undefined1 *)puVar9 = 0;
                  puVar9[2] = 0;
                  puVar9[3] = 0xf;
                  *(undefined1 *)puVar9 = 0;
                  *(longlong *)(param_1 + 0x10) = *(longlong *)(param_1 + 0x10) + 0x28;
                }
              }
            }
            break;
          }
          puVar12 = puVar12 + 4;
        } while (puVar12 != puVar9);
      }
      plVar13 = plVar13 + 6;
    } while (plVar13 != plVar15);
    param_1 = local_a0;
    plVar15 = local_50;
  }
  if (local_58 != (longlong *)0x0) {
    plVar14 = local_58;
    if (local_58 != plVar15) {
      do {
        if (0xf < (ulonglong)plVar14[3]) {
          pvVar4 = (void *)*plVar14;
          _Memory = pvVar4;
          if ((0xfff < plVar14[3] + 1U) &&
             (_Memory = *(void **)((longlong)pvVar4 + -8),
             0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)_Memory)))) goto LAB_18000711a;
          free(_Memory);
        }
        plVar14[2] = 0;
        plVar14[3] = 0xf;
        *(undefined1 *)plVar14 = 0;
        plVar14 = plVar14 + 6;
      } while (plVar14 != plVar15);
    }
    plVar14 = local_58;
    if ((0xfff < (ulonglong)(((local_48 - (longlong)local_58) / 0x30) * 0x30)) &&
       (plVar14 = (longlong *)local_58[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_58 + (-8 - (longlong)plVar14)))) {
LAB_18000711a:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar14);
  }
  return param_1;
}


