// 180010b50  ComplexConicalLabelParameters
// undefined ComplexConicalLabelParameters(ComplexConicalLabelParameters * this, ComplexConicalLabelParameters * param_1)

/* public: __cdecl DocumentWarp::ComplexConicalLabelParameters::ComplexConicalLabelParameters(struct
   DocumentWarp::ComplexConicalLabelParameters const & __ptr64) __ptr64 */

ComplexConicalLabelParameters * __thiscall
DocumentWarp::ComplexConicalLabelParameters::ComplexConicalLabelParameters
          (ComplexConicalLabelParameters *this,ComplexConicalLabelParameters *param_1)

{
  ComplexConicalLabelParameters *pCVar1;
  void *pvVar2;
  ulonglong uVar3;
  void *pvVar4;
  void *pvVar5;
  
                    /* 0x10b50  15  ??0ComplexConicalLabelParameters@DocumentWarp@@QEAA@AEBU01@@Z */
  _eh_vector_copy_constructor_iterator_
            (this,param_1,0x10,2,(_func_void_void_ptr_void_ptr *)&LAB_180010700,
             ComplexConicalWarpGridProperties::~ComplexConicalWarpGridProperties);
  pCVar1 = this + 0x20;
  *(ulonglong *)pCVar1 = 0;
  *(undefined8 *)(this + 0x28) = 0;
  *(undefined8 *)(this + 0x30) = 0;
  uVar3 = *(longlong *)(param_1 + 0x28) - *(longlong *)(param_1 + 0x20) >> 6;
  if (uVar3 != 0) {
    if (0x3ffffffffffffff < uVar3) {
                    /* WARNING: Subroutine does not return */
      FUN_18000eaa0();
    }
    FUN_1800143f0((ulonglong *)pCVar1,uVar3);
    pvVar4 = *(void **)pCVar1;
    pvVar2 = *(void **)(param_1 + 0x28);
    for (pvVar5 = *(void **)(param_1 + 0x20); pvVar5 != pvVar2;
        pvVar5 = (void *)((longlong)pvVar5 + 0x40)) {
      _eh_vector_copy_constructor_iterator_
                (pvVar4,pvVar5,0x20,2,(_func_void_void_ptr_void_ptr *)&LAB_18000abd0,
                 _guard_check_icall);
      pvVar4 = (void *)((longlong)pvVar4 + 0x40);
    }
    *(void **)(this + 0x28) = pvVar4;
  }
  *(undefined8 *)(this + 0x38) = *(undefined8 *)(param_1 + 0x38);
  return this;
}

