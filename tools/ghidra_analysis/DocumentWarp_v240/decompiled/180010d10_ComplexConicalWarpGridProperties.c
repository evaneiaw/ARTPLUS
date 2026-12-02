// 180010d10  ComplexConicalWarpGridProperties
// undefined ComplexConicalWarpGridProperties(ComplexConicalWarpGridProperties * this, ComplexConicalWarpGridProperties * param_1)

/* public: __cdecl
   DocumentWarp::ComplexConicalWarpGridProperties::ComplexConicalWarpGridProperties(struct
   DocumentWarp::ComplexConicalWarpGridProperties const & __ptr64) __ptr64 */

ComplexConicalWarpGridProperties * __thiscall
DocumentWarp::ComplexConicalWarpGridProperties::ComplexConicalWarpGridProperties
          (ComplexConicalWarpGridProperties *this,ComplexConicalWarpGridProperties *param_1)

{
  int *piVar1;
  undefined8 uVar2;
  
                    /* 0x10d10  18  ??0ComplexConicalWarpGridProperties@DocumentWarp@@QEAA@AEBU01@@Z
                        */
  *(undefined8 *)this = 0;
  *(undefined8 *)(this + 8) = 0;
  if (*(longlong *)(param_1 + 8) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *(undefined8 *)this = *(undefined8 *)param_1;
  *(undefined8 *)(this + 8) = *(undefined8 *)(param_1 + 8);
  *(undefined4 *)(this + 0x10) = *(undefined4 *)(param_1 + 0x10);
  uVar2 = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x18) = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x20) = uVar2;
  uVar2 = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(this + 0x28) = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(this + 0x30) = uVar2;
  *(undefined8 *)(this + 0x38) = *(undefined8 *)(param_1 + 0x38);
  return this;
}

