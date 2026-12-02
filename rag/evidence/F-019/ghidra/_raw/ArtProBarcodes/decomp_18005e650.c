// function: SelectBarCode
// address: 18005e650
// signature: Object * __thiscall SelectBarCode(jobstr * param_1, BarCode * param_2)
// callers: 
// callees: EXTERNAL:00000029 jobGetSpahan; EXTERNAL:000000b1 select; EXTERNAL:000000b0 deselectAll


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: class ArtDB::Object * __ptr64 __cdecl BarCodesController::SelectBarCode(struct jobstr *
   __ptr64,class BarCode const & __ptr64) __ptr64 */

Object * __thiscall
BarCodesController::SelectBarCode(BarCodesController *this,jobstr *param_1,BarCode *param_2)

{
  Object *pOVar1;
  SpatialTree *pSVar2;
  Object *pOVar3;
  
                    /* 0x5e650  716
                       ?SelectBarCode@BarCodesController@@QEAAPEAVObject@ArtDB@@PEAUjobstr@@AEBVBarCode@@@Z
                        */
  pOVar1 = (Object *)(*(undefined8 **)(param_2 + 8))[1];
  _DAT_18009ddc8 = (Object *)**(undefined8 **)(param_2 + 8);
  pOVar3 = _DAT_18009ddc8;
  if (pOVar1 != (Object *)0x0) {
    pOVar3 = pOVar1;
  }
  pSVar2 = jobGetSpahan(param_1);
  ArtDB::deselectAll(pSVar2);
  ArtDB::select(pOVar3,true);
  return pOVar3;
}


