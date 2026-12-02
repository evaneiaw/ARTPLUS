// function: BarCode
// address: 18005d0f0
// signature: undefined __thiscall BarCode(UsedBarcodesListItem * param_1)
// callers: 
// callees: 


/* private: __cdecl BarCode::BarCode(class UsedBarcodesListItem & __ptr64) __ptr64 */

BarCode * __thiscall BarCode::BarCode(BarCode *this,UsedBarcodesListItem *param_1)

{
                    /* 0x5d0f0  7  ??0BarCode@@AEAA@AEAVUsedBarcodesListItem@@@Z */
  *(UsedBarcodesListItem **)(this + 8) = param_1;
  *(undefined ***)this = _vftable_;
  return this;
}


