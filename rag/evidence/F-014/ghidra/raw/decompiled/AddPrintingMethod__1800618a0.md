modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 1800618a0
nome: AddPrintingMethod
assinatura: void AddPrintingMethod(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7ee0 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7c78 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 1800277a0 FUN_1800277a0
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::AddPrintingMethod(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64) */

void __cdecl
DocumentAutomationEngine::AddPrintingMethod
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  longlong lVar1;
  
                    /* 0x618a0  7
                       ?AddPrintingMethod@DocumentAutomationEngine@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    return;
  }
  FUN_1800277a0(lVar1,(char *)param_1);
  return;
}


```
