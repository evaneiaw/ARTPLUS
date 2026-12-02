// 18003ec70  GridInfoFactory
// undefined GridInfoFactory(GridInfoFactory * this, shared_ptr<DocumentWarp::GridInfo_const_> * param_1)

/* public: __cdecl DocumentWarp::GridInfoFactory::GridInfoFactory(class std::shared_ptr<class
   DocumentWarp::GridInfo const > const & __ptr64) __ptr64 */

GridInfoFactory * __thiscall
DocumentWarp::GridInfoFactory::GridInfoFactory
          (GridInfoFactory *this,shared_ptr<DocumentWarp::GridInfo_const_> *param_1)

{
                    /* 0x3ec70  25
                       ??0GridInfoFactory@DocumentWarp@@QEAA@AEBV?$shared_ptr@$$CBVGridInfo@DocumentWarp@@@std@@@Z
                        */
  FUN_18003eb50((undefined8 *)this);
  if (*(undefined8 **)param_1 != (undefined8 *)0x0) {
    FUN_18003ed20(*(void ***)this,*(undefined8 **)param_1);
    FUN_180011440((undefined8 *)(*(longlong *)this + 200),(undefined8 *)(*(longlong *)param_1 + 200)
                 );
  }
  return this;
}

