// 18003a8f0  SetWarpGrid
// void SetWarpGrid(Content * param_1, function<bool___cdecl(DocumentWarp::GridObject_const&___ptr64)> * param_2, shared_ptr<DocumentWarp::WarpGrid_const_> * param_3)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentWarp::SetWarpGrid(class ArtDoc::Content & __ptr64,class std::function<bool
   __cdecl(class DocumentWarp::GridObject const & __ptr64)> const & __ptr64,class
   std::shared_ptr<class DocumentWarp::WarpGrid const > const & __ptr64) */

void __cdecl
DocumentWarp::SetWarpGrid
          (Content *param_1,function<bool___cdecl(DocumentWarp::GridObject_const&___ptr64)> *param_2
          ,shared_ptr<DocumentWarp::WarpGrid_const_> *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  GridObject *this;
  longlong lVar4;
  longlong *plVar5;
  undefined8 *puVar6;
  ActionList *pAVar7;
  Layer *pLVar8;
  Layer *pLVar9;
  shared_ptr<DocumentWarp::WarpGrid_const_> *psVar10;
  ConstVisitor<class_DocumentWarp::GridObject> *pCVar11;
  shared_ptr<YAGL::Compound_const_> *psVar12;
  shared_ptr<DocumentWarp::Grid_const_> *psVar13;
  undefined8 *puVar14;
  undefined8 *puVar15;
  undefined1 auStackY_228 [32];
  Action *local_1e8;
  Action *local_1e0;
  undefined8 *local_1d8;
  undefined8 *puStack_1d0;
  longlong local_1c8;
  undefined8 local_1c0;
  undefined8 local_1b8;
  GridInfo *local_1b0;
  longlong *local_1a8;
  undefined **local_1a0;
  function<bool___cdecl(DocumentWarp::GridObject_const&___ptr64)> *local_198;
  undefined8 **local_190;
  undefined ***local_168;
  Action **local_160;
  ContentAction *local_158;
  undefined1 local_150 [8];
  longlong *local_148;
  longlong *local_138;
  longlong *local_128;
  undefined **local_120 [7];
  undefined ***local_e8;
  undefined **local_e0 [7];
  undefined ***local_a8;
  undefined **local_98;
  undefined **local_90;
  undefined **local_88 [7];
  undefined ***local_50;
  ulonglong local_48;
  
                    /* 0x3a8f0  163
                       ?SetWarpGrid@DocumentWarp@@YAXAEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVGridObject@DocumentWarp@@@Z@std@@AEBV?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@5@@Z
                        */
  local_48 = DAT_1800d04c0 ^ (ulonglong)auStackY_228;
  local_1d8 = (undefined8 *)0x0;
  puStack_1d0 = (undefined8 *)0x0;
  local_1c8 = 0;
  local_1a0 = std::
              _Func_impl_no_alloc<`void___cdecl_DocumentWarp::SetWarpGrid(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentWarp::GridObject_const&___ptr64)>_const&___ptr64,std::shared_ptr<DocumentWarp::WarpGrid_const_>_const&___ptr64)'::`2'::<lambda_1>,bool,DocumentWarp::GridObject&___ptr64>
              ::vftable;
  local_190 = &local_1d8;
  local_168 = &local_1a0;
  local_198 = param_2;
  ArtDoc::VisitorBase::VisitorBase((VisitorBase *)&local_98);
  local_98 = ArtDoc::SimpleVisitor<DocumentWarp::GridObject>::vftable;
  local_90 = ArtDoc::SimpleVisitor<DocumentWarp::GridObject>::vftable;
  local_50 = (undefined ***)0x0;
  if (local_168 != (undefined ***)0x0) {
    if (local_168 == &local_1a0) {
      local_50 = (undefined ***)(*(code *)(*local_168)[1])(local_168,local_88);
      if (local_168 == (undefined ***)0x0) goto LAB_18003a9d3;
      (*(code *)(*local_168)[4])
                (local_168,CONCAT71((int7)((ulonglong)&local_1a0 >> 8),local_168 != &local_1a0));
    }
    else {
      local_50 = local_168;
    }
    local_168 = (undefined ***)0x0;
  }
LAB_18003a9d3:
  (**(code **)(*(longlong *)param_1 + 0x10))(param_1,&local_98);
  puVar14 = puStack_1d0;
  if (local_1d8 != puStack_1d0) {
    local_160 = &local_1e0;
    puVar15 = local_1d8;
    do {
      this = (GridObject *)*puVar15;
      puVar6 = (undefined8 *)FUN_18003a500(local_150,this,param_3);
      local_158 = (ContentAction *)FUN_18008dd7c(0xd0);
      if (local_158 == (ContentAction *)0x0) {
        local_1e0 = (Action *)0x0;
      }
      else {
        local_1c0 = *puVar6;
        local_1b8 = puVar6[1];
        *puVar6 = 0;
        puVar6[1] = 0;
        local_120[0] = std::
                       _Func_impl_no_alloc<`void___cdecl_DocumentWarp::SetWarpGrid(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentWarp::GridObject_const&___ptr64)>_const&___ptr64,std::shared_ptr<DocumentWarp::WarpGrid_const_>_const&___ptr64)'::`6'::<lambda_3>,void,DocumentWarp::GridObject*___ptr64,std::shared_ptr<DocumentWarp::GridInfo_const_>_>
                       ::vftable;
        local_e8 = local_120;
        local_e0[0] = std::
                      _Func_impl_no_alloc<`void___cdecl_DocumentWarp::SetWarpGrid(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentWarp::GridObject_const&___ptr64)>_const&___ptr64,std::shared_ptr<DocumentWarp::WarpGrid_const_>_const&___ptr64)'::`6'::<lambda_2>,std::shared_ptr<DocumentWarp::GridInfo_const_>,DocumentWarp::GridObject*___ptr64>
                      ::vftable;
        local_a8 = local_e0;
        local_1e0 = (Action *)
                    FUN_180039dd0(local_158,(ContentObject *)this,(longlong *)local_e0,
                                  (longlong *)local_120,&local_1c0,0x10,0x80);
      }
      pAVar7 = ArtDoc::Action::GetActionList(local_1e0);
      local_1e8 = local_1e0;
      local_1e0 = (Action *)0x0;
      ArtDoc::ActionList::DoAction(pAVar7,&local_1e8);
      if (local_1e0 != (Action *)0x0) {
        (*(code *)**(undefined8 **)local_1e0)(local_1e0,1);
      }
      plVar5 = local_148;
      if (local_148 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_148 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*local_148)(local_148);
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
      pLVar8 = FUN_180054ce0((longlong)this);
      pLVar9 = FUN_180054c40((longlong)this);
      pCVar11 = (ConstVisitor<class_DocumentWarp::GridObject> *)&local_1b0;
      GridObject::GetGridInfo(this);
      psVar10 = GridInfo::GetWarpGrid(local_1b0);
      pCVar11 = ArtDoc::ConstVisitor<DocumentWarp::GridObject>::operator=
                          (*(ConstVisitor<DocumentWarp::GridObject> **)psVar10,pCVar11);
      psVar12 = (shared_ptr<YAGL::Compound_const_> *)Grid::GetBoundaryCompound(*(Grid **)pCVar11);
      FUN_18003ae70((longlong)pLVar9,psVar12);
      plVar5 = local_138;
      if (local_138 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_138 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*local_138)(local_138);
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
      psVar10 = GridInfo::GetWarpGrid(local_1b0);
      psVar13 = WarpGrid::GetDestination(*(WarpGrid **)psVar10);
      psVar12 = (shared_ptr<YAGL::Compound_const_> *)Grid::GetBoundaryCompound(*(Grid **)psVar13);
      FUN_18003ae70((longlong)pLVar8,psVar12);
      plVar5 = local_128;
      if (local_128 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_128 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*local_128)(local_128);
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
      plVar5 = local_1a8;
      if (local_1a8 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_1a8 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 == 1) {
          (**(code **)*local_1a8)(local_1a8);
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
      puVar15 = puVar15 + 1;
    } while (puVar15 != puVar14);
  }
  if (local_50 != (undefined ***)0x0) {
    (*(code *)(*local_50)[4])
              (local_50,CONCAT71((int7)((ulonglong)local_88 >> 8),local_50 != local_88));
    local_50 = (undefined ***)0x0;
  }
  local_90 = ArtDoc::Visitor<DocumentWarp::GridObject>::_vftable_;
  ArtDoc::VisitorBase::~VisitorBase((VisitorBase *)&local_98);
  if (local_1d8 != (undefined8 *)0x0) {
    puVar14 = local_1d8;
    if ((0xfff < (local_1c8 - (longlong)local_1d8 & 0xfffffffffffffff8U)) &&
       (puVar14 = (undefined8 *)local_1d8[-1],
       0x1f < (ulonglong)((longlong)local_1d8 + (-8 - (longlong)puVar14)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar14);
  }
  return;
}

