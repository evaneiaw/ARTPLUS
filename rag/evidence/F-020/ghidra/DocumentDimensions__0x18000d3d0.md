---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d3d0
funcao: DocumentDimensions::Box::Factory::SetDimension
nome: SetDimension
assinatura: "Factory * SetDimension(Factory * this, DimensionBase<YAGL::MilliPointCoordinateSystem> * param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240d0, Entry]
strings: []
---

# DocumentDimensions.dll :: SetDimension @ 0x18000d3d0

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetDimension`  
**Assinatura (Ghidra):** `Factory * SetDimension(Factory * this, DimensionBase<YAGL::MilliPointCoordinateSystem> * param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240d0 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetDimension(class YAGL::DimensionBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64) __ptr64 */

Factory * __thiscall
DocumentDimensions::Box::Factory::SetDimension
          (Factory *this,DimensionBase<YAGL::MilliPointCoordinateSystem> *param_1)

{
  undefined8 uVar1;
  
                    /* 0xd3d0  47
                       ?SetDimension@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBV?$DimensionBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z
                        */
  uVar1 = *(undefined8 *)(param_1 + 8);
  *(undefined8 *)(this + 0x60) = *(undefined8 *)param_1;
  *(undefined8 *)(this + 0x68) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x70) = *(undefined8 *)(param_1 + 0x10);
  *(undefined8 *)(this + 0x78) = uVar1;
  return this;
}

```
