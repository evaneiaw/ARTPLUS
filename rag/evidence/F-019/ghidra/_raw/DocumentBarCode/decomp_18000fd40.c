// function: GetMulticolorSeparations
// address: 18000fd40
// signature: optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> * __thiscall GetMulticolorSeparations(void)
// callers: 180040760 FUN_180040760; 1800598c0 FUN_1800598c0; 180051760 FUN_180051760; 18005b600 Regenerate; 18005ac40 FUN_18005ac40
// callees: 


/* public: class std::optional<class ArtColor::ColorList<struct ArtColor::ColorSpacePolicy> > const
   & __ptr64 __cdecl DocumentBarCode::BarCode::GetMulticolorSeparations(void)const __ptr64 */

optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> * __thiscall
DocumentBarCode::BarCode::GetMulticolorSeparations(BarCode *this)

{
                    /* 0xfd40  167
                       ?GetMulticolorSeparations@BarCode@DocumentBarCode@@QEBAAEBV?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@XZ
                        */
  return (optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> *)(this + 0x388);
}


