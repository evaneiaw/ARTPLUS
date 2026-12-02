---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18005d0f0
funcao: BarCode::BarCode(UsedBarcodesListItem&)
nome: Ghidra `BarCode` (namespace demangled)
confianca: alta
xrefs: []
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# BarCode::BarCode(UsedBarcodesListItem&)

**Endereço:** `0x18005d0f0`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `undefined __thiscall BarCode(UsedBarcodesListItem * param_1)`  
**Confiança:** alta

## Interpretação

Construtor do BarCode de controle (não o gráfico): guarda o ponteiro para UsedBarcodesListItem em +8 e instala a vtable. Usado pelo BarCodesController para iterar os barcodes usados no job.

## Xrefs

- chamadores: ``
- chamados: ``

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* private: __cdecl BarCode::BarCode(class UsedBarcodesListItem & __ptr64) __ptr64 */

BarCode * __thiscall BarCode::BarCode(BarCode *this,UsedBarcodesListItem *param_1)

{
                    /* 0x5d0f0  7  ??0BarCode@@AEAA@AEAVUsedBarcodesListItem@@@Z */
  *(UsedBarcodesListItem **)(this + 8) = param_1;
  *(undefined ***)this = _vftable_;
  return this;
}


```
