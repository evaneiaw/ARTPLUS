// 18006d960  WarpObjects
// WarpActionResult WarpObjects(Content * param_1, function<bool___cdecl(std::shared_ptr<ArtDoc::LayerProperties>_const&___ptr64)> * param_2, bool param_3, function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)> param_4, GridObject * param_5, WarpOptions * param_6)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* struct DocumentWarp::WarpActionResult __cdecl DocumentWarp::WarpObjects(class ArtDoc::Content &
   __ptr64,class std::function<bool __cdecl(class std::shared_ptr<class ArtDoc::LayerProperties>
   const & __ptr64)> const & __ptr64,bool,class std::function<bool __cdecl(class
   ArtDoc::ContentObject const & __ptr64)>,class DocumentWarp::GridObject const & __ptr64,struct
   DocumentWarp::WarpOptions const & __ptr64) */

undefined8 * __cdecl
DocumentWarp::WarpObjects
          (undefined8 *param_1,function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)> *param_2
          ,function<bool___cdecl(std::shared_ptr<ArtDoc::LayerProperties>_const&___ptr64)> *param_3,
          bool param_4,longlong *param_5,GridObject *param_6,undefined8 *param_7)

{
  int *piVar1;
  int iVar2;
  ConstVisitor<class_DocumentWarp::GridObject> CVar3;
  char cVar4;
  ulonglong uVar5;
  ConstVisitor<class_DocumentWarp::GridObject> *pCVar6;
  ConstVisitor<class_DocumentWarp::GridObject> *pCVar7;
  Document *pDVar8;
  ulonglong *puVar9;
  longlong *plVar10;
  undefined8 *puVar11;
  ConstVisitor<class_DocumentWarp::GridObject> *pCVar12;
  longlong lVar13;
  longlong *plVar14;
  shared_ptr<DocumentWarp::Grid_const_> *psVar15;
  ContentObject *pCVar16;
  undefined8 uVar17;
  Group *pGVar18;
  ContentObject *pCVar19;
  shared_ptr<DocumentEdit::ObjectContainer> *psVar20;
  ConstVisitor<class_DocumentWarp::GridObject> *pCVar21;
  ulonglong *puVar22;
  void *pvVar23;
  longlong *plVar24;
  undefined1 auStackY_8e8 [32];
  ConstVisitor<class_DocumentWarp::GridObject> *local_890;
  longlong lStack_888;
  ConstVisitor<class_DocumentWarp::GridObject> *local_880;
  longlong local_878;
  function<bool___cdecl(std::shared_ptr<ArtDoc::LayerProperties>_const&___ptr64)> *local_870;
  Document *local_868;
  void *local_860;
  undefined8 *puStack_858;
  undefined8 *local_850;
  undefined8 local_848;
  undefined8 uStack_840;
  longlong *local_838;
  longlong *local_830;
  longlong local_828;
  ulonglong *local_820;
  ulonglong *puStack_818;
  longlong local_810;
  void *local_808;
  undefined8 uStack_800;
  longlong local_7f8;
  GridObject *local_7f0;
  undefined8 *local_7e8;
  longlong *local_7e0;
  ConstVisitor<class_DocumentWarp::GridObject> *local_7d0;
  uint uStack_7c8;
  undefined4 uStack_7c4;
  WarpedArt *local_7b8;
  ConstVisitor<DocumentWarp::GridObject> *local_7b0;
  longlong *local_7a8;
  ConstVisitor<class_DocumentWarp::GridObject> **local_7a0;
  undefined8 local_798;
  void *local_790 [2];
  longlong local_780;
  longlong local_778 [7];
  longlong *local_740;
  undefined8 local_738;
  undefined8 uStack_730;
  undefined8 local_728;
  undefined8 uStack_720;
  LayerVisitor *local_718;
  undefined8 uStack_710;
  undefined4 local_708;
  undefined4 uStack_704;
  undefined4 uStack_700;
  undefined4 uStack_6fc;
  undefined8 local_6f8;
  undefined8 *local_6e8;
  longlong *local_6e0;
  longlong *local_6d0;
  ConstVisitor<class_DocumentWarp::GridObject> *local_6c8;
  undefined8 uStack_6c0;
  longlong *local_6b0;
  ContentObject local_6a8 [8];
  longlong *local_6a0;
  ContentObject local_698 [24];
  undefined8 local_680 [8];
  undefined1 local_640;
  CloneStrategy local_638 [144];
  Transformable local_5a8 [64];
  undefined1 local_568 [80];
  WarpGrid local_518 [384];
  void *local_398;
  ulonglong uStack_390;
  undefined8 local_388;
  ulonglong local_380;
  void *local_378;
  ulonglong uStack_370;
  undefined8 local_368;
  ulonglong local_360;
  undefined8 local_358;
  undefined8 local_350;
  undefined **local_348;
  void **local_340;
  undefined ***local_310;
  undefined **local_308 [14];
  undefined **local_298;
  undefined **local_290;
  undefined **local_288;
  WarpedArt local_280 [56];
  WarpedArt *local_248;
  longlong *local_240;
  longlong *local_238;
  longlong lStack_230;
  LayerVisitor local_228 [464];
  ulonglong local_58;
  
                    /* 0x6d960  175
                       ?WarpObjects@DocumentWarp@@YA?AUWarpActionResult@1@AEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBV?$shared_ptr@VLayerProperties@ArtDoc@@@std@@@Z@std@@_NV?$function@$$A6A_NAEBVContentObject@ArtDoc@@@Z@6@AEBVGridObject@1@AEBUWarpOptions@1@@Z
                        */
  local_58 = DAT_1800d04c0 ^ (ulonglong)auStackY_8e8;
  local_7e0 = param_5;
  local_6e0 = param_5;
  local_7f0 = param_6;
  local_870 = param_3;
  local_7e8 = param_1;
  local_6e8 = param_1;
  puVar11 = (undefined8 *)FUN_18006b1f0(local_568,param_7);
  local_738 = *puVar11;
  uStack_730 = puVar11[1];
  local_728 = puVar11[2];
  uStack_720 = puVar11[3];
  local_718 = (LayerVisitor *)puVar11[4];
  uStack_710 = puVar11[5];
  local_708 = *(undefined4 *)(puVar11 + 6);
  uStack_704 = *(undefined4 *)((longlong)puVar11 + 0x34);
  uStack_700 = *(undefined4 *)(puVar11 + 7);
  uStack_6fc = *(undefined4 *)((longlong)puVar11 + 0x3c);
  local_6f8 = puVar11[8];
  local_868 = (Document *)local_778;
  local_740 = (longlong *)0x0;
  puVar11 = (undefined8 *)param_5[7];
  if (puVar11 != (undefined8 *)0x0) {
    local_740 = (longlong *)(**(code **)*puVar11)(puVar11,local_778);
  }
  local_868 = (Document *)local_778;
  DocumentEdit::LayerVisitor::LayerVisitor((LayerVisitor *)local_308,param_3,param_4);
  local_308[0] = _anon_30396F22::ConsecutiveTopLevelObjectsCollector::vftable;
  local_298 = _anon_30396F22::ConsecutiveTopLevelObjectsCollector::vftable;
  local_290 = _anon_30396F22::ConsecutiveTopLevelObjectsCollector::vftable;
  local_288 = _anon_30396F22::ConsecutiveTopLevelObjectsCollector::vftable;
  local_7b8 = local_280;
  local_248 = (WarpedArt *)0x0;
  if (local_740 != (longlong *)0x0) {
    local_248 = (WarpedArt *)(**(code **)*local_740)(local_740,local_280);
  }
  local_240 = (longlong *)0x0;
  local_238 = (longlong *)0x0;
  lStack_230 = 0;
  if (local_740 != (longlong *)0x0) {
    (**(code **)(*local_740 + 0x20))
              (0,CONCAT71((int7)((ulonglong)local_778 >> 8),local_740 != local_778));
    local_740 = (longlong *)0x0;
  }
  (**(code **)(*(longlong *)param_2 + 0x10))(param_2,local_308);
  local_828 = lStack_230;
  local_830 = local_238;
  local_838 = local_240;
  lStack_230 = 0;
  local_238 = (longlong *)0x0;
  local_240 = (longlong *)0x0;
  FUN_18006cc80(local_790,param_2,&local_838);
  FUN_18006cb70((longlong *)&local_820,local_790);
  FUN_18006ab40((ConstVisitor<class_DocumentWarp::GridObject> *)&local_7b0,param_6,
                (shared_ptr<DocumentWarp::Grid_const_> *)&local_820,(ulonglong)local_708._2_2_,
                (double)param_7[2],(Content *)param_2,(char)local_708);
  local_880 = (ConstVisitor<class_DocumentWarp::GridObject> *)0x0;
  local_878 = 0;
  local_880 = (ConstVisitor<class_DocumentWarp::GridObject> *)FUN_18008dd7c(0x30);
  *(ConstVisitor<class_DocumentWarp::GridObject> **)local_880 = local_880;
  *(ConstVisitor<class_DocumentWarp::GridObject> **)(local_880 + 8) = local_880;
  *(ConstVisitor<class_DocumentWarp::GridObject> **)(local_880 + 0x10) = local_880;
  *(undefined2 *)(local_880 + 0x18) = 0x101;
  local_860 = (void *)0x0;
  puStack_858 = (undefined8 *)0x0;
  local_850 = (undefined8 *)0x0;
  local_808 = (void *)0x0;
  uStack_800 = 0;
  local_7f8 = 0;
  pCVar12 = (ConstVisitor<class_DocumentWarp::GridObject> *)
            ArtDoc::Content::GetDocument((Content *)param_2);
  local_868 = (Document *)pCVar12;
  ArtDoc::CloneStrategy::CloneStrategy(local_638,(Document *)pCVar12,0);
  puVar9 = puStack_818;
  for (puVar22 = local_820; puVar22 != puVar9; puVar22 = puVar22 + 1) {
    uVar5 = *puVar22;
    pCVar12 = ArtDoc::ConstVisitor<DocumentWarp::GridObject>::operator=(local_7b0,pCVar12);
    puVar11 = (undefined8 *)Grid::GetBoundaryCompound(*(Grid **)pCVar12);
    lVar13 = YAGL::Compound::GetBoundingBox((Compound *)*puVar11);
    local_640 = 0;
    local_348 = std::
                _Func_impl_no_alloc<`struct_DocumentWarp::WarpActionResult___cdecl_DocumentWarp::WarpObjects(ArtDoc::Content&___ptr64,std::function<bool___cdecl(std::shared_ptr<ArtDoc::LayerProperties>_const&___ptr64)>_const&___ptr64,bool,std::function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)>,DocumentWarp::GridObject_const&___ptr64,DocumentWarp::WarpOptions_const&___ptr64)'::`2'::<lambda_1>,void,ArtDoc::ContentObject&___ptr64>
                ::vftable;
    local_340 = &local_808;
    local_310 = &local_348;
    FUN_180056a70(local_228,param_3,param_4,uStack_720,local_718,local_638,(longlong **)&local_348,
                  local_680,lVar13);
    if (local_310 != (undefined ***)0x0) {
      (*(code *)(*local_310)[4])
                (local_310,CONCAT71((int7)((ulonglong)&local_348 >> 8),local_310 != &local_348));
      local_310 = (undefined ***)0x0;
    }
    plVar14 = local_6d0;
    if (local_6d0 != (longlong *)0x0) {
      LOCK();
      plVar24 = local_6d0 + 1;
      lVar13 = *plVar24;
      *(int *)plVar24 = (int)*plVar24 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*local_6d0)(local_6d0);
        LOCK();
        piVar1 = (int *)((longlong)plVar14 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar14 + 8))(plVar14);
        }
      }
    }
    (**(code **)(*(longlong *)(uVar5 + 0x20) + 0x10))((longlong *)(uVar5 + 0x20),local_228);
    lVar13 = FUN_180058520((longlong)local_228);
    pCVar7 = local_880;
    pCVar21 = *(ConstVisitor<class_DocumentWarp::GridObject> **)(local_880 + 8);
    uStack_7c8 = 0;
    CVar3 = pCVar21[0x19];
    local_7d0 = pCVar21;
    pCVar12 = local_880;
    while (pCVar6 = pCVar21, CVar3 == (ConstVisitor<class_DocumentWarp::GridObject>)0x0) {
      if (uVar5 <= *(ulonglong *)(pCVar6 + 0x20)) {
        pCVar21 = *(ConstVisitor<class_DocumentWarp::GridObject> **)pCVar6;
        pCVar12 = pCVar6;
      }
      else {
        pCVar21 = *(ConstVisitor<class_DocumentWarp::GridObject> **)(pCVar6 + 0x10);
      }
      uStack_7c8 = (uint)(uVar5 <= *(ulonglong *)(pCVar6 + 0x20));
      CVar3 = pCVar21[0x19];
      local_7d0 = pCVar6;
    }
    if ((pCVar12[0x19] != (ConstVisitor<class_DocumentWarp::GridObject>)0x0) ||
       (uVar5 < *(ulonglong *)(pCVar12 + 0x20))) {
      if (local_878 == 0x555555555555555) {
                    /* WARNING: Subroutine does not return */
        FUN_18002d130();
      }
      local_7a0 = &local_880;
      local_798 = 0;
      plVar14 = (longlong *)FUN_18008dd7c(0x30);
      plVar14[4] = uVar5;
      plVar14[5] = lVar13;
      *plVar14 = (longlong)pCVar7;
      plVar14[1] = (longlong)pCVar7;
      plVar14[2] = (longlong)pCVar7;
      *(undefined2 *)(plVar14 + 3) = 0;
      local_798 = 0;
      uStack_6c0 = CONCAT44(uStack_7c4,uStack_7c8);
      local_6c8 = local_7d0;
      pCVar12 = (ConstVisitor<class_DocumentWarp::GridObject> *)&local_6c8;
      FUN_18002ced0((longlong *)&local_880,(longlong *)pCVar12,plVar14);
    }
    FUN_1800573a0(local_228);
    param_3 = local_870;
  }
  FUN_180073760((undefined8 *)local_518,&local_7b0,&local_738);
  local_890 = (ConstVisitor<class_DocumentWarp::GridObject> *)0x0;
  lStack_888 = 0;
  local_890 = (ConstVisitor<class_DocumentWarp::GridObject> *)FUN_18008dd7c(0x30);
  *(ConstVisitor<class_DocumentWarp::GridObject> **)local_890 = local_890;
  *(ConstVisitor<class_DocumentWarp::GridObject> **)(local_890 + 8) = local_890;
  *(ConstVisitor<class_DocumentWarp::GridObject> **)(local_890 + 0x10) = local_890;
  *(undefined2 *)(local_890 + 0x18) = 0x101;
  psVar15 = WarpGrid::GetDestination(local_518);
  lVar13 = lStack_888;
  pCVar12 = local_890;
  if (*psVar15 == (shared_ptr<DocumentWarp::Grid_const_>)0x0) {
    local_890 = local_880;
    local_880 = pCVar12;
    lStack_888 = local_878;
    local_878 = lVar13;
  }
  else {
    pCVar16 = FUN_18005d0b0(local_698,&local_880,local_518,local_638);
    pCVar12 = local_890;
    if ((ContentObject *)&local_890 != pCVar16) {
      FUN_18005b8b0(&local_890,&local_890,*(longlong **)(local_890 + 8));
      *(ConstVisitor<class_DocumentWarp::GridObject> **)(pCVar12 + 8) = pCVar12;
      *(ConstVisitor<class_DocumentWarp::GridObject> **)pCVar12 = pCVar12;
      *(ConstVisitor<class_DocumentWarp::GridObject> **)(pCVar12 + 0x10) = pCVar12;
      pCVar12 = *(ConstVisitor<class_DocumentWarp::GridObject> **)pCVar16;
      *(ConstVisitor<class_DocumentWarp::GridObject> **)pCVar16 = local_890;
      lStack_888 = *(longlong *)(pCVar16 + 8);
      *(undefined8 *)(pCVar16 + 8) = 0;
      local_890 = pCVar12;
    }
    FUN_18005c380((longlong *)local_698);
  }
  local_358 = *param_7;
  local_350 = param_7[1];
  plVar14 = *(longlong **)local_890;
  cVar4 = *(char *)((longlong)plVar14 + 0x19);
  puVar11 = local_7e8;
  while (local_7e8 = puVar11, cVar4 == '\0') {
    uVar17 = ArtDoc::GetAbsoluteTransformation(local_5a8);
    puVar11 = (undefined8 *)GridObject::GetGridInfo(local_7f0);
    local_7b8 = (WarpedArt *)FUN_18008dd7c(0x3d0);
    if (local_7b8 == (WarpedArt *)0x0) {
      pGVar18 = (Group *)0x0;
    }
    else {
      if (puVar11[1] != 0) {
        LOCK();
        piVar1 = (int *)(puVar11[1] + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      local_848 = *puVar11;
      uStack_840 = puVar11[1];
      pGVar18 = (Group *)WarpedArt::WarpedArt(local_7b8,&local_848,uVar17,&local_358);
    }
    plVar24 = local_6b0;
    local_870 = (function<bool___cdecl(std::shared_ptr<ArtDoc::LayerProperties>_const&___ptr64)> *)
                pGVar18;
    if (local_6b0 != (longlong *)0x0) {
      LOCK();
      plVar10 = local_6b0 + 1;
      lVar13 = *plVar10;
      *(int *)plVar10 = (int)*plVar10 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*local_6b0)(local_6b0);
        LOCK();
        piVar1 = (int *)((longlong)plVar24 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar24 + 8))(plVar24);
        }
      }
    }
    pDVar8 = local_868;
    local_388 = 10;
    local_380 = 0xf;
    local_398 = (void *)s_Warp_Layer_18009e1c0._0_8_;
    uStack_390 = (ulonglong)(ushort)s_Warp_Layer_18009e1c0._8_2_;
    pCVar16 = FUN_1800548c0(pGVar18,(basic_string<char,std::char_traits<char>,std::allocator<char>_>
                                     *)local_868);
    if (0xf < local_380) {
      pvVar23 = local_398;
      if ((0xfff < local_380 + 1) &&
         (pvVar23 = *(void **)((longlong)local_398 + -8),
         0x1f < (ulonglong)((longlong)local_398 + (-8 - (longlong)pvVar23)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar23);
    }
    local_388 = 0;
    local_380 = 0xf;
    local_398 = (void *)((ulonglong)local_398 & 0xffffffffffffff00);
    local_368 = 10;
    local_360 = 0xf;
    local_378 = (void *)s_Warp_Layer_18009e1c0._0_8_;
    uStack_370 = (ulonglong)(ushort)s_Warp_Layer_18009e1c0._8_2_;
    pCVar19 = FUN_180054580(pGVar18,(basic_string<char,std::char_traits<char>,std::allocator<char>_>
                                     *)pDVar8);
    if (0xf < local_360) {
      pvVar23 = local_378;
      if ((0xfff < local_360 + 1) &&
         (pvVar23 = *(void **)((longlong)local_378 + -8),
         0x1f < (ulonglong)((longlong)local_378 + (-8 - (longlong)pvVar23)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar23);
    }
    local_368 = 0;
    local_360 = 0xf;
    local_378 = (void *)((ulonglong)local_378 & 0xffffffffffffff00);
    if ((ContentObject *)plVar14[5] != (ContentObject *)0x0) {
      ArtDoc::Group::AddOnTop((Group *)pCVar16,(ContentObject *)plVar14[5]);
    }
    DocumentEdit::InsertNewObjectAfter((ContentObject *)pGVar18,(ContentObject *)plVar14[4],false);
    psVar20 = (shared_ptr<DocumentEdit::ObjectContainer> *)
              DocumentEdit::ExtractObjectFromParent(local_6a8);
    DocumentEdit::InsertObjectOnTop(psVar20,(Group *)pCVar19,true);
    plVar24 = local_6a0;
    if (local_6a0 != (longlong *)0x0) {
      LOCK();
      plVar10 = local_6a0 + 1;
      lVar13 = *plVar10;
      *(int *)plVar10 = (int)*plVar10 + -1;
      UNLOCK();
      if ((int)lVar13 == 1) {
        (**(code **)*local_6a0)(local_6a0);
        LOCK();
        piVar1 = (int *)((longlong)plVar24 + 0xc);
        iVar2 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar24 + 8))(plVar24);
        }
      }
    }
    if (puStack_858 == local_850) {
      FUN_180068d00((longlong *)&local_860,puStack_858,(__uint64 *)&local_870);
    }
    else {
      *puStack_858 = pGVar18;
      puStack_858 = puStack_858 + 1;
    }
    plVar24 = (longlong *)plVar14[2];
    if (*(char *)((longlong)plVar24 + 0x19) == '\0') {
      cVar4 = *(char *)(*plVar24 + 0x19);
      plVar14 = plVar24;
      plVar24 = (longlong *)*plVar24;
      while (cVar4 == '\0') {
        cVar4 = *(char *)(*plVar24 + 0x19);
        plVar14 = plVar24;
        plVar24 = (longlong *)*plVar24;
      }
    }
    else {
      cVar4 = *(char *)(plVar14[1] + 0x19);
      plVar10 = (longlong *)plVar14[1];
      plVar24 = plVar14;
      while ((plVar14 = plVar10, cVar4 == '\0' && (plVar24 == (longlong *)plVar14[2]))) {
        cVar4 = *(char *)(plVar14[1] + 0x19);
        plVar10 = (longlong *)plVar14[1];
        plVar24 = plVar14;
      }
    }
    puVar11 = local_7e8;
    cVar4 = *(char *)((longlong)plVar14 + 0x19);
  }
  FUN_180069100(puVar11,(longlong *)&local_860);
  FUN_180069100(puVar11 + 3,(longlong *)&local_808);
  *(undefined1 *)(puVar11 + 6) = 0;
  cVar4 = *(char *)((longlong)*(longlong **)(local_890 + 8) + 0x19);
  plVar14 = *(longlong **)(local_890 + 8);
  while (cVar4 == '\0') {
    FUN_18005b8b0(&local_890,&local_890,(longlong *)plVar14[2]);
    plVar24 = (longlong *)*plVar14;
    free(plVar14);
    plVar14 = plVar24;
    cVar4 = *(char *)((longlong)plVar24 + 0x19);
  }
  free(local_890);
  FUN_180074780((longlong)local_518);
  ArtDoc::CloneStrategy::~CloneStrategy(local_638);
  if (local_808 != (void *)0x0) {
    pvVar23 = local_808;
    if ((0xfff < (ulonglong)((local_7f8 - (longlong)local_808 >> 3) * 8)) &&
       (pvVar23 = *(void **)((longlong)local_808 + -8),
       0x1f < (ulonglong)((longlong)local_808 + (-8 - (longlong)pvVar23)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar23);
    local_808 = (void *)0x0;
    uStack_800 = 0;
    local_7f8 = 0;
  }
  if (local_860 != (void *)0x0) {
    pvVar23 = local_860;
    if ((0xfff < (ulonglong)(((longlong)local_850 - (longlong)local_860 >> 3) * 8)) &&
       (pvVar23 = *(void **)((longlong)local_860 + -8),
       0x1f < (ulonglong)((longlong)local_860 + (-8 - (longlong)pvVar23)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar23);
  }
  cVar4 = *(char *)((longlong)*(longlong **)(local_880 + 8) + 0x19);
  plVar14 = *(longlong **)(local_880 + 8);
  while (cVar4 == '\0') {
    FUN_18005b8b0(&local_880,&local_880,(longlong *)plVar14[2]);
    plVar24 = (longlong *)*plVar14;
    free(plVar14);
    plVar14 = plVar24;
    cVar4 = *(char *)((longlong)plVar24 + 0x19);
  }
  free(local_880);
  if (local_7a8 != (longlong *)0x0) {
    LOCK();
    plVar14 = local_7a8 + 1;
    lVar13 = *plVar14;
    *(int *)plVar14 = (int)*plVar14 + -1;
    UNLOCK();
    if ((int)lVar13 == 1) {
      (**(code **)*local_7a8)(local_7a8);
      LOCK();
      piVar1 = (int *)((longlong)local_7a8 + 0xc);
      iVar2 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (**(code **)(*local_7a8 + 8))(local_7a8);
      }
    }
  }
  if (local_820 != (ulonglong *)0x0) {
    puVar22 = local_820;
    if ((0xfff < (ulonglong)((local_810 - (longlong)local_820 >> 3) * 8)) &&
       (puVar22 = (ulonglong *)local_820[-1],
       0x1f < (ulonglong)((longlong)local_820 + (-8 - (longlong)puVar22)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar22);
    local_820 = (ulonglong *)0x0;
    puStack_818 = (ulonglong *)0x0;
    local_810 = 0;
  }
  if (local_790[0] != (void *)0x0) {
    pvVar23 = local_790[0];
    if ((0xfff < (ulonglong)((local_780 - (longlong)local_790[0] >> 3) * 8)) &&
       (pvVar23 = *(void **)((longlong)local_790[0] + -8),
       0x1f < (ulonglong)((longlong)local_790[0] + (-8 - (longlong)pvVar23)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar23);
  }
  plVar14 = local_838;
  if (local_838 != (longlong *)0x0) {
    FUN_180068c70(local_838,local_830);
    plVar24 = plVar14;
    if ((0xfff < (local_828 - (longlong)plVar14 & 0xffffffffffffffe0U)) &&
       (plVar24 = (longlong *)plVar14[-1],
       0x1f < (ulonglong)((longlong)plVar14 + (-8 - (longlong)plVar24)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar24);
  }
  FUN_180069460((longlong *)&local_240);
  if (local_248 != (WarpedArt *)0x0) {
    (**(code **)(*(longlong *)local_248 + 0x20))
              (local_248,CONCAT71((int7)((ulonglong)local_280 >> 8),local_248 != local_280));
    local_248 = (WarpedArt *)0x0;
  }
  local_288 = ArtDoc::Visitor<DocumentWarp::GridObject>::_vftable_;
  local_290 = ArtDoc::Visitor<ArtDoc::Group>::vftable;
  local_298 = ArtDoc::Visitor<ArtDoc::ContentObject>::vftable;
  DocumentEdit::LayerVisitor::~LayerVisitor((LayerVisitor *)local_308);
  plVar24 = local_7e0;
  plVar14 = (longlong *)local_7e0[7];
  if (plVar14 != (longlong *)0x0) {
    (**(code **)(*plVar14 + 0x20))(plVar14,plVar14 != local_7e0);
    plVar24[7] = 0;
  }
  return puVar11;
}

