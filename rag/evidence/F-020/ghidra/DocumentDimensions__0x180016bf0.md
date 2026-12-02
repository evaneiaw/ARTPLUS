---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x180016bf0
funcao: FUN_180016bf0
nome: FUN_180016bf0
assinatura: "undefined FUN_180016bf0(Unit * param_1, ulonglong param_2, int param_3, longlong param_4, GAObject * param_5)"
confianca: media
papel_inferido: "escritor GADict de 'id:dimension.bounds' usando Localization::Quantity/GetString (inferencia)"
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [18002ed14, 180016b1e]
strings: ["mindecimals:0;", "width", "height", "id:dimension.bounds; ", "] [unit] ", "unit:", "decimals:", "English", "<span variable='", "</span>", "Source"]
---

# DocumentDimensions.dll :: FUN_180016bf0 @ 0x180016bf0

**Rotulo de trabalho:** `FUN_180016bf0(id:dimension.bounds writer)`  
**Assinatura (Ghidra):** `undefined FUN_180016bf0(Unit * param_1, ulonglong param_2, int param_3, longlong param_4, GAObject * param_5)`  
**Confianca:** media

## Xrefs de entrada

- 18002ed14 DATA from <data>
- 180016b1e UNCONDITIONAL_CALL from FUN_180016ab0@180016ab0

## Callees

- 1800039d0  FUN_1800039d0
- 180004380  FUN_180004380
- 180008e40  FUN_180008e40
- 180008fd0  FUN_180008fd0
- 180009010  FUN_180009010
- 180014b40  FUN_180014b40
- 180014fb0  FUN_180014fb0
- 180015cc0  FUN_180015cc0
- 180018428  FUN_180018428
- 180018464  free
- 1800189e0  __security_check_cookie
- 180019490  memmove
- EXTERNAL:00000066  ~Unit
- EXTERNAL:0000006a  MillimeterUnit
- EXTERNAL:0000006c  GetString
- EXTERNAL:0000006d  Quantity
- EXTERNAL:0000006f  ~Quantity
- EXTERNAL:000000ac  GAString
- EXTERNAL:000000b4  ~GADoc
- EXTERNAL:000000b9  GetDoc
- EXTERNAL:000000bb  ~GAString
- EXTERNAL:000000d4  Put
- EXTERNAL:000000d6  ~GBuffer
- EXTERNAL:000000d8  GName
- EXTERNAL:000000dd  GBuffer
- EXTERNAL:00000141  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `mindecimals:0;`
- `width`
- `height`
- `id:dimension.bounds; `
- `] [unit] `
- `unit:`
- `decimals:`
- `English`
- `<span variable="`
- `</span>`
- `Source`

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180016bf0(Unit *param_1,ulonglong param_2,int param_3,longlong param_4,GAObject *param_5)

