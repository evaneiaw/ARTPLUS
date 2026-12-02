---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18001eac0
funcao: DocumentBarCode::BarCodeModule::BarCodeModule
nome: Ghidra `BarCodeModule` (namespace demangled)
confianca: alta
xrefs: [0x18001f060, 0x180048720, 0x180014240, 0x180065a40, 0x180065574, 0x18001e7e0, 0x180010580, 0x1800108d0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::BarCodeModule::BarCodeModule

**Endereço:** `0x18001eac0`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `undefined __thiscall BarCodeModule(void)`  
**Confiança:** alta

## Interpretação

Construtor do módulo: registra readers/writers de PieceInfo e EskoGroup (RegisterPieceInfoReader/Writer, RegisterEskoPieceInfoReader, RegisterContentPostReader, RegisterCategory). É a evidência de que o barcode é persistido dentro do PDF como PieceInfo/EskoGroup e não como anotação.

## Xrefs

- chamadores: `18001f060 Create`
- chamados: `EXTERNAL:00000012 RegisterContentPostReader; 180048720 FUN_180048720; EXTERNAL:00000010 RegisterPieceInfoReader; 180014240 FUN_180014240; EXTERNAL:0000023a RegisterCategory; EXTERNAL:0000000f RegisterEskoGroupReader; 180065a40 __security_check_cookie; 180065574 FUN_180065574; 18001e7e0 FUN_18001e7e0; 180010580 FUN_180010580; 1800108d0 FUN_1800108d0; EXTERNAL:00000011 RegisterEskoPieceInfoReader; EXTERNAL:0000000d Module; EXTERNAL:00000013 RegisterPieceInfoWriter`

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: __cdecl DocumentBarCode::BarCodeModule::BarCodeModule(void) __ptr64 */

BarCodeModule * __thiscall DocumentBarCode::BarCodeModule::BarCodeModule(BarCodeModule *this)

{
  BarCodeModule *pBVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong *plVar5;
  longlong *plVar6;
  CDataCategory *pCVar7;
  int in_EDX;
  int *piVar8;
  undefined1 auStack_208 [32];
  BarCodeModule *local_1e8;
  undefined **local_1e0;
  code *local_1d8;
  undefined ***local_1a8;
  uint local_1a0;
  BarCodeModule *local_198;
  undefined8 local_190;
  undefined **local_188;
  code *local_180;
  undefined ***local_150;
  longlong local_148;
  longlong lStack_140;
  longlong local_138;
  BarCodeModule *local_128;
  longlong local_120 [3];
  undefined8 local_108;
  undefined8 uStack_100;
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined8 local_e8;
  undefined8 uStack_e0;
  undefined8 local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 uStack_a0;
  undefined8 local_98;
  undefined8 uStack_90;
  undefined8 local_88;
  undefined8 uStack_80;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 local_68;
  undefined8 uStack_60;
  undefined4 local_58;
  int local_54 [3];
  ulonglong local_48;
  
                    /* 0x1eac0  15  ??0BarCodeModule@DocumentBarCode@@QEAA@XZ */
  piVar8 = (int *)&local_108;
  local_48 = DAT_1800a5440 ^ (ulonglong)auStack_208;
  local_1a0 = 0;
  local_128 = this;
  if (in_EDX != 0) {
    *(undefined1 **)this = &_vbtable_;
    ArtDoc::Module::Module((Module *)(this + 0x20));
  }
  local_1a0 = (uint)(in_EDX != 0);
  *(undefined ***)(this + *(int *)(*(longlong *)this + 4)) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)this + 4) + -4) =
       *(int *)(*(longlong *)this + 4) + -0x20;
  pBVar1 = this + 8;
  local_108 = _DAT_180072210;
  uStack_100 = _UNK_180072218;
  local_f8 = _DAT_180072220;
  uStack_f0 = _UNK_180072228;
  local_e8 = _DAT_180072260;
  uStack_e0 = _UNK_180072268;
  local_d8 = _DAT_180072280;
  uStack_d0 = _UNK_180072288;
  local_c8 = _DAT_180072290;
  uStack_c0 = _UNK_180072298;
  local_b8 = _DAT_1800722a0;
  uStack_b0 = _UNK_1800722a8;
  local_a8 = _DAT_180072230;
  uStack_a0 = _UNK_180072238;
  local_98 = _DAT_180072240;
  uStack_90 = _UNK_180072248;
  local_88 = _DAT_180072270;
  uStack_80 = _UNK_180072278;
  local_78 = _DAT_1800722b0;
  uStack_70 = _UNK_1800722b8;
  local_68 = _DAT_180072250;
  uStack_60 = _UNK_180072258;
  local_58 = 8;
  *(longlong *)pBVar1 = 0;
  *(undefined8 *)(this + 0x10) = 0;
  local_1e8 = pBVar1;
  plVar5 = (longlong *)FUN_180065574(0x20);
  *plVar5 = (longlong)plVar5;
  plVar5[1] = (longlong)plVar5;
  plVar5[2] = (longlong)plVar5;
  *(undefined2 *)(plVar5 + 3) = 0x101;
  *(longlong **)pBVar1 = plVar5;
  do {
    plVar6 = FUN_18001e7e0((longlong *)pBVar1,local_120,plVar5,piVar8);
    lVar3 = *plVar6;
    lVar4 = plVar6[1];
    local_138 = plVar6[2];
    if ((char)local_138 == '\0') {
      if (*(longlong *)(this + 0x10) == 0x7ffffffffffffff) {
                    /* WARNING: Subroutine does not return */
        FUN_1800108d0();
      }
      lVar2 = *(longlong *)pBVar1;
      local_190 = 0;
      local_198 = pBVar1;
      plVar6 = (longlong *)FUN_180065574(0x20);
      *(int *)((longlong)plVar6 + 0x1c) = *piVar8;
      *plVar6 = lVar2;
      plVar6[1] = lVar2;
      plVar6[2] = lVar2;
      *(undefined2 *)(plVar6 + 3) = 0;
      local_190 = 0;
      local_148 = lVar3;
      lStack_140 = lVar4;
      FUN_180010580((longlong *)pBVar1,&local_148,plVar6);
    }
    piVar8 = piVar8 + 1;
  } while (piVar8 != local_54);
  pCVar7 = (CDataCategory *)FUN_180014240();
  VariableEngine::CCategoryPool::RegisterCategory(pCVar7,true);
  local_1e0 = std::
              _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::MarkReader,std::default_delete<ArtDoc::MarkReader>_>_(__cdecl*)(GAObject_const&___ptr64,YAGL::RectangleBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64),std::unique_ptr<class_ArtDoc::MarkReader,struct_std::default_delete<class_ArtDoc::MarkReader>_>,GAObject_const&___ptr64,YAGL::RectangleBase<struct_YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64>
              ::vftable;
  local_1d8 = FUN_180033760;
  local_1a8 = &local_1e0;
  ArtDoc::RegisterEskoPieceInfoReader(&PTR_s_bar_code_180072080,&local_1e0);
  local_1e0 = std::
              _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::MarkReader,std::default_delete<ArtDoc::MarkReader>_>_(__cdecl*)(GAObject_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64),std::unique_ptr<class_ArtDoc::MarkReader,struct_std::default_delete<class_ArtDoc::MarkReader>_>,GAObject_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64>
              ::vftable;
  local_1d8 = FUN_1800336e0;
  local_1a8 = &local_1e0;
  ArtDoc::RegisterEskoGroupReader(&PTR_s_bar_code_180072080,&local_1e0);
  local_1e0 = std::
              _Func_impl_no_alloc<void_(__cdecl*)(ArtDoc::Content&___ptr64,ArtDoc::PostReadContext_const&___ptr64),void,ArtDoc::Content&___ptr64,ArtDoc::PostReadContext_const&___ptr64>
              ::vftable;
  local_1d8 = FUN_180035460;
  local_1a8 = &local_1e0;
  ArtDoc::RegisterContentPostReader(&local_1e0);
  local_1e0 = std::
              _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::MarkReader,std::default_delete<ArtDoc::MarkReader>_>_(__cdecl*)(GAObject_const&___ptr64,YAGL::RectangleBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64),std::unique_ptr<class_ArtDoc::MarkReader,struct_std::default_delete<class_ArtDoc::MarkReader>_>,GAObject_const&___ptr64,YAGL::RectangleBase<struct_YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64>
              ::vftable;
  local_1d8 = FUN_180049fb0;
  local_1a8 = &local_1e0;
  ArtDoc::RegisterPieceInfoReader(&PTR_s_Esko_Barcode_1800720a0,&local_1e0);
  local_1e0 = std::
              _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::MarkReader,std::default_delete<ArtDoc::MarkReader>_>_(__cdecl*)(GAObject_const&___ptr64,YAGL::RectangleBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64),std::unique_ptr<class_ArtDoc::MarkReader,struct_std::default_delete<class_ArtDoc::MarkReader>_>,GAObject_const&___ptr64,YAGL::RectangleBase<struct_YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64>
              ::vftable;
  local_1d8 = FUN_180049fb0;
  local_1a8 = &local_1e0;
  ArtDoc::RegisterPieceInfoReader(&PTR_s_Esko_Barcode_1800720c0,&local_1e0);
  local_1e0 = std::
              _Func_impl_no_alloc<void_(__cdecl*)(ArtDoc::Content&___ptr64,ArtDoc::PostReadContext_const&___ptr64),void,ArtDoc::Content&___ptr64,ArtDoc::PostReadContext_const&___ptr64>
              ::vftable;
  local_1d8 = FUN_18001e560;
  local_1a8 = &local_1e0;
  ArtDoc::RegisterContentPostReader(&local_1e0);
  local_1e0 = std::
              _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::PieceInfoWriter,std::default_delete<ArtDoc::PieceInfoWriter>_>_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64),std::unique_ptr<ArtDoc::PieceInfoWriter_const_,std::default_delete<ArtDoc::PieceInfoWriter_const_>_>,ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64>
              ::vftable;
  local_1d8 = FUN_1800406e0;
  local_1a8 = &local_1e0;
  local_188 = std::
              _Func_impl_no_alloc<bool_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64),bool,ArtDoc::ContentObject_const&___ptr64>
              ::vftable;
  local_180 = FUN_180040660;
  local_150 = &local_188;
  ArtDoc::RegisterPieceInfoWriter(&local_188,&local_1e0);
  local_188 = std::
              _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::PieceInfoWriter,std::default_delete<ArtDoc::PieceInfoWriter>_>_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64),std::unique_ptr<ArtDoc::PieceInfoWriter_const_,std::default_delete<ArtDoc::PieceInfoWriter_const_>_>,ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64>
              ::vftable;
  local_180 = FUN_1800516d0;
  local_150 = &local_188;
  local_1e0 = std::
              _Func_impl_no_alloc<bool_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64),bool,ArtDoc::ContentObject_const&___ptr64>
              ::vftable;
  local_1d8 = FUN_180051650;
  local_1a8 = &local_1e0;
  ArtDoc::RegisterPieceInfoWriter(&local_1e0,&local_188);
  FUN_180048720();
  return this;
}


```
