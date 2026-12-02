modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18005fc70
nome: GetJobParameters
assinatura: vector<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_> GetJobParameters(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)
parametros: 1
retorno: vector<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_>

## Callers (xrefs de entrada)
- 1800a7f34 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7bb8 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 1800343d0 FUN_1800343d0
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::vector<struct std::pair<class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> >,class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > >,class std::allocator<struct std::pair<class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > > > __cdecl
   DocumentAutomationEngine::GetJobParameters(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::GetJobParameters
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  longlong lVar1;
  char *in_RDX;
  
                    /* 0x5fc70  28
                       ?GetJobParameters@DocumentAutomationEngine@@YA?AV?$vector@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@V?$allocator@U?$pair@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V12@@std@@@2@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@3@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    return param_1;
  }
  FUN_1800343d0(lVar1,(longlong *)param_1,in_RDX);
  return param_1;
}


```
