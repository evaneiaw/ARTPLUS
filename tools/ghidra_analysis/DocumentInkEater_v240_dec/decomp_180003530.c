// address: 180003530
// name: GetInkEaterArea
// namespace: DocumentInkEater
// signature: shared_ptr<YAGL::Compound_const_> __cdecl GetInkEaterArea(PageContent * param_1, shared_ptr<class_YAGL::Compound_const_> * param_2, AreaOptions * param_3)
// body_size: 1146
// --- callers ---
// --- callees ---
//   EXTERNAL:00000017 ~ConstVisitor<DocumentMarks::DynamicMark>
//   180004b30 FUN_180004b30
//   EXTERNAL:0000000d ~ConstVisitor<DocumentLayout::Grid>
//   EXTERNAL:0000000f ConstVisitor<DocumentStructuralDesign::Station>
//   EXTERNAL:00000052 Accept
//   180002090 FUN_180002090
//   EXTERNAL:00000050 ConstVisitorBase
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   EXTERNAL:0000000c ConstVisitor<DocumentLayout::Grid>
//   EXTERNAL:00000009 ConstVisitor<DocumentLayout::StaticGrid>
//   18000cb88 FUN_18000cb88
//   180001b60 FUN_180001b60
//   EXTERNAL:00000010 ~ConstVisitor<DocumentStructuralDesign::Station>
//   EXTERNAL:0000000a ~ConstVisitor<DocumentLayout::StaticGrid>
//   18000cbc4 free
//   EXTERNAL:0000004f ~ConstVisitorBase
//   EXTERNAL:00000015 ConstVisitor<DocumentMarks::DynamicMark>
//   180004a80 FUN_180004a80
// --- strings referenced ---
//   18000f158  "000140f2"
//   18000f2e0  "00013532"
//   18000f2c8  "000135fc"
//   18000f300  "00013b76"
//   18000f378  "00013a58"
//   18000f168  "00014190"
//   18000f5f0  "000161c6"
//   18000f380  "00013a10"
//   18000f310  "00013b34"
//   18000f2d0  "000135ba"
//   18000f2e8  "000134f6"
//   18000f150  "000140cc"
// --- decompiled ---

/* class std::shared_ptr<class YAGL::Compound const > __cdecl
   DocumentInkEater::GetInkEaterArea(class ArtDoc::PageContent const & __ptr64,class
   std::shared_ptr<class YAGL::Compound const > const & __ptr64,struct DocumentInkEater::AreaOptions
   const & __ptr64) */

