// function: GetNarrowBarWidth
// address: 180030790
// signature: optional<double> __cdecl GetNarrowBarWidth(BarCode * param_1)
// callers: 180030bc0 FUN_180030bc0
// callees: 1800626d0 FUN_1800626d0; 1800665a4 __RTDynamicCast; 18000fde0 GetParameters; EXTERNAL:00000213 GetNarrowBarWidth


/* class std::optional<double> __cdecl DocumentBarCode::GetNarrowBarWidth(class
   DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetNarrowBarWidth(BarCode *param_1)

{
  double dVar1;
  Parameters *pPVar2;
  NarrowBarWidth *this;
  longlong lVar3;
  double *pdVar4;
  BarCode *in_RDX;
  double dVar5;
  
                    /* 0x30790  170
                       ?GetNarrowBarWidth@DocumentBarCode@@YA?AV?$optional@N@std@@AEBVBarCode@1@@Z
                        */
  pPVar2 = BarCode::GetParameters(in_RDX);
  this = (NarrowBarWidth *)
         __RTDynamicCast(pPVar2,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::NarrowBarWidth::RTTI_Type_Descriptor,0);
  if (this != (NarrowBarWidth *)0x0) {
    lVar3 = BarCodeWrapper::NarrowBarWidth::GetNarrowBarWidth(this);
    if (*(char *)(lVar3 + 8) != '\0') {
      pdVar4 = (double *)BarCodeWrapper::NarrowBarWidth::GetNarrowBarWidth(this);
      dVar5 = FUN_1800626d0();
      dVar1 = *pdVar4;
      param_1[8] = (BarCode)0x1;
      *(double *)param_1 = dVar5 * dVar1;
      return param_1;
    }
  }
  param_1[8] = (BarCode)0x0;
  return param_1;
}


