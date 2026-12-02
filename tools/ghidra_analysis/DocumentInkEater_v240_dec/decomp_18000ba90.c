// address: 18000ba90
// name: FUN_18000ba90
// namespace: Global
// signature: longlong __fastcall FUN_18000ba90(longlong param_1, Content * param_2, PageBox param_3)
// body_size: 517
// --- callers ---
//   18000bca0 GetInkEaterPaint
//   18000a6f0 FUN_18000a6f0
// --- callees ---
//   EXTERNAL:00000027 GetID
//   180001650 FUN_180001650
//   EXTERNAL:00000029 GetPageBox
//   EXTERNAL:00000039 GetFormBBox
//   EXTERNAL:0000004e GetPage
//   EXTERNAL:00000070 GetContent
//   EXTERNAL:0000001a IsReferencePage
//   EXTERNAL:0000002d GetDocument
//   EXTERNAL:00000018 GetPageBox
//   EXTERNAL:00000026 GetContentTracker
//   1800025e0 FUN_1800025e0
//   EXTERNAL:00000028 GetType
//   EXTERNAL:0000003a GetFormTransformation
// --- strings referenced ---
//   18000f018  "00014dec"
//   18000f148  "00014eba"
//   18000f020  "00014d80"
//   18000f040  "00014b9c"
//   18000f008  "00014e3c"
//   18000f010  "00014e1a"
//   18000f258  "00014e7e"
//   18000f278  "00013d3c"
//   18000f268  "00013c32"
//   18000f0a0  "00015588"
//   18000f0a8  "00015512"
// --- decompiled ---

longlong FUN_18000ba90(longlong param_1,Content *param_2,PageBox param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong lVar5;
  undefined8 uVar6;
  Type TVar7;
  int iVar8;
  Page *this;
  RectangleBase<YAGL::MilliPointCoordinateSystem> *pRVar9;
  Document *this_00;
  ContentTracker *this_01;
  __uint64 _Var10;
  Value *pVVar11;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar12;
  FormPaint *this_02;
  bool bVar13;
  longlong *plStack_20;
  
  TVar7 = ArtDoc::Content::GetType(param_2);
  if ((char)TVar7 == '\0') {
    this = ArtDoc::PageContent::GetPage((PageContent *)param_2);
    pRVar9 = ArtDoc::Page::GetPageBox(this,param_3);
    uVar6 = *(undefined8 *)(pRVar9 + 0x10);
    *(undefined8 *)(param_1 + 8) = *(undefined8 *)(pRVar9 + 8);
    *(undefined8 *)(param_1 + 0x10) = uVar6;
    uVar6 = *(undefined8 *)(pRVar9 + 0x20);
    *(undefined8 *)(param_1 + 0x18) = *(undefined8 *)(pRVar9 + 0x18);
    *(undefined8 *)(param_1 + 0x20) = uVar6;
    uVar6 = *(undefined8 *)(pRVar9 + 0x30);
    *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(pRVar9 + 0x28);
    *(undefined8 *)(param_1 + 0x30) = uVar6;
    uVar6 = *(undefined8 *)(pRVar9 + 0x40);
    *(undefined8 *)(param_1 + 0x38) = *(undefined8 *)(pRVar9 + 0x38);
    *(undefined8 *)(param_1 + 0x40) = uVar6;
    *(RectangleBase<YAGL::MilliPointCoordinateSystem> *)(param_1 + 0x48) = pRVar9[0x48];
  }
  else {
    this_00 = ArtDoc::Content::GetDocument(param_2);
    this_01 = ArtDoc::Document::GetContentTracker(this_00);
    _Var10 = ArtDoc::Content::GetID(param_2);
    pVVar11 = ArtDoc::ContentTracker::GetContent(this_01,_Var10);
    if (((pVVar11 == (Value *)0x0) || (pVVar11 + 0x10 == (Value *)0x0)) ||
       (pVVar11[0x28] != (Value)0x2)) {
      plStack_20 = (longlong *)0x0;
      this_02 = (FormPaint *)0x0;
    }
    else {
      lVar4 = *(longlong *)(pVVar11 + 0x10);
      plStack_20 = (longlong *)0x0;
      lVar5 = *(longlong *)(lVar4 + 0x20);
      if (lVar5 == 0) {
LAB_18000bb5e:
        this_02 = (FormPaint *)0x0;
      }
      else {
        iVar8 = *(int *)(lVar5 + 8);
        do {
          if (iVar8 == 0) goto LAB_18000bb5e;
          LOCK();
          iVar3 = *(int *)(lVar5 + 8);
          bVar13 = iVar8 == iVar3;
          if (bVar13) {
            *(int *)(lVar5 + 8) = iVar8 + 1;
          }
          else {
            iVar8 = iVar3;
          }
          UNLOCK();
        } while (!bVar13);
        this_02 = *(FormPaint **)(lVar4 + 0x18);
        plStack_20 = *(longlong **)(lVar4 + 0x20);
      }
    }
    if (this_02 == (FormPaint *)0x0) {
      if (plStack_20 != (longlong *)0x0) {
        LOCK();
        plVar1 = plStack_20 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*plStack_20)(plStack_20);
          LOCK();
          piVar2 = (int *)((longlong)plStack_20 + 0xc);
          iVar8 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar8 == 1) {
            (**(code **)(*plStack_20 + 8))();
          }
        }
      }
      FUN_1800025e0(param_1);
    }
    else {
      bVar13 = DocumentEdit::IsReferencePage(this_02);
      if (bVar13) {
        pRVar9 = DocumentEdit::GetPageBox(this_02,param_3);
        uVar6 = *(undefined8 *)(pRVar9 + 0x10);
        *(undefined8 *)(param_1 + 8) = *(undefined8 *)(pRVar9 + 8);
        *(undefined8 *)(param_1 + 0x10) = uVar6;
        uVar6 = *(undefined8 *)(pRVar9 + 0x20);
        *(undefined8 *)(param_1 + 0x18) = *(undefined8 *)(pRVar9 + 0x18);
        *(undefined8 *)(param_1 + 0x20) = uVar6;
        uVar6 = *(undefined8 *)(pRVar9 + 0x30);
        *(undefined8 *)(param_1 + 0x28) = *(undefined8 *)(pRVar9 + 0x28);
        *(undefined8 *)(param_1 + 0x30) = uVar6;
        uVar6 = *(undefined8 *)(pRVar9 + 0x40);
        *(undefined8 *)(param_1 + 0x38) = *(undefined8 *)(pRVar9 + 0x38);
        *(undefined8 *)(param_1 + 0x40) = uVar6;
        *(RectangleBase<YAGL::MilliPointCoordinateSystem> *)(param_1 + 0x48) = pRVar9[0x48];
      }
      else {
        pRVar9 = ArtPaint::FormPaint::GetFormBBox(this_02);
        pTVar12 = ArtPaint::FormPaint::GetFormTransformation(this_02);
        FUN_180001650(param_1,(double *)pTVar12,(longlong)pRVar9);
      }
      if (plStack_20 != (longlong *)0x0) {
        LOCK();
        plVar1 = plStack_20 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*plStack_20)(plStack_20);
          LOCK();
          piVar2 = (int *)((longlong)plStack_20 + 0xc);
          iVar8 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar8 == 1) {
            (**(code **)(*plStack_20 + 8))();
          }
        }
      }
    }
  }
  return param_1;
}


