modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18005fc10
nome: GetJobInks
assinatura: vector<DocumentAutomationEngine::Ink,std::allocator<DocumentAutomationEngine::Ink>_> GetJobInks(path * param_1)
parametros: 1
retorno: vector<DocumentAutomationEngine::Ink,std::allocator<DocumentAutomationEngine::Ink>_>

## Callers (xrefs de entrada)
- 1800a7f30 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7bac -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18002e520 FUN_18002e520
- 180033960 FUN_180033960

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::vector<struct DocumentAutomationEngine::Ink,class std::allocator<struct
   DocumentAutomationEngine::Ink> > __cdecl DocumentAutomationEngine::GetJobInks(class
   boost::filesystem::path const & __ptr64) */

path * __cdecl DocumentAutomationEngine::GetJobInks(path *param_1)

{
  longlong lVar1;
  
                    /* 0x5fc10  27
                       ?GetJobInks@DocumentAutomationEngine@@YA?AV?$vector@UInk@DocumentAutomationEngine@@V?$allocator@UInk@DocumentAutomationEngine@@@std@@@std@@AEBVpath@filesystem@boost@@@Z
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *(undefined8 *)param_1 = 0;
    *(undefined8 *)(param_1 + 8) = 0;
    *(undefined8 *)(param_1 + 0x10) = 0;
    return param_1;
  }
  FUN_180033960(lVar1,(undefined8 *)param_1);
  return param_1;
}


```
