// 18003bb30  GridFactory
// undefined GridFactory(GridFactory * this, shared_ptr<DocumentWarp::Grid_const_> * param_1)

/* public: __cdecl DocumentWarp::GridFactory::GridFactory(class std::shared_ptr<class
   DocumentWarp::Grid const > const & __ptr64) __ptr64 */

GridFactory * __thiscall
DocumentWarp::GridFactory::GridFactory
          (GridFactory *this,shared_ptr<DocumentWarp::Grid_const_> *param_1)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  GridNode *pGVar4;
  longlong lVar5;
  longlong lVar6;
  undefined8 uVar7;
  longlong *plVar8;
  void *pvVar9;
  undefined8 *puVar10;
  
                    /* 0x3bb30  22
                       ??0GridFactory@DocumentWarp@@QEAA@AEBV?$shared_ptr@$$CBVGrid@DocumentWarp@@@std@@@Z
                        */
  puVar10 = (undefined8 *)FUN_18008dd7c(0x80);
  if (puVar10 == (undefined8 *)0x0) {
    puVar10 = (undefined8 *)0x0;
  }
  else {
    *puVar10 = 0;
    puVar10[1] = 0;
    *(undefined4 *)(puVar10 + 1) = 1;
    *(undefined4 *)((longlong)puVar10 + 0xc) = 1;
    *puVar10 = std::_Ref_count_obj2<DocumentWarp::Grid>::vftable;
    Grid::Grid((Grid *)(puVar10 + 2),0);
  }
  *(undefined8 **)this = puVar10 + 2;
  *(undefined8 **)(this + 8) = puVar10;
  this[0x10] = (GridFactory)0x0;
  puVar10[2] = **(undefined8 **)param_1;
  *(undefined8 *)(*(longlong *)this + 8) = *(undefined8 *)(*(longlong *)param_1 + 8);
  puVar10 = (undefined8 *)(*(longlong *)param_1 + 0x10);
  if ((undefined8 *)(*(longlong *)this + 0x10) != puVar10) {
    pGVar4 = (GridNode *)*puVar10;
    FUN_18003b1d0((undefined8 *)(*(longlong *)this + 0x10),pGVar4,
                  (*(longlong *)(*(longlong *)param_1 + 0x18) - (longlong)pGVar4) / 0xc0);
  }
  *(undefined1 *)(*(longlong *)this + 0x28) = *(undefined1 *)(*(longlong *)param_1 + 0x28);
  *(undefined1 *)(*(longlong *)this + 0x29) = *(undefined1 *)(*(longlong *)param_1 + 0x29);
  lVar5 = *(longlong *)param_1;
  lVar6 = *(longlong *)this;
  if (*(longlong *)(lVar5 + 0x38) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(lVar5 + 0x38) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  uVar7 = *(undefined8 *)(lVar5 + 0x38);
  *(undefined8 *)(lVar6 + 0x30) = *(undefined8 *)(lVar5 + 0x30);
  plVar8 = *(longlong **)(lVar6 + 0x38);
  *(undefined8 *)(lVar6 + 0x38) = uVar7;
  if (plVar8 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar8 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar8)(plVar8);
      LOCK();
      piVar1 = (int *)((longlong)plVar8 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar8 + 8))(plVar8);
      }
    }
  }
  puVar10 = (undefined8 *)(*(longlong *)param_1 + 0x40);
  if ((undefined8 *)(*(longlong *)this + 0x40) != puVar10) {
    pvVar9 = (void *)*puVar10;
    FUN_18003b400((undefined8 *)(*(longlong *)this + 0x40),pvVar9,
                  *(longlong *)(*(longlong *)param_1 + 0x48) - (longlong)pvVar9 >> 4);
  }
  puVar10 = (undefined8 *)(*(longlong *)param_1 + 0x58);
  if ((undefined8 *)(*(longlong *)this + 0x58) != puVar10) {
    pvVar9 = (void *)*puVar10;
    FUN_18003b400((undefined8 *)(*(longlong *)this + 0x58),pvVar9,
                  *(longlong *)(*(longlong *)param_1 + 0x60) - (longlong)pvVar9 >> 4);
  }
  return this;
}

