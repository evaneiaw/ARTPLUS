---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180046e20
funcao: DocumentBarCode::ParametersAction::AddBarcode
nome: Ghidra `ParametersAction` (namespace demangled)
confianca: alta
xrefs: [0x180046590, 0x180048180, 0x180023a70, 0x1800655b0, 0x1800463e0, 0x180045f50]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::ParametersAction::AddBarcode

**Endereço:** `0x180046e20`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `bool __thiscall AddBarcode(BarCode * param_1)`  
**Confiança:** alta

## Interpretação

Coleta a lista de BarCode a partir de +0x360, obtém a transformation do Action e empurra um registro de 0x238 bytes em +0x60 (FUN_180045f50/FUN_1800463e0) com Parameters, FontID, ColorList, lista de barcodes e transformação. É o snapshot usado por DoAction/UndoAction de ParametersAction.

## Xrefs

- chamadores: `180046590 ParametersAction; 180048180 FUN_180048180`
- chamados: `180023a70 FUN_180023a70; EXTERNAL:00000314 _invalid_parameter_noinfo_noreturn; EXTERNAL:00000022 GetTransformation; 1800655b0 free; 1800463e0 FUN_1800463e0; 180045f50 FUN_180045f50`

## Símbolo demangled (comentário do decompilador)

```
?AddBarcode@ParametersAction@DocumentBarCode@@AEAA_NAEAVBarCode@2@@Z */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* private: bool __cdecl DocumentBarCode::ParametersAction::AddBarcode(class
   DocumentBarCode::BarCode & __ptr64) __ptr64 */

bool __thiscall
DocumentBarCode::ParametersAction::AddBarcode(ParametersAction *this,BarCode *param_1)

{
  undefined8 *puVar1;
  longlong *plVar2;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar3;
  void *_Memory;
  BarCode *pBVar4;
  BarCode *local_res8;
  void *local_28;
  longlong *plStack_20;
  longlong *local_18;
  
                    /* 0x46e20  102
                       ?AddBarcode@ParametersAction@DocumentBarCode@@AEAA_NAEAVBarCode@2@@Z */
  local_28 = (void *)0x0;
  plStack_20 = (longlong *)0x0;
  plVar2 = (longlong *)0x0;
  local_18 = (longlong *)0x0;
  pBVar4 = *(BarCode **)(param_1 + 0x360);
  if (pBVar4 != (BarCode *)0x0) {
    do {
      local_res8 = pBVar4;
      if (plStack_20 == plVar2) {
        FUN_180023a70((longlong *)&local_28,plStack_20,&local_res8);
        plVar2 = local_18;
      }
      else {
        *plStack_20 = (longlong)pBVar4;
        plStack_20 = plStack_20 + 1;
      }
      pBVar4 = *(BarCode **)(pBVar4 + 8);
    } while (pBVar4 != (BarCode *)0x0);
  }
  pTVar3 = ArtDoc::Transformable::GetTransformation((Transformable *)param_1);
  puVar1 = *(undefined8 **)(this + 0x68);
  local_res8 = param_1;
  if (puVar1 == *(undefined8 **)(this + 0x70)) {
    FUN_180045f50((longlong *)(this + 0x60),puVar1,&local_res8,(undefined8 *)(param_1 + 0x370),
                  (undefined8 *)(param_1 + 0x380),(longlong)(param_1 + 0x388),&local_28,
                  (undefined8 *)pTVar3);
  }
  else {
    FUN_1800463e0(this + 0x60,puVar1,&local_res8,(undefined8 *)(param_1 + 0x370),
                  (undefined8 *)(param_1 + 0x380),(longlong)(param_1 + 0x388),&local_28,
                  (undefined8 *)pTVar3);
    *(longlong *)(this + 0x68) = *(longlong *)(this + 0x68) + 0x238;
  }
  if (local_28 != (void *)0x0) {
    _Memory = local_28;
    if ((0xfff < ((longlong)local_18 - (longlong)local_28 & 0xfffffffffffffff8U)) &&
       (_Memory = *(void **)((longlong)local_28 + -8),
       0x1f < (ulonglong)((longlong)local_28 + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  return false;
}


```
