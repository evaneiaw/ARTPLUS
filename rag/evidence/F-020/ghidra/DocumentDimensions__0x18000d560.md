---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d560
funcao: DocumentDimensions::Box::Factory::SetRepresentationRectangle
nome: SetRepresentationRectangle
assinatura: "Factory * SetRepresentationRectangle(Factory * this, RectangleBase<YAGL::MilliPointCoordinateSystem> * param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024104, Entry]
strings: []
---

# DocumentDimensions.dll :: SetRepresentationRectangle @ 0x18000d560

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetRepresentationRectangle`  
**Assinatura (Ghidra):** `Factory * SetRepresentationRectangle(Factory * this, RectangleBase<YAGL::MilliPointCoordinateSystem> * param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 180024104 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetRepresentationRectangle(class YAGL::RectangleBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64) __ptr64 */

Factory * __thiscall
DocumentDimensions::Box::Factory::SetRepresentationRectangle
          (Factory *this,RectangleBase<YAGL::MilliPointCoordinateSystem> *param_1)

{
  undefined8 uVar1;
  
                    /* 0xd560  60
                       ?SetRepresentationRectangle@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBV?$RectangleBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z
                        */
  uVar1 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)(this + 0x10) = *(undefined8 *)param_1;
  *(undefined8 *)(this + 0x18) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x20) = *(undefined8 *)(param_1 + 0x10);
  *(undefined8 *)(this + 0x28) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(this + 0x30) = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x38) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x38);
  *(undefined8 *)(this + 0x40) = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(this + 0x48) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x48);
  *(undefined8 *)(this + 0x50) = *(undefined8 *)(param_1 + 0x40);
  *(undefined8 *)(this + 0x58) = uVar1;
  return this;
}

```
