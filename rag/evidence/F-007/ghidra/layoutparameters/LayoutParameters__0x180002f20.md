---
modulo: LayoutParameters
versao: 24.03.10017
funcao: 0x180002f20
nome: FUN_180002f20
assinatura: "undefined FUN_180002f20(AbstractDOMParser * param_1, GridParameters * param_2)"
confianca: media
programa: LayoutParameters.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutParameters.dll
token_busca: "0x180002f20"
---

# LayoutParameters :: FUN_180002f20 @ 0x180002f20

## Xrefs de entrada

- 1800121a4  DATA  from <data>
- 180002440  UNCONDITIONAL_CALL  from FromFile @ 180002310
- 18000263f  UNCONDITIONAL_CALL  from FromXml @ 1800024b0

## Callees

- 180001300  SetBleed
- 180001320  SetCellGapX
- 180001330  SetCellGapY
- 180001350  SetCellNumbersX
- 180001360  SetCellNumbersY
- 180001370  SetCellRotation
- 180001390  SetCellSizeX
- 1800013a0  SetCellSizeY
- 1800013b0  SetClipOverlaps
- 1800013c0  SetContinuousPrintingDirection
- 1800013d0  SetFillingSequence
- 180001410  SetHeadTurn
- 180001420  SetOverlapDistance
- 180001430  SetRollover
- 180001440  SetStagger
- 180001450  SetStaggerOffset
- 180001460  SetStaggerPartialLabels
- 180001470  SetStaggerRepeat
- 1800016f0  FUN_1800016f0
- 180001800  FUN_180001800
- 180002760  FUN_180002760
- 1800029d0  FUN_1800029d0
- 180002c20  FUN_180002c20
- 180008120  free
- 1800081c0  __security_check_cookie
- 180008f6e  memcmp
- EXTERNAL:00000045  transcode
- EXTERNAL:00000047  release
- EXTERNAL:0000004e  getDocument
- EXTERNAL:0000009a  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `Layout`
- `Version`
- `Numbers`
- `Rotation`
- `Value`
- `Bleed`
- `Rollover`
- `LeftOverRight`
- `RightOverLeft`
- `TopOverBottom`
- `BottomOverTop`
- `ClipOverlaps`
- `OverlapDistance`
- `ContinuousPrinting`
- `NoContinuousPrinting`
- `ContinuousPrintingDirectionHorizontal`
- `ContinuousPrintingDirectionVertical`
- `Stagger`
- `NoStagger`
- `StaggerRows`
- `StaggerColumns`
- `Offset`
- `Repeat`
- `PartialLabels`
- `HeadTurn`
- `NoHeadTurn`
- `HeadTurnRow`
- `HeadTurnColumn`
- `HeadTurnRowColumn`
- `FillingSequence`
- `First`
- `LeftToRightAcrossSheet`
- `RightToLeftAcrossSheet`
- `Second`
- `BottomToTopAcrossSheet`
- `TopToBottomAcrossSheet`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_180002f20(AbstractDOMParser *param_1,GridParameters *param_2)

