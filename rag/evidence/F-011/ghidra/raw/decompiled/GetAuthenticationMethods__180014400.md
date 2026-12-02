modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180014400
nome: GetAuthenticationMethods
assinatura: vector<DocumentAutomationEngine::AuthenticationMethodProperties,std::allocator<DocumentAutomationEngine::AuthenticationMethodProperties>_> GetAuthenticationMethods(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1, optional<DocumentAutomationEngine::ConnectionType> * param_2)
parametros: 2
retorno: vector<DocumentAutomationEngine::AuthenticationMethodProperties,std::allocator<DocumentAutomationEngine::AuthenticationMethodProperties>_>

## Callers (xrefs de entrada)
- 1800a7f08 -> DATA/IAT reference (no containing function) (DATA)
- 1800c4e28 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18002d490 FUN_18002d490

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::vector<struct DocumentAutomationEngine::AuthenticationMethodProperties,class
   std::allocator<struct DocumentAutomationEngine::AuthenticationMethodProperties> > __cdecl
   DocumentAutomationEngine::GetAuthenticationMethods(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64,class std::optional<enum
   DocumentAutomationEngine::ConnectionType> const & __ptr64) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::GetAuthenticationMethods
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1,
          optional<DocumentAutomationEngine::ConnectionType> *param_2)

{
  int *in_R8;
  
                    /* 0x14400  17
                       ?GetAuthenticationMethods@DocumentAutomationEngine@@YA?AV?$vector@UAuthenticationMethodProperties@DocumentAutomationEngine@@V?$allocator@UAuthenticationMethodProperties@DocumentAutomationEngine@@@std@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@3@AEBV?$optional@W4ConnectionType@DocumentAutomationEngine@@@3@@Z
                        */
  FUN_18002d490((longlong *)param_1,(char *)param_2,in_R8);
  return param_1;
}


```
