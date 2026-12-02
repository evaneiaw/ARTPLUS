modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180065c50
nome: LoadWorkflowVariables
assinatura: void LoadWorkflowVariables(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7f90 -> unknown (DATA)
- 1800c7e88 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)

## Callees (xrefs de saida)
- 18002e520 FUN_18002e520
- 18003d680 FUN_18003d680

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::LoadWorkflowVariables(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64) */

void __cdecl
DocumentAutomationEngine::LoadWorkflowVariables
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  longlong lVar1;
  
                    /* 0x65c50  51
                       ?LoadWorkflowVariables@DocumentAutomationEngine@@YAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  lVar1 = FUN_18002e520();
  FUN_18003d680(lVar1,(char *)param_1);
  return;
}


```
