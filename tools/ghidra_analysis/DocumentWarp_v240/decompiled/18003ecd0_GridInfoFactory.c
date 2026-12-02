// 18003ecd0  GridInfoFactory
// undefined GridInfoFactory(GridInfoFactory * this, shared_ptr<DocumentWarp::WarpGrid_const_> * param_1)

/* public: __cdecl DocumentWarp::GridInfoFactory::GridInfoFactory(class std::shared_ptr<class
   DocumentWarp::WarpGrid const > const & __ptr64) __ptr64 */

GridInfoFactory * __thiscall
DocumentWarp::GridInfoFactory::GridInfoFactory
          (GridInfoFactory *this,shared_ptr<DocumentWarp::WarpGrid_const_> *param_1)

{
                    /* 0x3ecd0  26
                       ??0GridInfoFactory@DocumentWarp@@QEAA@AEBV?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@@Z
                        */
  FUN_18003eb50((undefined8 *)this);
  FUN_180011440((undefined8 *)(*(longlong *)this + 200),(undefined8 *)param_1);
  return this;
}

