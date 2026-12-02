---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18005e650
funcao: BarCodesController::SelectBarCode
nome: Ghidra `BarCodesController` (namespace demangled)
confianca: alta
xrefs: []
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# BarCodesController::SelectBarCode

**Endereço:** `0x18005e650`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `Object * __thiscall SelectBarCode(jobstr * param_1, BarCode * param_2)`  
**Confiança:** alta

## Interpretação

Seleciona no job (jobGetSpahan/select/deselectAll) o objeto ArtDB correspondente ao BarCode: pega o objeto em (*(param_2+8))[1] e grava o estado de seleção global em DAT_18009ddc8. É a operação de "localizar/selecionar barcode" na UI.

## Xrefs

- chamadores: ``
- chamados: `EXTERNAL:00000029 jobGetSpahan; EXTERNAL:000000b1 select; EXTERNAL:000000b0 deselectAll`

## Símbolo demangled (comentário do decompilador)

```
?SelectBarCode@BarCodesController@@QEAAPEAVObject@ArtDB@@PEAUjobstr@@AEBVBarCode@@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: class ArtDB::Object * __ptr64 __cdecl BarCodesController::SelectBarCode(struct jobstr *
   __ptr64,class BarCode const & __ptr64) __ptr64 */

Object * __thiscall
BarCodesController::SelectBarCode(BarCodesController *this,jobstr *param_1,BarCode *param_2)

{
  Object *pOVar1;
  SpatialTree *pSVar2;
  Object *pOVar3;
  
                    /* 0x5e650  716
                       ?SelectBarCode@BarCodesController@@QEAAPEAVObject@ArtDB@@PEAUjobstr@@AEBVBarCode@@@Z
                        */
  pOVar1 = (Object *)(*(undefined8 **)(param_2 + 8))[1];
  _DAT_18009ddc8 = (Object *)**(undefined8 **)(param_2 + 8);
  pOVar3 = _DAT_18009ddc8;
  if (pOVar1 != (Object *)0x0) {
    pOVar3 = pOVar1;
  }
  pSVar2 = jobGetSpahan(param_1);
  ArtDB::deselectAll(pSVar2);
  ArtDB::select(pOVar3,true);
  return pOVar3;
}


```
