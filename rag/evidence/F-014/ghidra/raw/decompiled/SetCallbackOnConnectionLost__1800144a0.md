modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 1800144a0
nome: SetCallbackOnConnectionLost
assinatura: void SetCallbackOnConnectionLost(function<void___cdecl(void)> param_1)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7fc8 -> DATA/IAT reference (no containing function) (DATA)
- 1800c4e4c -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 180042410 FUN_180042410

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::SetCallbackOnConnectionLost(class std::function<void
   __cdecl(void)>) */

void __cdecl DocumentAutomationEngine::SetCallbackOnConnectionLost(longlong *param_1)

{
  longlong *plVar1;
  longlong local_48 [7];
  longlong *local_10;
  
                    /* 0x144a0  65
                       ?SetCallbackOnConnectionLost@DocumentAutomationEngine@@YAXV?$function@$$A6AXXZ@std@@@Z
                        */
  local_10 = (longlong *)0x0;
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    if (plVar1 == param_1) {
      local_10 = (longlong *)(**(code **)(*plVar1 + 8))(plVar1,local_48);
      plVar1 = (longlong *)param_1[7];
      if (plVar1 == (longlong *)0x0) goto LAB_1800144f7;
      (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    }
    else {
      local_10 = plVar1;
    }
    param_1[7] = 0;
  }
LAB_1800144f7:
  FUN_180042410(local_48);
  plVar1 = (longlong *)param_1[7];
  if (plVar1 != (longlong *)0x0) {
    (**(code **)(*plVar1 + 0x20))(plVar1,plVar1 != param_1);
    param_1[7] = 0;
  }
  return;
}


```
