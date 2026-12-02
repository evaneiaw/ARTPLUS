---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18005d130
funcao: BarCodesController::BarCodesController
nome: Ghidra `BarCodesController` (namespace demangled)
confianca: alta
xrefs: []
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# BarCodesController::BarCodesController

**Endereço:** `0x18005d130`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `undefined __thiscall BarCodesController(void)`  
**Confiança:** alta

## Interpretação

Construtor do controlador de barcodes (registra os eventos/iteradores da lista de barcodes usados). Ver também SelectBarCode no mesmo objeto.

## Xrefs

- chamadores: ``
- chamados: `EXTERNAL:00000044 EventDispatcher`

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* private: __cdecl BarCodesController::BarCodesController(void) __ptr64 */

BarCodesController * __thiscall BarCodesController::BarCodesController(BarCodesController *this)

{
                    /* 0x5d130  9  ??0BarCodesController@@AEAA@XZ */
  ArtProCore::EventDispatcher::EventDispatcher((EventDispatcher *)this);
  *(undefined ***)this = _vftable_;
  return this;
}


```
