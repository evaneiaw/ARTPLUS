// 180038cd0  GridNode
// undefined GridNode(GridNode * this, PointBase<YAGL::MilliPointCoordinateSystem> * param_1, optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> * param_2, optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> * param_3, optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> * param_4, optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> * param_5)

/* public: __cdecl DocumentWarp::GridNode::GridNode(class YAGL::PointBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64,class std::optional<class
   YAGL::PointBase<struct YAGL::MilliPointCoordinateSystem> > const & __ptr64,class
   std::optional<class YAGL::PointBase<struct YAGL::MilliPointCoordinateSystem> > const &
   __ptr64,class std::optional<class YAGL::PointBase<struct YAGL::MilliPointCoordinateSystem> >
   const & __ptr64,class std::optional<class YAGL::PointBase<struct
   YAGL::MilliPointCoordinateSystem> > const & __ptr64) __ptr64 */

GridNode * __thiscall
DocumentWarp::GridNode::GridNode
          (GridNode *this,PointBase<YAGL::MilliPointCoordinateSystem> *param_1,
          optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> *param_2,
          optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> *param_3,
          optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> *param_4,
          optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_> *param_5)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
                    /* 0x38cd0  30
                       ??0GridNode@DocumentWarp@@QEAA@AEBV?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@AEBV?$optional@V?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@std@@111@Z
                        */
  uVar1 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)this = *(undefined8 *)param_1;
  *(undefined8 *)(this + 8) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x10) = *(undefined8 *)(param_1 + 0x10);
  *(undefined8 *)(this + 0x18) = uVar1;
  this[0x40] = (GridNode)0x0;
  if (param_2[0x20] != (optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_>)0x0) {
    uVar1 = *(undefined8 *)(param_2 + 8);
    *(undefined8 *)(this + 0x20) = *(undefined8 *)param_2;
    *(undefined8 *)(this + 0x28) = uVar1;
    uVar1 = *(undefined8 *)(param_2 + 0x10);
    uVar2 = *(undefined8 *)(param_2 + 0x18);
    this[0x40] = (GridNode)0x1;
    *(undefined8 *)(this + 0x30) = uVar1;
    *(undefined8 *)(this + 0x38) = uVar2;
  }
  this[0x68] = (GridNode)0x0;
  if (param_3[0x20] != (optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_>)0x0) {
    uVar1 = *(undefined8 *)(param_3 + 8);
    *(undefined8 *)(this + 0x48) = *(undefined8 *)param_3;
    *(undefined8 *)(this + 0x50) = uVar1;
    uVar1 = *(undefined8 *)(param_3 + 0x10);
    uVar2 = *(undefined8 *)(param_3 + 0x18);
    this[0x68] = (GridNode)0x1;
    *(undefined8 *)(this + 0x58) = uVar1;
    *(undefined8 *)(this + 0x60) = uVar2;
  }
  this[0x90] = (GridNode)0x0;
  if (param_4[0x20] != (optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_>)0x0) {
    uVar1 = *(undefined8 *)(param_4 + 8);
    *(undefined8 *)(this + 0x70) = *(undefined8 *)param_4;
    *(undefined8 *)(this + 0x78) = uVar1;
    uVar1 = *(undefined8 *)(param_4 + 0x10);
    uVar2 = *(undefined8 *)(param_4 + 0x18);
    this[0x90] = (GridNode)0x1;
    *(undefined8 *)(this + 0x80) = uVar1;
    *(undefined8 *)(this + 0x88) = uVar2;
  }
  this[0xb8] = (GridNode)0x0;
  if (param_5[0x20] != (optional<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_>)0x0) {
    uVar1 = *(undefined8 *)(param_5 + 8);
    *(undefined8 *)(this + 0x98) = *(undefined8 *)param_5;
    *(undefined8 *)(this + 0xa0) = uVar1;
    uVar1 = *(undefined8 *)(param_5 + 0x10);
    uVar2 = *(undefined8 *)(param_5 + 0x18);
    this[0xb8] = (GridNode)0x1;
    *(undefined8 *)(this + 0xa8) = uVar1;
    *(undefined8 *)(this + 0xb0) = uVar2;
  }
  return this;
}

