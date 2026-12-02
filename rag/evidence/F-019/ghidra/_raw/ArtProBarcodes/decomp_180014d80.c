// function: SetBarCode
// address: 180014d80
// signature: void __thiscall SetBarCode(BarQR * param_1)
// callers: 
// callees: 18001a590 operator=


/* public: void __cdecl QRBarData::SetBarCode(class BarQR const & __ptr64) __ptr64 */

void __thiscall QRBarData::SetBarCode(QRBarData *this,BarQR *param_1)

{
                    /* 0x14d80  718  ?SetBarCode@QRBarData@@QEAAXAEBVBarQR@@@Z */
  BarQR::operator=((BarQR *)(this + 0x10),param_1);
  return;
}


