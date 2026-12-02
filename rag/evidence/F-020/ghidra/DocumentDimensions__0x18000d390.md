---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d390
funcao: DocumentDimensions::Box::Factory::SetColumnWidths
nome: SetColumnWidths
assinatura: "Factory * SetColumnWidths(Factory * this, vector<YAGL::CoordinateBase<YAGL::MilliPointCoordinateSystem>,std::allocator<YAGL::CoordinateBase<YAGL::MilliPointCoordinateSystem>_>_> * param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240cc, 18002e7a4, Entry]
strings: []
---

# DocumentDimensions.dll :: SetColumnWidths @ 0x18000d390

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetColumnWidths`  
**Assinatura (Ghidra):** `Factory * SetColumnWidths(Factory * this, vector<YAGL::CoordinateBase<YAGL::MilliPointCoordinateSystem>,std::allocator<YAGL::CoordinateBase<YAGL::MilliPointCoordinateSystem>_>_> * param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240cc DATA from <data>
- 18002e7a4 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- 180009fb0  FUN_180009fb0

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetColumnWidths(class std::vector<class
   YAGL::CoordinateBase<struct YAGL::MilliPointCoordinateSystem>,class std::allocator<class
   YAGL::CoordinateBase<struct YAGL::MilliPointCoordinateSystem> > > const & __ptr64) __ptr64 */

Factory * __thiscall
DocumentDimensions::Box::Factory::SetColumnWidths
          (Factory *this,
          vector<YAGL::CoordinateBase<YAGL::MilliPointCoordinateSystem>,std::allocator<YAGL::CoordinateBase<YAGL::MilliPointCoordinateSystem>_>_>
          *param_1)

{
                    /* 0xd390  46
                       ?SetColumnWidths@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBV?$vector@V?$CoordinateBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@V?$allocator@V?$CoordinateBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@std@@@std@@@Z
                        */
  if (this + 0x198 != (Factory *)param_1) {
    FUN_180009fb0((ulonglong *)(this + 0x198),*(void **)param_1,
                  *(longlong *)(param_1 + 8) - (longlong)*(void **)param_1 >> 4);
  }
  return this;
}

```
