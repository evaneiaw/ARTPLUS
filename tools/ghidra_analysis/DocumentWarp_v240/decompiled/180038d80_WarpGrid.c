// 180038d80  WarpGrid
// undefined WarpGrid(WarpGrid * this, Key param_1)

/* public: __cdecl DocumentWarp::WarpGrid::WarpGrid(class DocumentWarp::WarpGrid::Key) __ptr64 */

WarpGrid * __thiscall DocumentWarp::WarpGrid::WarpGrid(WarpGrid *this)

{
                    /* 0x38d80  33  ??0WarpGrid@DocumentWarp@@QEAA@VKey@01@@Z */
  *(undefined8 *)this = 0;
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 *)this = 0;
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 *)(this + 0x10) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  *(undefined8 *)(this + 0x10) = 0;
  *(undefined8 *)(this + 0x18) = 0;
  this[0x20] = (WarpGrid)0x0;
  this[0x22] = (WarpGrid)0x0;
  return this;
}

