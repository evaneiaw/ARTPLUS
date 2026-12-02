// function: AddCheckDigit
// address: 18005c920
// signature: void __cdecl AddCheckDigit(Content * param_1, function<bool___cdecl(DocumentBarCode::BarCode_const&___ptr64)> param_2, bool param_3)
// callers: 
// callees: 18002b370 FUN_18002b370; 180008be0 FUN_180008be0; EXTERNAL:00000019 GetActionList; 180065574 FUN_180065574; EXTERNAL:00000018 DoAction; 180065a40 __security_check_cookie


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentBarCode::AddCheckDigit(class ArtDoc::Content & __ptr64,class
   std::function<bool __cdecl(class DocumentBarCode::BarCode const & __ptr64)>,bool) */

void __cdecl DocumentBarCode::AddCheckDigit(undefined8 param_1,longlong *param_2,undefined1 param_3)

{
  undefined8 *puVar1;
  longlong *plVar2;
  ParametersAction *pPVar3;
  ActionList *pAVar4;
  bool bVar5;
  undefined1 auStack_108 [32];
  ParametersAction *local_e8;
  Action *local_e0;
  ParametersAction *local_d8;
  ParametersAction **local_d0;
  longlong *local_c8;
  longlong local_c0 [7];
  undefined8 local_88;
  undefined **local_78;
  undefined1 local_70;
  undefined ***local_40;
  ulonglong local_38;
  
                    /* 0x5c920  103
                       ?AddCheckDigit@DocumentBarCode@@YAXAEAVContent@ArtDoc@@V?$function@$$A6A_NAEBVBarCode@DocumentBarCode@@@Z@std@@_N@Z
                        */
  local_38 = DAT_1800a5440 ^ (ulonglong)auStack_108;
  bVar5 = false;
  local_e0 = (Action *)((ulonglong)local_e0 & 0xffffffff00000000);
  local_c8 = param_2;
  pPVar3 = (ParametersAction *)FUN_180065574(0xe0);
  local_e8 = (ParametersAction *)0x0;
  local_d8 = pPVar3;
  if (pPVar3 != (ParametersAction *)0x0) {
    local_78 = std::
               _Func_impl_no_alloc<`void___cdecl_DocumentBarCode::AddCheckDigit(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentBarCode::BarCode_const&___ptr64)>,bool)'::`2'::<lambda_1>,std::shared_ptr<BarCodeWrapper::Parameters>,DocumentBarCode::BarCode_const&___ptr64,BarCodeWrapper::Parameters_const&___ptr64>
               ::vftable;
    local_40 = &local_78;
    bVar5 = true;
    local_e0 = (Action *)CONCAT44(local_e0._4_4_,1);
    local_d0 = (ParametersAction **)local_c0;
    local_88 = 0;
    puVar1 = (undefined8 *)param_2[7];
    local_70 = param_3;
    if (puVar1 != (undefined8 *)0x0) {
      local_88 = (**(code **)*puVar1)(puVar1,local_c0);
    }
    local_e8 = FUN_18002b370(pPVar3,param_1,local_c0,(longlong)&local_78);
  }
  if ((bVar5) && (local_40 != (undefined ***)0x0)) {
    (*(code *)(*local_40)[4])
              (local_40,CONCAT71((int7)((ulonglong)&local_78 >> 8),local_40 != &local_78));
  }
  local_d0 = &local_e8;
  pAVar4 = ArtDoc::Action::GetActionList((Action *)local_e8);
  local_e0 = (Action *)local_e8;
  local_e8 = (ParametersAction *)0x0;
  ArtDoc::ActionList::DoAction(pAVar4,&local_e0);
  if (local_e8 != (ParametersAction *)0x0) {
    (*(code *)**(undefined8 **)local_e8)(local_e8,1);
  }
  plVar2 = (longlong *)param_2[7];
  if (plVar2 != (longlong *)0x0) {
    (**(code **)(*plVar2 + 0x20))(plVar2,plVar2 != param_2);
    param_2[7] = 0;
  }
  return;
}


