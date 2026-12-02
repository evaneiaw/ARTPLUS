// function: BarCode
// address: 18000dc30
// signature: undefined __thiscall BarCode(Parameters * param_1)
// callers: 1800293f0 FUN_1800293f0; 180006460 AddBarCodeAction; 1800337f0 FUN_1800337f0; 18004a030 FUN_18004a030
// callees: EXTERNAL:0000011a Group; 18000bda0 FUN_18000bda0


/* public: __cdecl DocumentBarCode::BarCode::BarCode(class BarCodeWrapper::Parameters const &
   __ptr64) __ptr64 */

BarCode * __thiscall DocumentBarCode::BarCode::BarCode(BarCode *this,Parameters *param_1)

{
                    /* 0xdc30  11
                       ??0BarCode@DocumentBarCode@@QEAA@AEBVParameters@BarCodeWrapper@@@Z */
  ArtDoc::Group::Group((Group *)this,0x9d);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  (**(code **)(*(longlong *)param_1 + 8))(param_1,this + 0x370);
  *(undefined8 *)(this + 0x380) = 0;
  this[0x448] = (BarCode)0x0;
  this[0x450] = (BarCode)0x0;
  FUN_18000bda0((longlong)(this + 0x458),5);
  return this;
}


