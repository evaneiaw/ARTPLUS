
/* private: void __cdecl DocumentVariableData::Barcode::RegenerateBarcode(class
   DocumentBarCode::BarCode & __ptr64) __ptr64 */

void __thiscall DocumentVariableData::Barcode::RegenerateBarcode(Barcode *this,BarCode *param_1)

{
  Mode MVar1;
  
                    /* 0x1be90  296
                       ?RegenerateBarcode@Barcode@DocumentVariableData@@AEAAXAEAVBarCode@DocumentBarCode@@@Z
                        */
  MVar1 = Object::GetMode((Object *)this);
  if ((MVar1 == 0) || (MVar1 != 1)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00018001beaf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DocumentBarCode::Direct::Regenerate(param_1);
  return;
}

