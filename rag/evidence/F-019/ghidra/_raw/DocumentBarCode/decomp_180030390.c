// function: SetMulticolorOverprint
// address: 180030390
// signature: void __cdecl SetMulticolorOverprint(Content * param_1, function<bool___cdecl(DocumentBarCode::BarCode_const&___ptr64)> * param_2, bool param_3)
// callers: 
// callees: 180046a20 ~ParametersAction; 180065574 FUN_180065574; 1800655b0 free; EXTERNAL:00000019 GetActionList; 180046630 ParametersAction; EXTERNAL:00000018 DoAction


/* void __cdecl DocumentBarCode::SetMulticolorOverprint(class ArtDoc::Content & __ptr64,class
   std::function<bool __cdecl(class DocumentBarCode::BarCode const & __ptr64)> const & __ptr64,bool)
    */

void __cdecl
DocumentBarCode::SetMulticolorOverprint
          (Content *param_1,function<bool___cdecl(DocumentBarCode::BarCode_const&___ptr64)> *param_2
          ,bool param_3)

{
  undefined8 *puVar1;
  ParametersAction *pPVar2;
  ActionList *pAVar3;
  ParametersAction *local_res20;
  ParametersAction *local_58;
  ParametersAction **local_50;
  undefined1 local_48 [56];
  undefined8 local_10;
  
                    /* 0x30390  256
                       ?SetMulticolorOverprint@DocumentBarCode@@YAXAEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVBarCode@DocumentBarCode@@@Z@std@@_N@Z
                        */
  pPVar2 = (ParametersAction *)FUN_180065574(0xa8);
  local_58 = pPVar2;
  if (pPVar2 == (ParametersAction *)0x0) {
    local_res20 = (ParametersAction *)0x0;
  }
  else {
    local_50 = (ParametersAction **)local_48;
    local_10 = 0;
    puVar1 = *(undefined8 **)(param_2 + 0x38);
    if (puVar1 != (undefined8 *)0x0) {
      local_10 = (**(code **)*puVar1)(puVar1,local_48);
    }
    ParametersAction::ParametersAction(pPVar2,param_1,local_48);
    *(undefined ***)pPVar2 = _anon_51BF89FB::MulticolorOverprintAction::vftable;
    pPVar2[0xa0] = (ParametersAction)param_3;
    local_res20 = pPVar2;
  }
  local_50 = &local_res20;
  pAVar3 = ArtDoc::Action::GetActionList((Action *)local_res20);
  local_58 = local_res20;
  local_res20 = (ParametersAction *)0x0;
  ArtDoc::ActionList::DoAction(pAVar3,&local_58);
  pPVar2 = local_res20;
  if (local_res20 != (ParametersAction *)0x0) {
    ParametersAction::~ParametersAction(local_res20);
    free(pPVar2);
  }
  return;
}


