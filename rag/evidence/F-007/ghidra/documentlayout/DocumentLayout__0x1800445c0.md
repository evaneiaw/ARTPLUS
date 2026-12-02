---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x1800445c0
nome: FUN_1800445c0
assinatura: "undefined8 FUN_1800445c0(GADict * param_1, longlong param_2, undefined8 * param_3, longlong * param_4)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Cell"
---

# DocumentLayout :: FUN_1800445c0 @ 0x1800445c0

## Xrefs de entrada

- 18009d378  DATA  from <data>
- 1800417d9  UNCONDITIONAL_CALL  from FUN_180041770 @ 180041770

## Callees

- 180021b60  FUN_180021b60
- 180023e90  FUN_180023e90
- 18003fe60  FUN_18003fe60
- 180041be0  FUN_180041be0
- 180042ce0  FUN_180042ce0
- 180051104  `eh_vector_destructor_iterator'
- 180051210  free
- 1800512b0  __security_check_cookie
- 1800523f0  _CxxThrowException
- EXTERNAL:00000191  Get
- EXTERNAL:00000193  GetArray
- EXTERNAL:00000194  GetStream
- EXTERNAL:00000199  ~GAArray
- EXTERNAL:0000019c  ~GAStream
- EXTERNAL:000001a5  GetNumber
- EXTERNAL:000001a7  GetLength
- EXTERNAL:000001a8  IsStream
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

undefined8 FUN_1800445c0(GADict *param_1,longlong param_2,undefined8 *param_3,longlong *param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  double dVar4;
  longlong lVar5;
  bool bVar6;
  char cVar7;
  long lVar8;
  undefined8 uVar9;
  GANumber *pGVar10;
  GAObject *this;
  undefined8 uVar11;
  undefined8 *puVar12;
  longlong *plVar13;
  uint uVar14;
  undefined1 auStack_178 [32];
  GName local_158 [8];
  char *local_150;
  double local_148;
  uint local_140 [4];
  longlong *local_130;
  longlong *local_128;
  longlong lStack_120;
  char *local_118;
  ulonglong *puStack_110;
  GName local_108 [8];
  GName local_100 [8];
  GName local_f8 [8];
  GName local_f0 [8];
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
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
  ulonglong local_68 [5];
  
  local_68[0] = DAT_180083180 ^ (ulonglong)auStack_178;
  uVar14 = 0;
  local_140[0] = 0;
  GName::GName(local_100,"Cell");
  GADict::GetDict(param_1,local_158);
  uStack_e0 = 0;
  local_d8 = _DAT_18005d130;
  uStack_d0 = _UNK_18005d138;
  local_e8 = (ulonglong)CONCAT24(s_Bounds_18005e2c8._4_2_,s_Bounds_18005e2c8._0_4_);
  uStack_c0 = 0;
  local_b8 = _DAT_18005d130;
  uStack_b0 = _UNK_18005d138;
  local_c8 = (ulonglong)CONCAT24(s_Rotate_18005e2d0._4_2_,s_Rotate_18005e2d0._0_4_);
  uStack_a0 = 0;
  local_98 = _DAT_18005d120;
  uStack_90 = _UNK_18005d128;
  local_a8 = (ulonglong)CONCAT14(s_Angle_18005e54c[4],s_Angle_18005e54c._0_4_);
  uStack_80 = 0;
  local_78 = _DAT_18005d110;
  uStack_70 = _UNK_18005d118;
  local_88 = 0x6b73614d;
  local_118 = (char *)&local_e8;
  puStack_110 = local_68;
  FUN_18003fe60(&local_130,(longlong *)&local_118);
  uVar9 = FUN_180042ce0((GADict *)local_158,&local_130);
  if (local_130 != (longlong *)0x0) {
    FUN_180023e90(local_130,local_128);
    plVar13 = local_130;
    if ((0xfff < (lStack_120 - (longlong)local_130 & 0xffffffffffffffe0U)) &&
       (plVar13 = (longlong *)local_130[-1],
       0x1f < (ulonglong)((longlong)local_130 + (-8 - (longlong)plVar13)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar13);
    local_130 = (longlong *)0x0;
    local_128 = (longlong *)0x0;
    lStack_120 = 0;
  }
  _eh_vector_destructor_iterator_(&local_e8,0x20,4,FUN_18000b7f0);
  GName::GName(local_f8,"Rotate");
  bVar6 = GADict::Has((GADict *)local_158,local_f8);
  if (bVar6) {
    GName::GName(local_f0,"Rotate");
    pGVar10 = (GANumber *)GADict::GetNumber((GADict *)local_158,(GName *)&local_118);
    uVar14 = 1;
    local_140[0] = 1;
    dVar4 = GANumber::Get(pGVar10);
    dVar4 = (double)CONCAT44((uint)((ulonglong)dVar4 >> 0x20) ^ DAT_18005a9b0._4_4_,
                             SUB84(dVar4,0) ^ (uint)DAT_18005a9b0) * _DAT_18005e960;
  }
  else {
    GName::GName((GName *)&local_130,"Angle");
    bVar6 = GADict::Has((GADict *)local_158,(GName *)&local_130);
    if (bVar6) {
      GName::GName((GName *)&local_148,"Angle");
      pGVar10 = (GANumber *)GADict::GetNumber((GADict *)local_158,(GName *)&local_150);
      uVar14 = 2;
      local_140[0] = 2;
      dVar4 = GANumber::Get(pGVar10);
    }
    else {
      dVar4 = 0.0;
    }
  }
  param_3[2] = dVar4;
  if ((uVar14 & 2) != 0) {
    uVar14 = uVar14 & 0xfffffffd;
    GANumber::~GANumber((GANumber *)&local_150);
  }
  if ((uVar14 & 1) != 0) {
    uVar14 = uVar14 & 0xfffffffe;
    GANumber::~GANumber((GANumber *)&local_118);
  }
  GName::GName((GName *)&local_118,"Bounds");
  GADict::Get((GADict *)local_158,local_108);
  bVar6 = GAObject::IsArray((GAObject *)local_108);
  if (!bVar6) {
    local_150 = "Bounds";
                    /* WARNING: Subroutine does not return */
    _CxxThrowException((GName *)&local_150,(ThrowInfo *)&DAT_1800724f0);
  }
  GName::GName((GName *)&local_150,"Bounds");
  GADict::GetArray((GADict *)local_158,(GName *)local_140);
  if (((char)uVar9 == '\0') && (lVar8 = GAArray::GetLength((GAArray *)local_140), lVar8 == 2)) {
    uVar9 = 0;
  }
  else {
    uVar9 = 1;
  }
  pGVar10 = (GANumber *)GAArray::GetNumber((GAArray *)local_140,(long)&local_130);
  local_148 = GANumber::Get(pGVar10);
  local_148 = local_148 * DAT_18005a958;
  *(double *)(param_2 + 0x20) = local_148;
  GANumber::~GANumber((GANumber *)&local_130);
  pGVar10 = (GANumber *)GAArray::GetNumber((GAArray *)local_140,(long)&local_130);
  local_148 = GANumber::Get(pGVar10);
  local_148 = local_148 * DAT_18005a958;
  *(double *)(param_2 + 0x28) = local_148;
  GANumber::~GANumber((GANumber *)&local_130);
  dVar4 = *(double *)(param_2 + 0x20);
  if (dVar4 < 0.0) {
LAB_180044b2f:
    local_118 = "Bounds";
                    /* WARNING: Subroutine does not return */
    _CxxThrowException(&local_118,(ThrowInfo *)&DAT_1800724f0);
  }
  if (dVar4 <= 0.0) {
    if (dVar4 == 0.0) {
      cVar7 = '\0';
    }
    else {
      cVar7 = -0x80;
    }
  }
  else {
    cVar7 = -1;
  }
  if ((-1 < cVar7) || (dVar4 = *(double *)(param_2 + 0x28), dVar4 < 0.0)) goto LAB_180044b2f;
  if (dVar4 <= 0.0) {
    if (dVar4 == 0.0) {
      cVar7 = '\0';
    }
    else {
      cVar7 = -0x80;
    }
  }
  else {
    cVar7 = -1;
  }
  if (-1 < cVar7) goto LAB_180044b2f;
  GAArray::~GAArray((GAArray *)local_140);
  GName::GName((GName *)&local_150,"Mask");
  bVar6 = GADict::Has((GADict *)local_158,(GName *)&local_150);
  if (bVar6) {
    GName::GName((GName *)&local_148,"Mask");
    this = (GAObject *)GADict::Get((GADict *)local_158,(GName *)&local_130);
    uVar14 = uVar14 | 4;
    local_140[0] = uVar14;
    bVar6 = GAObject::IsStream(this);
    if (bVar6) {
      bVar6 = false;
      goto LAB_180044a51;
    }
  }
  bVar6 = true;
LAB_180044a51:
  if ((uVar14 & 4) != 0) {
    GAObject::~GAObject((GAObject *)&local_130);
  }
  if (bVar6) {
    local_150 = "Mask";
                    /* WARNING: Subroutine does not return */
    _CxxThrowException((GName *)&local_150,(ThrowInfo *)&DAT_1800724f0);
  }
  GName::GName((GName *)&local_150,"Mask");
  uVar11 = GADict::GetStream((GADict *)local_158,(GName *)&local_148);
  puVar12 = FUN_180041be0(&local_130,uVar11,param_4);
  FUN_180021b60(param_3,puVar12);
  plVar13 = local_128;
  if (local_128 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_128 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_128)(local_128);
      LOCK();
      piVar2 = (int *)((longlong)plVar13 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar13 + 8))(plVar13);
      }
    }
  }
  GAStream::~GAStream((GAStream *)&local_148);
  GAObject::~GAObject((GAObject *)local_108);
  GADict::~GADict((GADict *)local_158);
  return uVar9;
}

```
