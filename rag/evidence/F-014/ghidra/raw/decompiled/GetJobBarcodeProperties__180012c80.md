modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180012c80
nome: GetJobBarcodeProperties
assinatura: vector<DocumentAutomationEngine::BarcodeProperties,std::allocator<DocumentAutomationEngine::BarcodeProperties>_> GetJobBarcodeProperties(path * param_1)
parametros: 1
retorno: vector<DocumentAutomationEngine::BarcodeProperties,std::allocator<DocumentAutomationEngine::BarcodeProperties>_>

## Callers (xrefs de entrada)
- 1800a7f24 -> DATA/IAT reference (no containing function) (DATA)
- 1800c4bb8 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 180012550 FUN_180012550

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::vector<struct DocumentAutomationEngine::BarcodeProperties,class std::allocator<struct
   DocumentAutomationEngine::BarcodeProperties> > __cdecl
   DocumentAutomationEngine::GetJobBarcodeProperties(class boost::filesystem::path const & __ptr64)
    */

path * __cdecl DocumentAutomationEngine::GetJobBarcodeProperties(path *param_1)

{
  path *in_RDX;
  
                    /* 0x12c80  24
                       ?GetJobBarcodeProperties@DocumentAutomationEngine@@YA?AV?$vector@UBarcodeProperties@DocumentAutomationEngine@@V?$allocator@UBarcodeProperties@DocumentAutomationEngine@@@std@@@std@@AEBVpath@filesystem@boost@@@Z
                        */
  FUN_180012550((longlong *)param_1,in_RDX,0);
  return param_1;
}


```
