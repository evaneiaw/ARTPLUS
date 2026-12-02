modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180065a40
nome: IsResourceUpToDate
assinatura: optional<bool> IsResourceUpToDate(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)
parametros: 1
retorno: optional<bool>

## Callers (xrefs de entrada)
- 1800a7f88 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7e34 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18003cca0 FUN_18003cca0
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::optional<bool> __cdecl DocumentAutomationEngine::IsResourceUpToDate(class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64) */

basic_string<char,std::char_traits<char>,std::allocator<char>_> * __cdecl
DocumentAutomationEngine::IsResourceUpToDate
          (basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  longlong lVar1;
  undefined8 *in_RDX;
  
                    /* 0x65a40  49
                       ?IsResourceUpToDate@DocumentAutomationEngine@@YA?AV?$optional@_N@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@3@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    param_1[1] = (basic_string<char,std::char_traits<char>,std::allocator<char>_>)0x0;
    return param_1;
  }
  FUN_18003cca0(lVar1,(longlong)param_1,in_RDX);
  return param_1;
}


```
