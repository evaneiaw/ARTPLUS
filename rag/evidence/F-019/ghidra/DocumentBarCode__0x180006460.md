---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180006460
funcao: DocumentBarCode::AddBarCodeAction::AddBarCodeAction(Content&, Layer*, Transformation, Type, string, optional<string>, optional<Margins>)
nome: Ghidra `AddBarCodeAction` (namespace demangled)
confianca: alta
xrefs: [0x1800665a4, 0x180008be0, 0x18000dc30, 0x180006950, 0x180006210, 0x180065574, 0x180062040, 0x180065a40]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::AddBarCodeAction::AddBarCodeAction(Content&, Layer*, Transformation, Type, string, optional<string>, optional<Margins>)

**Endereço:** `0x180006460`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `undefined __thiscall AddBarCodeAction(Content * param_1, Layer * param_2, TransformationBase<YAGL::MilliPointCoordinateSystem> * param_3, Type * param_4, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_5, optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_> param_6, optional<DocumentBarCode::Margins> * param_7)`  
**Confiança:** alta

## Interpretação

Construtor do comando "Add Barcode": deriva de ArtDoc::ContentAction (tipo 0x10), chama BarCodeWrapper::CreateParameters, GetMinimumSupportedVersion/SetVersion, SetCode, SetClearAreaMargins/Margins, SetTransformation e Parameters::Validate. É a operação canônica de inserção de um barcode novo no documento.

## Xrefs

- chamadores: ``
- chamados: `EXTERNAL:0000021d CreateParameters; 1800665a4 __RTDynamicCast; 180008be0 FUN_180008be0; EXTERNAL:0000021b GetMinimumSupportedVersion; EXTERNAL:00000223 Margins; 18000dc30 BarCode; EXTERNAL:00000221 SetVersion; EXTERNAL:0000015e SetTransformation; 180006950 FUN_180006950; 180006210 FUN_180006210; EXTERNAL:00000220 SetClearAreaMargins; EXTERNAL:0000021c Validate; EXTERNAL:00000222 SetCode; EXTERNAL:00000166 ContentAction; 180065574 FUN_180065574; 180062040 FUN_180062040; 180065a40 __security_check_cookie`

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: __cdecl DocumentBarCode::AddBarCodeAction::AddBarCodeAction(class ArtDoc::Content &
   __ptr64,class ArtDoc::Layer * __ptr64,class YAGL::TransformationBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64,enum BarCodeWrapper::Type const & __ptr64,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64,class std::optional<class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> > >,class std::optional<struct DocumentBarCode::Margins> const & __ptr64)
   __ptr64 */

AddBarCodeAction * __thiscall
DocumentBarCode::AddBarCodeAction::AddBarCodeAction
          (AddBarCodeAction *this,undefined8 param_1,undefined8 param_2,
          TransformationBase<YAGL::MilliPointCoordinateSystem> *param_3,undefined8 param_4,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_5,longlong *param_7
          ,double *param_8)