{
  bool bVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  double dVar5;
  longlong lVar6;
  byte ****ppppbVar7;
  int iVar8;
  DOMDocument *pDVar9;
  longlong *plVar10;
  void *pvVar11;
  byte ****ppppbVar12;
  undefined8 uVar13;
  DOMDocument *pDVar14;
  wchar_t ****ppppwVar15;
  longlong lVar16;
  longlong lVar17;
  undefined8 ****ppppuVar18;
  undefined8 ****ppppuVar19;
  Rotation RVar20;
  Stagger SVar21;
  uint uVar22;
  ulonglong uVar23;
  size_t sVar24;
  undefined8 ****ppppuVar25;
  FillingSequence FVar26;
  ulonglong uVar27;
  FillingSequence FVar28;
  bool bVar29;
  uint uVar30;
  uint uVar31;
  uint uVar32;
  undefined1 auStack_188 [32];
  char local_168;
  uint local_164;
  int local_160 [2];
  double local_158;
  longlong *local_150;
  char *local_148;
  char *local_140;
  undefined8 ****local_138;
  undefined8 ****local_130;
  undefined8 uStack_128;
  longlong local_120;
  ulonglong local_118;
  undefined8 ****local_110;
  undefined8 uStack_108;
  longlong local_100;
  ulonglong local_f8;
  wchar_t ****local_f0;
  undefined8 uStack_e8;
  undefined8 local_e0;
  ulonglong local_d8;
  wchar_t ****local_d0;
  undefined8 uStack_c8;
  undefined8 local_c0;
  ulonglong local_b8;
  byte ****local_b0;
  undefined8 uStack_a8;
  longlong local_a0;
  ulonglong local_98;
  ulonglong local_90;
  
  local_90 = DAT_180011040 ^ (ulonglong)auStack_188;
  uVar22 = 0;
  local_164 = 0;
  pDVar9 = xercesc_3_2::AbstractDOMParser::getDocument(param_1);
  pDVar14 = pDVar9 + 0x18;
  if (pDVar9 == (DOMDocument *)0x0) {
    pDVar14 = (DOMDocument *)0x0;
  }
  plVar10 = (longlong *)(**(code **)(*(longlong *)pDVar14 + 0x30))();
  uStack_128 = 0;
  local_120 = 0;
  uVar27 = 0xf;
  local_118 = 0xf;
  local_130 = (undefined8 ****)0x0;
  local_150 = (longlong *)(**(code **)(*plVar10 + 0x30))(plVar10);
  dVar5 = DAT_18000ad28;
  dVar4 = DAT_18000ad20;
  dVar3 = DAT_18000ad18;
  dVar2 = DAT_18000ad10;
  ppppuVar25 = local_130;
  if (local_150 != (longlong *)0x0) {
    uVar31 = (uint)DAT_18000ad50;
    uVar32 = (uint)((ulonglong)DAT_18000ad50 >> 0x20);
    do {
      plVar10 = local_150;
      iVar8 = (**(code **)(*local_150 + 0x18))(local_150);
      if (iVar8 == 1) {
        pvVar11 = (void *)(**(code **)(*plVar10 + 8))(plVar10);
        local_f0 = (wchar_t ****)0x0;
        uStack_e8 = 0;
        local_e0 = 0;
        local_d8 = 0;
        uVar23 = 0xffffffffffffffff;
        do {
          uVar23 = uVar23 + 1;
        } while (*(short *)((longlong)pvVar11 + uVar23 * 2) != 0);
        FUN_180001800(&local_f0,pvVar11,uVar23);
        ppppwVar15 = (wchar_t ****)&local_f0;
        if (7 < local_d8) {
          ppppwVar15 = local_f0;
        }
        local_148 = xercesc_3_2::XMLString::transcode
                              ((wchar_t *)ppppwVar15,*(MemoryManager **)fgMemoryManager_exref);
        local_110 = (undefined8 ****)0x0;
        uStack_108 = 0;
        local_100 = 0;
        local_f8 = 0;
        sVar24 = 0xffffffffffffffff;
        do {
          sVar24 = sVar24 + 1;
        } while (local_148[sVar24] != '\0');
        FUN_1800016f0(&local_110,local_148,sVar24);
        uVar22 = uVar22 | 2;
        local_164 = uVar22;
        xercesc_3_2::XMLString::release(&local_148,*(MemoryManager **)fgMemoryManager_exref);
        if (7 < local_d8) {
          ppppwVar15 = local_f0;
          if ((0xfff < local_d8 * 2 + 2) &&
             (ppppwVar15 = (wchar_t ****)local_f0[-1],
             0x1f < (ulonglong)((longlong)local_f0 + (-8 - (longlong)ppppwVar15)))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(ppppwVar15);
        }
        lVar6 = local_100;
        ppppuVar19 = local_110;
        local_e0 = 0;
        local_d8 = 7;
        local_f0 = (wchar_t ****)((ulonglong)local_f0 & 0xffffffffffff0000);
        local_168 = 0xf < local_f8;
        local_138 = local_110;
        ppppuVar18 = &local_110;
        if (0xf < local_f8) {
          ppppuVar18 = local_110;
        }
        if ((local_100 == 6) && (iVar8 = memcmp(ppppuVar18,"Layout",6), iVar8 == 0)) {
          FUN_180002c20(plVar10,&DAT_18000a9e0,(longlong *)&local_130);
          FUN_180002760(plVar10,"Version",&local_158);
          goto LAB_180003d93;
        }
        ppppuVar18 = &local_110;
        if (local_168 != '\0') {
          ppppuVar18 = ppppuVar19;
        }
        if ((lVar6 == 4) && (iVar8 = memcmp(ppppuVar18,&DAT_18000a9f0,4), iVar8 == 0)) {
          plVar10 = (longlong *)(**(code **)(*plVar10 + 0x30))(plVar10);
          uVar30 = local_164;
          while (local_164 = uVar22, plVar10 != (longlong *)0x0) {
            local_164 = uVar30;
            pvVar11 = (void *)(**(code **)(*plVar10 + 8))(plVar10);
            local_d0 = (wchar_t ****)0x0;
            uStack_c8 = 0;
            local_c0 = 0;
            local_b8 = 0;
            uVar27 = 0xffffffffffffffff;
            do {
              uVar27 = uVar27 + 1;
            } while (*(short *)((longlong)pvVar11 + uVar27 * 2) != 0);
            FUN_180001800(&local_d0,pvVar11,uVar27);
            ppppwVar15 = (wchar_t ****)&local_d0;
            if (7 < local_b8) {
              ppppwVar15 = local_d0;
            }
            local_140 = xercesc_3_2::XMLString::transcode
                                  ((wchar_t *)ppppwVar15,*(MemoryManager **)fgMemoryManager_exref);
            local_b0 = (byte ****)0x0;
            uStack_a8 = 0;
            local_a0 = 0;
            local_98 = 0;
            sVar24 = 0xffffffffffffffff;
            do {
              sVar24 = sVar24 + 1;
            } while (local_140[sVar24] != '\0');
            FUN_1800016f0(&local_b0,local_140,sVar24);
            local_164 = uVar22 | 1;
            xercesc_3_2::XMLString::release(&local_140,*(MemoryManager **)fgMemoryManager_exref);
            if (7 < local_b8) {
              ppppwVar15 = local_d0;
              if ((0xfff < local_b8 * 2 + 2) &&
                 (ppppwVar15 = (wchar_t ****)local_d0[-1],
                 0x1f < (ulonglong)((longlong)local_d0 + (-8 - (longlong)ppppwVar15)))) {
                    /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
              }
              free(ppppwVar15);
            }
            uVar27 = local_98;
            lVar6 = local_a0;
            ppppbVar7 = local_b0;
            local_c0 = 0;
            local_b8 = 7;
            local_d0 = (wchar_t ****)((ulonglong)local_d0 & 0xffffffffffff0000);
            bVar1 = 0xf < local_98;
            ppppbVar12 = (byte ****)&local_b0;
            if (0xf < local_98) {
              ppppbVar12 = local_b0;
            }
            if (local_a0 == 4) {
              lVar16 = 0;
              do {
                lVar17 = lVar16 + 1;
                if (*(byte *)((longlong)ppppbVar12 + lVar16) != (&DAT_18000a9f8)[lVar16]) {
                  uVar22 = -(uint)(*(byte *)((longlong)ppppbVar12 + lVar16) <
                                  (byte)(&DAT_18000a9f8)[lVar16]) | 1;
                  goto LAB_1800032ed;
                }
                lVar16 = lVar17;
              } while (lVar17 != 4);
              uVar22 = 0;
LAB_1800032ed:
              if (uVar22 != 0) goto LAB_180003346;
              uVar23 = FUN_180002760(plVar10,&DAT_18000aa00,&local_158);
              if ((int)uVar23 != 0) {
                LayoutParameters::GridParameters::SetCellSizeX(param_2,local_158);
              }
              uVar23 = FUN_180002760(plVar10,&DAT_18000aa04,&local_158);
              if ((int)uVar23 != 0) {
                LayoutParameters::GridParameters::SetCellSizeY(param_2,local_158);
              }
            }
            else {
LAB_180003346:
              ppppbVar12 = (byte ****)&local_b0;
              if (bVar1) {
                ppppbVar12 = local_b0;
              }
              if ((local_a0 == 7) && (iVar8 = memcmp(ppppbVar12,"Numbers",7), iVar8 == 0)) {
                uVar23 = FUN_1800029d0(plVar10,&DAT_18000aa00,local_160);
                if ((int)uVar23 != 0) {
                  LayoutParameters::GridParameters::SetCellNumbersX(param_2,local_160[0]);
                }
                uVar23 = FUN_1800029d0(plVar10,&DAT_18000aa04,local_160);
                if ((int)uVar23 != 0) {
                  LayoutParameters::GridParameters::SetCellNumbersY(param_2,local_160[0]);
                }
              }
              else {
                ppppbVar12 = (byte ****)&local_b0;
                if (bVar1) {
                  ppppbVar12 = ppppbVar7;
                }
                if (lVar6 == 3) {
                  bVar29 = *(byte *)ppppbVar12 < 0x47;
                  if (((*(byte *)ppppbVar12 == 0x47) &&
                      (bVar29 = *(byte *)((longlong)ppppbVar12 + 1) < 0x61,
                      *(byte *)((longlong)ppppbVar12 + 1) == 0x61)) &&
                     (bVar29 = *(byte *)((longlong)ppppbVar12 + 2) < 0x70,
                     *(byte *)((longlong)ppppbVar12 + 2) == 0x70)) {
                    uVar22 = 0;
                  }
                  else {
                    uVar22 = -(uint)bVar29 | 1;
                  }
                  if (uVar22 == 0) {
                    uVar23 = FUN_180002760(plVar10,&DAT_18000aa00,&local_158);
                    if ((int)uVar23 != 0) {
                      LayoutParameters::GridParameters::SetCellGapX(param_2,local_158);
                    }
                    uVar23 = FUN_180002760(plVar10,&DAT_18000aa04,&local_158);
                    if ((int)uVar23 != 0) {
                      LayoutParameters::GridParameters::SetCellGapY(param_2,local_158);
                    }
                    goto LAB_1800034e0;
                  }
                }
                ppppbVar12 = (byte ****)&local_b0;
                if (bVar1) {
                  ppppbVar12 = ppppbVar7;
                }
                if (((lVar6 == 8) && (iVar8 = memcmp(ppppbVar12,"Rotation",8), iVar8 == 0)) &&
                   (uVar23 = FUN_180002760(plVar10,"Value",&local_158), (int)uVar23 != 0)) {
                  uVar22 = SUB84(local_158,0) & uVar31;
                  uVar30 = (uint)((ulonglong)local_158 >> 0x20) & uVar32;
                  if (dVar2 < (double)CONCAT44(uVar30,uVar22) ||
                      dVar2 == (double)CONCAT44(uVar30,uVar22)) {
                    uVar22 = SUB84(local_158 - dVar3,0) & uVar31;
                    uVar30 = (uint)((ulonglong)(local_158 - dVar3) >> 0x20) & uVar32;
                    if (dVar2 < (double)CONCAT44(uVar30,uVar22) ||
                        dVar2 == (double)CONCAT44(uVar30,uVar22)) {
                      uVar22 = SUB84(local_158 - dVar4,0) & uVar31;
                      uVar30 = (uint)((ulonglong)(local_158 - dVar4) >> 0x20) & uVar32;
                      if (dVar2 < (double)CONCAT44(uVar30,uVar22) ||
                          dVar2 == (double)CONCAT44(uVar30,uVar22)) {
                        if (dVar2 <= (double)CONCAT44((uint)((ulonglong)(local_158 - dVar5) >> 0x20)
                                                      & uVar32,SUB84(local_158 - dVar5,0) & uVar31))
                        goto LAB_1800034e0;
                        RVar20 = 0x10e;
                      }
                      else {
                        RVar20 = 0xb4;
                      }
                    }
                    else {
                      RVar20 = 0x5a;
                    }
                  }
                  else {
                    RVar20 = 0;
                  }
                  LayoutParameters::GridParameters::SetCellRotation(param_2,RVar20);
                }
              }
            }
LAB_1800034e0:
            local_164 = local_164 & 0xfffffffe;
            if (bVar1) {
              ppppbVar12 = ppppbVar7;
              if ((0xfff < uVar27 + 1) &&
                 (ppppbVar12 = (byte ****)ppppbVar7[-1],
                 (byte *)0x1f < (byte *)((longlong)ppppbVar7 + (-8 - (longlong)ppppbVar12)))) {
                    /* WARNING: Subroutine does not return */
                _invalid_parameter_noinfo_noreturn();
              }
              free(ppppbVar12);
            }
            plVar10 = (longlong *)(**(code **)(*plVar10 + 0x48))(plVar10);
            uVar22 = local_164;
            uVar30 = local_164;
          }
LAB_180003d98:
          uVar27 = local_118;
          uVar22 = local_164;
        }
        else {
          ppppuVar18 = &local_110;
          if (local_168 != '\0') {
            ppppuVar18 = ppppuVar19;
          }
          if ((lVar6 == 5) && (iVar8 = memcmp(ppppuVar18,"Bleed",5), iVar8 == 0)) {
            uVar23 = FUN_180002760(plVar10,"Value",&local_158);
            if ((int)uVar23 != 0) {
              LayoutParameters::GridParameters::SetBleed(param_2,local_158);
            }
          }
          else {
            ppppuVar18 = &local_110;
            if (local_168 != '\0') {
              ppppuVar18 = ppppuVar19;
            }
            if ((lVar6 == 8) && (iVar8 = memcmp(ppppuVar18,"Rollover",8), iVar8 == 0)) {
              uVar13 = FUN_180002c20(plVar10,"Value",(longlong *)&local_130);
              uVar27 = local_118;
              lVar6 = local_120;
              ppppuVar25 = local_130;
              if ((int)uVar13 == 0) goto LAB_180003d93;
              bVar1 = 0xf < local_118;
              ppppuVar19 = &local_130;
              if (0xf < local_118) {
                ppppuVar19 = local_130;
              }
              if ((local_120 == 4) && (iVar8 = memcmp(ppppuVar19,&DAT_18000aa44,4), iVar8 == 0)) {
                LayoutParameters::GridParameters::SetRollover(param_2,0);
                uVar22 = local_164;
              }
              else {
                ppppuVar19 = &local_130;
                if (bVar1) {
                  ppppuVar19 = ppppuVar25;
                }
                if ((lVar6 == 0xd) && (iVar8 = memcmp(ppppuVar19,"LeftOverRight",0xd), iVar8 == 0))
                {
                  LayoutParameters::GridParameters::SetRollover(param_2,1);
                  uVar22 = local_164;
                }
                else {
                  ppppuVar19 = &local_130;
                  if (bVar1) {
                    ppppuVar19 = ppppuVar25;
                  }
                  if ((lVar6 == 0xd) && (iVar8 = memcmp(ppppuVar19,"RightOverLeft",0xd), iVar8 == 0)
                     ) {
                    LayoutParameters::GridParameters::SetRollover(param_2,2);
                    uVar22 = local_164;
                  }
                  else {
                    ppppuVar19 = &local_130;
                    if (bVar1) {
                      ppppuVar19 = ppppuVar25;
                    }
                    if ((lVar6 == 0xd) &&
                       (iVar8 = memcmp(ppppuVar19,"TopOverBottom",0xd), iVar8 == 0)) {
                      LayoutParameters::GridParameters::SetRollover(param_2,3);
                      uVar22 = local_164;
                    }
                    else {
                      ppppuVar19 = &local_130;
                      if (bVar1) {
                        ppppuVar19 = ppppuVar25;
                      }
                      if ((lVar6 != 0xd) ||
                         (iVar8 = memcmp(ppppuVar19,"BottomOverTop",0xd), iVar8 != 0))
                      goto LAB_180003b79;
                      LayoutParameters::GridParameters::SetRollover(param_2,4);
                      uVar22 = local_164;
                    }
                  }
                }
              }
            }
            else {
              ppppuVar18 = &local_110;
              if (local_168 != '\0') {
                ppppuVar18 = ppppuVar19;
              }
              if ((lVar6 == 0xc) && (iVar8 = memcmp(ppppuVar18,"ClipOverlaps",0xc), iVar8 == 0)) {
                uVar23 = FUN_1800029d0(plVar10,"Value",local_160);
                if ((int)uVar23 != 0) {
                  LayoutParameters::GridParameters::SetClipOverlaps(param_2,local_160[0] != 0);
                }
              }
              else {
                ppppuVar18 = &local_110;
                if (local_168 != '\0') {
                  ppppuVar18 = ppppuVar19;
                }
                if ((lVar6 == 0xf) && (iVar8 = memcmp(ppppuVar18,"OverlapDistance",0xf), iVar8 == 0)
                   ) {
                  uVar23 = FUN_180002760(plVar10,"Value",&local_158);
                  if ((int)uVar23 != 0) {
                    LayoutParameters::GridParameters::SetOverlapDistance(param_2,local_158);
                  }
                }
                else {
                  ppppuVar18 = &local_110;
                  if (local_168 != '\0') {
                    ppppuVar18 = ppppuVar19;
                  }
                  if ((lVar6 == 0x12) &&
                     (iVar8 = memcmp(ppppuVar18,"ContinuousPrinting",0x12), iVar8 == 0)) {
                    uVar13 = FUN_180002c20(plVar10,"Value",(longlong *)&local_130);
                    uVar27 = local_118;
                    lVar6 = local_120;
                    ppppuVar25 = local_130;
                    if ((int)uVar13 == 0) goto LAB_180003d93;
                    bVar1 = 0xf < local_118;
                    ppppuVar19 = &local_130;
                    if (0xf < local_118) {
                      ppppuVar19 = local_130;
                    }
                    if ((local_120 == 0x14) &&
                       (iVar8 = memcmp(ppppuVar19,"NoContinuousPrinting",0x14), iVar8 == 0)) {
                      LayoutParameters::GridParameters::SetContinuousPrintingDirection(param_2,0);
                      uVar22 = local_164;
                    }
                    else {
                      ppppuVar19 = &local_130;
                      if (bVar1) {
                        ppppuVar19 = ppppuVar25;
                      }
                      if ((lVar6 == 0x25) &&
                         (iVar8 = memcmp(ppppuVar19,"ContinuousPrintingDirectionHorizontal",0x25),
                         iVar8 == 0)) {
                        LayoutParameters::GridParameters::SetContinuousPrintingDirection(param_2,1);
                        uVar22 = local_164;
                      }
                      else {
                        ppppuVar19 = &local_130;
                        if (bVar1) {
                          ppppuVar19 = ppppuVar25;
                        }
                        if ((lVar6 == 0x23) &&
                           (iVar8 = memcmp(ppppuVar19,"ContinuousPrintingDirectionVertical",0x23),
                           iVar8 == 0)) {
                          LayoutParameters::GridParameters::SetContinuousPrintingDirection
                                    (param_2,2);
                          uVar22 = local_164;
                        }
                        else {
LAB_180003b79:
                          uVar22 = local_164;
                        }
                      }
                    }
                  }
                  else {
                    ppppuVar18 = &local_110;
                    if (local_168 != '\0') {
                      ppppuVar18 = ppppuVar19;
                    }
                    if ((lVar6 == 7) && (iVar8 = memcmp(ppppuVar18,"Stagger",7), iVar8 == 0)) {
                      uVar13 = FUN_180002c20(plVar10,"Value",(longlong *)&local_130);
                      uVar27 = local_118;
                      lVar6 = local_120;
                      ppppuVar25 = local_130;
                      if ((int)uVar13 != 0) {
                        bVar1 = 0xf < local_118;
                        ppppuVar19 = &local_130;
                        if (0xf < local_118) {
                          ppppuVar19 = local_130;
                        }
                        if ((local_120 == 9) &&
                           (iVar8 = memcmp(ppppuVar19,"NoStagger",9), iVar8 == 0)) {
                          SVar21 = 0;
LAB_1800039b7:
                          LayoutParameters::GridParameters::SetStagger(param_2,SVar21);
                        }
                        else {
                          ppppuVar19 = &local_130;
                          if (bVar1) {
                            ppppuVar19 = ppppuVar25;
                          }
                          if ((lVar6 == 0xb) &&
                             (iVar8 = memcmp(ppppuVar19,"StaggerRows",0xb), iVar8 == 0)) {
                            SVar21 = 1;
                            goto LAB_1800039b7;
                          }
                          ppppuVar19 = &local_130;
                          if (bVar1) {
                            ppppuVar19 = ppppuVar25;
                          }
                          if ((lVar6 == 0xe) &&
                             (iVar8 = memcmp(ppppuVar19,"StaggerColumns",0xe), iVar8 == 0)) {
                            SVar21 = 2;
                            goto LAB_1800039b7;
                          }
                        }
                        uVar22 = local_164;
                      }
                      uVar23 = FUN_180002760(plVar10,"Offset",&local_158);
                      if ((int)uVar23 != 0) {
                        LayoutParameters::GridParameters::SetStaggerOffset(param_2,local_158);
                      }
                      uVar23 = FUN_1800029d0(plVar10,"Repeat",local_160);
                      if ((int)uVar23 != 0) {
                        LayoutParameters::GridParameters::SetStaggerRepeat(param_2,local_160[0]);
                      }
                      uVar23 = FUN_1800029d0(plVar10,"PartialLabels",local_160);
                      if ((int)uVar23 != 0) {
                        LayoutParameters::GridParameters::SetStaggerPartialLabels
                                  (param_2,local_160[0] != 0);
                      }
                    }
                    else {
                      ppppuVar18 = &local_110;
                      if (local_168 != '\0') {
                        ppppuVar18 = ppppuVar19;
                      }
                      if ((lVar6 == 8) && (iVar8 = memcmp(ppppuVar18,"HeadTurn",8), iVar8 == 0)) {
                        uVar13 = FUN_180002c20(plVar10,"Value",(longlong *)&local_130);
                        uVar27 = local_118;
                        lVar6 = local_120;
                        ppppuVar25 = local_130;
                        if ((int)uVar13 == 0) {
LAB_180003d93:
                          ppppuVar25 = local_130;
                          local_164 = uVar22;
                          goto LAB_180003d98;
                        }
                        bVar1 = 0xf < local_118;
                        ppppuVar19 = &local_130;
                        if (0xf < local_118) {
                          ppppuVar19 = local_130;
                        }
                        if ((local_120 == 10) &&
                           (iVar8 = memcmp(ppppuVar19,"NoHeadTurn",10), iVar8 == 0)) {
                          LayoutParameters::GridParameters::SetHeadTurn(param_2,0);
                          uVar22 = local_164;
                        }
                        else {
                          ppppuVar19 = &local_130;
                          if (bVar1) {
                            ppppuVar19 = ppppuVar25;
                          }
                          if ((lVar6 == 0xb) &&
                             (iVar8 = memcmp(ppppuVar19,"HeadTurnRow",0xb), iVar8 == 0)) {
                            LayoutParameters::GridParameters::SetHeadTurn(param_2,1);
                            uVar22 = local_164;
                          }
                          else {
                            ppppuVar19 = &local_130;
                            if (bVar1) {
                              ppppuVar19 = ppppuVar25;
                            }
                            if ((lVar6 != 0xe) ||
                               (iVar8 = memcmp(ppppuVar19,"HeadTurnColumn",0xe), iVar8 != 0)) {
                              ppppuVar19 = &local_130;
                              if (bVar1) {
                                ppppuVar19 = ppppuVar25;
                              }
                              if ((lVar6 == 0x11) &&
                                 (iVar8 = memcmp(ppppuVar19,"HeadTurnRowColumn",0x11), iVar8 == 0))
                              {
                                LayoutParameters::GridParameters::SetHeadTurn(param_2,3);
                              }
                              goto LAB_180003b79;
                            }
                            LayoutParameters::GridParameters::SetHeadTurn(param_2,2);
                            uVar22 = local_164;
                          }
                        }
                      }
                      else {
                        ppppuVar18 = &local_110;
                        if (local_168 != '\0') {
                          ppppuVar18 = ppppuVar19;
                        }
                        if ((lVar6 == 0xf) &&
                           (iVar8 = memcmp(ppppuVar18,"FillingSequence",0xf), iVar8 == 0)) {
                          FVar26 = 0;
                          FVar28 = 0;
                          uVar13 = FUN_180002c20(plVar10,"First",(longlong *)&local_130);
                          lVar6 = local_120;
                          ppppuVar25 = local_130;
                          if ((int)uVar13 != 0) {
                            bVar1 = 0xf < local_118;
                            ppppuVar19 = &local_130;
                            if (0xf < local_118) {
                              ppppuVar19 = local_130;
                            }
                            if ((local_120 != 0x16) ||
                               (iVar8 = memcmp(ppppuVar19,"LeftToRightAcrossSheet",0x16), iVar8 != 0
                               )) {
                              ppppuVar19 = &local_130;
                              if (bVar1) {
                                ppppuVar19 = ppppuVar25;
                              }
                              if ((lVar6 == 0x16) &&
                                 (iVar8 = memcmp(ppppuVar19,"RightToLeftAcrossSheet",0x16),
                                 iVar8 == 0)) {
                                FVar26 = 1;
                              }
                              else {
                                ppppuVar19 = &local_130;
                                if (bVar1) {
                                  ppppuVar19 = ppppuVar25;
                                }
                                if ((lVar6 == 0x16) &&
                                   (iVar8 = memcmp(ppppuVar19,"BottomToTopAcrossSheet",0x16),
                                   iVar8 == 0)) {
                                  FVar26 = 2;
                                }
                                else {
                                  ppppuVar19 = &local_130;
                                  if (bVar1) {
                                    ppppuVar19 = ppppuVar25;
                                  }
                                  if (lVar6 == 0x16) {
                                    iVar8 = memcmp(ppppuVar19,"TopToBottomAcrossSheet",0x16);
                                    FVar26 = 0;
                                    if (iVar8 == 0) {
                                      FVar26 = 3;
                                    }
                                  }
                                }
                              }
                            }
                            uVar13 = FUN_180002c20(local_150,"Second",(longlong *)&local_130);
                            lVar6 = local_120;
                            ppppuVar25 = local_130;
                            if ((int)uVar13 != 0) {
                              bVar1 = 0xf < local_118;
                              ppppuVar19 = &local_130;
                              if (0xf < local_118) {
                                ppppuVar19 = local_130;
                              }
                              if ((local_120 != 0x16) ||
                                 (iVar8 = memcmp(ppppuVar19,"LeftToRightAcrossSheet",0x16),
                                 iVar8 != 0)) {
                                ppppuVar19 = &local_130;
                                if (bVar1) {
                                  ppppuVar19 = ppppuVar25;
                                }
                                if ((lVar6 == 0x16) &&
                                   (iVar8 = memcmp(ppppuVar19,"RightToLeftAcrossSheet",0x16),
                                   iVar8 == 0)) {
                                  FVar28 = 1;
                                }
                                else {
                                  ppppuVar19 = &local_130;
                                  if (bVar1) {
                                    ppppuVar19 = ppppuVar25;
                                  }
                                  if ((lVar6 == 0x16) &&
                                     (iVar8 = memcmp(ppppuVar19,"BottomToTopAcrossSheet",0x16),
                                     iVar8 == 0)) {
                                    FVar28 = 2;
                                  }
                                  else {
                                    ppppuVar19 = &local_130;
                                    if (bVar1) {
                                      ppppuVar19 = ppppuVar25;
                                    }
                                    if (lVar6 == 0x16) {
                                      iVar8 = memcmp(ppppuVar19,"TopToBottomAcrossSheet",0x16);
                                      FVar28 = 0;
                                      if (iVar8 == 0) {
                                        FVar28 = 3;
                                      }
                                    }
                                  }
                                }
                              }
                              LayoutParameters::GridParameters::SetFillingSequence
                                        (param_2,FVar26,FVar28);
                              goto LAB_180003d98;
                            }
                            uVar22 = local_164;
                          }
                          goto LAB_180003d93;
                        }
                      }
                    }
                  }
                }
              }
            }
          }
        }
        uVar22 = uVar22 & 0xfffffffd;
        local_164 = uVar22;
        if (local_168 != '\0') {
          ppppuVar19 = local_138;
          if ((0xfff < local_f8 + 1) &&
             (ppppuVar19 = (undefined8 ****)local_138[-1],
             0x1f < (ulonglong)((longlong)local_138 + (-8 - (longlong)ppppuVar19)))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(ppppuVar19);
        }
        plVar10 = local_150;
      }
      local_150 = (longlong *)(**(code **)(*plVar10 + 0x48))(plVar10);
    } while (local_150 != (longlong *)0x0);
  }
  if (0xf < uVar27) {
    ppppuVar19 = ppppuVar25;
    if ((0xfff < uVar27 + 1) &&
       (ppppuVar19 = (undefined8 ****)ppppuVar25[-1],
       0x1f < (ulonglong)((longlong)ppppuVar25 + (-8 - (longlong)ppppuVar19)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(ppppuVar19);
  }
  return;
}

```
