// function: GetDataMatrixSymbolSize
// address: 18005db90
// signature: optional<BarCodeWrapper::DataMatrixParameters::SymbolSize> __cdecl GetDataMatrixSymbolSize(BarCode * param_1)
// callers: 
// callees: 1800665a4 __RTDynamicCast; 18000fde0 GetParameters; EXTERNAL:000001b3 GetSymbolSize


/* class std::optional<enum BarCodeWrapper::DataMatrixParameters::SymbolSize> __cdecl
   DocumentBarCode::GetDataMatrixSymbolSize(class DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetDataMatrixSymbolSize(BarCode *param_1)

{
  SymbolSize SVar1;
  Parameters *pPVar2;
  DataMatrixParameters *this;
  BarCode *in_RDX;
  
                    /* 0x5db90  147
                       ?GetDataMatrixSymbolSize@DocumentBarCode@@YA?AV?$optional@W4SymbolSize@DataMatrixParameters@BarCodeWrapper@@@std@@AEBVBarCode@1@@Z
                        */
  pPVar2 = BarCode::GetParameters(in_RDX);
  this = (DataMatrixParameters *)
         __RTDynamicCast(pPVar2,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::DataMatrixParameters::RTTI_Type_Descriptor,0);
  if (this == (DataMatrixParameters *)0x0) {
    param_1[4] = (BarCode)0x0;
    return param_1;
  }
  SVar1 = BarCodeWrapper::DataMatrixParameters::GetSymbolSize(this);
  *(SymbolSize *)param_1 = SVar1;
  param_1[4] = (BarCode)0x1;
  return param_1;
}


