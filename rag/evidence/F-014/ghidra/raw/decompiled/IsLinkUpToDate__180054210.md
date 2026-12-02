modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180054210
nome: IsLinkUpToDate
assinatura: optional<bool> IsLinkUpToDate(uri * param_1, optional<boost::posix_time::ptime> * param_2, optional<unsigned___int64> * param_3, optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_> * param_4)
parametros: 4
retorno: optional<bool>

## Callers (xrefs de entrada)
- 1800a7f84 -> DATA/IAT reference (no containing function) (DATA)
- 1800c760c -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18003cc30 FUN_18003cc30
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::optional<bool> __cdecl DocumentAutomationEngine::IsLinkUpToDate(class
   boost::network::uri::uri const & __ptr64,class std::optional<class boost::posix_time::ptime>
   const & __ptr64,class std::optional<unsigned __int64> const & __ptr64,class std::optional<class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > const &
   __ptr64) */

uri * __cdecl
DocumentAutomationEngine::IsLinkUpToDate
          (uri *param_1,optional<boost::posix_time::ptime> *param_2,
          optional<unsigned___int64> *param_3,
          optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_> *param_4)

{
  longlong lVar1;
  
                    /* 0x54210  48
                       ?IsLinkUpToDate@DocumentAutomationEngine@@YA?AV?$optional@_N@std@@AEBVuri@4network@boost@@AEBV?$optional@Vptime@posix_time@boost@@@3@AEBV?$optional@_K@3@AEBV?$optional@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@3@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    param_1[1] = (uri)0x0;
  }
  else {
    FUN_18003cc30(lVar1,param_1,param_2,param_3,param_4);
  }
  return param_1;
}


```
