// function: GetBarCode
// address: 1800089b0
// signature: BarCode * __thiscall GetBarCode(void)
// callers: 
// callees: 


/* public: class DocumentBarCode::BarCode & __ptr64 __cdecl
   DocumentBarCode::AddBarCodeAction::GetBarCode(void)const __ptr64 */

BarCode * __thiscall DocumentBarCode::AddBarCodeAction::GetBarCode(AddBarCodeAction *this)

{
                    /* 0x89b0  137
                       ?GetBarCode@AddBarCodeAction@DocumentBarCode@@QEBAAEAVBarCode@2@XZ */
  return *(BarCode **)(this + 0x60);
}


