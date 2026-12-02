// 180042ab0  SetGridInfo
// void SetGridInfo(GridObject * this, shared_ptr<DocumentWarp::GridInfo_const_> * param_1)

/* public: void __cdecl DocumentWarp::GridObject::SetGridInfo(class std::shared_ptr<class
   DocumentWarp::GridInfo const > const & __ptr64) __ptr64 */

void __thiscall
DocumentWarp::GridObject::SetGridInfo
          (GridObject *this,shared_ptr<DocumentWarp::GridInfo_const_> *param_1)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  undefined8 uVar5;
  longlong lVar6;
  
                    /* 0x42ab0  157
                       ?SetGridInfo@GridObject@DocumentWarp@@QEAAXAEBV?$shared_ptr@$$CBVGridInfo@DocumentWarp@@@std@@@Z
                        */
  if (*(longlong *)(param_1 + 8) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  plVar4 = *(longlong **)(this + 0x378);
  uVar5 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)(this + 0x370) = *(undefined8 *)param_1;
  *(undefined8 *)(this + 0x378) = uVar5;
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return;
}

