// 18003be20  WarpGridFactory
// undefined WarpGridFactory(WarpGridFactory * this, shared_ptr<DocumentWarp::Grid_const_> * param_1, shared_ptr<DocumentWarp::Grid_const_> * param_2)

/* public: __cdecl DocumentWarp::WarpGridFactory::WarpGridFactory(class std::shared_ptr<class
   DocumentWarp::Grid const > const & __ptr64,class std::shared_ptr<class DocumentWarp::Grid const >
   const & __ptr64) __ptr64 */

WarpGridFactory * __thiscall
DocumentWarp::WarpGridFactory::WarpGridFactory
          (WarpGridFactory *this,shared_ptr<DocumentWarp::Grid_const_> *param_1,
          shared_ptr<DocumentWarp::Grid_const_> *param_2)

{
  undefined8 *puVar1;
  
                    /* 0x3be20  34
                       ??0WarpGridFactory@DocumentWarp@@QEAA@AEBV?$shared_ptr@$$CBVGrid@DocumentWarp@@@std@@0@Z
                        */
  puVar1 = (undefined8 *)FUN_18008dd7c(0x38);
  if (puVar1 == (undefined8 *)0x0) {
    puVar1 = (undefined8 *)0x0;
  }
  else {
    *puVar1 = 0;
    puVar1[1] = 0;
    *(undefined4 *)(puVar1 + 1) = 1;
    *(undefined4 *)((longlong)puVar1 + 0xc) = 1;
    *puVar1 = std::_Ref_count_obj2<DocumentWarp::WarpGrid>::vftable;
    WarpGrid::WarpGrid((WarpGrid *)(puVar1 + 2),0);
  }
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 **)this = puVar1 + 2;
  *(undefined8 **)(this + 8) = puVar1;
  this[0x10] = (WarpGridFactory)0x1;
  FUN_180011440(puVar1 + 2,(undefined8 *)param_1);
  FUN_180011440((undefined8 *)(*(longlong *)this + 0x10),(undefined8 *)param_2);
  return this;
}

