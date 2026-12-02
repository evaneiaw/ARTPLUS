---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x180040d80
nome: FUN_180040d80
assinatura: "undefined8 * FUN_180040d80(undefined8 * param_1, GADict * param_2, longlong * param_3, char param_4)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Horizontal"
---

# DocumentLayout :: FUN_180040d80 @ 0x180040d80

## Xrefs de entrada

- 18009d294  DATA  from <data>
- 18004154d  UNCONDITIONAL_CALL  from FUN_180041120 @ 180041120

## Callees

- 180021be0  CalculateGridBoundingBox
- 1800237c0  FUN_1800237c0
- 180024ce0  Grid
- 180026c90  SetDeprecatedWebDirection
- 180026ce0  SetGridBox
- 180026d60  SetHasLayoutSettingConflict
- 1800345e0  GetLayoutProperties
- 18003ef40  FUN_18003ef40
- 180043c90  FUN_180043c90
- 180044130  FUN_180044130
- 180044b70  FUN_180044b70
- 1800453c0  FUN_1800453c0
- 180045ad0  FUN_180045ad0
- 180045f90  FUN_180045f90
- 1800460e0  FUN_1800460e0
- 1800511d4  FUN_1800511d4
- 1800523f0  _CxxThrowException
- EXTERNAL:0000000d  SetHasNewFeatures
- EXTERNAL:0000008d  GetPage
- EXTERNAL:00000140  GetProperties
- EXTERNAL:00000198  operator==
- EXTERNAL:000001b0  ~GAName
- EXTERNAL:000001b7  Has
- EXTERNAL:000001bb  GetName
- EXTERNAL:000001da  GName

## Strings referenciadas no corpo

- `ContinuousPrintingDirection`
- `Horizontal`
- `Vertical`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

