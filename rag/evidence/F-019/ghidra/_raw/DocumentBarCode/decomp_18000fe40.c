// function: SetMulticolorSeparations
// address: 18000fe40
// signature: void __thiscall SetMulticolorSeparations(optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> param_1)
// callers: 180047f60 UndoActionSelf; 180047380 DoActionSelf; 180047970 RedoActionSelf; 1800337f0 FUN_1800337f0; 18004a030 FUN_18004a030
// callees: EXTERNAL:0000021a GetType; 180006a10 FUN_180006a10; 1800109b0 FUN_1800109b0; 18000a4c0 FUN_18000a4c0


/* public: void __cdecl DocumentBarCode::BarCode::SetMulticolorSeparations(class std::optional<class
   ArtColor::ColorList<struct ArtColor::ColorSpacePolicy> >) __ptr64 */

void __thiscall DocumentBarCode::BarCode::SetMulticolorSeparations(BarCode *this,longlong param_2)

{
  Type TVar1;
  
                    /* 0xfe40  257
                       ?SetMulticolorSeparations@BarCode@DocumentBarCode@@QEAAXV?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@@Z
                        */
  if (*(char *)(param_2 + 0xc0) != '\0') {
    TVar1 = BarCodeWrapper::Parameters::GetType(*(Parameters **)(this + 0x370));
    if ((TVar1 < 0x1e) && ((0x2a040000U >> (TVar1 & 0x1f) & 1) != 0)) {
      FUN_18000a4c0((longlong)(this + 0x388),param_2);
      goto LAB_18000feb3;
    }
  }
  if (this[0x448] != (BarCode)0x0) {
    FUN_180006a10((longlong)(this + 0x3a8));
    FUN_1800109b0((longlong *)(this + 0x390));
    this[0x448] = (BarCode)0x0;
  }
LAB_18000feb3:
  if (*(char *)(param_2 + 0xc0) != '\0') {
    FUN_180006a10(param_2 + 0x20);
    FUN_1800109b0((longlong *)(param_2 + 8));
  }
  return;
}


