---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x180044130
nome: FUN_180044130
assinatura: "undefined1 FUN_180044130(GADict * param_1, longlong param_2, longlong * param_3)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Cell"
---

# DocumentLayout :: FUN_180044130 @ 0x180044130

## Xrefs de entrada

- 18009d36c  DATA  from <data>
- 180040e0e  UNCONDITIONAL_CALL  from FUN_180040d80 @ 180040d80

## Callees

- 180023e90  FUN_180023e90
- 18003fe60  FUN_18003fe60
- 180042ce0  FUN_180042ce0
- 180044ca0  FUN_180044ca0
- 180051104  `eh_vector_destructor_iterator'
- 180051210  free
- 1800512b0  __security_check_cookie
- 1800523f0  _CxxThrowException
- EXTERNAL:00000191  Get
- EXTERNAL:00000193  GetArray
- EXTERNAL:00000199  ~GAArray
- EXTERNAL:000001a5  GetNumber
- EXTERNAL:000001a7  GetLength
- EXTERNAL:000001aa  IsArray
- EXTERNAL:000001ac  ~GAObject
- EXTERNAL:000001ad  ~GANumber
- EXTERNAL:000001ae  Get
- EXTERNAL:000001b7  Has
- EXTERNAL:000001b9  ~GADict
- EXTERNAL:000001ba  GetDict
- EXTERNAL:000001bc  GetNumber
- EXTERNAL:000001da  GName
- EXTERNAL:00000213  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `Bounds`
- `Rotate`
- `Angle`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 FUN_180044130(GADict *param_1,longlong param_2,longlong *param_3)

{
  double dVar1;
  bool bVar2;
  bool bVar3;
  bool bVar4;
  char cVar5;
  long lVar6;
  undefined8 uVar7;
  GANumber *pGVar8;
  ulonglong uVar9;
  longlong *_Memory;
  undefined1 uVar10;
  undefined1 auStack_168 [32];
  GName local_148 [16];
  undefined4 local_138 [2];
  GName local_130 [8];
  double local_128;
  char *local_120;
  char *local_118;
  ulonglong *puStack_110;
  GName local_108 [8];
  longlong *local_100;
  longlong *local_f8;
  longlong lStack_f0;
  GName local_e8 [8];
  GName local_e0 [8];
  GName local_d8 [16];
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined8 local_58;
  undefined8 uStack_50;
  ulonglong local_48 [4];
  
  local_48[0] = DAT_180083180 ^ (ulonglong)auStack_168;
  bVar2 = false;
  bVar4 = false;
  local_138[0] = 0;
  GName::GName(local_e8,"Cell");
  GADict::GetDict(param_1,local_148);
  uStack_c0 = 0;
  local_b8 = _DAT_18005d130;
  uStack_b0 = _UNK_18005d138;
  local_c8 = (ulonglong)CONCAT24(s_Bounds_18005e2c8._4_2_,s_Bounds_18005e2c8._0_4_);
  uStack_a0 = 0;
  local_98 = _DAT_18005d130;
  uStack_90 = _UNK_18005d138;
  local_a8 = (ulonglong)CONCAT24(s_Rotate_18005e2d0._4_2_,s_Rotate_18005e2d0._0_4_);
  uStack_80 = 0;
  local_78 = _DAT_18005d120;
  uStack_70 = _UNK_18005d128;
  local_88 = (ulonglong)CONCAT14(s_Angle_18005e54c[4],s_Angle_18005e54c._0_4_);
  uStack_60 = 0;
  local_58 = _DAT_18005d110;
  uStack_50 = _UNK_18005d118;
  local_68 = 0x6b73614d;
  local_118 = (char *)&local_c8;
  puStack_110 = local_48;
  FUN_18003fe60(&local_100,(longlong *)&local_118);
  uVar7 = FUN_180042ce0((GADict *)local_148,&local_100);
  if (local_100 != (longlong *)0x0) {
    FUN_180023e90(local_100,local_f8);
    _Memory = local_100;
    if ((0xfff < (lStack_f0 - (longlong)local_100 & 0xffffffffffffffe0U)) &&
       (_Memory = (longlong *)local_100[-1],
       0x1f < (ulonglong)((longlong)local_100 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
    local_100 = (longlong *)0x0;
    local_f8 = (longlong *)0x0;
    lStack_f0 = 0;
  }
  _eh_vector_destructor_iterator_(&local_c8,0x20,4,FUN_18000b7f0);
  GName::GName(local_e0,"Rotate");
  bVar3 = GADict::Has((GADict *)local_148,local_e0);
  if (bVar3) {
    GName::GName(local_d8,"Rotate");
    pGVar8 = (GANumber *)GADict::GetNumber((GADict *)local_148,(GName *)&local_118);
    bVar2 = true;
    bVar4 = false;
    local_138[0] = 1;
    dVar1 = GANumber::Get(pGVar8);
    dVar1 = (double)CONCAT44((uint)((ulonglong)dVar1 >> 0x20) ^ DAT_18005a9b0._4_4_,
                             SUB84(dVar1,0) ^ (uint)DAT_18005a9b0) * _DAT_18005e960;
  }
  else {
    GName::GName(local_130,"Angle");
    bVar3 = GADict::Has((GADict *)local_148,local_130);
    if (bVar3) {
      GName::GName((GName *)&local_128,"Angle");
      pGVar8 = (GANumber *)GADict::GetNumber((GADict *)local_148,(GName *)&local_120);
      bVar2 = false;
      bVar4 = true;
      local_138[0] = 2;
      dVar1 = GANumber::Get(pGVar8);
    }
    else {
      dVar1 = 0.0;
    }
  }
  param_3[5] = (longlong)dVar1;
  if (bVar4) {
    GANumber::~GANumber((GANumber *)&local_120);
  }
  if (bVar2) {
    GANumber::~GANumber((GANumber *)&local_118);
  }
  GName::GName((GName *)&local_118,"Bounds");
  GADict::Get((GADict *)local_148,local_108);
  bVar4 = GAObject::IsArray((GAObject *)local_108);
  if (bVar4) {
    GName::GName((GName *)&local_120,"Bounds");
    GADict::GetArray((GADict *)local_148,(GName *)local_138);
    if (((char)uVar7 != '\0') ||
       (lVar6 = GAArray::GetLength((GAArray *)local_138), bVar4 = false, lVar6 != 2)) {
      bVar4 = true;
    }
    pGVar8 = (GANumber *)GAArray::GetNumber((GAArray *)local_138,(long)local_130);
    local_128 = GANumber::Get(pGVar8);
    local_128 = local_128 * DAT_18005a958;
    *(double *)(param_2 + 0x20) = local_128;
    GANumber::~GANumber((GANumber *)local_130);
    pGVar8 = (GANumber *)GAArray::GetNumber((GAArray *)local_138,(long)local_130);
    local_128 = GANumber::Get(pGVar8);
    local_128 = local_128 * DAT_18005a958;
    *(double *)(param_2 + 0x28) = local_128;
    GANumber::~GANumber((GANumber *)local_130);
    dVar1 = *(double *)(param_2 + 0x20);
    if (0.0 <= dVar1) {
      if (dVar1 <= 0.0) {
        if (dVar1 == 0.0) {
          cVar5 = '\0';
        }
        else {
          cVar5 = -0x80;
        }
      }
      else {
        cVar5 = -1;
      }
      if ((cVar5 < '\0') && (dVar1 = *(double *)(param_2 + 0x28), 0.0 <= dVar1)) {
        if (dVar1 <= 0.0) {
          if (dVar1 == 0.0) {
            cVar5 = '\0';
          }
          else {
            cVar5 = -0x80;
          }
        }
        else {
          cVar5 = -1;
        }
        if (cVar5 < '\0') {
          GAArray::~GAArray((GAArray *)local_138);
          uVar9 = FUN_180044ca0((GADict *)local_148,param_3);
          if (((char)uVar9 != '\0') || (uVar10 = 0, bVar4)) {
            uVar10 = 1;
          }
          GAObject::~GAObject((GAObject *)local_108);
          GADict::~GADict((GADict *)local_148);
          return uVar10;
        }
      }
    }
    local_118 = "Bounds";
                    /* WARNING: Subroutine does not return */
    _CxxThrowException(&local_118,(ThrowInfo *)&DAT_1800724f0);
  }
  local_120 = "Bounds";
                    /* WARNING: Subroutine does not return */
  _CxxThrowException((GName *)&local_120,(ThrowInfo *)&DAT_1800724f0);
}

```
