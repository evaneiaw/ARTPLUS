modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180061940
nome: RemovePrintingMethod
assinatura: void RemovePrintingMethod(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7fc0 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7c9c -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 180040a20 FUN_180040a20
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::RemovePrintingMethod(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64) */

void __cdecl
DocumentAutomationEngine::RemovePrintingMethod
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  longlong lVar1;
  
                    /* 0x61940  63
                       ?RemovePrintingMethod@DocumentAutomationEngine@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    return;
  }
  FUN_180040a20(lVar1,(char *)param_1);
  return;
}


```
