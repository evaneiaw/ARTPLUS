modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 1800618d0
nome: GetPrintingMethods
assinatura: vector<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_> GetPrintingMethods(void)
parametros: 0
retorno: vector<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_>

## Callers (xrefs de entrada)
- 1800a7f40 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7c84 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 1800351c0 FUN_1800351c0
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::vector<class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> >,class std::allocator<class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > > > __cdecl
   DocumentAutomationEngine::GetPrintingMethods(void) */

void __cdecl DocumentAutomationEngine::GetPrintingMethods(void)

{
  longlong lVar1;
  undefined8 *in_RCX;
  
                    /* 0x618d0  31
                       ?GetPrintingMethods@DocumentAutomationEngine@@YA?AV?$vector@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@XZ
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *in_RCX = 0;
    in_RCX[1] = 0;
    in_RCX[2] = 0;
    return;
  }
  FUN_1800351c0(lVar1,in_RCX);
  return;
}


```
