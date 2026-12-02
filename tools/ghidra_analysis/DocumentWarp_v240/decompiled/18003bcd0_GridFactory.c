// 18003bcd0  GridFactory
// undefined GridFactory(GridFactory * this, __uint64 param_1, __uint64 param_2, vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> * param_3)

/* public: __cdecl DocumentWarp::GridFactory::GridFactory(unsigned __int64,unsigned __int64,class
   std::vector<struct DocumentWarp::GridNode,class std::allocator<struct DocumentWarp::GridNode> >
   && __ptr64) __ptr64 */

GridFactory * __thiscall
DocumentWarp::GridFactory::GridFactory
          (GridFactory *this,__uint64 param_1,__uint64 param_2,
          vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> *param_3)

{
  longlong lVar1;
  void *pvVar2;
  undefined8 *puVar3;
  vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> *pvVar4;
  void *_Memory;
  
                    /* 0x3bcd0  23
                       ??0GridFactory@DocumentWarp@@QEAA@_K0$$QEAV?$vector@UGridNode@DocumentWarp@@V?$allocator@UGridNode@DocumentWarp@@@std@@@std@@@Z
                        */
  puVar3 = (undefined8 *)FUN_18008dd7c(0x80);
  if (puVar3 == (undefined8 *)0x0) {
    puVar3 = (undefined8 *)0x0;
  }
  else {
    *puVar3 = 0;
    puVar3[1] = 0;
    *(undefined4 *)(puVar3 + 1) = 1;
    *(undefined4 *)((longlong)puVar3 + 0xc) = 1;
    *puVar3 = std::_Ref_count_obj2<DocumentWarp::Grid>::vftable;
    Grid::Grid((Grid *)(puVar3 + 2),0);
  }
  *(undefined8 **)this = puVar3 + 2;
  *(undefined8 **)(this + 8) = puVar3;
  this[0x10] = (GridFactory)0x1;
  puVar3[2] = param_1;
  *(__uint64 *)(*(longlong *)this + 8) = param_2;
  lVar1 = *(longlong *)this;
  pvVar4 = (vector<DocumentWarp::GridNode,std::allocator<DocumentWarp::GridNode>_> *)(lVar1 + 0x10);
  if (pvVar4 != param_3) {
    pvVar2 = *(void **)pvVar4;
    if (pvVar2 != (void *)0x0) {
      _Memory = pvVar2;
      if ((0xfff < (ulonglong)(((*(longlong *)(lVar1 + 0x20) - (longlong)pvVar2) / 0xc0) * 0xc0)) &&
         (_Memory = *(void **)((longlong)pvVar2 + -8),
         0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(_Memory);
      *(longlong *)pvVar4 = 0;
      *(undefined8 *)(lVar1 + 0x18) = 0;
      *(undefined8 *)(lVar1 + 0x20) = 0;
    }
    *(longlong *)pvVar4 = *(longlong *)param_3;
    *(undefined8 *)(lVar1 + 0x18) = *(undefined8 *)(param_3 + 8);
    *(undefined8 *)(lVar1 + 0x20) = *(undefined8 *)(param_3 + 0x10);
    *(undefined8 *)param_3 = 0;
    *(undefined8 *)(param_3 + 8) = 0;
    *(undefined8 *)(param_3 + 0x10) = 0;
  }
  return this;
}

