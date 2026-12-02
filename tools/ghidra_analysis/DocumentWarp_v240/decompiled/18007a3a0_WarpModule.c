// 18007a3a0  WarpModule
// undefined WarpModule(WarpModule * this)

/* public: __cdecl DocumentWarp::WarpModule::WarpModule(void) __ptr64 */

WarpModule * __thiscall DocumentWarp::WarpModule::WarpModule(WarpModule *this)

{
  int in_EDX;
  
                    /* 0x7a3a0  37  ??0WarpModule@DocumentWarp@@QEAA@XZ */
  if (in_EDX != 0) {
    *(undefined1 **)this = &_vbtable_;
    ArtDoc::Module::Module((Module *)(this + 0x10));
  }
  *(undefined ***)(this + *(int *)(*(longlong *)this + 4)) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)this + 4) + -4) =
       *(int *)(*(longlong *)this + 4) + -0x10;
  FUN_180064290();
  FUN_18005f630();
  FUN_180064aa0();
  return this;
}

