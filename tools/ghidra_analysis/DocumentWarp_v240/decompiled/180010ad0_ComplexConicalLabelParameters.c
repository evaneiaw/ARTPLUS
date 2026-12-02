// 180010ad0  ComplexConicalLabelParameters
// undefined ComplexConicalLabelParameters(ComplexConicalLabelParameters * this, ComplexConicalLabelParameters * param_1)

/* public: __cdecl DocumentWarp::ComplexConicalLabelParameters::ComplexConicalLabelParameters(struct
   DocumentWarp::ComplexConicalLabelParameters && __ptr64) __ptr64 */

ComplexConicalLabelParameters * __thiscall
DocumentWarp::ComplexConicalLabelParameters::ComplexConicalLabelParameters
          (ComplexConicalLabelParameters *this,ComplexConicalLabelParameters *param_1)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  
                    /* 0x10ad0  14  ??0ComplexConicalLabelParameters@DocumentWarp@@QEAA@$$QEAU01@@Z
                        */
  _eh_vector_copy_constructor_iterator_
            (this,param_1,0x10,2,(_func_void_void_ptr_void_ptr *)&LAB_1800106d0,
             ComplexConicalWarpGridProperties::~ComplexConicalWarpGridProperties);
  uVar1 = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(param_1 + 0x30) = 0;
  uVar2 = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(param_1 + 0x28) = 0;
  uVar3 = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(param_1 + 0x20) = 0;
  *(undefined8 *)(this + 0x20) = uVar3;
  *(undefined8 *)(this + 0x28) = uVar2;
  *(undefined8 *)(this + 0x30) = uVar1;
  *(undefined8 *)(this + 0x38) = *(undefined8 *)(param_1 + 0x38);
  return this;
}

