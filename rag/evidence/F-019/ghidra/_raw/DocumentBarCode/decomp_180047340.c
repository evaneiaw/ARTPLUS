// function: ConvertMulticolorSeparationsSelf
// address: 180047340
// signature: optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> __thiscall ConvertMulticolorSeparationsSelf(BarCode * param_1, optional<class_ArtColor::ColorList<struct_ArtColor::ColorSpacePolicy>_> * param_2)
// callers: 
// callees: 18000ce00 FUN_18000ce00


/* protected: virtual class std::optional<class ArtColor::ColorList<struct
   ArtColor::ColorSpacePolicy> > __cdecl
   DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf(class
   DocumentBarCode::BarCode const & __ptr64,class std::optional<class ArtColor::ColorList<struct
   ArtColor::ColorSpacePolicy> > const & __ptr64) __ptr64 */

BarCode * __thiscall
DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf
          (ParametersAction *this,BarCode *param_1,
          optional<class_ArtColor::ColorList<struct_ArtColor::ColorSpacePolicy>_> *param_2)

{
  longlong in_R9;
  
                    /* 0x47340  120
                       ?ConvertMulticolorSeparationsSelf@ParametersAction@DocumentBarCode@@MEAA?AV?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@AEBVBarCode@2@AEBV34@@Z
                        */
  param_1[0xc0] = (BarCode)0x0;
  if (*(char *)(in_R9 + 0xc0) != '\0') {
    FUN_18000ce00((longlong)param_1,in_R9);
    param_1[0xc0] = (BarCode)0x1;
  }
  return param_1;
}


