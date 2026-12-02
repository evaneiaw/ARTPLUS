// 180010cc0  ComplexConicalWarpGridProperties
// undefined ComplexConicalWarpGridProperties(ComplexConicalWarpGridProperties * this, ComplexConicalWarpGridProperties * param_1)

/* public: __cdecl
   DocumentWarp::ComplexConicalWarpGridProperties::ComplexConicalWarpGridProperties(struct
   DocumentWarp::ComplexConicalWarpGridProperties && __ptr64) __ptr64 */

ComplexConicalWarpGridProperties * __thiscall
DocumentWarp::ComplexConicalWarpGridProperties::ComplexConicalWarpGridProperties
          (ComplexConicalWarpGridProperties *this,ComplexConicalWarpGridProperties *param_1)

{
  undefined8 uVar1;
  
                    /* 0x10cc0  17
                       ??0ComplexConicalWarpGridProperties@DocumentWarp@@QEAA@$$QEAU01@@Z */
  *(undefined8 *)this = 0;
  *(undefined8 *)(this + 8) = 0;
  *(undefined8 *)this = *(undefined8 *)param_1;
  *(undefined8 *)(this + 8) = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)param_1 = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  *(undefined4 *)(this + 0x10) = *(undefined4 *)(param_1 + 0x10);
  uVar1 = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x18) = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x20) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(this + 0x28) = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(this + 0x30) = uVar1;
  *(undefined8 *)(this + 0x38) = *(undefined8 *)(param_1 + 0x38);
  return this;
}

