// 18000b1e0  GridNode
// undefined GridNode(GridNode * this, GridNode * param_1)

/* public: __cdecl DocumentWarp::GridNode::GridNode(struct DocumentWarp::GridNode && __ptr64)
   __ptr64 */

GridNode * __thiscall DocumentWarp::GridNode::GridNode(GridNode *this,GridNode *param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  
                    /* 0xb1e0  27  ??0GridNode@DocumentWarp@@QEAA@$$QEAU01@@Z
                       0xb1e0  28  ??0GridNode@DocumentWarp@@QEAA@AEBU01@@Z */
  uVar1 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)this = *(undefined8 *)param_1;
  *(undefined8 *)(this + 8) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x10) = *(undefined8 *)(param_1 + 0x10);
  *(undefined8 *)(this + 0x18) = uVar1;
  this[0x40] = (GridNode)0x0;
  if (param_1[0x40] != (GridNode)0x0) {
    uVar1 = *(undefined8 *)(param_1 + 0x28);
    *(undefined8 *)(this + 0x20) = *(undefined8 *)(param_1 + 0x20);
    *(undefined8 *)(this + 0x28) = uVar1;
    uVar1 = *(undefined8 *)(param_1 + 0x30);
    uVar2 = *(undefined8 *)(param_1 + 0x38);
    this[0x40] = (GridNode)0x1;
    *(undefined8 *)(this + 0x30) = uVar1;
    *(undefined8 *)(this + 0x38) = uVar2;
  }
  this[0x68] = (GridNode)0x0;
  if (param_1[0x68] != (GridNode)0x0) {
    uVar1 = *(undefined8 *)(param_1 + 0x50);
    *(undefined8 *)(this + 0x48) = *(undefined8 *)(param_1 + 0x48);
    *(undefined8 *)(this + 0x50) = uVar1;
    uVar1 = *(undefined8 *)(param_1 + 0x58);
    uVar2 = *(undefined8 *)(param_1 + 0x60);
    this[0x68] = (GridNode)0x1;
    *(undefined8 *)(this + 0x58) = uVar1;
    *(undefined8 *)(this + 0x60) = uVar2;
  }
  this[0x90] = (GridNode)0x0;
  if (param_1[0x90] != (GridNode)0x0) {
    uVar1 = *(undefined8 *)(param_1 + 0x78);
    *(undefined8 *)(this + 0x70) = *(undefined8 *)(param_1 + 0x70);
    *(undefined8 *)(this + 0x78) = uVar1;
    uVar1 = *(undefined8 *)(param_1 + 0x80);
    uVar2 = *(undefined8 *)(param_1 + 0x88);
    this[0x90] = (GridNode)0x1;
    *(undefined8 *)(this + 0x80) = uVar1;
    *(undefined8 *)(this + 0x88) = uVar2;
  }
  this[0xb8] = (GridNode)0x0;
  if (param_1[0xb8] != (GridNode)0x0) {
    uVar1 = *(undefined8 *)(param_1 + 0xa0);
    *(undefined8 *)(this + 0x98) = *(undefined8 *)(param_1 + 0x98);
    *(undefined8 *)(this + 0xa0) = uVar1;
    uVar1 = *(undefined8 *)(param_1 + 0xa8);
    uVar2 = *(undefined8 *)(param_1 + 0xb0);
    this[0xb8] = (GridNode)0x1;
    *(undefined8 *)(this + 0xa8) = uVar1;
    *(undefined8 *)(this + 0xb0) = uVar2;
  }
  return this;
}

