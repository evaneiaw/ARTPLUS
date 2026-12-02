---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x180011840
funcao: FUN_180011840
nome: FUN_180011840
assinatura: "longlong * * * * FUN_180011840(longlong * * * * param_1, undefined8 * param_2)"
confianca: media
papel_inferido: "leitor de GADict com chave 'dimension.bounds' (inferencia: string referenciada no corpo)"
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [18002eaf8, 1800130aa]
strings: ["format", "dimension.bounds", "[width] [unit]", "[height] [unit]", "decimals", "mindecimals", "Unsupported Unit", "Source"]
---

# DocumentDimensions.dll :: FUN_180011840 @ 0x180011840

**Rotulo de trabalho:** `FUN_180011840(dimension.bounds reader)`  
**Assinatura (Ghidra):** `longlong * * * * FUN_180011840(longlong * * * * param_1, undefined8 * param_2)`  
**Confianca:** media

## Xrefs de entrada

- 18002eaf8 DATA from <data>
- 1800130aa UNCONDITIONAL_CALL from FUN_180012e20@180012e20

## Callees

- 1800029c0  FUN_1800029c0
- 180004220  FUN_180004220
- 180008f40  FUN_180008f40
- 180008fd0  FUN_180008fd0
- 18000d7c0  FUN_18000d7c0
- 18000dd70  FUN_18000dd70
- 18000e7b0  FUN_18000e7b0
- 18000e9f0  FUN_18000e9f0
- 18000ef80  FUN_18000ef80
- 18000f0f0  FUN_18000f0f0
- 18000f4e0  FUN_18000f4e0
- 18000f530  FUN_18000f530
- 18000f7a0  FUN_18000f7a0
- 18000fc10  FUN_18000fc10
- 18000fda0  FUN_18000fda0
- 1800113d0  FUN_1800113d0
- 180013f20  FUN_180013f20
- 1800141a0  FUN_1800141a0
- 180014300  FUN_180014300
- 18001829c  _Init
- 180018428  FUN_180018428
- 180018464  free
- 1800189e0  __security_check_cookie
- 180019478  _CxxThrowException
- 18001948a  memcpy
- 1800194a8  memcmp
- EXTERNAL:00000066  ~Unit
- EXTERNAL:00000067  Unit
- EXTERNAL:0000006a  MillimeterUnit
- EXTERNAL:00000071  operator=
- EXTERNAL:00000073  CentimeterUnit
- EXTERNAL:00000074  InchUnit
- EXTERNAL:00000075  PointUnit
- EXTERNAL:00000141  _invalid_parameter_noinfo_noreturn
- EXTERNAL:0000014a  atoi

## Strings referenciadas no corpo

- `format`
- `dimension.bounds`
- `[width] [unit]`
- `[height] [unit]`
- `decimals`
- `mindecimals`
- `Unsupported Unit`
- `Source`

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

longlong **** FUN_180011840(longlong ****param_1,undefined8 *param_2)

