---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180014d80
funcao: QRBarData::SetBarCode
nome: Ghidra `QRBarData` (namespace demangled)
confianca: alta
xrefs: [0x18001a590]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# QRBarData::SetBarCode

**Endereço:** `0x180014d80`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `void __thiscall SetBarCode(BarQR * param_1)`  
**Confiança:** alta

## Interpretação

Setter: chama BarQR::operator=(this+0x10, param_1). Mostra que QRBarData agrega o BarQR por valor no offset 0x10.

## Xrefs

- chamadores: ``
- chamados: `18001a590 operator=`

## Símbolo demangled (comentário do decompilador)

```
/* 0x14d80  718  ?SetBarCode@QRBarData@@QEAAXAEBVBarQR@@@Z */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: void __cdecl QRBarData::SetBarCode(class BarQR const & __ptr64) __ptr64 */

void __thiscall QRBarData::SetBarCode(QRBarData *this,BarQR *param_1)

{
                    /* 0x14d80  718  ?SetBarCode@QRBarData@@QEAAXAEBVBarQR@@@Z */
  BarQR::operator=((BarQR *)(this + 0x10),param_1);
  return;
}


```
