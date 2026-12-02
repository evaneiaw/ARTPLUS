// function: Create
// address: 18001f060
// signature: unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> __cdecl Create(void)
// callers: 
// callees: 180065574 FUN_180065574; 18001eac0 BarCodeModule


/* public: static class std::unique_ptr<class ArtDoc::Module,struct std::default_delete<class
   ArtDoc::Module> > __cdecl DocumentBarCode::BarCodeModule::Create(void) */

void __cdecl DocumentBarCode::BarCodeModule::Create(void)

{
  BarCodeModule *this;
  longlong *plVar1;
  longlong *in_RCX;
  
                    /* 0x1f060  123
                       ?Create@BarCodeModule@DocumentBarCode@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ
                        */
  this = (BarCodeModule *)FUN_180065574(0x28);
  if (this == (BarCodeModule *)0x0) {
    plVar1 = (longlong *)0x0;
  }
  else {
    plVar1 = (longlong *)BarCodeModule(this);
  }
  if (plVar1 == (longlong *)0x0) {
    *in_RCX = 0;
    return;
  }
  *in_RCX = (longlong)*(int *)(*plVar1 + 4) + (longlong)plVar1;
  return;
}