{
  byte bVar1;
  longlong *****ppppplVar2;
  longlong *****ppppplVar3;
  void *pvVar4;
  longlong ****pppplVar5;
  char cVar6;
  int iVar7;
  uint uVar8;
  longlong *plVar9;
  ulonglong uVar10;
  undefined8 ***pppuVar11;
  _Locimp *p_Var12;
  undefined8 *puVar13;
  longlong *plVar14;
  longlong *******ppppppplVar15;
  longlong ******pppppplVar16;
  longlong ******pppppplVar17;
  longlong *******ppppppplVar18;
  undefined8 *****pppppuVar19;
  void *_Memory;
  undefined8 *****pppppuVar20;
  longlong *******ppppppplVar21;
  longlong lVar22;
  longlong lVar23;
  undefined1 *puVar24;
  ulonglong uVar25;
  longlong ******pppppplVar26;
  ushort uVar27;
  Unit *pUVar28;
  size_t sVar29;
  longlong ***ppplVar30;
  longlong *******ppppppplVar31;
  ulonglong uVar32;
  bool bVar33;
  undefined1 auStack_4a8 [32];
  undefined2 local_488;
  longlong *******local_480;
  Unit *local_478;
  longlong *******local_470;
  longlong local_468;
  longlong *******local_460;
  undefined8 uStack_458;
  _Locimp *local_450;
  undefined8 local_448;
  longlong ****local_440;
  longlong *****local_438;
  undefined8 uStack_430;
  _Locimp *local_428;
  undefined8 local_420;
  longlong *local_418;
  longlong *plStack_410;
  longlong local_408;
  longlong *******local_3f8;
  ulonglong uStack_3f0;
  longlong *******local_3e8;
  longlong *local_3e0;
  undefined1 *local_3d8;
  char *local_3d0;
  Unit local_3c8 [40];
  _Locimp *local_3a0;
  undefined8 local_398 [13];
  undefined8 local_330 [13];
  longlong ******local_2c8 [20];
  longlong local_228 [20];
  undefined8 *****local_188;
  longlong lStack_180;
  longlong ******local_178;
  ulonglong local_170;
  undefined8 *****local_168 [2];
  longlong ******local_158;
  ulonglong local_150;
  longlong ******local_148 [2];
  size_t local_138;
  ulonglong local_130;
  undefined8 *local_128;
  longlong local_120;
  longlong *****local_118 [4];
  undefined8 local_f8 [4];
  undefined8 local_d8 [4];
  undefined1 local_b8;
  longlong local_a8 [4];
  undefined8 local_88 [4];
  undefined8 local_68 [4];
  undefined1 local_48;
  ulonglong local_38;
  
  local_38 = DAT_18002c100 ^ (ulonglong)auStack_4a8;
  local_470 = (longlong *******)0x0;
  local_468 = 0;
  local_480 = (longlong *******)param_1;
  local_440 = param_1;
  local_470 = (longlong *******)FUN_180018428(0x60);
  *local_470 = (longlong ******)local_470;
  local_470[1] = (longlong ******)local_470;
  local_470[2] = (longlong ******)local_470;
  *(undefined2 *)(local_470 + 3) = 0x101;
  lStack_180 = 0;
  local_178 = (longlong ******)0x1;
  local_170 = 0xf;
  local_188 = (undefined8 *****)0x27;
  local_480 = (longlong *******)&local_438;
  uStack_430 = 0;
  local_428 = (_Locimp *)0x1;
  local_420 = 0xf;
  local_438 = (longlong *****)0x3b;
  uStack_458 = 0;
  local_450 = (_Locimp *)0x1;
  local_448 = 0xf;
  local_460 = (longlong *******)0x5c;
  FUN_18000f530(local_a8,(longlong *)&local_460,(longlong *)&local_438,(longlong *)&local_188);
  if ((ulonglong)param_2[3] < 0x10) {
    local_128 = param_2;
  }
  else {
    local_128 = (undefined8 *)*param_2;
  }
  local_120 = (longlong)local_128 + param_2[2];
  local_480 = (longlong *******)local_118;
  FUN_180004220(local_118,local_a8);
  FUN_180004220(local_f8,local_88);
  FUN_180004220(local_d8,local_68);
  lVar23 = local_120;
  local_b8 = local_48;
  local_480 = local_2c8;
  plVar9 = FUN_18000f4e0(local_398,local_118);
  FUN_18000f7a0((char *)local_2c8,plVar9,lVar23,lVar23);
  lVar23 = local_120;
  puVar13 = local_128;
  plVar9 = FUN_18000f4e0(local_330,local_118);
  FUN_18000f7a0((char *)local_228,plVar9,(longlong)puVar13,lVar23);
  FUN_18000dd70((ulonglong *)&local_418,local_228,(longlong *)local_2c8);
  local_478 = (Unit *)plStack_410;
  plVar9 = local_418;
  pUVar28 = (Unit *)plStack_410;
  if (local_418 != plStack_410) {
    do {
      local_188 = (undefined8 *****)0x0;
      lStack_180 = 0;
      local_178 = (longlong ******)0x0;
      local_170 = 0;
      uVar32 = plVar9[2];
      plVar14 = plVar9;
      if (0xf < (ulonglong)plVar9[3]) {
        plVar14 = (longlong *)*plVar9;
      }
      if (0x7fffffffffffffff < uVar32) goto LAB_18001260d;
      local_170 = 0xf;
      if (uVar32 < 0x10) {
        local_188 = (undefined8 *****)*plVar14;
        lStack_180 = plVar14[1];
        local_178 = (longlong ******)uVar32;
      }
      else {
        uVar25 = uVar32 | 0xf;
        if (uVar25 < 0x8000000000000000) {
          if (uVar25 < 0x16) {
            uVar25 = 0x16;
          }
          sVar29 = uVar25 + 1;
          if (0xfff < sVar29) {
            uVar10 = uVar25 + 0x28;
            if (uVar10 <= sVar29) {
                    /* WARNING: Subroutine does not return */
              FUN_180008f40();
            }
            goto LAB_180011b18;
          }
          if (sVar29 == 0) {
            local_188 = (undefined8 *****)0x0;
          }
          else {
            local_188 = (undefined8 *****)FUN_180018428(sVar29);
          }
        }
        else {
          uVar25 = 0x7fffffffffffffff;
          uVar10 = 0x8000000000000027;
LAB_180011b18:
          pppuVar11 = (undefined8 ***)FUN_180018428(uVar10);
          if (pppuVar11 == (undefined8 ***)0x0) goto LAB_180012001;
          local_188 = (undefined8 *****)((longlong)pppuVar11 + 0x27U & 0xffffffffffffffe0);
          local_188[-1] = (undefined8 ****)pppuVar11;
        }
        local_178 = (longlong ******)uVar32;
        local_170 = uVar25;
        memcpy(local_188,plVar14,uVar32 + 1);
      }
      p_Var12 = std::locale::_Init(true);
      local_460 = (longlong *******)CONCAT62(local_460._2_6_,0x48);
      local_450 = p_Var12;
      local_3a0 = p_Var12;
      (**(code **)(*(longlong *)p_Var12 + 8))(p_Var12);
      local_480 = (longlong *******)&local_460;
      local_438._0_2_ = local_460._0_2_;
      local_428 = local_450;
      (**(code **)(*(longlong *)local_450 + 8))();
      FUN_18000f0f0((byte *)&local_188,(ushort *)&local_438);
      local_438 = (longlong *****)CONCAT62(local_438._2_6_,local_460._0_2_);
      local_428 = local_450;
      (**(code **)(*(longlong *)local_450 + 8))();
      FUN_18000ef80((byte *)&local_188,(ushort *)&local_438);
      if ((local_450 != (_Locimp *)0x0) &&
         (puVar13 = (undefined8 *)(**(code **)(*(longlong *)local_450 + 0x10))(),
         puVar13 != (undefined8 *)0x0)) {
        (**(code **)*puVar13)(puVar13,1);
      }
      if ((p_Var12 != (_Locimp *)0x0) &&
         (puVar13 = (undefined8 *)(**(code **)(*(longlong *)p_Var12 + 0x10))(p_Var12),
         puVar13 != (undefined8 *)0x0)) {
        (**(code **)*puVar13)(puVar13,1);
      }
      if (local_178 != (longlong ******)0x0) {
        FUN_1800113d0(local_168,&local_188);
        uVar32 = local_150;
        pppppplVar26 = local_158;
        pppppuVar20 = local_168[0];
        local_460 = (longlong *******)local_470[1];
        uStack_458 = uStack_458 & 0xffffffff00000000;
        cVar6 = *(char *)((longlong)local_460 + 0x19);
        ppppppplVar18 = local_460;
        local_480 = local_470;
        ppppppplVar15 = local_470;
        while (ppppppplVar31 = ppppppplVar18, cVar6 == '\0') {
          ppppppplVar18 = ppppppplVar31 + 4;
          pppppuVar19 = local_168;
          if (0xf < uVar32) {
            pppppuVar19 = pppppuVar20;
          }
          pppppplVar17 = ppppppplVar31[6];
          if ((longlong ******)0xf < ppppppplVar31[7]) {
            ppppppplVar18 = (longlong *******)*ppppppplVar18;
          }
          pppppplVar16 = pppppplVar17;
          if (pppppplVar26 < pppppplVar17) {
            pppppplVar16 = pppppplVar26;
          }
          local_460 = ppppppplVar31;
          iVar7 = memcmp(ppppppplVar18,pppppuVar19,(size_t)pppppplVar16);
          if (iVar7 == 0) {
            if (pppppplVar17 < pppppplVar26) {
              cVar6 = -1;
              goto LAB_180011cdc;
            }
            if (pppppplVar26 < pppppplVar17) goto LAB_180011cda;
LAB_180011cee:
            uStack_458 = CONCAT44(uStack_458._4_4_,1);
            ppppppplVar18 = (longlong *******)*ppppppplVar31;
          }
          else {
            if (iVar7 < 0) {
              cVar6 = -1;
            }
            else {
LAB_180011cda:
              cVar6 = '\x01';
            }
LAB_180011cdc:
            if (-1 < cVar6) goto LAB_180011cee;
            uStack_458 = (ulonglong)uStack_458._4_4_ << 0x20;
            ppppppplVar18 = (longlong *******)ppppppplVar31[2];
            ppppppplVar31 = ppppppplVar15;
          }
          cVar6 = *(char *)((longlong)ppppppplVar18 + 0x19);
          ppppppplVar15 = ppppppplVar31;
        }
        if (*(char *)((longlong)ppppppplVar15 + 0x19) == '\0') {
          ppppppplVar18 = ppppppplVar15 + 4;
          pppppplVar17 = ppppppplVar15[6];
          if ((longlong ******)0xf < ppppppplVar15[7]) {
            ppppppplVar18 = (longlong *******)*ppppppplVar18;
          }
          pppppuVar19 = local_168;
          if (0xf < uVar32) {
            pppppuVar19 = pppppuVar20;
          }
          pppppplVar16 = pppppplVar26;
          if (pppppplVar17 < pppppplVar26) {
            pppppplVar16 = pppppplVar17;
          }
          iVar7 = memcmp(pppppuVar19,ppppppplVar18,(size_t)pppppplVar16);
          if (iVar7 == 0) {
            if (pppppplVar26 < pppppplVar17) {
              cVar6 = -1;
              goto LAB_180011d50;
            }
            if (pppppplVar17 < pppppplVar26) goto LAB_180011d4e;
          }
          else {
            if (iVar7 < 0) {
              cVar6 = -1;
            }
            else {
LAB_180011d4e:
              cVar6 = '\x01';
            }
LAB_180011d50:
            if (cVar6 < '\0') goto LAB_180011d5b;
          }
        }
        else {
LAB_180011d5b:
          if (local_468 == 0x2aaaaaaaaaaaaaa) {
            FUN_1800141a0();
LAB_18001260d:
                    /* WARNING: Subroutine does not return */
            FUN_180008fd0();
          }
          local_3e8 = (longlong *******)&local_470;
          local_3e0 = (longlong *)0x0;
          plVar14 = (longlong *)FUN_180014300(&local_470,1);
          local_3e0 = plVar14;
          FUN_180004220(plVar14 + 4,local_168);
          plVar14[8] = 0;
          plVar14[9] = 0;
          plVar14[10] = 0;
          plVar14[0xb] = 0xf;
          *(undefined1 *)(plVar14 + 8) = 0;
          *plVar14 = (longlong)local_480;
          plVar14[1] = (longlong)local_480;
          plVar14[2] = (longlong)local_480;
          *(undefined2 *)(plVar14 + 3) = 0;
          local_3e0 = (longlong *)0x0;
          local_3f8 = local_460;
          uStack_3f0 = uStack_458;
          ppppppplVar15 =
               (longlong *******)
               FUN_180013f20((longlong *)&local_470,(longlong *)&local_3f8,plVar14);
          pppppuVar20 = local_168[0];
          uVar32 = local_150;
        }
        if (ppppppplVar15 + 8 != local_148) {
          puVar24 = (undefined1 *)local_148;
          if (0xf < local_130) {
            puVar24 = (undefined1 *)CONCAT71(local_148[0]._1_7_,local_148[0]._0_1_);
          }
          FUN_18000d7c0((longlong *)(ppppppplVar15 + 8),puVar24,local_138);
          pppppuVar20 = local_168[0];
          uVar32 = local_150;
        }
        if (0xf < local_130) {
          pvVar4 = (void *)CONCAT71(local_148[0]._1_7_,local_148[0]._0_1_);
          _Memory = pvVar4;
          if ((0xfff < local_130 + 1) &&
             (_Memory = *(void **)((longlong)pvVar4 + -8),
             0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)_Memory)))) goto LAB_180011ffa;
          free(_Memory);
          pppppuVar20 = local_168[0];
          uVar32 = local_150;
        }
        local_138 = 0;
        local_130 = 0xf;
        local_148[0]._0_1_ = 0;
        if (0xf < uVar32) {
          pppppuVar19 = pppppuVar20;
          if ((0xfff < uVar32 + 1) &&
             (pppppuVar19 = (undefined8 *****)pppppuVar20[-1],
             0x1f < (ulonglong)((longlong)pppppuVar20 + (-8 - (longlong)pppppuVar19)))) {
LAB_180011ffa:
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(pppppuVar19);
        }
        pUVar28 = local_478;
      }
      if (0xf < local_170) {
        pppppuVar20 = local_188;
        if ((0xfff < local_170 + 1) &&
           (pppppuVar20 = (undefined8 *****)local_188[-1],
           0x1f < (ulonglong)((longlong)local_188 + (-8 - (longlong)pppppuVar20)))) {
LAB_180012001:
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pppppuVar20);
      }
      plVar9 = plVar9 + 4;
    } while ((Unit *)plVar9 != pUVar28);
  }
  local_3d8 = &DAT_18001eb7c;
  local_3d0 = "format";
  local_478 = (Unit *)&local_3d8;
  do {
    pUVar28 = local_478;
    local_188 = (undefined8 *****)0x0;
    lStack_180 = 0;
    local_178 = (longlong ******)0x0;
    local_170 = 0;
    sVar29 = 0xffffffffffffffff;
    do {
      sVar29 = sVar29 + 1;
    } while ((*(undefined1 **)local_478)[sVar29] != '\0');
    FUN_1800029c0(&local_188,*(undefined1 **)local_478,sVar29);
    uVar32 = local_170;
    pppppplVar26 = local_178;
    pppppuVar20 = local_188;
    ppppppplVar18 = local_470;
    ppppppplVar15 = (longlong *******)local_470[1];
    ppppppplVar31 = local_470;
    if (*(char *)((longlong)local_470[1] + 0x19) == '\0') {
      do {
        ppppppplVar21 = ppppppplVar15 + 4;
        pppppuVar19 = &local_188;
        if (0xf < uVar32) {
          pppppuVar19 = pppppuVar20;
        }
        pppppplVar17 = ppppppplVar15[6];
        if ((longlong ******)0xf < ppppppplVar15[7]) {
          ppppppplVar21 = (longlong *******)*ppppppplVar21;
        }
        pppppplVar16 = pppppplVar17;
        if (pppppplVar26 < pppppplVar17) {
          pppppplVar16 = pppppplVar26;
        }
        iVar7 = memcmp(ppppppplVar21,pppppuVar19,(size_t)pppppplVar16);
        if (iVar7 == 0) {
          if (pppppplVar17 < pppppplVar26) {
            cVar6 = -1;
            goto LAB_180012015;
          }
          if (pppppplVar26 < pppppplVar17) goto LAB_180012013;
LAB_18001201f:
          ppppppplVar21 = (longlong *******)*ppppppplVar15;
          ppppppplVar31 = ppppppplVar15;
        }
        else {
          if (iVar7 < 0) {
            cVar6 = -1;
          }
          else {
LAB_180012013:
            cVar6 = '\x01';
          }
LAB_180012015:
          if (-1 < cVar6) goto LAB_18001201f;
          ppppppplVar21 = (longlong *******)ppppppplVar15[2];
        }
        ppppppplVar15 = ppppppplVar21;
      } while (*(char *)((longlong)ppppppplVar21 + 0x19) == '\0');
      pUVar28 = local_478;
    }
    if (*(char *)((longlong)ppppppplVar31 + 0x19) == '\0') {
      ppppppplVar15 = ppppppplVar31 + 4;
      pppppplVar17 = ppppppplVar31[6];
      if ((longlong ******)0xf < ppppppplVar31[7]) {
        ppppppplVar15 = (longlong *******)*ppppppplVar15;
      }
      pppppuVar19 = &local_188;
      if (0xf < uVar32) {
        pppppuVar19 = pppppuVar20;
      }
      pppppplVar16 = pppppplVar26;
      if (pppppplVar17 < pppppplVar26) {
        pppppplVar16 = pppppplVar17;
      }
      iVar7 = memcmp(pppppuVar19,ppppppplVar15,(size_t)pppppplVar16);
      if (iVar7 == 0) {
        if (pppppplVar26 < pppppplVar17) {
          cVar6 = -1;
          goto LAB_18001207e;
        }
        if (pppppplVar17 < pppppplVar26) goto LAB_18001207c;
      }
      else {
        if (iVar7 < 0) {
          cVar6 = -1;
        }
        else {
LAB_18001207c:
          cVar6 = '\x01';
        }
LAB_18001207e:
        if (cVar6 < '\0') goto LAB_180012082;
      }
    }
    else {
LAB_180012082:
      ppppppplVar31 = ppppppplVar18;
    }
    if (0xf < uVar32) {
      pppppuVar19 = pppppuVar20;
      if ((0xfff < uVar32 + 1) &&
         (pppppuVar19 = (undefined8 *****)pppppuVar20[-1],
         0x1f < (ulonglong)((longlong)pppppuVar20 + (-8 - (longlong)pppppuVar19)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pppppuVar19);
    }
    if (ppppppplVar31 == ppppppplVar18) {
      local_440 = (longlong ****)0x18001ea2c;
                    /* WARNING: Subroutine does not return */
      _CxxThrowException(&local_440,(ThrowInfo *)&DAT_180023e60);
    }
    local_478 = pUVar28 + 8;
  } while (local_478 != local_3c8);
  ppplVar30 = (longlong ***)0x2;
  Localization::MillimeterUnit();
  local_488 = (ushort)(byte)local_488;
  pppppplVar26 = *local_470;
  cVar6 = *(char *)((longlong)pppppplVar26 + 0x19);
  uVar27 = local_488;
  pppplVar5 = local_440;
  do {
    local_440 = pppplVar5;
    if (cVar6 != '\0') {
      *(ushort *)pppplVar5 = uVar27;
      Localization::Unit::Unit((Unit *)(pppplVar5 + 1),local_3c8);
      pppplVar5[5] = ppplVar30;
      Localization::Unit::~Unit(local_3c8);
      if (local_418 != (longlong *)0x0) {
        FUN_18000e7b0(local_418,plStack_410);
        plVar9 = local_418;
        if ((0xfff < (local_408 - (longlong)local_418 & 0xffffffffffffffe0U)) &&
           (plVar9 = (longlong *)local_418[-1],
           0x1f < (ulonglong)((longlong)local_418 + (-8 - (longlong)plVar9)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(plVar9);
        local_418 = (longlong *)0x0;
        plStack_410 = (longlong *)0x0;
        local_408 = 0;
      }
      FUN_18000fc10((longlong *)local_118);
      FUN_18000fc10(local_a8);
      cVar6 = *(char *)((longlong)local_470[1] + 0x19);
      pppppplVar26 = local_470[1];
      while (cVar6 == '\0') {
        FUN_18000e9f0(&local_470,&local_470,(longlong *)pppppplVar26[2]);
        pppppplVar17 = (longlong ******)*pppppplVar26;
        FUN_18000fda0((longlong *)(pppppplVar26 + 4));
        free(pppppplVar26);
        pppppplVar26 = pppppplVar17;
        cVar6 = *(char *)((longlong)pppppplVar17 + 0x19);
      }
      free(local_470);
      return pppplVar5;
    }
    pppppplVar17 = pppppplVar26 + 4;
    ppppplVar2 = pppppplVar26[6];
    ppppplVar3 = pppppplVar26[7];
    pppppplVar16 = pppppplVar17;
    if ((longlong *****)0xf < ppppplVar3) {
      pppppplVar16 = (longlong ******)*pppppplVar17;
    }
    if (ppppplVar2 == (longlong *****)0x2) {
      bVar33 = *(byte *)pppppplVar16 < 0x69;
      if ((*(byte *)pppppplVar16 == 0x69) &&
         (bVar33 = *(byte *)((longlong)pppppplVar16 + 1) < 100,
         *(byte *)((longlong)pppppplVar16 + 1) == 100)) {
        uVar8 = 0;
      }
      else {
        uVar8 = -(uint)bVar33 | 1;
      }
      if (uVar8 != 0) goto LAB_18001218e;
      pppppplVar17 = pppppplVar26 + 8;
      if ((longlong *****)0xf < pppppplVar26[0xb]) {
        pppppplVar17 = (longlong ******)*pppppplVar17;
      }
      if (pppppplVar26[10] != (longlong *****)0x10) goto LAB_1800125c5;
      iVar7 = memcmp(pppppplVar17,"dimension.bounds",0x10);
joined_r0x00018001222d:
      if (iVar7 != 0) goto LAB_1800125c5;
    }
    else {
LAB_18001218e:
      pppppplVar16 = pppppplVar17;
      if ((longlong *****)0xf < ppppplVar3) {
        pppppplVar16 = (longlong ******)*pppppplVar17;
      }
      if (ppppplVar2 == (longlong *****)0x6) {
        lVar23 = 0;
        do {
          lVar22 = lVar23 + 1;
          if (*(byte *)((longlong)pppppplVar16 + lVar23) != "format"[lVar23]) {
            uVar8 = -(uint)(*(byte *)((longlong)pppppplVar16 + lVar23) < (byte)"format"[lVar23]) | 1
            ;
            goto LAB_1800121cd;
          }
          lVar23 = lVar22;
        } while (lVar22 != 6);
        uVar8 = 0;
LAB_1800121cd:
        if (uVar8 == 0) {
          pppppplVar16 = pppppplVar26 + 8;
          ppppplVar2 = pppppplVar26[10];
          ppppplVar3 = pppppplVar26[0xb];
          pppppplVar17 = pppppplVar16;
          if ((longlong *****)0xf < ppppplVar3) {
            pppppplVar17 = (longlong ******)*pppppplVar16;
          }
          if (ppppplVar2 != (longlong *****)0xe) {
LAB_180012206:
            if ((longlong *****)0xf < ppppplVar3) {
              pppppplVar16 = (longlong ******)*pppppplVar16;
            }
            if (ppppplVar2 != (longlong *****)0xf) goto LAB_1800125c5;
            iVar7 = memcmp(pppppplVar16,"[height] [unit]",0xf);
            goto joined_r0x00018001222d;
          }
          iVar7 = memcmp(pppppplVar17,"[width] [unit]",0xe);
          if (iVar7 != 0) goto LAB_180012206;
          goto LAB_18001241e;
        }
      }
      pppppplVar16 = pppppplVar17;
      if ((longlong *****)0xf < ppppplVar3) {
        pppppplVar16 = (longlong ******)*pppppplVar17;
      }
      if (ppppplVar2 == (longlong *****)0x4) {
        lVar23 = 0;
        do {
          lVar22 = lVar23 + 1;
          if (*(byte *)((longlong)pppppplVar16 + lVar23) != (&DAT_18001ebc0)[lVar23]) {
            uVar8 = -(uint)(*(byte *)((longlong)pppppplVar16 + lVar23) <
                           (byte)(&DAT_18001ebc0)[lVar23]) | 1;
            goto LAB_18001226d;
          }
          lVar23 = lVar22;
        } while (lVar22 != 4);
        uVar8 = 0;
LAB_18001226d:
        if (uVar8 == 0) {
          pppppplVar16 = pppppplVar26 + 8;
          ppppplVar2 = pppppplVar26[10];
          ppppplVar3 = pppppplVar26[0xb];
          pppppplVar17 = pppppplVar16;
          if ((longlong *****)0xf < ppppplVar3) {
            pppppplVar17 = (longlong ******)*pppppplVar16;
          }
          if (ppppplVar2 == (longlong *****)0x2) {
            bVar1 = *(byte *)pppppplVar17;
            if ((bVar1 == 0x6d) && (bVar1 = *(byte *)((longlong)pppppplVar17 + 1), bVar1 == 0x6d)) {
              uVar8 = 0;
            }
            else {
              uVar8 = -(uint)(bVar1 < 0x6d) | 1;
            }
            if (uVar8 != 0) goto LAB_1800122bd;
            Localization::MillimeterUnit();
          }
          else {
LAB_1800122bd:
            pppppplVar17 = pppppplVar16;
            if ((longlong *****)0xf < ppppplVar3) {
              pppppplVar17 = (longlong ******)*pppppplVar16;
            }
            if (ppppplVar2 == (longlong *****)0x2) {
              bVar33 = *(byte *)pppppplVar17 < 99;
              if ((*(byte *)pppppplVar17 == 99) &&
                 (bVar33 = *(byte *)((longlong)pppppplVar17 + 1) < 0x6d,
                 *(byte *)((longlong)pppppplVar17 + 1) == 0x6d)) {
                uVar8 = 0;
              }
              else {
                uVar8 = -(uint)bVar33 | 1;
              }
              if (uVar8 == 0) {
                Localization::CentimeterUnit();
                goto LAB_18001236b;
              }
            }
            pppppplVar17 = pppppplVar16;
            if ((longlong *****)0xf < ppppplVar3) {
              pppppplVar17 = (longlong ******)*pppppplVar16;
            }
            if (ppppplVar2 == (longlong *****)0x2) {
              bVar33 = *(byte *)pppppplVar17 < 0x69;
              if ((*(byte *)pppppplVar17 == 0x69) &&
                 (bVar33 = *(byte *)((longlong)pppppplVar17 + 1) < 0x6e,
                 *(byte *)((longlong)pppppplVar17 + 1) == 0x6e)) {
                uVar8 = 0;
              }
              else {
                uVar8 = -(uint)bVar33 | 1;
              }
              if (uVar8 == 0) {
                Localization::InchUnit();
                goto LAB_18001236b;
              }
            }
            if ((longlong *****)0xf < ppppplVar3) {
              pppppplVar16 = (longlong ******)*pppppplVar16;
            }
            if (ppppplVar2 != (longlong *****)0x2) {
LAB_1800125a7:
              local_480 = (longlong *******)0x18001eb68;
                    /* WARNING: Subroutine does not return */
              _CxxThrowException(&local_480,(ThrowInfo *)&DAT_180023e60);
            }
            bVar33 = *(byte *)pppppplVar16 < 0x70;
            if ((*(byte *)pppppplVar16 == 0x70) &&
               (bVar33 = *(byte *)((longlong)pppppplVar16 + 1) < 0x74,
               *(byte *)((longlong)pppppplVar16 + 1) == 0x74)) {
              uVar8 = 0;
            }
            else {
              uVar8 = -(uint)bVar33 | 1;
            }
            if (uVar8 != 0) goto LAB_1800125a7;
            Localization::PointUnit();
          }
LAB_18001236b:
          Localization::Unit::operator=(local_3c8,(Unit *)&local_188);
          Localization::Unit::~Unit((Unit *)&local_188);
          goto LAB_18001241e;
        }
      }
      pppppplVar16 = pppppplVar17;
      if ((longlong *****)0xf < ppppplVar3) {
        pppppplVar16 = (longlong ******)*pppppplVar17;
      }
      if ((ppppplVar2 == (longlong *****)0x8) &&
         (iVar7 = memcmp(pppppplVar16,"decimals",8), iVar7 == 0)) {
        pppppplVar17 = pppppplVar26 + 8;
        if ((longlong *****)0xf < pppppplVar26[0xb]) {
          pppppplVar17 = (longlong ******)*pppppplVar17;
        }
        iVar7 = atoi((char *)pppppplVar17);
        ppplVar30 = (longlong ***)(longlong)iVar7;
      }
      else {
        if ((longlong *****)0xf < ppppplVar3) {
          pppppplVar17 = (longlong ******)*pppppplVar17;
        }
        if ((ppppplVar2 != (longlong *****)0xb) ||
           (iVar7 = memcmp(pppppplVar17,"mindecimals",0xb), iVar7 != 0)) {
LAB_1800125c5:
          local_480 = (longlong *******)0x18001ea2c;
                    /* WARNING: Subroutine does not return */
          _CxxThrowException(&local_480,(ThrowInfo *)&DAT_180023e60);
        }
        pppppplVar17 = pppppplVar26 + 8;
        if ((longlong *****)0xf < pppppplVar26[0xb]) {
          pppppplVar17 = (longlong ******)*pppppplVar17;
        }
        iVar7 = atoi((char *)pppppplVar17);
        local_488 = CONCAT11(1,iVar7 == 0);
        uVar27 = local_488;
      }
    }
LAB_18001241e:
    pppppplVar17 = (longlong ******)pppppplVar26[2];
    if (*(char *)((longlong)pppppplVar17 + 0x19) == '\0') {
      cVar6 = *(char *)((longlong)*pppppplVar17 + 0x19);
      pppppplVar26 = pppppplVar17;
      pppppplVar17 = (longlong ******)*pppppplVar17;
      while (cVar6 == '\0') {
        cVar6 = *(char *)((longlong)*pppppplVar17 + 0x19);
        pppppplVar26 = pppppplVar17;
        pppppplVar17 = (longlong ******)*pppppplVar17;
      }
    }
    else {
      cVar6 = *(char *)((longlong)pppppplVar26[1] + 0x19);
      pppppplVar16 = (longlong ******)pppppplVar26[1];
      pppppplVar17 = pppppplVar26;
      while ((pppppplVar26 = pppppplVar16, cVar6 == '\0' &&
             (pppppplVar17 == (longlong ******)pppppplVar26[2]))) {
        cVar6 = *(char *)((longlong)pppppplVar26[1] + 0x19);
        pppppplVar16 = (longlong ******)pppppplVar26[1];
        pppppplVar17 = pppppplVar26;
      }
    }
    cVar6 = *(char *)((longlong)pppppplVar26 + 0x19);
    pppplVar5 = local_440;
  } while( true );
}

```
