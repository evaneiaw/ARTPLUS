modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180065ce0
nome: RefreshSmartNames
assinatura: void RefreshSmartNames(int param_1, optional<boost::filesystem::path> param_2)
parametros: 2
retorno: void

## Callers (xrefs de entrada)
- 1800a7fb4 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7ea0 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18003ff30 FUN_18003ff30
- 18002e520 FUN_18002e520
- 18000a4b0 FUN_18000a4b0
- 18000c690 FUN_18000c690

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::RefreshSmartNames(int,class std::optional<class
   boost::filesystem::path>) */

void __cdecl DocumentAutomationEngine::RefreshSmartNames(int param_1,longlong *param_2)

{
  SmartNameUtils *pSVar1;
  bool bVar2;
  undefined8 ***local_38 [4];
  undefined1 local_18;
  
                    /* 0x65ce0  60
                       ?RefreshSmartNames@DocumentAutomationEngine@@YAXHV?$optional@Vpath@filesystem@boost@@@std@@@Z
                        */
  pSVar1 = (SmartNameUtils *)FUN_18002e520();
  if (pSVar1 != (SmartNameUtils *)0x0) {
    local_18 = 0;
    bVar2 = (char)param_2[4] != '\0';
    if (bVar2) {
      FUN_18000a4b0(local_38,param_2);
    }
    local_18 = bVar2;
    FUN_18003ff30(pSVar1,param_1,local_38);
  }
  if ((char)param_2[4] != '\0') {
    FUN_18000c690(param_2);
  }
  return;
}


```
