modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180065dd0
nome: SetTaskID
assinatura: void SetTaskID(optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_> param_1)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7fd4 -> unknown (DATA)
- 1800c7eb8 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)

## Callees (xrefs de saida)
- 180010100 FUN_180010100
- 18002e520 FUN_18002e520
- 180010610 FUN_180010610
- 180043920 FUN_180043920

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::SetTaskID(class std::optional<class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > >) */

void __cdecl DocumentAutomationEngine::SetTaskID(longlong *param_1)

{
  longlong lVar1;
  bool bVar2;
  longlong local_38 [4];
  undefined1 local_18;
  
                    /* 0x65dd0  68
                       ?SetTaskID@DocumentAutomationEngine@@YAXV?$optional@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@@Z
                        */
  lVar1 = FUN_18002e520();
  local_18 = 0;
  bVar2 = (char)param_1[4] != '\0';
  if (bVar2) {
    FUN_180010100(local_38,param_1);
  }
  local_18 = bVar2;
  FUN_180043920(lVar1,local_38);
  FUN_180010610(param_1);
  return;
}


```
