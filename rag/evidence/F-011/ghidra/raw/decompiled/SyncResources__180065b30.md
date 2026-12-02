modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180065b30
nome: SyncResources
assinatura: optional<bool> SyncResources(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_2, SyncDirection param_3)
parametros: 3
retorno: optional<bool>

## Callers (xrefs de entrada)
- 1800a7fd8 -> unknown (DATA)
- 1800c7e58 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)

## Callees (xrefs de saida)
- 18002e520 FUN_18002e520
- 1800458d0 FUN_1800458d0

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::optional<bool> __cdecl DocumentAutomationEngine::SyncResources(class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   const & __ptr64,enum DocumentAutomationEngine::SyncDirection) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::SyncResources
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_2,
          SyncDirection param_3)

{
  longlong lVar1;
  undefined4 in_register_00000084;
  int in_R9D;
  
                    /* 0x65b30  69
                       ?SyncResources@DocumentAutomationEngine@@YA?AV?$optional@_N@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@3@0W4SyncDirection@1@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    param_1[1] = (basic_string<char,std::char_traits<char>,std::allocator<char>_>)0x0;
  }
  else {
    FUN_1800458d0(lVar1,(undefined2 *)param_1,(undefined8 *)param_2,
                  CONCAT44(in_register_00000084,param_3),in_R9D);
  }
  return param_1;
}


```
