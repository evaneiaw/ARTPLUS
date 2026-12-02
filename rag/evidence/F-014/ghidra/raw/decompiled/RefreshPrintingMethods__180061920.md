modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180061920
nome: RefreshPrintingMethods
assinatura: void RefreshPrintingMethods(void)
parametros: 0
retorno: void

## Callers (xrefs de entrada)
- 1800a7fb0 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7c90 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18002e520 FUN_18002e520
- 18003f690 FUN_18003f690

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::RefreshPrintingMethods(void) */

void __cdecl DocumentAutomationEngine::RefreshPrintingMethods(void)

{
  longlong lVar1;
  
                    /* 0x61920  59  ?RefreshPrintingMethods@DocumentAutomationEngine@@YAXXZ */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    return;
  }
  FUN_18003f690(lVar1);
  return;
}


```
