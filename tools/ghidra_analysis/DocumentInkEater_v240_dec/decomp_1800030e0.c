// address: 1800030e0
// name: FUN_1800030e0
// namespace: Global
// signature: undefined __fastcall FUN_1800030e0(undefined8 param_1, longlong param_2, undefined8 * param_3)
// body_size: 380
// --- callers ---
//   1800045c0 FUN_1800045c0
//   1800044b0 FUN_1800044b0
// --- callees ---
//   EXTERNAL:0000000e ConstVisitor<DocumentLayout::Station>
//   EXTERNAL:00000050 ConstVisitorBase
//   180004990 FUN_180004990
//   1800049d0 FUN_1800049d0
//   EXTERNAL:00000005 ~ConstVisitor<DocumentLayout::Station>
//   EXTERNAL:0000004f ~ConstVisitorBase
//   18000d050 __security_check_cookie
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   18000f158  "000140f2"
//   18000f2f0  "0001379a"
//   18000f2a8  "0001375c"
//   18000f150  "000140cc"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_1800030e0(undefined8 param_1,longlong param_2,undefined8 *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  undefined1 auStack_e8 [32];
  undefined **local_c8;
  undefined8 local_c0;
  undefined8 local_b8;
  longlong *plStack_b0;
  undefined ***local_90;
  undefined **local_78;
  undefined **local_70;
  undefined **local_68 [7];
  undefined ***local_30;
  ulonglong local_28;
  
  local_28 = DAT_1800170c0 ^ (ulonglong)auStack_e8;
  if (param_3[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_3[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_b8 = *param_3;
  plVar4 = (longlong *)param_3[1];
  local_c8 = std::
             _Func_impl_no_alloc<`private:_void___cdecl__anon_9E634229::StationCompoundGetter::CollectGridStationCompounds(ArtDoc::Group_const&___ptr64,std::shared_ptr<YAGL::Compound_const_>_const&___ptr64)___ptr64'::`2'::<lambda_1>,bool,DocumentLayout::Station_const&___ptr64>
             ::vftable;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    *(int *)(plVar4 + 1) = (int)plVar4[1] + 1;
    UNLOCK();
  }
  local_90 = &local_c8;
  local_c0 = param_1;
  plStack_b0 = plVar4;
  ArtDoc::ConstVisitorBase::ConstVisitorBase((ConstVisitorBase *)&local_78);
  ArtDoc::ConstVisitor<DocumentLayout::Station>::ConstVisitor<DocumentLayout::Station>
            ((ConstVisitor<DocumentLayout::Station> *)&local_70);
  local_78 = ArtDoc::SimpleVisitor<DocumentLayout::Station_const_>::vftable;
  local_70 = ArtDoc::SimpleVisitor<DocumentLayout::Station_const_>::vftable;
  local_30 = (undefined ***)0x0;
  if (local_90 != (undefined ***)0x0) {
    if (local_90 == &local_c8) {
      local_30 = (undefined ***)(*(code *)(*local_90)[1])(local_90,local_68);
      if (local_90 == (undefined ***)0x0) goto LAB_1800031c7;
      (*(code *)(*local_90)[4])
                (local_90,CONCAT71((int7)((ulonglong)&local_c8 >> 8),local_90 != &local_c8));
    }
    else {
      local_30 = local_90;
    }
    local_90 = (undefined ***)0x0;
  }
LAB_1800031c7:
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  (**(code **)(*(longlong *)(param_2 + 0x20) + 8))((longlong *)(param_2 + 0x20),&local_78);
  if (local_30 != (undefined ***)0x0) {
    (*(code *)(*local_30)[4])
              (local_30,CONCAT71((int7)((ulonglong)local_68 >> 8),local_30 != local_68));
    local_30 = (undefined ***)0x0;
  }
  ArtDoc::ConstVisitor<DocumentLayout::Station>::~ConstVisitor<DocumentLayout::Station>
            ((ConstVisitor<DocumentLayout::Station> *)&local_70);
  ArtDoc::ConstVisitorBase::~ConstVisitorBase((ConstVisitorBase *)&local_78);
  return;
}


