// address: 18000a6f0
// name: FUN_18000a6f0
// namespace: Global
// signature: ulonglong * __fastcall FUN_18000a6f0(ulonglong * param_1, Content * param_2, longlong param_3, undefined1 param_4, longlong param_5, undefined8 * param_6, PageBox * param_7)
// body_size: 1445
// --- callers ---
//   18000bca0 GetInkEaterPaint
// --- callees ---
//   EXTERNAL:0000002d GetDocument
//   180008490 FUN_180008490
//   180005a00 FUN_180005a00
//   180008ef0 FUN_180008ef0
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   18000ba90 FUN_18000ba90
//   18000cbc4 free
//   180008310 FUN_180008310
//   18000ae60 FUN_18000ae60
//   EXTERNAL:00000054 GetFillPaint
//   180007160 FUN_180007160
//   EXTERNAL:0000004d SetFillPaint
//   EXTERNAL:0000004c IsClippingObject
// --- strings referenced ---
//   18000f138  "00014f3e"
//   18000f178  "0001424e"
//   18000f040  "00014b9c"
//   18000f140  "00014eec"
//   18001032c  "0x3f800000"
//   18000f5f0  "000161c6"
// --- decompiled ---

ulonglong *
FUN_18000a6f0(ulonglong *param_1,Content *param_2,longlong param_3,undefined1 param_4,
             longlong param_5,undefined8 *param_6,PageBox *param_7)

