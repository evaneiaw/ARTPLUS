modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180065be0
nome: GetDotShapes
assinatura: vector<DocumentAutomationEngine::DotShape,std::allocator<DocumentAutomationEngine::DotShape>_> GetDotShapes(void)
parametros: 0
retorno: vector<DocumentAutomationEngine::DotShape,std::allocator<DocumentAutomationEngine::DotShape>_>

## Callers (xrefs de entrada)
- 1800a7f10 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7e70 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18002e9e0 FUN_18002e9e0
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::vector<struct DocumentAutomationEngine::DotShape,class std::allocator<struct
   DocumentAutomationEngine::DotShape> > __cdecl DocumentAutomationEngine::GetDotShapes(void) */

void __cdecl DocumentAutomationEngine::GetDotShapes(void)

{
  longlong lVar1;
  undefined8 *in_RCX;
  
                    /* 0x65be0  19
                       ?GetDotShapes@DocumentAutomationEngine@@YA?AV?$vector@UDotShape@DocumentAutomationEngine@@V?$allocator@UDotShape@DocumentAutomationEngine@@@std@@@std@@XZ
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *in_RCX = 0;
    in_RCX[1] = 0;
    in_RCX[2] = 0;
    return;
  }
  FUN_18002e9e0(lVar1,in_RCX);
  return;
}


```
