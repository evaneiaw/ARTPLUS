---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x1800049d0
funcao: crebarcodabar::crebarcodabar(crebarcodabar const&)
nome: Ghidra `crebarcodabar` (namespace demangled)
confianca: alta
xrefs: [0x18000b0a0]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# crebarcodabar::crebarcodabar(crebarcodabar const&)

**Endereço:** `0x1800049d0`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `undefined __thiscall crebarcodabar(crebarcodabar * param_1)`  
**Confiança:** alta

## Interpretação

Mesmo padrão de cópia para Codabar: vtable barData, campos +8/+0xc, vtables de crebarcodabar e do typ interno, e cópia dos parâmetros. Confirma que Codabar é uma família de criador registrada como as demais.

## Xrefs

- chamadores: `18000b0a0 clone`
- chamados: ``

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: __cdecl crebarcodabar::crebarcodabar(class crebarcodabar && __ptr64) __ptr64 */

crebarcodabar * __thiscall crebarcodabar::crebarcodabar(crebarcodabar *this,crebarcodabar *param_1)

{
  undefined8 uVar1;
  
                    /* 0x49d0  146  ??0crebarcodabar@@QEAA@$$QEAV0@@Z
                       0x49d0  147  ??0crebarcodabar@@QEAA@AEBV0@@Z */
  *(undefined ***)this = barData::_vftable_;
  *(undefined4 *)(this + 8) = *(undefined4 *)(param_1 + 8);
  *(undefined4 *)(this + 0xc) = *(undefined4 *)(param_1 + 0xc);
  *(undefined ***)this = _vftable_;
  *(undefined ***)(this + 0x10) = barcodabarTyp::_vftable_;
  uVar1 = *(undefined8 *)(param_1 + 0x20);
  *(undefined8 *)(this + 0x18) = *(undefined8 *)(param_1 + 0x18);
  *(undefined8 *)(this + 0x20) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x30);
  *(undefined8 *)(this + 0x28) = *(undefined8 *)(param_1 + 0x28);
  *(undefined8 *)(this + 0x30) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x40);
  *(undefined8 *)(this + 0x38) = *(undefined8 *)(param_1 + 0x38);
  *(undefined8 *)(this + 0x40) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x50);
  *(undefined8 *)(this + 0x48) = *(undefined8 *)(param_1 + 0x48);
  *(undefined8 *)(this + 0x50) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x60);
  *(undefined8 *)(this + 0x58) = *(undefined8 *)(param_1 + 0x58);
  *(undefined8 *)(this + 0x60) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x70);
  *(undefined8 *)(this + 0x68) = *(undefined8 *)(param_1 + 0x68);
  *(undefined8 *)(this + 0x70) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x80);
  *(undefined8 *)(this + 0x78) = *(undefined8 *)(param_1 + 0x78);
  *(undefined8 *)(this + 0x80) = uVar1;
  uVar1 = *(undefined8 *)(param_1 + 0x90);
  *(undefined8 *)(this + 0x88) = *(undefined8 *)(param_1 + 0x88);
  *(undefined8 *)(this + 0x90) = uVar1;
  *(undefined4 *)(this + 0x98) = *(undefined4 *)(param_1 + 0x98);
  *(undefined4 *)(this + 0x9c) = *(undefined4 *)(param_1 + 0x9c);
  this[0xa0] = param_1[0xa0];
  this[0xa1] = param_1[0xa1];
  this[0xa2] = param_1[0xa2];
  this[0xa3] = param_1[0xa3];
  return this;
}


```
