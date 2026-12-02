// function: GetNarrowBarRatio
// address: 180030700
// signature: optional<double> __cdecl GetNarrowBarRatio(BarCode * param_1)
// callers: 
// callees: EXTERNAL:000001c7 GetNarrowToWideRatio; 1800665a4 __RTDynamicCast; 18000fde0 GetParameters


/* class std::optional<double> __cdecl DocumentBarCode::GetNarrowBarRatio(class
   DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetNarrowBarRatio(BarCode *param_1)

{
  Parameters *pPVar1;
  NarrowBarRatio *this;
  longlong lVar2;
  undefined8 *puVar3;
  BarCode *in_RDX;
  
                    /* 0x30700  169
                       ?GetNarrowBarRatio@DocumentBarCode@@YA?AV?$optional@N@std@@AEBVBarCode@1@@Z
                        */
  pPVar1 = BarCode::GetParameters(in_RDX);
  this = (NarrowBarRatio *)
         __RTDynamicCast(pPVar1,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::NarrowBarRatio::RTTI_Type_Descriptor,0);
  if (this != (NarrowBarRatio *)0x0) {
    lVar2 = BarCodeWrapper::NarrowBarRatio::GetNarrowToWideRatio(this);
    if (*(char *)(lVar2 + 8) != '\0') {
      puVar3 = (undefined8 *)BarCodeWrapper::NarrowBarRatio::GetNarrowToWideRatio(this);
      param_1[8] = (BarCode)0x1;
      *(undefined8 *)param_1 = *puVar3;
      return param_1;
    }
  }
  param_1[8] = (BarCode)0x0;
  return param_1;
}


