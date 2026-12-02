modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 1800097e0
nome: __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__
assinatura: undefined __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__(void)
parametros: 0
retorno: undefined

## Callers (xrefs de entrada)
- 1800a7fe8 -> unknown (DATA)
- 1800c4324 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)
- 18000a92b -> AutomationEngineModule @ 18000a8b0 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- 1800683fb __BG_INITIALIZATION_FUNCTION_Ticket__
- 180078f23 __BG_INITIALIZATION_FUNCTION_aaserver_c__
- 18006674b __BG_INITIALIZATION_FUNCTION_aesynclib__
- 180078f41 __BG_INITIALIZATION_FUNCTION_bgtypes__
- 180078f35 __BG_INITIALIZATION_FUNCTION_BGMWare__

## Strings referenciadas
- 1800bee00 : 0x0

## Pseudocodigo (Ghidra Decompiler)
```c

void __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__(void)

{
  char cVar1;
  
                    /* 0x97e0  73  __BG_INITIALIZATION_FUNCTION_DocumentAutomationEngine__ */
  if (DAT_1800bee00 == '\0') {
    cVar1 = __BG_INITIALIZATION_FUNCTION_aaserver_c__();
    if (cVar1 != '\0') {
      cVar1 = __BG_INITIALIZATION_FUNCTION_aesynclib__();
      if (cVar1 != '\0') {
        cVar1 = __BG_INITIALIZATION_FUNCTION_bgtypes__();
        if (cVar1 != '\0') {
          cVar1 = __BG_INITIALIZATION_FUNCTION_BGMWare__();
          if (cVar1 != '\0') {
            cVar1 = __BG_INITIALIZATION_FUNCTION_Ticket__();
            if (cVar1 != '\0') {
              DAT_1800bee00 = 1;
              return;
            }
          }
        }
      }
    }
    DAT_1800bee00 = '\0';
  }
  return;
}


```
