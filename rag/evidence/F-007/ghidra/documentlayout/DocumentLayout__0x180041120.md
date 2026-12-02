---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x180041120
nome: FUN_180041120
assinatura: "undefined8 * FUN_180041120(MarkReader * param_1, undefined8 * param_2)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Cell"
---

# DocumentLayout :: FUN_180041120 @ 0x180041120

## Xrefs de entrada

- 18009d2a0  DATA  from <data>
- 18005e2a0  DATA  from <data>

## Callees

- 180023e90  FUN_180023e90
- 1800250f0  ~Grid
- 18003fe60  FUN_18003fe60
- 180040d80  FUN_180040d80
- 180041770  FUN_180041770
- 180042ce0  FUN_180042ce0
- 18004bc70  ~StaticGrid
- 180051104  `eh_vector_destructor_iterator'
- 1800511d4  FUN_1800511d4
- 180051210  free
- 1800512b0  __security_check_cookie
- EXTERNAL:00000067  Group
- EXTERNAL:0000006c  GetProperties
- EXTERNAL:0000008a  GetActiveErrors
- EXTERNAL:0000008c  AssociateObjectWithError
- EXTERNAL:0000008e  AddError
- EXTERNAL:0000012f  GetType
- EXTERNAL:00000191  Get
- EXTERNAL:000001a8  IsStream
- EXTERNAL:000001ac  ~GAObject
- EXTERNAL:000001b7  Has
- EXTERNAL:000001b9  ~GADict
- EXTERNAL:000001ba  GetDict
- EXTERNAL:000001da  GName
- EXTERNAL:00000213  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `Private`
- `Count`
- `Bleed`
- `ContinuousPrintingDirection`
- `Stagger`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x000180041655) */
/* WARNING: Removing unreachable block (ram,0x000180041684) */
/* WARNING: Removing unreachable block (ram,0x000180041688) */
/* WARNING: Removing unreachable block (ram,0x0001800416ac) */
/* WARNING: Removing unreachable block (ram,0x0001800416b9) */
/* WARNING: Removing unreachable block (ram,0x0001800416ce) */
/* WARNING: Removing unreachable block (ram,0x0001800416d7) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined8 * FUN_180041120(MarkReader *param_1,undefined8 *param_2)

{
  MarkReader *pMVar1;
  longlong *plVar2;
  int *piVar3;
  int iVar4;
  bool bVar5;
  longlong lVar6;
  Grid *pGVar7;
  bool bVar8;
  Type TVar9;
  Content *this;
  undefined8 uVar10;
  GAObject *this_00;
  undefined8 *puVar11;
  Group *this_01;
  longlong *plVar12;
  GADict *pGVar13;
  undefined1 auStack_208 [40];
  GName local_1e0 [8];
  Grid *local_1d8;
  ulonglong *puStack_1d0;
  undefined4 local_1c8;
  GName local_1c0 [8];
  GADict local_1b8 [8];
  Group *local_1b0;
  MarkReader *local_1a8;
  longlong *local_198;
  longlong *local_190;
  longlong lStack_188;
  undefined8 local_178;
  longlong *plStack_170;
  GName local_168 [8];
  GName local_160 [8];
  GName local_158 [8];
  GName local_150 [8];
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_138;
  undefined8 uStack_130;
  undefined8 local_128;
  undefined8 uStack_120;
  undefined8 local_118;
  undefined8 uStack_110;
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  char *local_a8;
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
  
  local_48[0] = DAT_180083180 ^ (ulonglong)auStack_208;
  bVar5 = false;
  local_1c8 = 0;
  local_178 = 0;
  plStack_170 = (longlong *)0x0;
  pMVar1 = param_1 + 0x28;
  puVar11 = param_2;
  local_1b0 = (Group *)param_2;
  local_1a8 = pMVar1;
  this = (Content *)(**(code **)(**(longlong **)pMVar1 + 0x28))();
  TVar9 = ArtDoc::Content::GetType(this);
  if ((char)TVar9 != '\0') {
    this_01 = (Group *)FUN_1800511d4(0x2d0);
    if (this_01 == (Group *)0x0) {
      this_01 = (Group *)0x0;
    }
    else {
      puVar11 = (undefined8 *)0x4;
      local_1b0 = this_01;
      ArtDoc::Group::Group(this_01,4);
      *(undefined ***)this_01 = ArtDoc::Group::vftable;
      *(undefined ***)(this_01 + 0x20) = ArtDoc::Group::vftable;
    }
    plVar12 = plStack_170;
    *param_2 = this_01;
    if (plStack_170 == (longlong *)0x0) {
      return puVar11;
    }
    LOCK();
    plVar2 = plStack_170 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 != 1) {
      return puVar11;
    }
    local_1b0 = this_01;
    (**(code **)*plStack_170)(plStack_170);
    LOCK();
    piVar3 = (int *)((longlong)plVar12 + 0xc);
    iVar4 = *piVar3;
    *piVar3 = *piVar3 + -1;
    UNLOCK();
    if (iVar4 == 1) {
      (**(code **)(*plVar12 + 8))(plVar12);
      return puVar11;
    }
    return puVar11;
  }
  ArtDoc::MarkReader::GetProperties(param_1);
  GName::GName(local_168,"Private");
  GADict::GetDict(local_1b8,local_1e0);
  uStack_140 = 0;
  local_138 = _DAT_18005d110;
  uStack_130 = _UNK_18005d118;
  local_148 = 0x6c6c6543;
  uStack_120 = 0;
  local_118 = _DAT_18005d120;
  uStack_110 = _UNK_18005d128;
  local_128 = (ulonglong)CONCAT14(s_Count_18005e360[4],s_Count_18005e360._0_4_);
  uStack_100 = 0;
  local_f8 = _DAT_18005d110;
  uStack_f0 = _UNK_18005d118;
  local_108 = 0x70657453;
  uStack_e0 = 0;
  local_d8 = _DAT_18005d110;
  uStack_d0 = _UNK_18005d118;
  local_e8 = 0x6e727554;
  uStack_c0 = 0;
  local_b8 = _DAT_18005d120;
  uStack_b0 = _UNK_18005d128;
  local_c8 = (ulonglong)CONCAT14(s_Bleed_18005e370[4],s_Bleed_18005e370._0_4_);
  local_a8 = (char *)0x0;
  uStack_a0 = 0;
  local_98 = 0;
  uStack_90 = 0;
  local_a8 = (char *)FUN_1800511d4(0x20);
  uVar10 = s_ContinuousPrintingDirection_18005e378._8_8_;
  local_98 = _DAT_18005e9a0;
  uStack_90 = _UNK_18005e9a8;
  *(undefined8 *)local_a8 = s_ContinuousPrintingDirection_18005e378._0_8_;
  *(undefined8 *)(local_a8 + 8) = uVar10;
  *(undefined8 *)(local_a8 + 0x10) = s_ContinuousPrintingDirection_18005e378._16_8_;
  *(undefined2 *)(local_a8 + 0x18) = s_ContinuousPrintingDirection_18005e378._24_2_;
  local_a8[0x1a] = s_ContinuousPrintingDirection_18005e378[0x1a];
  local_a8[0x1b] = '\0';
  uStack_80 = 0;
  local_78 = _DAT_18005e970;
  uStack_70 = _UNK_18005e978;
  local_88 = (ulonglong)
             CONCAT16(s_Stagger_18005e3b0[6],
                      CONCAT24(s_Stagger_18005e3b0._4_2_,s_Stagger_18005e3b0._0_4_));
  local_58 = _DAT_18005e980;
  uStack_50 = _UNK_18005e988;
  local_68 = 0x6e6f697469736f50;
  uStack_60 = 0;
  local_1d8 = (Grid *)&local_148;
  puStack_1d0 = local_48;
  FUN_18003fe60(&local_198,(longlong *)&local_1d8);
  uVar10 = FUN_180042ce0((GADict *)local_1e0,&local_198);
  if (local_198 != (longlong *)0x0) {
    FUN_180023e90(local_198,local_190);
    plVar12 = local_198;
    if ((0xfff < (lStack_188 - (longlong)local_198 & 0xffffffffffffffe0U)) &&
       (plVar12 = (longlong *)local_198[-1],
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)plVar12)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar12);
    local_198 = (longlong *)0x0;
    local_190 = (longlong *)0x0;
    lStack_188 = 0;
  }
  _eh_vector_destructor_iterator_(&local_148,0x20,8,FUN_18000b7f0);
  GName::GName(local_160,"Cell");
  GADict::GetDict((GADict *)local_1e0,local_1c0);
  GName::GName(local_158,"Mask");
  bVar8 = GADict::Has((GADict *)local_1c0,local_158);
  if (bVar8) {
    GName::GName(local_150,"Mask");
    this_00 = (GAObject *)GADict::Get((GADict *)local_1c0,(GName *)&local_1d8);
    bVar5 = true;
    local_1c8 = 2;
    bVar8 = GAObject::IsStream(this_00);
    if (bVar8) {
      bVar8 = true;
      goto LAB_180041519;
    }
  }
  bVar8 = false;
LAB_180041519:
  if (bVar5) {
    GAObject::~GAObject((GAObject *)&local_1d8);
  }
  GADict::~GADict((GADict *)local_1c0);
  pGVar13 = (GADict *)local_1e0;
  if (bVar8) {
    puVar11 = FUN_180041770(&local_1d8,pGVar13,*(longlong **)pMVar1,(char)uVar10);
    pGVar7 = local_1d8;
    uVar10 = *puVar11;
    *puVar11 = 0;
    *param_2 = uVar10;
    if (local_1d8 != (Grid *)0x0) {
      DocumentLayout::StaticGrid::~StaticGrid((StaticGrid *)local_1d8);
      pGVar13 = (GADict *)0x740;
      free(pGVar7);
    }
    GADict::~GADict((GADict *)local_1e0);
    GADict::~GADict(local_1b8);
  }
  else {
    puVar11 = FUN_180040d80(&local_1d8,pGVar13,*(longlong **)pMVar1,(char)uVar10);
    pGVar7 = local_1d8;
    uVar10 = *puVar11;
    *puVar11 = 0;
    *param_2 = uVar10;
    if (local_1d8 != (Grid *)0x0) {
      DocumentLayout::Grid::~Grid(local_1d8);
      pGVar13 = (GADict *)0x7e0;
      free(pGVar7);
    }
    GADict::~GADict((GADict *)local_1e0);
    GADict::~GADict(local_1b8);
  }
  return (undefined8 *)pGVar13;
}

```
