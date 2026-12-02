---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180004c80
funcao: crebarean13::crebarean13(crebarean13 const&)
nome: Ghidra `crebarean13` (namespace demangled)
confianca: alta
xrefs: []
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# crebarean13::crebarean13(crebarean13 const&)

**Endereço:** `0x180004c80`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `undefined __thiscall crebarean13(crebarean13 * param_1)`  
**Confiança:** alta

## Interpretação

Construtor de cópia do criador EAN-13: instala vtable de barData, copia os campos int de +8/+0xc, instala as vtables de crebarean13 e de barean13Typ (+0x10) e copia os dados de parâmetro (+0x18..+0x30). Documenta a herança barData -> crebarean13 -> barean13Typ.

## Xrefs

- chamadores: ``
- chamados: ``

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: __cdecl crebarean13::crebarean13(class crebarean13 && __ptr64) __ptr64 */

crebarean13 * __thiscall crebarean13::crebarean13(crebarean13 *this,crebarean13 *param_1)

{
  undefined8 uVar1;
  
                    /* 0x4c80  152  ??0crebarean13@@QEAA@$$QEAV0@@Z
                       0x4c80  153  ??0crebarean13@@QEAA@AEBV0@@Z */
  *(undefined ***)this = barData::_vftable_;
  *(undefined4 *)(this + 8) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(this + 0xc) = *(undefined4 *)(param_1 + 0xc);
  *(undefined ***)this = _vftable_;
  *(undefined ***)(this + 0x10) = barean13Typ::_vftable_;
  uVar1 = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x18) = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x20) = uVar1;
  *(undefined2 *)(this + 0x28) = *(undefined2 *)(param_1 + 0x28);
  *(undefined4 *)(this + 0x30) = *(undefined4 *)(param_1 + 0x30);
  *(undefined4 *)(this + 0x34) = *(undefined4 *)(param_1 + 0x34);
  *(undefined4 *)(this + 0x38) = *(undefined4 *)(param_1 + 0x38);
  this[0x3c] = param_1[0x3c];
  this[0x3d] = param_1[0x3d];
  this[0x3e] = param_1[0x3e];
  this[0x3f] = param_1[0x3f];
  *(undefined4 *)(this + 0x40) = *(undefined4 *)(param_1 + 0x40);
  *(undefined4 *)(this + 0x44) = *(undefined4 *)(param_1 + 0x44);
  this[0x48] = param_1[0x48];
  *(undefined4 *)(this + 0x4c) = *(undefined4 *)(param_1 + 0x4c);
  return this;
}


```