{
  size_t sVar1;
  longlong lVar2;
  void *pvVar3;
  undefined8 uVar4;
  undefined8 *puVar5;
  undefined8 *******pppppppuVar6;
  longlong *plVar7;
  Unit *pUVar8;
  GBuffer *pGVar9;
  GAObject *pGVar10;
  GName *pGVar11;
  undefined8 ******ppppppuVar12;
  char *******pppppppcVar13;
  ulonglong uVar14;
  double *pdVar15;
  undefined8 *puVar16;
  undefined1 *puVar17;
  void *pvVar18;
  char *pcVar19;
  uint uVar20;
  uint uVar21;
  char *pcVar22;
  undefined1 auStackY_3b8 [32];
  ulonglong in_stack_fffffffffffffc68;
  byte local_378;
  uint local_370 [2];
  ulonglong local_368;
  GADoc local_360 [8];
  GAObject *local_358;
  Quantity local_350 [40];
  undefined8 *******local_328;
  undefined8 uStack_320;
  longlong local_318;
  ulonglong uStack_310;
  undefined8 *******local_308;
  undefined8 ******ppppppuStack_300;
  undefined8 ******local_2f8;
  undefined8 ******ppppppuStack_2f0;
  undefined8 *******local_2e8;
  longlong lStack_2e0;
  longlong local_2d8;
  ulonglong uStack_2d0;
  undefined8 local_2c8;
  undefined8 uStack_2c0;
  undefined8 local_2b8;
  ulonglong local_2b0;
  void *local_2a8;
  undefined8 uStack_2a0;
  undefined8 local_298;
  ulonglong uStack_290;
  undefined8 local_288 [2];
  longlong local_278;
  ulonglong uStack_270;
  undefined8 local_268 [2];
  longlong local_258;
  ulonglong uStack_250;
  longlong local_248 [2];
  longlong local_238;
  ulonglong uStack_230;
  void *local_228;
  undefined8 uStack_220;
  undefined8 local_218;
  ulonglong local_210;
  void *local_208;
  longlong lStack_200;
  longlong local_1f8;
  ulonglong uStack_1f0;
  char *******local_1e8;
  longlong lStack_1e0;
  longlong local_1d8;
  ulonglong uStack_1d0;
  undefined8 local_1c8;
  undefined8 uStack_1c0;
  undefined8 local_1b8;
  ulonglong local_1b0;
  undefined8 local_1a8;
  undefined8 uStack_1a0;
  undefined8 local_198;
  ulonglong local_190;
  void *local_188;
  undefined8 uStack_180;
  undefined8 local_178;
  ulonglong uStack_170;
  undefined8 *******local_168;
  longlong lStack_160;
  size_t local_158;
  ulonglong uStack_150;
  longlong local_148 [2];
  undefined8 local_138;
  ulonglong uStack_130;
  longlong local_128 [2];
  undefined8 local_118;
  ulonglong uStack_110;
  undefined8 local_108 [2];
  undefined8 local_f8;
  ulonglong uStack_f0;
  Quantity local_e8;
  undefined7 uStack_e7;
  undefined8 local_d8;
  ulonglong uStack_d0;
  undefined8 ******local_c8;
  undefined8 ******ppppppuStack_c0;
  undefined8 ******local_b8;
  undefined8 ******ppppppuStack_b0;
  undefined8 ******local_a8;
  undefined8 ******ppppppuStack_a0;
  undefined8 ******local_98;
  undefined8 ******ppppppuStack_90;
  char *local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  ulonglong uStack_70;
  GBuffer local_68 [20];
  char local_54 [4];
  ulonglong local_50;
  
  local_50 = DAT_18002c100 ^ (ulonglong)auStackY_3b8;
  local_358 = param_5;
  local_370[0] = 0;
  local_368 = param_2;
  GAObject::GetDoc(param_5);
  pcVar19 = "";
  if (*(char *)(param_4 + 0x1a8) != '\0') {
    pcVar19 = "mindecimals:0;";
  }
  pcVar22 = local_54 + 1;
  do {
    pcVar22 = pcVar22 + -1;
    uVar14 = param_2 / 10;
    *pcVar22 = (char)param_2 + (char)uVar14 * -10 + '0';
    param_2 = uVar14;
  } while (uVar14 != 0);
  FUN_180014b40(&local_208,pcVar22,local_54 + 1);
  puVar5 = FUN_180015cc0(local_108,param_1);
  if (param_3 == 0) {
    uStack_1a0 = 0;
    local_198 = 5;
    local_190 = 0xf;
    local_1a8 = (void *)(ulonglong)CONCAT14(s_width_18001f20c[4],s_width_18001f20c._0_4_);
    puVar16 = &local_1a8;
    uVar20 = 0xd;
  }
  else {
    uStack_1c0 = 0;
    local_1b8 = 6;
    local_1b0 = 0xf;
    local_1c8 = (void *)(ulonglong)CONCAT24(s_height_18001f214._4_2_,s_height_18001f214._0_4_);
    puVar16 = &local_1c8;
    uVar20 = 0xe;
  }
  local_2a8 = (void *)0x0;
  uStack_2a0 = 0;
  local_298 = 0;
  uStack_290 = 0xf;
  local_370[0] = uVar20;
  local_88 = (char *)FUN_180018428(0x20);
  uVar4 = s_id_dimension_bounds__18001f220._8_8_;
  *(undefined8 *)local_88 = s_id_dimension_bounds__18001f220._0_8_;
  *(undefined8 *)(local_88 + 8) = uVar4;
  *(undefined4 *)(local_88 + 0x10) = s_id_dimension_bounds__18001f220._16_4_;
  local_88[0x14] = s_id_dimension_bounds__18001f220[0x14];
  local_88[0x15] = '\0';
  local_88[0x15] = 'f';
  local_88[0x16] = 'o';
  local_88[0x17] = 'r';
  local_88[0x18] = 'm';
  local_88[0x19] = 'a';
  local_88[0x1a] = 't';
  local_88[0x1b] = ':';
  local_88[0x1c] = '[';
  local_88[0x1d] = '\0';
  uStack_80 = uStack_2a0;
  local_78 = 0x1d;
  uStack_70 = 0x1f;
  local_298 = 0;
  uStack_290 = 0xf;
  local_2a8 = (void *)((ulonglong)local_88 & 0xffffffffffffff00);
  local_370[0] = uVar20 | 0x10;
  FUN_180004380(local_248,(ulonglong)local_378,&local_88,puVar16);
  local_370[0] = uVar20 | 0x30;
  if (uStack_230 - local_238 < 9) {
    in_stack_fffffffffffffc68 = 0;
    plVar7 = FUN_1800039d0(local_248,9,(ulonglong)local_378,"] [unit] ",9);
  }
  else {
    puVar17 = (undefined1 *)local_248;
    if (0xf < uStack_230) {
      puVar17 = (undefined1 *)CONCAT71(local_248[0]._1_7_,(undefined1)local_248[0]);
    }
    puVar17 = puVar17 + local_238;
    local_238 = local_238 + 9;
    memmove(puVar17,"] [unit] ",9);
    puVar17[9] = 0;
    plVar7 = local_248;
  }
  local_2e8 = (undefined8 *******)0x0;
  lStack_2e0 = 0;
  local_2d8 = 0;
  uStack_2d0 = 0;
  local_2e8 = (undefined8 *******)*plVar7;
  lStack_2e0 = plVar7[1];
  lVar2 = plVar7[2];
  uStack_2d0 = plVar7[3];
  plVar7[2] = 0;
  plVar7[3] = 0xf;
  *(undefined1 *)plVar7 = 0;
  local_370[0] = uVar20 | 0x70;
  if (uStack_2d0 - lVar2 < 2) {
    in_stack_fffffffffffffc68 = 0;
    local_2d8 = lVar2;
    pppppppuVar6 = (undefined8 *******)
                   FUN_1800039d0(&local_2e8,2,(ulonglong)local_378,&DAT_18001f1e0,2);
  }
  else {
    local_2d8 = lVar2 + 2;
    pppppppuVar6 = &local_2e8;
    if (0xf < uStack_2d0) {
      pppppppuVar6 = local_2e8;
    }
    *(undefined2 *)((longlong)pppppppuVar6 + lVar2) = 0x203b;
    *(undefined1 *)((longlong)pppppppuVar6 + lVar2 + 2) = 0;
    pppppppuVar6 = &local_2e8;
  }
  local_308 = (undefined8 *******)0x0;
  ppppppuStack_300 = (undefined8 ******)0x0;
  local_2f8 = (undefined8 ******)0x0;
  ppppppuStack_2f0 = (undefined8 ******)0x0;
  local_308 = (undefined8 *******)*pppppppuVar6;
  ppppppuStack_300 = pppppppuVar6[1];
  local_2f8 = pppppppuVar6[2];
  ppppppuStack_2f0 = pppppppuVar6[3];
  pppppppuVar6[2] = (undefined8 ******)0x0;
  pppppppuVar6[3] = (undefined8 ******)0xf;
  *(undefined1 *)pppppppuVar6 = 0;
  local_370[0] = uVar20 | 0xf0;
  if ((ulonglong)((longlong)ppppppuStack_2f0 - (longlong)local_2f8) < 5) {
    in_stack_fffffffffffffc68 = 0;
    pppppppuVar6 = (undefined8 *******)FUN_1800039d0(&local_308,5,(ulonglong)local_378,"unit:",5);
  }
  else {
    pppppppuVar6 = &local_308;
    if ((undefined8 ******)0xf < ppppppuStack_2f0) {
      pppppppuVar6 = local_308;
    }
    pvVar18 = (void *)((longlong)pppppppuVar6 + (longlong)local_2f8);
    local_2f8 = (undefined8 ******)((longlong)local_2f8 + 5);
    memmove(pvVar18,"unit:",5);
    *(undefined1 *)((longlong)pvVar18 + 5) = 0;
    pppppppuVar6 = &local_308;
  }
  local_a8 = *pppppppuVar6;
  ppppppuStack_a0 = pppppppuVar6[1];
  local_98 = pppppppuVar6[2];
  ppppppuStack_90 = pppppppuVar6[3];
  pppppppuVar6[2] = (undefined8 ******)0x0;
  pppppppuVar6[3] = (undefined8 ******)0xf;
  *(undefined1 *)pppppppuVar6 = 0;
  local_370[0] = uVar20 | 0x1f0;
  FUN_180004380(local_268,(ulonglong)local_378,&local_a8,puVar5);
  lVar2 = local_258;
  local_370[0] = uVar20 | 0x3f0;
  if (uStack_250 - local_258 < 2) {
    in_stack_fffffffffffffc68 = 0;
    puVar5 = FUN_1800039d0(local_268,2,(ulonglong)local_378,&DAT_18001f1e0,2);
  }
  else {
    local_258 = local_258 + 2;
    puVar17 = (undefined1 *)local_268;
    if (0xf < uStack_250) {
      puVar17 = (undefined1 *)CONCAT71(local_268[0]._1_7_,(undefined1)local_268[0]);
    }
    *(undefined2 *)(puVar17 + lVar2) = 0x203b;
    puVar17[lVar2 + 2] = 0;
    puVar5 = local_268;
  }
  local_328 = (undefined8 *******)0x0;
  uStack_320 = 0;
  local_318 = 0;
  uStack_310 = 0;
  local_328 = (undefined8 *******)*puVar5;
  uStack_320 = puVar5[1];
  local_318 = puVar5[2];
  uStack_310 = puVar5[3];
  puVar5[2] = 0;
  puVar5[3] = 0xf;
  *(undefined1 *)puVar5 = 0;
  local_370[0] = uVar20 | 0x7f0;
  if (uStack_310 - local_318 < 9) {
    in_stack_fffffffffffffc68 = 0;
    pppppppuVar6 = (undefined8 *******)
                   FUN_1800039d0(&local_328,9,(ulonglong)local_378,"decimals:",9);
  }
  else {
    pppppppuVar6 = &local_328;
    if (0xf < uStack_310) {
      pppppppuVar6 = local_328;
    }
    pvVar18 = (void *)((longlong)pppppppuVar6 + local_318);
    local_318 = local_318 + 9;
    memmove(pvVar18,"decimals:",9);
    *(undefined1 *)((longlong)pvVar18 + 9) = 0;
    pppppppuVar6 = &local_328;
  }
  local_c8 = *pppppppuVar6;
  ppppppuStack_c0 = pppppppuVar6[1];
  local_b8 = pppppppuVar6[2];
  ppppppuStack_b0 = pppppppuVar6[3];
  pppppppuVar6[2] = (undefined8 ******)0x0;
  pppppppuVar6[3] = (undefined8 ******)0xf;
  *(undefined1 *)pppppppuVar6 = 0;
  local_370[0] = uVar20 | 0xff0;
  FUN_180004380(local_288,(ulonglong)local_378,&local_c8,&local_208);
  lVar2 = local_278;
  local_370[0] = uVar20 | 0x1ff0;
  if (uStack_270 - local_278 < 2) {
    in_stack_fffffffffffffc68 = 0;
    puVar5 = FUN_1800039d0(local_288,2,(ulonglong)local_378,&DAT_18001f1e0,2);
  }
  else {
    local_278 = local_278 + 2;
    puVar17 = (undefined1 *)local_288;
    if (0xf < uStack_270) {
      puVar17 = (undefined1 *)CONCAT71(local_288[0]._1_7_,(undefined1)local_288[0]);
    }
    *(undefined2 *)(puVar17 + lVar2) = 0x203b;
    puVar17[lVar2 + 2] = 0;
    puVar5 = local_288;
  }
  local_188 = (void *)0x0;
  uStack_180 = 0;
  local_178 = 0;
  uStack_170 = 0;
  local_188 = (void *)*puVar5;
  uStack_180 = puVar5[1];
  local_178 = puVar5[2];
  uStack_170 = puVar5[3];
  puVar5[2] = 0;
  puVar5[3] = 0xf;
  *(undefined1 *)puVar5 = 0;
  uVar21 = uVar20 | 0x3ff0;
  uVar14 = 0xffffffffffffffff;
  do {
    uVar14 = uVar14 + 1;
  } while (pcVar19[uVar14] != '\0');
  local_370[0] = uVar21;
  plVar7 = FUN_180009010((longlong *)&local_188,pcVar19,uVar14);
  local_168 = (undefined8 *******)*plVar7;
  lStack_160 = plVar7[1];
  sVar1 = plVar7[2];
  uStack_150 = plVar7[3];
  plVar7[2] = 0;
  plVar7[3] = 0xf;
  *(undefined1 *)plVar7 = 0;
  local_158 = sVar1;
  if (0xf < uStack_170) {
    pvVar18 = local_188;
    if ((0xfff < uStack_170 + 1) &&
       (pvVar18 = *(void **)((longlong)local_188 + -8),
       0x1f < (ulonglong)((longlong)local_188 + (-8 - (longlong)pvVar18)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar18);
  }
  local_178 = _DAT_18001e0b0;
  uStack_170 = _UNK_18001e0b8;
  local_188 = (void *)((ulonglong)local_188 & 0xffffffffffffff00);
  if (0xf < uStack_270) {
    pvVar3 = (void *)CONCAT71(local_288[0]._1_7_,(undefined1)local_288[0]);
    pvVar18 = pvVar3;
    if ((0xfff < uStack_270 + 1) &&
       (pvVar18 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar18)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar18);
  }
  local_278 = _DAT_18001e0b0;
  uStack_270 = _UNK_18001e0b8;
  local_288[0]._0_1_ = 0;
  if ((undefined8 ******)0xf < ppppppuStack_b0) {
    ppppppuVar12 = local_c8;
    if ((0xfff < (longlong)ppppppuStack_b0 + 1U) &&
       (ppppppuVar12 = (undefined8 ******)local_c8[-1],
       0x1f < (ulonglong)((longlong)local_c8 + (-8 - (longlong)ppppppuVar12)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(ppppppuVar12);
  }
  if (0xf < uStack_310) {
    pppppppuVar6 = local_328;
    if ((0xfff < uStack_310 + 1) &&
       (pppppppuVar6 = (undefined8 *******)local_328[-1],
       0x1f < (ulonglong)((longlong)local_328 + (-8 - (longlong)pppppppuVar6)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pppppppuVar6);
  }
  local_318 = _DAT_18001e0b0;
  uStack_310 = _UNK_18001e0b8;
  local_328 = (undefined8 *******)((ulonglong)local_328 & 0xffffffffffffff00);
  if (0xf < uStack_250) {
    pvVar3 = (void *)CONCAT71(local_268[0]._1_7_,(undefined1)local_268[0]);
    pvVar18 = pvVar3;
    if ((0xfff < uStack_250 + 1) &&
       (pvVar18 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar18)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar18);
  }
  local_258 = _DAT_18001e0b0;
  uStack_250 = _UNK_18001e0b8;
  local_268[0]._0_1_ = 0;
  if ((undefined8 ******)0xf < ppppppuStack_90) {
    ppppppuVar12 = local_a8;
    if ((0xfff < (longlong)ppppppuStack_90 + 1U) &&
       (ppppppuVar12 = (undefined8 ******)local_a8[-1],
       0x1f < (ulonglong)((longlong)local_a8 + (-8 - (longlong)ppppppuVar12)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(ppppppuVar12);
  }
  if ((undefined8 ******)0xf < ppppppuStack_2f0) {
    pppppppuVar6 = local_308;
    if ((0xfff < (longlong)ppppppuStack_2f0 + 1U) &&
       (pppppppuVar6 = (undefined8 *******)local_308[-1],
       0x1f < (ulonglong)((longlong)local_308 + (-8 - (longlong)pppppppuVar6)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pppppppuVar6);
  }
  local_2f8 = (undefined8 ******)_DAT_18001e0b0;
  ppppppuStack_2f0 = (undefined8 ******)_UNK_18001e0b8;
  local_308 = (undefined8 *******)((ulonglong)local_308 & 0xffffffffffffff00);
  if (0xf < uStack_2d0) {
    pppppppuVar6 = local_2e8;
    if ((0xfff < uStack_2d0 + 1) &&
       (pppppppuVar6 = (undefined8 *******)local_2e8[-1],
       0x1f < (ulonglong)((longlong)local_2e8 + (-8 - (longlong)pppppppuVar6)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pppppppuVar6);
  }
  local_2d8 = _DAT_18001e0b0;
  uStack_2d0 = _UNK_18001e0b8;
  local_2e8 = (undefined8 *******)((ulonglong)local_2e8 & 0xffffffffffffff00);
  if (0xf < uStack_230) {
    pvVar3 = (void *)CONCAT71(local_248[0]._1_7_,(undefined1)local_248[0]);
    pvVar18 = pvVar3;
    if ((0xfff < uStack_230 + 1) &&
       (pvVar18 = *(void **)((longlong)pvVar3 + -8),
       0x1f < (ulonglong)((longlong)pvVar3 + (-8 - (longlong)pvVar18)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar18);
  }
  local_238 = _DAT_18001e0b0;
  uStack_230 = _UNK_18001e0b8;
  local_248[0]._0_1_ = 0;
  if (0xf < uStack_70) {
    pcVar19 = local_88;
    if ((0xfff < uStack_70 + 1) &&
       (pcVar19 = *(char **)(local_88 + -8), (char *)0x1f < local_88 + (-8 - (longlong)pcVar19))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pcVar19);
  }
  if (0xf < uStack_290) {
    pvVar18 = local_2a8;
    if ((0xfff < uStack_290 + 1) &&
       (pvVar18 = *(void **)((longlong)local_2a8 + -8),
       0x1f < (ulonglong)((longlong)local_2a8 + (-8 - (longlong)pvVar18)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar18);
  }
  local_298 = 0;
  uStack_290 = 0xf;
  local_2a8 = (void *)((ulonglong)local_2a8 & 0xffffffffffffff00);
  if ((uVar20 & 2) != 0) {
    uVar21 = uVar20 & 0xfffffffd;
    if (0xf < local_1b0) {
      FUN_180008e40(&local_1c8,local_1c8,local_1b0);
    }
  }
  if (((uVar21 & 1) != 0) && (0xf < local_190)) {
    FUN_180008e40(&local_1a8,local_1a8,local_190);
  }
  if (0xf < uStack_f0) {
    FUN_180008e40(local_108,(void *)CONCAT71(local_108[0]._1_7_,(undefined1)local_108[0]),uStack_f0)
    ;
  }
  local_f8 = _DAT_18001e0b0;
  uStack_f0 = _UNK_18001e0b8;
  local_108[0]._0_1_ = 0;
  if (0xf < uStack_1f0) {
    FUN_180008e40(&local_208,local_208,uStack_1f0);
  }
  pUVar8 = (Unit *)Localization::MillimeterUnit();
  pdVar15 = (double *)(param_4 + 0x60);
  if (param_3 != 0) {
    pdVar15 = (double *)(param_4 + 0x70);
  }
  Localization::Quantity::Quantity(local_350,(*pdVar15 * _DAT_18001e530) / _DAT_18001e540,pUVar8);
  Localization::Unit::~Unit((Unit *)&local_208);
  uStack_220 = 0;
  local_218 = 1;
  local_210 = 0xf;
  local_228 = (void *)0x2e;
  uStack_2c0 = 0;
  local_2b8 = 7;
  local_2b0 = 0xf;
  local_2c8 = (void *)(ulonglong)
                      CONCAT16(s_English_18001e520[6],
                               CONCAT24(s_English_18001e520._4_2_,s_English_18001e520._0_4_));
  puVar5 = (undefined8 *)
           Localization::GetString
                     (&local_e8,(Unit *)local_350,(__uint64)param_1,SUB81(local_368,0),
                      (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>
                       *)(in_stack_fffffffffffffc68 & 0xffffffffffffff00),
                      (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>
                       *)&local_2c8,SUB81(&local_228,0));
  if (0x7fffffffffffffff - sVar1 < 0x10) {
                    /* WARNING: Subroutine does not return */
    FUN_180008fd0();
  }
  pppppppuVar6 = &local_168;
  if (0xf < uStack_150) {
    pppppppuVar6 = local_168;
  }
  FUN_180014fb0(local_128,(ulonglong)local_378,&local_168,"<span variable=\"",0x10,pppppppuVar6,
                sVar1);
  plVar7 = FUN_180009010(local_128,&DAT_18001f240,2);
  local_208 = (void *)*plVar7;
  lStack_200 = plVar7[1];
  local_1f8 = plVar7[2];
  uStack_1f0 = plVar7[3];
  plVar7[2] = 0;
  plVar7[3] = 0xf;
  *(undefined1 *)plVar7 = 0;
  FUN_180004380(local_148,(ulonglong)local_378,&local_208,puVar5);
  plVar7 = FUN_180009010(local_148,"</span>",7);
  local_1e8 = (char *******)*plVar7;
  lStack_1e0 = plVar7[1];
  local_1d8 = plVar7[2];
  uStack_1d0 = plVar7[3];
  plVar7[2] = 0;
  plVar7[3] = 0xf;
  *(undefined1 *)plVar7 = 0;
  if (0xf < uStack_130) {
    FUN_180008e40(local_148,(void *)CONCAT71(local_148[0]._1_7_,(undefined1)local_148[0]),uStack_130
                 );
  }
  local_138 = _DAT_18001e0b0;
  uStack_130 = _UNK_18001e0b8;
  local_148[0]._0_1_ = 0;
  if (0xf < uStack_1f0) {
    pvVar18 = local_208;
    if ((0xfff < uStack_1f0 + 1) &&
       (pvVar18 = *(void **)((longlong)local_208 + -8),
       0x1f < (ulonglong)((longlong)local_208 + (-8 - (longlong)pvVar18)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar18);
  }
  if (0xf < uStack_110) {
    FUN_180008e40(local_128,(void *)CONCAT71(local_128[0]._1_7_,(undefined1)local_128[0]),uStack_110
                 );
  }
  local_118 = _DAT_18001e0b0;
  uStack_110 = _UNK_18001e0b8;
  local_128[0]._0_1_ = 0;
  if (0xf < uStack_d0) {
    FUN_180008e40(&local_e8,(void *)CONCAT71(uStack_e7,local_e8),uStack_d0);
  }
  local_d8 = _DAT_18001e0b0;
  uStack_d0 = _UNK_18001e0b8;
  local_e8 = (Quantity)0x0;
  if (0xf < local_2b0) {
    FUN_180008e40(&local_2c8,local_2c8,local_2b0);
  }
  local_2b8 = 0;
  local_2b0 = 0xf;
  local_2c8 = (void *)((ulonglong)local_2c8 & 0xffffffffffffff00);
  if (0xf < local_210) {
    FUN_180008e40(&local_228,local_228,local_210);
  }
  local_218 = 0;
  local_210 = 0xf;
  local_228 = (void *)((ulonglong)local_228 & 0xffffffffffffff00);
  pppppppcVar13 = (char *******)&local_1e8;
  if (0xf < uStack_1d0) {
    pppppppcVar13 = local_1e8;
  }
  pGVar9 = (GBuffer *)GBuffer::GBuffer(local_68,(char *)pppppppcVar13);
  pGVar10 = (GAObject *)GAString::GAString((GAString *)&local_368,local_360,pGVar9,0);
  pGVar11 = (GName *)GName::GName((GName *)local_370,"Source");
  GADict::Put((GADict *)local_358,pGVar11,pGVar10);
  GAString::~GAString((GAString *)&local_368);
  GBuffer::~GBuffer(local_68);
  if (0xf < uStack_1d0) {
    pppppppcVar13 = local_1e8;
    if ((0xfff < uStack_1d0 + 1) &&
       (pppppppcVar13 = (char *******)local_1e8[-1],
       (char *)0x1f < (char *)((longlong)local_1e8 + (-8 - (longlong)pppppppcVar13)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pppppppcVar13);
  }
  local_1d8 = _DAT_18001e0b0;
  uStack_1d0 = _UNK_18001e0b8;
  local_1e8 = (char *******)((ulonglong)local_1e8 & 0xffffffffffffff00);
  Localization::Quantity::~Quantity(local_350);
  if (0xf < uStack_150) {
    pppppppuVar6 = local_168;
    if ((0xfff < uStack_150 + 1) &&
       (pppppppuVar6 = (undefined8 *******)local_168[-1],
       0x1f < (ulonglong)((longlong)local_168 + (-8 - (longlong)pppppppuVar6)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pppppppuVar6);
  }
  GADoc::~GADoc(local_360);
  return;
}

```
