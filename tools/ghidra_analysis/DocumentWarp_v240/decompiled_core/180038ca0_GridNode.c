// 180038ca0  GridNode
// undefined GridNode(GridNode * this, PointBase<YAGL::MilliPointCoordinateSystem> * param_1)

/* public: __cdecl DocumentWarp::GridNode::GridNode(class YAGL::PointBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64) __ptr64 */

GridNode * __thiscall
DocumentWarp::GridNode::GridNode
          (GridNode *this,PointBase<YAGL::MilliPointCoordinateSystem> *param_1)

{
  undefined8 uVar1;
  
                    /* 0x38ca0  29
                       ??0GridNode@DocumentWarp@@QEAA@AEBV?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z
                        */
  uVar1 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)this = *(undefined8 *)param_1;
  *(undefined8 *)(this + 8) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x10) = *(undefined8 *)(param_1 + 0x10);
  *(undefined8 *)(this + 0x18) = uVar1;
  this[0x40] = (GridNode)0x0;
  this[0x68] = (GridNode)0x0;
  this[0x90] = (GridNode)0x0;
  this[0xb8] = (GridNode)0x0;
  return this;
}

