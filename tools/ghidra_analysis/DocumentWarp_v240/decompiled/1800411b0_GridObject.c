// 1800411b0  GridObject
// undefined GridObject(GridObject * this, shared_ptr<DocumentWarp::GridInfo_const_> param_1)

/* public: __cdecl DocumentWarp::GridObject::GridObject(class std::shared_ptr<class
   DocumentWarp::GridInfo const >) __ptr64 */

GridObject * __thiscall DocumentWarp::GridObject::GridObject(GridObject *this,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
                    /* 0x411b0  32
                       ??0GridObject@DocumentWarp@@QEAA@V?$shared_ptr@$$CBVGridInfo@DocumentWarp@@@std@@@Z
                        */
  ArtDoc::Group::Group((Group *)this,0x85);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(undefined8 *)(this + 0x370) = 0;
  *(undefined8 *)(this + 0x378) = 0;
  if (param_2[1] != 0) {
    LOCK();
    piVar1 = (int *)(param_2[1] + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *(undefined8 *)(this + 0x370) = *param_2;
  *(undefined8 *)(this + 0x378) = param_2[1];
  this[0x380] = (GridObject)0x0;
  FUN_18003f9c0((longlong)(this + 0x388),3);
  plVar4 = (longlong *)param_2[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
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
  return this;
}