{
  longlong *plVar1;
  int *piVar2;
  longlong lVar3;
  Parameters *this_00;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar4;
  ClearArea *this_01;
  longlong *plVar5;
  int iVar6;
  BarCode *this_02;
  undefined8 *puVar7;
  undefined8 uVar8;
  undefined1 auStackY_158 [32];
  Parameters *local_120;
  longlong *local_118;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *local_110;
  AddBarCodeAction *local_108;
  ClearArea *local_100;
  longlong *plStack_f8;
  double local_f0;
  double local_e8;
  double local_e0;
  AddBarCodeAction *local_d8;
  longlong *local_d0;
  BarCode *local_c8;
  undefined8 local_c0;
  longlong *local_b8;
  Margins local_b0 [40];
  undefined **local_88 [7];
  undefined ***local_50;
  ulonglong local_48;
  
                    /* 0x6460  9
                       ??0AddBarCodeAction@DocumentBarCode@@QEAA@AEAVContent@ArtDoc@@PEAVLayer@3@AEBV?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@AEBW4Type@BarCodeWrapper@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$optional@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@AEBV?$optional@UMargins@DocumentBarCode@@@std@@@Z
                        */
  local_48 = DAT_1800a5440 ^ (ulonglong)auStackY_158;
  local_d0 = param_7;
  uVar8 = 0;
  local_110 = param_3;
  local_d8 = this;
  ArtDoc::ContentAction::ContentAction((ContentAction *)this,param_1,0x10);
  *(undefined ***)this = _vftable_;
  *(undefined8 *)(this + 0x60) = 0;
  *(undefined8 *)(this + 0x68) = param_2;
  local_108 = this + 0x70;
  this[0x90] = (AddBarCodeAction)0x0;
  if ((char)param_7[4] != '\0') {
    FUN_180006210((undefined8 *)local_108,param_7);
    this[0x90] = (AddBarCodeAction)0x1;
  }
  this[0x98] = (AddBarCodeAction)0x0;
  BarCodeWrapper::CreateParameters((Type)&local_120);
  this_00 = local_120;
  iVar6 = BarCodeWrapper::GetMinimumSupportedVersion(local_120);
  BarCodeWrapper::Parameters::SetVersion(this_00,iVar6);
  BarCodeWrapper::Parameters::SetCode(local_120,param_5);
  if (*(char *)(param_8 + 4) != '\0') {
    local_100 = (ClearArea *)
                __RTDynamicCast(local_120,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                                &BarCodeWrapper::ClearArea::RTTI_Type_Descriptor);
    if (local_100 == (ClearArea *)0x0) {
      local_100 = (ClearArea *)0x0;
      plStack_f8 = (longlong *)0x0;
    }
    else {
      if (local_118 != (longlong *)0x0) {
        LOCK();
        *(int *)(local_118 + 1) = (int)local_118[1] + 1;
        UNLOCK();
      }
      plStack_f8 = local_118;
    }
    plVar1 = plStack_f8;
    this_01 = local_100;
    if (local_100 != (ClearArea *)0x0) {
      local_f0 = param_8[3] * DAT_180070a88;
      local_e8 = param_8[2] * DAT_180070a88;
      local_e0 = param_8[1] * DAT_180070a88;
      local_108 = (AddBarCodeAction *)(*param_8 * DAT_180070a88);
      BarCodeWrapper::Margins::Margins(local_b0,(double *)&local_108,&local_e0,&local_e8,&local_f0);
      BarCodeWrapper::ClearArea::SetClearAreaMargins(this_01,local_b0);
    }
    plVar5 = plStack_f8;
    if (plVar1 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar1 + 1;
      lVar3 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar3 == 1) {
        (**(code **)*plStack_f8)(plStack_f8);
        LOCK();
        piVar2 = (int *)((longlong)plVar5 + 0xc);
        iVar6 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar6 == 1) {
          (**(code **)(*plStack_f8 + 8))();
        }
      }
    }
  }
  local_88[0] = std::
                _Func_impl_no_alloc<`public:___cdecl_DocumentBarCode::AddBarCodeAction::AddBarCodeAction(ArtDoc::Content&___ptr64,ArtDoc::Layer*___ptr64,YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,BarCodeWrapper::Type_const&___ptr64,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const&___ptr64,std::optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>,std::optional<DocumentBarCode::Margins>_const&___ptr64)___ptr64'::`2'::<lambda_1>,void,BarCodeWrapper::Message,BarCodeWrapper::Severity,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>
                ::vftable;
  local_50 = local_88;
  BarCodeWrapper::Validate
            (local_120,0x26c1e0,
             (function<void___cdecl(BarCodeWrapper::Message,BarCodeWrapper::Severity,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>)>
              *)local_88);
  if (local_50 != (undefined ***)0x0) {
    (*(code *)(*local_50)[4])
              (local_50,CONCAT71((int7)((ulonglong)local_88 >> 8),local_50 != local_88));
  }
  this_02 = (BarCode *)FUN_180065574(0x4a8);
  pTVar4 = local_110;
  local_c8 = this_02;
  if (this_02 != (BarCode *)0x0) {
    puVar7 = FUN_180062040(&local_c0,(longlong *)local_120,(double *)local_110);
    uVar8 = BarCode::BarCode(this_02,(Parameters *)*puVar7);
  }
  *(undefined8 *)(this + 0x60) = uVar8;
  if ((this_02 != (BarCode *)0x0) && (local_b8 != (longlong *)0x0)) {
    LOCK();
    plVar1 = local_b8 + 1;
    lVar3 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_b8)(local_b8);
      LOCK();
      piVar2 = (int *)((longlong)local_b8 + 0xc);
      iVar6 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*local_b8 + 8))(local_b8);
      }
    }
  }
  ArtDoc::Transformable::SetTransformation(*(Transformable **)(this + 0x60),pTVar4,0);
  if (local_118 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_118 + 1;
    lVar3 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_118)(local_118);
      LOCK();
      piVar2 = (int *)((longlong)local_118 + 0xc);
      iVar6 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar6 == 1) {
        (**(code **)(*local_118 + 8))(local_118);
      }
    }
  }
  FUN_180006950(param_7);
  return this;
}


```
