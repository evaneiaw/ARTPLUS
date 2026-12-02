// 18003bfa0  WarpGridFactory
// undefined WarpGridFactory(WarpGridFactory * this, __uint64 param_1, __uint64 param_2, vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> * param_3, vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> * param_4)

/* public: __cdecl DocumentWarp::WarpGridFactory::WarpGridFactory(unsigned __int64,unsigned
   __int64,class std::vector<struct DocumentWarp::GridNode,class std::allocator<struct
   DocumentWarp::GridNode> > && __ptr64,class std::vector<struct DocumentWarp::GridNode,class
   std::allocator<struct DocumentWarp::GridNode> > && __ptr64) __ptr64 */

WarpGridFactory * __thiscall
DocumentWarp::WarpGridFactory::WarpGridFactory
          (WarpGridFactory *this,__uint64 param_1,__uint64 param_2,
          vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> *param_3,
          vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> *param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  GridFactory *pGVar6;
  longlong *local_60;
  longlong *local_50;
  GridFactory local_48 [8];
  longlong *local_40;
  GridFactory local_30 [8];
  longlong *local_28;
  
                    /* 0x3bfa0  36
                       ??0WarpGridFactory@DocumentWarp@@QEAA@_K0$$QEAV?$vector@UGridNode@DocumentWarp@@V?$allocator@UGridNode@DocumentWarp@@@std@@@std@@1@Z
                        */
  puVar5 = (undefined8 *)FUN_18008dd7c(0x38);
  if (puVar5 == (undefined8 *)0x0) {
    puVar5 = (undefined8 *)0x0;
  }
  else {
    *puVar5 = 0;
    puVar5[1] = 0;
    *(undefined4 *)(puVar5 + 1) = 1;
    *(undefined4 *)((longlong)puVar5 + 0xc) = 1;
    *puVar5 = std::_Ref_count_obj2<DocumentWarp::WarpGrid>::vftable;
    WarpGrid::WarpGrid((WarpGrid *)(puVar5 + 2),0);
  }
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 **)this = puVar5 + 2;
  *(undefined8 **)(this + 8) = puVar5;
  this[0x10] = (WarpGridFactory)0x1;
  pGVar6 = (GridFactory *)GridFactory::GridFactory(local_48,param_1,param_2,param_3);
  puVar5 = (undefined8 *)GridFactory::Get(pGVar6);
  FUN_1800113c0(*(undefined8 **)this,puVar5);
  if (local_60 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_60 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_60)(local_60);
      LOCK();
      piVar2 = (int *)((longlong)local_60 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_60 + 8))(local_60);
      }
    }
  }
  if (local_40 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_40 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_40)(local_40);
      LOCK();
      piVar2 = (int *)((longlong)local_40 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_40 + 8))(local_40);
      }
    }
  }
  pGVar6 = (GridFactory *)GridFactory::GridFactory(local_30,param_1,param_2,param_4);
  puVar5 = (undefined8 *)GridFactory::Get(pGVar6);
  FUN_1800113c0((undefined8 *)(*(longlong *)this + 0x10),puVar5);
  if (local_50 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_50 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_50)(local_50);
      LOCK();
      piVar2 = (int *)((longlong)local_50 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_50 + 8))(local_50);
      }
    }
  }
  if (local_28 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_28 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_28)(local_28);
      LOCK();
      piVar2 = (int *)((longlong)local_28 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_28 + 8))(local_28);
      }
    }
  }
  return this;
}