{
  int *piVar1;
  PageBox *pPVar2;
  int iVar3;
  PageBox PVar4;
  undefined8 *puVar5;
  Path *this;
  Fillable *pFVar6;
  longlong lVar7;
  bool bVar8;
  shared_ptr<ArtPaint::Paint_const_> *psVar9;
  Document *pDVar10;
  undefined8 *puVar11;
  longlong *plVar12;
  longlong *plVar13;
  longlong *plVar14;
  longlong *local_158;
  longlong *plStack_150;
  longlong *local_148;
  longlong *local_140;
  longlong *plStack_138;
  longlong local_130;
  longlong *local_128;
  longlong *plStack_120;
  longlong local_118;
  Path *local_110;
  longlong local_108;
  longlong *local_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  longlong local_d8;
  longlong lStack_d0;
  undefined1 local_c0 [8];
  longlong *local_b8;
  undefined1 local_b0 [8];
  longlong *local_a8;
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_98 [96];
  
  FUN_18000ba90((longlong)local_98,param_2,*param_7);
  PVar4 = param_7[1];
  local_158 = (longlong *)0x0;
  plStack_150 = (longlong *)0x0;
  local_148 = (longlong *)0x0;
  puVar5 = (undefined8 *)param_6[1];
  plVar13 = (longlong *)0x0;
  plVar12 = local_158;
  for (puVar11 = (undefined8 *)*param_6; local_158 = plVar12, puVar11 != puVar5;
      puVar11 = puVar11 + 1) {
    this = (Path *)*puVar11;
    bVar8 = ArtDoc::Path::IsClippingObject(this);
    if (!bVar8) {
      psVar9 = ArtDoc::Fillable::GetFillPaint((Fillable *)this);
      if (*(longlong *)(psVar9 + 8) != 0) {
        LOCK();
        piVar1 = (int *)(*(longlong *)(psVar9 + 8) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
        plVar13 = plStack_150;
      }
      local_108 = *(longlong *)psVar9;
      local_100 = *(longlong **)(psVar9 + 8);
      local_110 = this;
      if (plVar13 == local_148) {
        FUN_180008ef0((longlong *)&local_158,plVar13,(longlong *)&local_110);
      }
      else {
        *plVar13 = (longlong)this;
        plVar13[1] = local_108;
        plVar13[2] = (longlong)local_100;
        local_100 = (longlong *)0x0;
        plStack_150 = plVar13 + 3;
      }
      plVar12 = local_100;
      plVar13 = plStack_150;
      if (local_100 != (longlong *)0x0) {
        LOCK();
        plVar13 = local_100 + 1;
        lVar7 = *plVar13;
        *(int *)plVar13 = (int)*plVar13 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*local_100)(local_100);
          LOCK();
          piVar1 = (int *)((longlong)plVar12 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*local_100 + 8))();
          }
        }
        plVar13 = plStack_150;
      }
    }
    plVar12 = local_158;
  }
  pPVar2 = param_7 + 4;
  if (plVar12 != plVar13) {
    do {
      pFVar6 = (Fillable *)*plVar12;
      pDVar10 = ArtDoc::Content::GetDocument(param_2);
      puVar11 = (undefined8 *)FUN_18000ae60(local_c0,(undefined8 *)pPVar2,0,1,pDVar10);
      local_f8 = *puVar11;
      uStack_f0 = puVar11[1];
      *puVar11 = 0;
      puVar11[1] = 0;
      ArtDoc::Fillable::SetFillPaint(pFVar6,&local_f8);
      plVar14 = local_b8;
      if (local_b8 != (longlong *)0x0) {
        LOCK();
        plVar13 = local_b8 + 1;
        lVar7 = *plVar13;
        *(int *)plVar13 = (int)*plVar13 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*local_b8)(local_b8);
          LOCK();
          piVar1 = (int *)((longlong)plVar14 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar14 + 8))(plVar14);
          }
        }
        plVar13 = plStack_150;
      }
      plVar12 = plVar12 + 3;
    } while (plVar12 != plVar13);
  }
  plVar12 = local_158;
  FUN_180007160((longlong *)&local_128,param_2,param_3,param_4,param_5,local_98,
                *(undefined8 *)(param_7 + 2),(longlong *)pPVar2,PVar4 == 1);
  if (plVar12 != plVar13) {
    do {
      pFVar6 = (Fillable *)*plVar12;
      pDVar10 = ArtDoc::Content::GetDocument(param_2);
      puVar11 = (undefined8 *)FUN_18000ae60(local_b0,(undefined8 *)pPVar2,0x3f800000,1,pDVar10);
      local_e8 = *puVar11;
      uStack_e0 = puVar11[1];
      *puVar11 = 0;
      puVar11[1] = 0;
      ArtDoc::Fillable::SetFillPaint(pFVar6,&local_e8);
      plVar14 = local_a8;
      if (local_a8 != (longlong *)0x0) {
        LOCK();
        plVar13 = local_a8 + 1;
        lVar7 = *plVar13;
        *(int *)plVar13 = (int)*plVar13 + -1;
        UNLOCK();
        if ((int)lVar7 == 1) {
          (**(code **)*local_a8)(local_a8);
          LOCK();
          piVar1 = (int *)((longlong)plVar14 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plVar14 + 8))(plVar14);
          }
        }
        plVar13 = plStack_150;
      }
      plVar12 = plVar12 + 3;
    } while (plVar12 != plVar13);
    plVar12 = local_158;
  }
  FUN_180007160((longlong *)&local_140,param_2,param_3,param_4,param_5,local_98,
                *(undefined8 *)(param_7 + 2),(longlong *)pPVar2,PVar4 == 1);
  if (plVar12 != plVar13) {
    plVar12 = plVar12 + 2;
    do {
      pFVar6 = (Fillable *)plVar12[-2];
      if (*plVar12 != 0) {
        LOCK();
        piVar1 = (int *)(*plVar12 + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
        plVar13 = plStack_150;
      }
      local_d8 = plVar12[-1];
      lStack_d0 = *plVar12;
      ArtDoc::Fillable::SetFillPaint(pFVar6,&local_d8);
      plVar14 = plVar12 + 1;
      plVar12 = plVar12 + 3;
    } while (plVar14 != plVar13);
    plVar12 = local_158;
  }
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  FUN_180008310(param_1,((longlong)plStack_120 - (longlong)local_128) / 0x38,(longlong *)&local_128,
                (longlong *)&plStack_120);
  param_1[3] = 0;
  param_1[4] = 0;
  param_1[5] = 0;
  FUN_180008310(param_1 + 3,((longlong)plStack_138 - (longlong)local_140) / 0x38,
                (longlong *)&local_140,(longlong *)&plStack_138);
  if (local_140 != (longlong *)0x0) {
    FUN_180005a00(local_140,plStack_138);
    plVar14 = local_140;
    if ((0xfff < (ulonglong)(((local_130 - (longlong)local_140) / 0x38) * 0x38)) &&
       (plVar14 = (longlong *)local_140[-1],
       0x1f < (ulonglong)((longlong)local_140 + (-8 - (longlong)plVar14)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar14);
    local_140 = (longlong *)0x0;
    plStack_138 = (longlong *)0x0;
    local_130 = 0;
  }
  if (local_128 != (longlong *)0x0) {
    FUN_180005a00(local_128,plStack_120);
    plVar14 = local_128;
    if ((0xfff < (ulonglong)(((local_118 - (longlong)local_128) / 0x38) * 0x38)) &&
       (plVar14 = (longlong *)local_128[-1],
       0x1f < (ulonglong)((longlong)local_128 + (-8 - (longlong)plVar14)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar14);
    local_128 = (longlong *)0x0;
    plStack_120 = (longlong *)0x0;
    local_118 = 0;
  }
  if (plVar12 != (longlong *)0x0) {
    FUN_180008490((longlong)plVar12,(longlong)plVar13);
    plVar13 = plVar12;
    if ((0xfff < (ulonglong)((((longlong)local_148 - (longlong)plVar12) / 0x18) * 0x18)) &&
       (plVar13 = (longlong *)plVar12[-1],
       0x1f < (ulonglong)((longlong)plVar12 + (-8 - (longlong)plVar13)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar13);
  }
  return param_1;
}


