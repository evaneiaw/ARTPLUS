---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d930
funcao: DocumentDimensions::DimensionsModule::DimensionsModule
nome: DimensionsModule
assinatura: "undefined DimensionsModule(DimensionsModule * this)"
confianca: media
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024030, 18002e858, Entry, 18000db89]
strings: []
---

# DocumentDimensions.dll :: DimensionsModule @ 0x18000d930

**Rotulo de trabalho:** `DocumentDimensions::DimensionsModule::DimensionsModule`  
**Assinatura (Ghidra):** `undefined DimensionsModule(DimensionsModule * this)`  
**Confianca:** media

## Xrefs de entrada

- 180024030 DATA from <data>
- 18002e858 DATA from <data>
- Entry Point EXTERNAL from <data>
- 18000db89 UNCONDITIONAL_CALL from Create@18000db60

## Callees

- EXTERNAL:00000031  Module
- EXTERNAL:00000033  RegisterPieceInfoReader
- EXTERNAL:00000034  RegisterPieceInfoWriter

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: __cdecl DocumentDimensions::DimensionsModule::DimensionsModule(void) __ptr64 */

DimensionsModule * __thiscall
DocumentDimensions::DimensionsModule::DimensionsModule(DimensionsModule *this)

{
  int in_EDX;
  undefined **local_88;
  code *local_80;
  undefined ***local_50;
  undefined **local_48;
  code *local_40;
  undefined ***local_10;
  
                    /* 0xd930  7  ??0DimensionsModule@DocumentDimensions@@QEAA@XZ */
  if (in_EDX != 0) {
    *(undefined1 **)this = &_vbtable_;
    ArtDoc::Module::Module((Module *)(this + 0x10));
  }
  *(undefined ***)(this + *(int *)(*(longlong *)this + 4)) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)this + 4) + -4) =
       *(int *)(*(longlong *)this + 4) + -0x10;
  local_88 = std::
             _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::MarkReader,std::default_delete<ArtDoc::MarkReader>_>_(__cdecl*)(GAObject_const&___ptr64,YAGL::RectangleBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64),std::unique_ptr<class_ArtDoc::MarkReader,struct_std::default_delete<class_ArtDoc::MarkReader>_>,GAObject_const&___ptr64,YAGL::RectangleBase<struct_YAGL::MilliPointCoordinateSystem>_const&___ptr64,ArtDoc::Document&___ptr64,ArtDoc::ReadContext&___ptr64>
             ::vftable;
  local_80 = FUN_180011350;
  local_50 = &local_88;
  ArtDoc::RegisterPieceInfoReader(&PTR_s_Esko_DimensionObject_18001e578,&local_88);
  local_88 = std::
             _Func_impl_no_alloc<class_std::unique_ptr<ArtDoc::PieceInfoWriter,std::default_delete<ArtDoc::PieceInfoWriter>_>_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64),std::unique_ptr<ArtDoc::PieceInfoWriter_const_,std::default_delete<ArtDoc::PieceInfoWriter_const_>_>,ArtDoc::ContentObject_const&___ptr64,ArtDoc::WriteContext&___ptr64>
             ::vftable;
  local_80 = FUN_1800153e0;
  local_50 = &local_88;
  local_48 = std::
             _Func_impl_no_alloc<bool_(__cdecl*)(ArtDoc::ContentObject_const&___ptr64),bool,ArtDoc::ContentObject_const&___ptr64>
             ::vftable;
  local_40 = FUN_180015380;
  local_10 = &local_48;
  ArtDoc::RegisterPieceInfoWriter(&local_48,&local_88);
  return this;
}

```
