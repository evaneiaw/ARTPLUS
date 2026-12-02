// function: GetQRErrorCorrection
// address: 18002b7f0
// signature: optional<BarCodeWrapper::QRErrorCorrection::ErrorCorrection> __cdecl GetQRErrorCorrection(BarCode * param_1)
// callers: 
// callees: 1800665a4 __RTDynamicCast; 18000fde0 GetParameters; EXTERNAL:000001dc GetErrorCorrection


/* class std::optional<enum BarCodeWrapper::QRErrorCorrection::ErrorCorrection> __cdecl
   DocumentBarCode::GetQRErrorCorrection(class DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetQRErrorCorrection(BarCode *param_1)

{
  ErrorCorrection EVar1;
  Parameters *pPVar2;
  QRErrorCorrection *this;
  BarCode *in_RDX;
  
                    /* 0x2b7f0  176
                       ?GetQRErrorCorrection@DocumentBarCode@@YA?AV?$optional@W4ErrorCorrection@QRErrorCorrection@BarCodeWrapper@@@std@@AEBVBarCode@1@@Z
                        */
  pPVar2 = BarCode::GetParameters(in_RDX);
  this = (QRErrorCorrection *)
         __RTDynamicCast(pPVar2,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::QRErrorCorrection::RTTI_Type_Descriptor,0);
  if (this == (QRErrorCorrection *)0x0) {
    param_1[4] = (BarCode)0x0;
    return param_1;
  }
  EVar1 = BarCodeWrapper::QRErrorCorrection::GetErrorCorrection(this);
  *(ErrorCorrection *)param_1 = EVar1;
  param_1[4] = (BarCode)0x1;
  return param_1;
}


