modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180014460
nome: GetServerVersion
assinatura: optional<DocumentAutomationEngine::ServerVersion> GetServerVersion(void)
parametros: 0
retorno: optional<DocumentAutomationEngine::ServerVersion>

## Callers (xrefs de entrada)
- 1800a7f6c -> DATA/IAT reference (no containing function) (DATA)
- 1800c4e40 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18003a610 FUN_18003a610
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::optional<struct DocumentAutomationEngine::ServerVersion> __cdecl
   DocumentAutomationEngine::GetServerVersion(void) */

void __cdecl DocumentAutomationEngine::GetServerVersion(void)

{
  longlong lVar1;
  long *plVar2;
  undefined8 *in_RCX;
  long local_res10 [6];
  
                    /* 0x14460  42
                       ?GetServerVersion@DocumentAutomationEngine@@YA?AV?$optional@UServerVersion@DocumentAutomationEngine@@@std@@XZ
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *(undefined1 *)(in_RCX + 1) = 0;
    return;
  }
  plVar2 = FUN_18003a610(lVar1,local_res10);
  *(undefined1 *)(in_RCX + 1) = 1;
  *in_RCX = *(undefined8 *)plVar2;
  return;
}


```
