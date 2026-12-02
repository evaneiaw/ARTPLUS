modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180066700
nome: GetWorkflows
assinatura: vector<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_> GetWorkflows(void)
parametros: 0
retorno: vector<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_>

## Callers (xrefs de entrada)
- 1800a7f74 -> unknown (DATA)
- 1800c7f3c -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)

## Callees (xrefs de saida)
- 18003b870 FUN_18003b870
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::vector<class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> >,class std::allocator<class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > > > __cdecl
   DocumentAutomationEngine::GetWorkflows(void) */

void __cdecl DocumentAutomationEngine::GetWorkflows(void)

{
  longlong lVar1;
  longlong *in_RCX;
  
                    /* 0x66700  44
                       ?GetWorkflows@DocumentAutomationEngine@@YA?AV?$vector@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$allocator@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@2@@std@@XZ
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *in_RCX = 0;
    in_RCX[1] = 0;
    in_RCX[2] = 0;
    return;
  }
  FUN_18003b870(lVar1,in_RCX);
  return;
}


```
