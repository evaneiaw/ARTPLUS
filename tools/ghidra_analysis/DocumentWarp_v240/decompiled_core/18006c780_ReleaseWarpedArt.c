// 18006c780  ReleaseWarpedArt
// vector<ArtDoc::ContentObject*___ptr64,std::allocator<ArtDoc::ContentObject*___ptr64>_> ReleaseWarpedArt(Content * param_1, function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)> param_2)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* class std::vector<class ArtDoc::ContentObject * __ptr64,class std::allocator<class
   ArtDoc::ContentObject * __ptr64> > __cdecl DocumentWarp::ReleaseWarpedArt(class ArtDoc::Content &
   __ptr64,class std::function<bool __cdecl(class ArtDoc::ContentObject const & __ptr64)>) */

longlong * __cdecl
DocumentWarp::ReleaseWarpedArt(longlong *param_1,longlong *param_2,longlong *param_3)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  ContentObject *pCVar4;
  undefined8 *puVar5;
  longlong lVar6;
  longlong *plVar7;
  void *_Memory;
  bool bVar8;
  Layer *pLVar9;
  Group *pGVar10;
  ContentObject *pCVar11;
  shared_ptr<DocumentEdit::ObjectContainer> *psVar12;
  undefined8 *puVar13;
  undefined8 *puVar14;
  undefined1 auStack_208 [32];
  undefined4 local_1e8;
  ContentObject *local_1e0;
  ContentObject *local_1d8;
  undefined8 *local_1d0;
  undefined8 *puStack_1c8;
  longlong local_1c0;
  longlong *local_1b8;
  longlong *local_1b0;
  longlong *local_1a8;
  Group *local_1a0;
  ContentObject local_198 [8];
  longlong *local_190;
  ContentObject local_188 [8];
  longlong *local_180;
  undefined **local_178;
  undefined8 **local_170;
  undefined ***local_140;
  ContentObject local_138 [56];
  undefined8 local_100;
  VisitorBase local_f8 [8];
  longlong local_f0 [7];
  longlong *local_b8;
  longlong local_b0 [7];
  longlong *local_78;
  void *local_70 [5];
  ulonglong local_48;
  
                    /* 0x6c780  154
                       ?ReleaseWarpedArt@DocumentWarp@@YA?AV?$vector@PEAVContentObject@ArtDoc@@V?$allocator@PEAVContentObject@ArtDoc@@@std@@@std@@AEAVContent@ArtDoc@@V?$function@$$A6A_NAEBVContentObject@ArtDoc@@@Z@3@@Z
                        */
  local_48 = DAT_1800d04c0 ^ (ulonglong)auStack_208;
  *param_1 = 0;
  param_1[1] = 0;
  param_1[2] = 0;
  local_1e8 = 1;
  local_1d0 = (undefined8 *)0x0;
  puStack_1c8 = (undefined8 *)0x0;
  local_1c0 = 0;
  local_1d8 = (ContentObject *)&local_178;
  local_178 = std::
              _Func_impl_no_alloc<`class_std::vector<ArtDoc::ContentObject*___ptr64,std::allocator<ArtDoc::ContentObject*___ptr64>_>___cdecl_DocumentWarp::ReleaseWarpedArt(ArtDoc::Content&___ptr64,std::function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)>)'::`2'::<lambda_1>,void,ArtDoc::ContentObject&___ptr64>
              ::vftable;
  local_170 = &local_1d0;
  local_140 = &local_178;
  local_1e0 = local_138;
  local_100 = 0;
  puVar13 = (undefined8 *)param_3[7];
  local_1b8 = param_3;
  local_1b0 = param_1;
  local_1a8 = param_3;
  if (puVar13 != (undefined8 *)0x0) {
    local_100 = (**(code **)*puVar13)(puVar13,local_138);
  }
  FUN_1800691f0(local_f8,(longlong *)local_138,(longlong *)&local_178);
  (**(code **)(*param_2 + 0x10))(param_2,local_f8);
  puVar13 = puStack_1c8;
  puVar14 = local_1d0;
  if (local_1d0 != puStack_1c8) {
    do {
      pCVar4 = (ContentObject *)*puVar14;
      pLVar9 = FUN_180054c40((longlong)pCVar4);
      if (pLVar9 != (Layer *)0x0) {
        bVar8 = ArtDoc::ContainsClippingObject((Group *)pLVar9);
        if (bVar8) {
          pGVar10 = (Group *)FUN_18008dd7c(0x370);
          local_1a0 = pGVar10;
          if (pGVar10 == (Group *)0x0) {
            pGVar10 = (Group *)0x0;
          }
          else {
            ArtDoc::Group::Group(pGVar10,0x1ff);
            *(undefined ***)pGVar10 = ArtDoc::Group::vftable;
            *(undefined ***)(pGVar10 + 0x20) = ArtDoc::Group::vftable;
          }
          pCVar11 = DocumentEdit::InsertNewObjectAfter((ContentObject *)pGVar10,pCVar4,true);
          puVar5 = (undefined8 *)param_1[1];
          local_1e0 = pCVar11;
          if (puVar5 == (undefined8 *)param_1[2]) {
            FUN_180068d00(param_1,puVar5,(__uint64 *)&local_1e0);
          }
          else {
            *puVar5 = pCVar11;
            param_1[1] = param_1[1] + 8;
          }
          lVar6 = *(longlong *)(pLVar9 + 0x360);
          while (lVar6 != 0) {
            psVar12 = (shared_ptr<DocumentEdit::ObjectContainer> *)
                      DocumentEdit::ExtractObjectFromParent(local_198);
            DocumentEdit::InsertObjectOnTop(psVar12,(Group *)pCVar11,true);
            plVar7 = local_190;
            if (local_190 != (longlong *)0x0) {
              LOCK();
              plVar1 = local_190 + 1;
              lVar6 = *plVar1;
              *(int *)plVar1 = (int)*plVar1 + -1;
              UNLOCK();
              if ((int)lVar6 == 1) {
                (**(code **)*local_190)(local_190);
                LOCK();
                piVar2 = (int *)((longlong)plVar7 + 0xc);
                iVar3 = *piVar2;
                *piVar2 = *piVar2 + -1;
                UNLOCK();
                if (iVar3 == 1) {
                  (**(code **)(*plVar7 + 8))(plVar7);
                }
              }
            }
            lVar6 = *(longlong *)(pLVar9 + 0x360);
          }
        }
        else {
          lVar6 = *(longlong *)(pLVar9 + 0x360);
          while (lVar6 != 0) {
            psVar12 = (shared_ptr<DocumentEdit::ObjectContainer> *)
                      DocumentEdit::ExtractObjectFromParent(local_188);
            pCVar11 = DocumentEdit::InsertObjectBefore(psVar12,pCVar4,true);
            plVar7 = local_180;
            if (local_180 != (longlong *)0x0) {
              LOCK();
              plVar1 = local_180 + 1;
              lVar6 = *plVar1;
              *(int *)plVar1 = (int)*plVar1 + -1;
              UNLOCK();
              if ((int)lVar6 == 1) {
                (**(code **)*local_180)(local_180);
                LOCK();
                piVar2 = (int *)((longlong)plVar7 + 0xc);
                iVar3 = *piVar2;
                *piVar2 = *piVar2 + -1;
                UNLOCK();
                if (iVar3 == 1) {
                  (**(code **)(*plVar7 + 8))(plVar7);
                }
              }
            }
            puVar5 = (undefined8 *)param_1[1];
            local_1d8 = pCVar11;
            if (puVar5 == (undefined8 *)param_1[2]) {
              FUN_180068d00(param_1,puVar5,(__uint64 *)&local_1d8);
            }
            else {
              *puVar5 = pCVar11;
              param_1[1] = param_1[1] + 8;
            }
            lVar6 = *(longlong *)(pLVar9 + 0x360);
          }
        }
      }
      DocumentEdit::Delete(pCVar4);
      puVar14 = puVar14 + 1;
    } while (puVar14 != puVar13);
    param_3 = local_1b8;
  }
  FUN_180055a80((longlong)local_70);
  _Memory = local_70[0];
  local_70[0] = (void *)0x0;
  free(_Memory);
  if (local_78 != (longlong *)0x0) {
    (**(code **)(*local_78 + 0x20))
              (local_78,CONCAT71((int7)((ulonglong)local_b0 >> 8),local_78 != local_b0));
    local_78 = (longlong *)0x0;
  }
  if (local_b8 != (longlong *)0x0) {
    (**(code **)(*local_b8 + 0x20))
              (local_b8,CONCAT71((int7)((ulonglong)local_f0 >> 8),local_b8 != local_f0));
    local_b8 = (longlong *)0x0;
  }
  ArtDoc::VisitorBase::~VisitorBase(local_f8);
  if (local_1d0 != (undefined8 *)0x0) {
    puVar13 = local_1d0;
    if ((0xfff < (ulonglong)((local_1c0 - (longlong)local_1d0 >> 3) * 8)) &&
       (puVar13 = (undefined8 *)local_1d0[-1],
       0x1f < (ulonglong)((longlong)local_1d0 + (-8 - (longlong)puVar13)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar13);
    local_1d0 = (undefined8 *)0x0;
    puStack_1c8 = (undefined8 *)0x0;
    local_1c0 = 0;
  }
  plVar7 = (longlong *)param_3[7];
  if (plVar7 != (longlong *)0x0) {
    (**(code **)(*plVar7 + 0x20))(plVar7,plVar7 != param_3);
    param_3[7] = 0;
  }
  return param_1;
}

