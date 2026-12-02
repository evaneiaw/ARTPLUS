// function: SetMulticolorSeparations
// address: 1800304a0
// signature: void __cdecl SetMulticolorSeparations(BarCode * param_1, optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> param_2)
// callers: 
// callees: 180046590 ParametersAction; 18002f920 FUN_18002f920; 180065574 FUN_180065574; 18000cbb0 FUN_18000cbb0; 180006a10 FUN_180006a10; 1800109b0 FUN_1800109b0


/* void __cdecl DocumentBarCode::SetMulticolorSeparations(class DocumentBarCode::BarCode &
   __ptr64,class std::optional<class ArtColor::ColorList<struct ArtColor::ColorSpacePolicy> >) */

void __cdecl DocumentBarCode::SetMulticolorSeparations(BarCode *param_1,longlong param_2)

{
  ParametersAction *this;
  bool bVar1;
  ParametersAction *local_res18;
  ParametersAction *local_res20;
  undefined1 local_e0 [8];
  longlong local_d8 [3];
  undefined1 local_c0 [160];
  char local_20;
  
                    /* 0x304a0  258
                       ?SetMulticolorSeparations@DocumentBarCode@@YAXAEAVBarCode@1@V?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@@Z
                        */
  this = (ParametersAction *)FUN_180065574(0x168);
  local_res20 = this;
  if (this == (ParametersAction *)0x0) {
    local_res18 = (ParametersAction *)0x0;
  }
  else {
    local_20 = 0;
    bVar1 = *(char *)(param_2 + 0xc0) != '\0';
    if (bVar1) {
      FUN_18000cbb0((longlong)local_e0,param_2);
    }
    local_20 = bVar1;
    ParametersAction::ParametersAction(this,param_1);
    *(undefined ***)this = _anon_51BF89FB::MulticolorSeparationsAction::vftable;
    this[0x160] = (ParametersAction)0x0;
    if (local_20 != '\0') {
      FUN_18000cbb0((longlong)(this + 0xa0),(longlong)local_e0);
      this[0x160] = (ParametersAction)0x1;
    }
    local_res18 = this;
    if (local_20 != '\0') {
      FUN_180006a10((longlong)local_c0);
      FUN_1800109b0(local_d8);
    }
  }
  FUN_18002f920(&local_res18);
  if (*(char *)(param_2 + 0xc0) != '\0') {
    FUN_180006a10(param_2 + 0x20);
    FUN_1800109b0((longlong *)(param_2 + 8));
  }
  return;
}


