---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x180012620
funcao: FUN_180012620
nome: FUN_180012620
assinatura: "ulonglong FUN_180012620(GADict * param_1, longlong param_2)"
confianca: media
papel_inferido: "validador de ArrowHead a partir de GADict; strings 'Unsupported Arrowhead Style/Size' (inferencia)"
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [18002eb04, 180010e7e]
strings: ["Style", "Curved", "Small", "Empty", "Filled", "Unsupported Arrowhead Size", "Unsupported Arrowhead Style"]
---

# DocumentDimensions.dll :: FUN_180012620 @ 0x180012620

**Rotulo de trabalho:** `FUN_180012620(arrowhead validator)`  
**Assinatura (Ghidra):** `ulonglong FUN_180012620(GADict * param_1, longlong param_2)`  
**Confianca:** media

## Xrefs de entrada

- 18002eb04 DATA from <data>
- 180010e7e UNCONDITIONAL_CALL from FUN_1800103d0@1800103d0

## Callees

- 180004220  FUN_180004220
- 1800116b0  FUN_1800116b0
- 180018358  `eh_vector_destructor_iterator'
- 180018428  FUN_180018428
- 180018464  free
- 1800189e0  __security_check_cookie
- 180019478  _CxxThrowException
- EXTERNAL:000000c3  ~GAName
- EXTERNAL:000000c4  operator==
- EXTERNAL:000000cd  GetName
- EXTERNAL:000000cf  GetBool
- EXTERNAL:000000d0  ~GABool
- EXTERNAL:000000d1  Get
- EXTERNAL:000000d8  GName
- EXTERNAL:00000141  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `Style`
- `Curved`
- `Small`
- `Empty`
- `Filled`
- `Unsupported Arrowhead Size`
- `Unsupported Arrowhead Style`

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

ulonglong FUN_180012620(GADict *param_1,longlong param_2)

{
  void *pvVar1;
  longlong *plVar2;
  bool bVar3;
  uint uVar4;
  ulonglong uVar5;
  void *_Memory;
  longlong *plVar6;
  ulonglong *puVar7;
  undefined1 auStack_128 [32];
  GName local_108 [8];
  GName local_100 [8];
  GName local_f8 [8];
  longlong *local_f0;
  longlong *plStack_e8;
  longlong *local_e0;
  GName local_d8 [8];
  char *local_d0;
  longlong **local_c8;
  char *local_c0;
  char *local_b8;
  longlong *local_b0;
  longlong *local_a8;
  longlong **local_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 local_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 local_60;
  undefined8 local_58;
  undefined8 uStack_50;
  undefined8 local_48;
  undefined8 local_40;
  ulonglong local_38 [2];
  
  local_38[0] = DAT_18002c100 ^ (ulonglong)auStack_128;
  uStack_90 = 0;
  local_88 = 5;
  local_80 = 0xf;
  local_98 = (ulonglong)CONCAT14(s_Style_18001ea4c[4],s_Style_18001ea4c._0_4_);
  uStack_70 = 0;
  local_68 = 4;
  local_60 = 0xf;
  local_78 = 0x657a6953;
  uStack_50 = 0;
  local_48 = 6;
  local_40 = 0xf;
  local_58 = (ulonglong)CONCAT24(s_Curved_18001ea80._4_2_,s_Curved_18001ea80._0_4_);
  local_f0 = (longlong *)0x0;
  plStack_e8 = (longlong *)0x0;
  local_e0 = (longlong *)0x0;
  local_f0 = (longlong *)FUN_180018428(0x60);
  local_e0 = local_f0 + 0xc;
  local_c8 = &local_f0;
  puVar7 = &local_98;
  local_a0 = &local_f0;
  plStack_e8 = local_f0;
  local_b0 = local_f0;
  local_a8 = local_f0;
  do {
    plVar6 = local_a8;
    FUN_180004220(local_a8,puVar7);
    local_a8 = plVar6 + 4;
    puVar7 = puVar7 + 4;
  } while (puVar7 != local_38);
  plStack_e8 = local_a8;
  uVar5 = FUN_1800116b0(param_1,&local_f0);
  plVar2 = plStack_e8;
  plVar6 = local_f0;
  if (local_f0 != (longlong *)0x0) {
    for (; plVar6 != plVar2; plVar6 = plVar6 + 4) {
      if (0xf < (ulonglong)plVar6[3]) {
        pvVar1 = (void *)*plVar6;
        _Memory = pvVar1;
        if ((0xfff < plVar6[3] + 1U) &&
           (_Memory = *(void **)((longlong)pvVar1 + -8),
           0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)_Memory)))) goto LAB_1800127f0;
        free(_Memory);
      }
      plVar6[2] = 0;
      plVar6[3] = 0xf;
      *(undefined1 *)plVar6 = 0;
    }
    plVar6 = local_f0;
    if ((0xfff < ((longlong)local_e0 - (longlong)local_f0 & 0xffffffffffffffe0U)) &&
       (plVar6 = (longlong *)local_f0[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_f0 + (-8 - (longlong)plVar6)))) {
LAB_1800127f0:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar6);
    local_f0 = (longlong *)0x0;
    plStack_e8 = (longlong *)0x0;
    local_e0 = (longlong *)0x0;
  }
  _eh_vector_destructor_iterator_(&local_98,0x20,3,FUN_1800051d0);
  GName::GName(local_d8,"Style");
  GADict::GetName(param_1,local_f8);
  GName::GName((GName *)&local_d0,"Size");
  GADict::GetName(param_1,local_100);
  GName::GName(local_d8,"Curved");
  GADict::GetBool(param_1,local_108);
  bVar3 = GAName::operator==((GAName *)local_f8,"Open");
  if (bVar3) {
    bVar3 = GAName::operator==((GAName *)local_100,"Big");
    if (bVar3) {
      bVar3 = GABool::Get((GABool *)local_108);
      uVar4 = (bVar3 ^ 1) + 2;
    }
    else {
      bVar3 = GAName::operator==((GAName *)local_100,"Small");
      if (!bVar3) {
        local_d0 = "Unsupported Arrowhead Size";
                    /* WARNING: Subroutine does not return */
        _CxxThrowException(&local_d0,(ThrowInfo *)&DAT_180023e60);
      }
      bVar3 = GABool::Get((GABool *)local_108);
      uVar4 = bVar3 ^ 1;
    }
  }
  else {
    bVar3 = GAName::operator==((GAName *)local_f8,"Empty");
    if (bVar3) {
      bVar3 = GAName::operator==((GAName *)local_100,"Big");
      if (bVar3) {
        bVar3 = GABool::Get((GABool *)local_108);
        uVar4 = (bVar3 ^ 1) + 6;
      }
      else {
        bVar3 = GAName::operator==((GAName *)local_100,"Small");
        if (!bVar3) {
          local_c0 = "Unsupported Arrowhead Size";
                    /* WARNING: Subroutine does not return */
          _CxxThrowException(&local_c0,(ThrowInfo *)&DAT_180023e60);
        }
        bVar3 = GABool::Get((GABool *)local_108);
        uVar4 = (bVar3 ^ 1) + 4;
      }
    }
    else {
      bVar3 = GAName::operator==((GAName *)local_f8,"Filled");
      if (!bVar3) {
        local_c8 = (longlong **)0x18001ec40;
                    /* WARNING: Subroutine does not return */
        _CxxThrowException(&local_c8,(ThrowInfo *)&DAT_180023e60);
      }
      bVar3 = GAName::operator==((GAName *)local_100,"Big");
      if (bVar3) {
        bVar3 = GABool::Get((GABool *)local_108);
        uVar4 = (bVar3 ^ 1) + 10;
      }
      else {
        bVar3 = GAName::operator==((GAName *)local_100,"Small");
        if (!bVar3) {
          local_b8 = "Unsupported Arrowhead Size";
                    /* WARNING: Subroutine does not return */
          _CxxThrowException(&local_b8,(ThrowInfo *)&DAT_180023e60);
        }
        bVar3 = GABool::Get((GABool *)local_108);
        uVar4 = (bVar3 ^ 1) + 8;
      }
    }
  }
  *(uint *)(param_2 + 200) = uVar4;
  GABool::~GABool((GABool *)local_108);
  GAName::~GAName((GAName *)local_100);
  GAName::~GAName((GAName *)local_f8);
  return uVar5 & 0xff;
}

```
