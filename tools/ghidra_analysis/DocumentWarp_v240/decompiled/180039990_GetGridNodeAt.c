// 180039990  GetGridNodeAt
// GridNode * GetGridNodeAt(Grid * this, __uint64 param_1, __uint64 param_2)

/* public: struct DocumentWarp::GridNode const & __ptr64 __cdecl
   DocumentWarp::Grid::GetGridNodeAt(unsigned __int64,unsigned __int64)const __ptr64 */

GridNode * __thiscall
DocumentWarp::Grid::GetGridNodeAt(Grid *this,__uint64 param_1,__uint64 param_2)

{
                    /* 0x39990  122  ?GetGridNodeAt@Grid@DocumentWarp@@QEBAAEBUGridNode@2@_K0@Z
                       0x39990  125
                       ?GetNodePointAt@Grid@DocumentWarp@@QEBAAEBV?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@_K0@Z
                        */
  return (GridNode *)
         ((param_1 * *(longlong *)(this + 8) + param_2) * 0xc0 + *(longlong *)(this + 0x10));
}

