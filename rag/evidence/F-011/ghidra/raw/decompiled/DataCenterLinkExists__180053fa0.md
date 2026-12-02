modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180053fa0
nome: DataCenterLinkExists
assinatura: bool DataCenterLinkExists(uri * param_1)
parametros: 1
retorno: bool

## Callers (xrefs de entrada)
- 1800a7f00 -> DATA/IAT reference (no containing function) (DATA)
- 1800c75f4 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)
- 18000bd63 -> FUN_18000bd60 @ 18000bd60 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- EXTERNAL:00000080 ToPath
- 18002cea0 FUN_18002cea0
- 18002e520 FUN_18002e520
- 18000c690 FUN_18000c690

## Strings referenciadas
- 1800c1738 : 0x0
- 180085768 : 000ae97a

## Pseudocodigo (Ghidra Decompiler)
```c

/* bool __cdecl DocumentAutomationEngine::DataCenterLinkExists(class boost::network::uri::uri const
   & __ptr64) */

bool __cdecl DocumentAutomationEngine::DataCenterLinkExists(uri *param_1)

{
  bool bVar1;
  bool bVar2;
  longlong lVar3;
  uri local_38 [32];
  char local_18;
  
                    /* 0x53fa0  15
                       ?DataCenterLinkExists@DocumentAutomationEngine@@YA_NAEBVuri@2network@boost@@@Z
                        */
  bVar2 = false;
  if (DAT_1800c1738 != 0) {
    lVar3 = ExtraBoostFilesystem::FolderMapping::ToPath((FolderMapping *)DAT_1800c1738,local_38);
    bVar2 = true;
    if (*(char *)(lVar3 + 0x20) == '\0') {
      bVar1 = true;
      goto LAB_180053fdf;
    }
  }
  bVar1 = false;
LAB_180053fdf:
  if ((bVar2) && (local_18 != '\0')) {
    FUN_18000c690((longlong *)local_38);
  }
  if (!bVar1) {
    lVar3 = FUN_18002e520();
    if (lVar3 != 0) {
      bVar2 = FUN_18002cea0(lVar3);
      return bVar2;
    }
  }
  return false;
}


```
