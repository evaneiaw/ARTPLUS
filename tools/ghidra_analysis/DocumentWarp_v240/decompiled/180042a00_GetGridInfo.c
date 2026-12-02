// 180042a00  GetGridInfo
// shared_ptr<DocumentWarp::GridInfo_const_> GetGridInfo(GridObject * this)

/* public: class std::shared_ptr<class DocumentWarp::GridInfo const > const __cdecl
   DocumentWarp::GridObject::GetGridInfo(void)const __ptr64 */

void __thiscall DocumentWarp::GridObject::GetGridInfo(GridObject *this)

{
  int *piVar1;
  undefined8 *in_RDX;
  
                    /* 0x42a00  120
                       ?GetGridInfo@GridObject@DocumentWarp@@QEBA?BV?$shared_ptr@$$CBVGridInfo@DocumentWarp@@@std@@XZ
                       0x42a00  121
                       ?GetGridInfo@WarpedArt@DocumentWarp@@QEBA?BV?$shared_ptr@$$CBVGridInfo@DocumentWarp@@@std@@XZ
                        */
  *in_RDX = 0;
  in_RDX[1] = 0;
  if (*(longlong *)(this + 0x378) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(this + 0x378) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *in_RDX = *(undefined8 *)(this + 0x370);
  in_RDX[1] = *(undefined8 *)(this + 0x378);
  return;
}