undefined8 * FUN_180040d80(undefined8 *param_1,GADict *param_2,longlong *param_3,char param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  char cVar6;
  bool bVar7;
  bool bVar8;
  ulonglong uVar9;
  GAName *this;
  Grid *this_00;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRVar10;
  PageContent *this_01;
  Properties *pPVar11;
  undefined8 local_1b8;
  undefined4 local_1b0;
  GName local_1a8 [8];
  Grid *local_1a0;
  GName local_198 [8];
  int local_190 [4];
  char local_180;
  char local_178;
  GridProperties local_168 [16];
  undefined8 local_158;
  undefined8 uStack_150;
  undefined8 local_148;
  undefined8 uStack_140;
  undefined8 local_130;
  undefined8 local_118;
  undefined4 local_110;
  undefined1 local_100;
  longlong local_f8 [4];
  undefined1 local_d8;
  undefined8 local_c8;
  longlong *plStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined1 local_98;
  undefined8 local_90;
  longlong *local_88;
  undefined8 local_78;
  longlong local_70 [7];
  char local_38;
  char local_30;
  
  this_00 = (Grid *)0x0;
  local_1b0 = 0;
  local_158 = 0;
  uStack_150 = 0;
  local_148 = 0;
  uStack_140 = 0;
  local_130 = 0;
  local_118 = 0;
  local_110 = 0;
  local_100 = 0;
  local_f8[0]._0_4_ = 0;
  local_d8 = 0;
  local_c8 = 0;
  plStack_c0 = (longlong *)0x0;
  local_b8 = 0;
  uStack_b0 = 0;
  local_a8 = 0;
  uStack_a0 = 0;
  local_98 = 1;
  local_90 = 0;
  local_88 = (longlong *)0x0;
  cVar6 = FUN_180044130(param_2,(longlong)local_168,local_f8);
  if ((cVar6 != '\0') || (bVar8 = false, param_4 != '\0')) {
    bVar8 = true;
  }
  bVar7 = FUN_180044b70(param_2,(__int64 *)local_168);
  if ((bVar7) || (bVar7 = false, bVar8)) {
    bVar7 = true;
  }
  bVar8 = FUN_180045f90(param_2,(longlong)local_168);
  if ((bVar8) || (bVar8 = false, bVar7)) {
    bVar8 = true;
  }
  uVar9 = FUN_1800460e0(param_2,(longlong)local_168);
  if (((char)uVar9 != '\0') || (bVar7 = false, bVar8)) {
    bVar7 = true;
  }
  cVar6 = FUN_180043c90(param_2,(longlong)local_168);
  if ((cVar6 != '\0') || (bVar8 = false, bVar7)) {
    bVar8 = true;
  }
  local_1b8._0_5_ = (uint5)(uint)local_1b8;
  GName::GName(local_1a8,"ContinuousPrintingDirection");
  bVar7 = GADict::Has(param_2,local_1a8);
  if (bVar7) {
    GName::GName(local_1a8,"ContinuousPrintingDirection");
    this = (GAName *)GADict::GetName(param_2,local_198);
    bVar7 = GAName::operator==(this,"None");
    if (bVar7) {
      local_1b8._0_5_ = (uint5)(uint)local_1b8;
    }
    else {
      bVar7 = GAName::operator==(this,"Horizontal");
      if (bVar7) {
        local_1b8 = local_1b8 & 0xffffffff00000000;
      }
      else {
        bVar7 = GAName::operator==(this,"Vertical");
        if (!bVar7) {
          local_1a0 = (Grid *)0x18005e378;
                    /* WARNING: Subroutine does not return */
          _CxxThrowException(&local_1a0,(ThrowInfo *)&DAT_1800724f0);
        }
        local_1b8 = CONCAT44(local_1b8._4_4_,1);
      }
      local_1b8._0_5_ = CONCAT14(1,(uint)local_1b8);
    }
    GAName::~GAName((GAName *)local_198);
  }
  uVar9 = FUN_180045ad0(param_2,(longlong)local_168);
  if (((char)uVar9 != '\0') || (bVar7 = false, bVar8)) {
    bVar7 = true;
  }
  FUN_1800453c0(&local_78,param_2);
  if ((local_30 != '\0') || (bVar7)) {
    bVar8 = true;
  }
  else {
    bVar8 = false;
  }
  local_1a0 = (Grid *)FUN_1800511d4(0x7e0);
  if (local_1a0 != (Grid *)0x0) {
    this_00 = (Grid *)DocumentLayout::Grid::Grid(local_1a0,(GridCellProperties *)local_f8,local_168)
    ;
  }
  *param_1 = this_00;
  local_1b0 = 3;
  pRVar10 = (RectangleBase<YAGL::MilliPointCoordinateSystem> *)
            DocumentLayout::CalculateGridBoundingBox((Grid *)local_190);
  DocumentLayout::Grid::SetGridBox(this_00,pRVar10);
  this_01 = (PageContent *)(**(code **)(*param_3 + 0x28))(param_3);
  ArtDoc::PageContent::GetPage(this_01);
  DocumentLayout::GetLayoutProperties((Page *)local_190);
  if (local_178 == '\0') {
    DocumentLayout::SetDeprecatedWebDirection
              ((Grid *)*param_1,(optional<DocumentLayout::WebDirection> *)&local_1b8);
  }
  else {
    if (local_180 == '\0') {
      if (local_1b8._4_1_ == '\0') goto LAB_18004102d;
    }
    else if ((local_1b8._4_1_ != '\0') && ((uint)local_1b8 == local_190[0])) goto LAB_18004102d;
    DocumentLayout::Grid::SetHasLayoutSettingConflict((Grid *)*param_1,true);
  }
LAB_18004102d:
  if (local_38 != '\0') {
    pPVar11 = ArtDoc::ContentObject::GetProperties((ContentObject *)*param_1);
    FUN_18003ef40((longlong *)pPVar11,&PTR_s_DocumentLayout_Grid_Position_18005df38,&local_78);
  }
  if (bVar8) {
    DocumentMarks::DynamicObject::SetHasNewFeatures((DynamicObject *)*param_1,true);
  }
  if (local_38 != '\0') {
    FUN_1800237c0(local_70);
  }
  plVar5 = local_88;
  if (local_88 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_88 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_88)(local_88);
      LOCK();
      piVar2 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  plVar5 = plStack_c0;
  if (plStack_c0 != (longlong *)0x0) {
    LOCK();
    plVar1 = plStack_c0 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*plStack_c0)(plStack_c0);
      LOCK();
      piVar2 = (int *)((longlong)plVar5 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  FUN_1800237c0(local_f8);
  return param_1;
}

```
