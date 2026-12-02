// 18003f1e0  SetWarpGrid
// GridInfoFactory * SetWarpGrid(GridInfoFactory * this, shared_ptr<DocumentWarp::WarpGrid_const_> * param_1)

/* public: class DocumentWarp::GridInfoFactory & __ptr64 __cdecl
   DocumentWarp::GridInfoFactory::SetWarpGrid(class std::shared_ptr<class DocumentWarp::WarpGrid
   const > const & __ptr64) __ptr64 */

GridInfoFactory * __thiscall
DocumentWarp::GridInfoFactory::SetWarpGrid
          (GridInfoFactory *this,shared_ptr<DocumentWarp::WarpGrid_const_> *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong *local_18;
  longlong *local_10;
  
                    /* 0x3f1e0  164
                       ?SetWarpGrid@GridInfoFactory@DocumentWarp@@QEAAAEAV12@AEBV?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@@Z
                        */
  if (*(longlong *)this == 0) {
    local_10 = (longlong *)FUN_18008dd7c(0xe8);
    if (local_10 == (longlong *)0x0) {
      local_10 = (longlong *)0x0;
    }
    else {
      *local_10 = 0;
      local_10[1] = 0;
      *(undefined4 *)(local_10 + 1) = 1;
      *(undefined4 *)((longlong)local_10 + 0xc) = 1;
      *local_10 = (longlong)std::_Ref_count_obj2<DocumentWarp::GridInfo>::vftable;
      local_10[2] = 0;
      local_10[3] = 0;
      local_10[4] = 0;
      local_10[5] = 0xf;
      *(undefined1 *)(local_10 + 2) = 0;
      local_10[6] = 0;
      local_10[7] = 0;
      *(undefined1 *)(local_10 + 8) = 0;
      *(undefined1 *)(local_10 + 0xb) = 0;
      *(undefined1 *)(local_10 + 0xe) = 0;
      *(undefined1 *)(local_10 + 0x11) = 0;
      *(undefined1 *)(local_10 + 0x14) = 0;
      *(undefined1 *)(local_10 + 0x17) = 0;
      *(undefined1 *)(local_10 + 0x1a) = 0;
      local_10[0x1b] = 0;
      local_10[0x1c] = 0;
    }
    local_18 = local_10 + 2;
    FUN_1800113c0((undefined8 *)this,&local_18);
    plVar5 = local_10;
    if (local_10 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_10 + 1;
      lVar4 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*local_10)(local_10);
        LOCK();
        piVar2 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_10 + 8))();
        }
      }
    }
  }
  FUN_180011440((undefined8 *)(*(longlong *)this + 200),(undefined8 *)param_1);
  return this;
}