PageContent * __cdecl
DocumentInkEater::GetInkEaterArea
          (PageContent *param_1,shared_ptr<class_YAGL::Compound_const_> *param_2,
          AreaOptions *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  longlong lVar10;
  ulonglong uVar11;
  ulonglong uVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  void *pvVar15;
  void *pvVar16;
  undefined8 *in_R9;
  undefined8 *local_d8;
  undefined8 *puStack_d0;
  undefined8 *local_c8;
  void *local_c0;
  void *local_b8;
  longlong local_b0;
  undefined **local_a8;
  undefined **local_a0;
  undefined **local_98;
  undefined **local_90;
  undefined **local_88;
  undefined8 local_80;
  undefined8 uStack_78;
  undefined8 local_70;
  undefined8 uStack_68;
  void *local_60;
  void *local_58;
  longlong lStack_50;
  
                    /* 0x3530  1
                       ?GetInkEaterArea@DocumentInkEater@@YA?AV?$shared_ptr@$$CBVCompound@YAGL@@@std@@AEBVPageContent@ArtDoc@@AEBV23@AEBUAreaOptions@1@@Z
                        */
  uVar6 = *in_R9;
  uVar7 = in_R9[1];
  uVar8 = in_R9[2];
  uVar9 = in_R9[3];
  ArtDoc::ConstVisitorBase::ConstVisitorBase((ConstVisitorBase *)&local_a8);
  ArtDoc::ConstVisitor<DocumentLayout::Grid>::ConstVisitor<DocumentLayout::Grid>
            ((ConstVisitor<DocumentLayout::Grid> *)&local_a0);
  ArtDoc::ConstVisitor<DocumentLayout::StaticGrid>::ConstVisitor<DocumentLayout::StaticGrid>
            ((ConstVisitor<DocumentLayout::StaticGrid> *)&local_98);
  ArtDoc::ConstVisitor<DocumentMarks::DynamicMark>::ConstVisitor<DocumentMarks::DynamicMark>
            ((ConstVisitor<DocumentMarks::DynamicMark> *)&local_90);
  ArtDoc::ConstVisitor<DocumentStructuralDesign::Station>::
  ConstVisitor<DocumentStructuralDesign::Station>
            ((ConstVisitor<DocumentStructuralDesign::Station> *)&local_88);
  local_a8 = _anon_9E634229::StationCompoundGetter::vftable;
  local_a0 = _anon_9E634229::StationCompoundGetter::vftable;
  local_98 = _anon_9E634229::StationCompoundGetter::vftable;
  local_90 = _anon_9E634229::StationCompoundGetter::vftable;
  local_88 = _anon_9E634229::StationCompoundGetter::vftable;
  local_60 = (void *)0x0;
  local_58 = (void *)0x0;
  lStack_50 = 0;
  local_80 = uVar6;
  uStack_78 = uVar7;
  local_70 = uVar8;
  uStack_68 = uVar9;
  ArtDoc::PageContent::Accept((PageContent *)param_2,(ConstVisitorBase *)&local_a8);
  local_b0 = lStack_50;
  local_b8 = local_58;
  pvVar15 = local_60;
  lStack_50 = 0;
  local_58 = (void *)0x0;
  local_60 = (void *)0x0;
  local_c0 = pvVar15;
  if (pvVar15 == local_b8) {
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
  }
  else {
    local_d8 = (undefined8 *)0x0;
    puStack_d0 = (undefined8 *)0x0;
    local_c8 = (undefined8 *)0x0;
    uVar11 = (longlong)local_b8 - (longlong)pvVar15 >> 4;
    if (uVar11 != 0) {
      if (0xfffffffffffffff < uVar11) {
                    /* WARNING: Subroutine does not return */
        FUN_180004b30();
      }
      uVar12 = uVar11 * 0x10;
      if (uVar12 < 0x1000) {
        if (uVar12 == 0) {
          local_d8 = (undefined8 *)0x0;
        }
        else {
          local_d8 = (undefined8 *)FUN_18000cb88(uVar12);
        }
      }
      else {
        if (uVar12 + 0x27 <= uVar12) {
                    /* WARNING: Subroutine does not return */
          FUN_180004a80();
        }
        lVar10 = FUN_18000cb88(uVar12 + 0x27);
        if (lVar10 == 0) goto LAB_1800037f6;
        local_d8 = (undefined8 *)(lVar10 + 0x27U & 0xffffffffffffffe0);
        local_d8[-1] = lVar10;
      }
      local_c8 = local_d8 + uVar11 * 2;
      puStack_d0 = local_d8;
      if (pvVar15 != local_b8) {
        lVar10 = (longlong)pvVar15 - (longlong)local_d8;
        do {
          *puStack_d0 = 0;
          puStack_d0[1] = 0;
          lVar4 = *(longlong *)(lVar10 + 8 + (longlong)puStack_d0);
          if (lVar4 != 0) {
            LOCK();
            piVar2 = (int *)(lVar4 + 8);
            *piVar2 = *piVar2 + 1;
            UNLOCK();
          }
          *puStack_d0 = *(undefined8 *)(lVar10 + (longlong)puStack_d0);
          puStack_d0[1] = *(undefined8 *)(lVar10 + 8 + (longlong)puStack_d0);
          puStack_d0 = puStack_d0 + 2;
        } while ((void *)(lVar10 + (longlong)puStack_d0) != local_b8);
        pvVar15 = local_c0;
      }
    }
    if (puStack_d0 == local_c8) {
      FUN_180002090((longlong *)&local_d8,(longlong)puStack_d0,(undefined8 *)param_3);
    }
    else {
      *puStack_d0 = 0;
      puStack_d0[1] = 0;
      if (*(longlong *)(param_3 + 8) != 0) {
        LOCK();
        piVar2 = (int *)(*(longlong *)(param_3 + 8) + 8);
        *piVar2 = *piVar2 + 1;
        UNLOCK();
        pvVar15 = local_c0;
      }
      *puStack_d0 = *(undefined8 *)param_3;
      puStack_d0[1] = *(undefined8 *)(param_3 + 8);
      puStack_d0 = puStack_d0 + 2;
    }
    puVar14 = puStack_d0;
    puVar13 = local_d8;
    FUN_180001b60((vector<std::shared_ptr<YAGL::Compound_const_>,std::allocator<std::shared_ptr<YAGL::Compound_const_>_>_>
                   *)param_1,(longlong)local_d8,(longlong)puStack_d0);
    if (puVar13 != (undefined8 *)0x0) {
      if (puVar13 != puVar14) {
        do {
          plVar5 = (longlong *)puVar13[1];
          if (plVar5 != (longlong *)0x0) {
            LOCK();
            plVar1 = plVar5 + 1;
            lVar10 = *plVar1;
            *(int *)plVar1 = (int)*plVar1 + -1;
            UNLOCK();
            if ((int)lVar10 == 1) {
              (**(code **)*plVar5)(plVar5);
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
          puVar13 = puVar13 + 2;
        } while (puVar13 != puStack_d0);
        puVar13 = local_d8;
        pvVar15 = local_c0;
      }
      puVar14 = puVar13;
      if ((0xfff < ((longlong)local_c8 - (longlong)puVar13 & 0xfffffffffffffff0U)) &&
         (puVar14 = (undefined8 *)puVar13[-1],
         0x1f < (ulonglong)((longlong)puVar13 + (-8 - (longlong)puVar14)))) {
LAB_1800037f6:
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar14);
    }
  }
  if (pvVar15 != (void *)0x0) {
    if (pvVar15 != local_b8) {
      do {
        plVar5 = *(longlong **)((longlong)pvVar15 + 8);
        if (plVar5 != (longlong *)0x0) {
          LOCK();
          plVar1 = plVar5 + 1;
          lVar10 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar10 == 1) {
            (**(code **)*plVar5)(plVar5);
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
        pvVar15 = (void *)((longlong)pvVar15 + 0x10);
      } while (pvVar15 != local_b8);
      pvVar15 = local_c0;
    }
    pvVar16 = pvVar15;
    if ((0xfff < (local_b0 - (longlong)pvVar15 & 0xfffffffffffffff0U)) &&
       (pvVar16 = *(void **)((longlong)pvVar15 + -8),
       0x1f < (ulonglong)((longlong)pvVar15 + (-8 - (longlong)pvVar16)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar16);
  }
  pvVar16 = local_58;
  pvVar15 = local_60;
  if (local_60 != (void *)0x0) {
    for (; pvVar15 != pvVar16; pvVar15 = (void *)((longlong)pvVar15 + 0x10)) {
      plVar5 = *(longlong **)((longlong)pvVar15 + 8);
      if (plVar5 != (longlong *)0x0) {
        LOCK();
        plVar1 = plVar5 + 1;
        lVar10 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar10 == 1) {
          (**(code **)*plVar5)(plVar5);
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
    }
    pvVar15 = local_60;
    if ((0xfff < (lStack_50 - (longlong)local_60 & 0xfffffffffffffff0U)) &&
       (pvVar15 = *(void **)((longlong)local_60 + -8),
       0x1f < (ulonglong)((longlong)local_60 + (-8 - (longlong)pvVar15)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar15);
    local_60 = (void *)0x0;
    local_58 = (void *)0x0;
    lStack_50 = 0;
  }
  ArtDoc::ConstVisitor<DocumentStructuralDesign::Station>::
  ~ConstVisitor<DocumentStructuralDesign::Station>
            ((ConstVisitor<DocumentStructuralDesign::Station> *)&local_88);
  ArtDoc::ConstVisitor<DocumentMarks::DynamicMark>::~ConstVisitor<DocumentMarks::DynamicMark>
            ((ConstVisitor<DocumentMarks::DynamicMark> *)&local_90);
  ArtDoc::ConstVisitor<DocumentLayout::StaticGrid>::~ConstVisitor<DocumentLayout::StaticGrid>
            ((ConstVisitor<DocumentLayout::StaticGrid> *)&local_98);
  ArtDoc::ConstVisitor<DocumentLayout::Grid>::~ConstVisitor<DocumentLayout::Grid>
            ((ConstVisitor<DocumentLayout::Grid> *)&local_a0);
  ArtDoc::ConstVisitorBase::~ConstVisitorBase((ConstVisitorBase *)&local_a8);
  return param_1;
}


