---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180014d60
funcao: QRBarData::GetBarCode
nome: Ghidra `QRBarData` (namespace demangled)
confianca: alta
xrefs: []
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# QRBarData::GetBarCode

**Endereço:** `0x180014d60`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `BarQR * __thiscall GetBarCode(void)`  
**Confiança:** alta

## Interpretação

Getter de uma linha: devolve BarQR& em this+0x10. Três símbolos (getNsc de barcoupTyp, GetBarCode const e não-const) foram dobrados neste endereço pelo ICF — registrar como aliasing, não como três métodos distintos.

## Xrefs

- chamadores: ``
- chamados: ``

## Símbolo demangled (comentário do decompilador)

```
/* 0x14d60  596  ?GetBarCode@QRBarData@@QEAAAEAVBarQR@@XZ
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: class BarQR & __ptr64 __cdecl QRBarData::GetBarCode(void) __ptr64 */

BarQR * __thiscall QRBarData::GetBarCode(QRBarData *this)

{
                    /* 0x14d60  596  ?GetBarCode@QRBarData@@QEAAAEAVBarQR@@XZ
                       0x14d60  597  ?GetBarCode@QRBarData@@QEBAAEBVBarQR@@XZ
                       0x14d60  1180  ?getNsc@barcoupTyp@@QEBAPEBDXZ */
  return (BarQR *)(this + 0x10);
}


```
