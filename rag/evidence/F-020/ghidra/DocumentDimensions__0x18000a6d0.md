---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000a6d0
funcao: DocumentDimensions::Box::Factory::Factory(Document; BoxProperties)
nome: Factory
assinatura: "undefined Factory(Factory * this, Document * param_1, BoxProperties * param_2)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024038, 18002e684, Entry, 180010a30]
strings: []
---

# DocumentDimensions.dll :: Factory @ 0x18000a6d0

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::Factory(Document; BoxProperties)`  
**Assinatura (Ghidra):** `undefined Factory(Factory * this, Document * param_1, BoxProperties * param_2)`  
**Confianca:** alta

## Xrefs de entrada

- 180024038 DATA from <data>
- 18002e684 DATA from <data>
- Entry Point EXTERNAL from <data>
- 180010a30 UNCONDITIONAL_CALL from FUN_1800103d0@1800103d0

## Callees

- 1800047a0  FUN_1800047a0

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: __cdecl DocumentDimensions::Box::Factory::Factory(class ArtDoc::Document const &
   __ptr64,struct DocumentDimensions::BoxProperties const & __ptr64) __ptr64 */

Factory * __thiscall
DocumentDimensions::Box::Factory::Factory(Factory *this,Document *param_1,BoxProperties *param_2)

{
                    /* 0xa6d0  9
                       ??0Factory@Box@DocumentDimensions@@QEAA@AEBVDocument@ArtDoc@@AEBUBoxProperties@2@@Z
                        */
  *(Document **)this = param_1;
  FUN_1800047a0((undefined8 *)(this + 8),(undefined8 *)param_2);
  *(undefined8 *)(this + 0x1b8) = 0;
  *(undefined8 *)(this + 0x1c0) = 0;
  *(undefined8 *)(this + 0x1b8) = 0;
  *(undefined8 *)(this + 0x1c0) = 0;
  *(undefined8 *)(this + 0x1c8) = 0;
  *(undefined8 *)(this + 0x1d0) = 0;
  return this;
}

```
