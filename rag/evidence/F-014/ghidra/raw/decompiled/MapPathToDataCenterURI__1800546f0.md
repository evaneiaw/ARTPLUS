modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 1800546f0
nome: MapPathToDataCenterURI
assinatura: optional<boost::network::uri::uri> MapPathToDataCenterURI(path * param_1)
parametros: 1
retorno: optional<boost::network::uri::uri>

## Callers (xrefs de entrada)
- 1800a7f9c -> DATA/IAT reference (no containing function) (DATA)
- 1800c763c -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)
- 18003c30d -> FUN_18003c250 @ 18003c250 (UNCONDITIONAL_CALL)
- 18004705d -> FUN_180047040 @ 180047040 (UNCONDITIONAL_CALL)
- 18000bd2f -> FUN_18000bd20 @ 18000bd20 (UNCONDITIONAL_CALL)
- 18002aa53 -> FUN_18002a9f0 @ 18002a9f0 (UNCONDITIONAL_CALL)
- 18002adb3 -> FUN_18002ad50 @ 18002ad50 (UNCONDITIONAL_CALL)
- 180031f00 -> FUN_180031ec0 @ 180031ec0 (UNCONDITIONAL_CALL)
- 180035af0 -> FUN_180035ab0 @ 180035ab0 (UNCONDITIONAL_CALL)
- 1800363c1 -> FUN_180036340 @ 180036340 (UNCONDITIONAL_CALL)
- 1800370b0 -> FUN_180037070 @ 180037070 (UNCONDITIONAL_CALL)
- 1800376ac -> FUN_180037460 @ 180037460 (UNCONDITIONAL_CALL)
- 18005fd59 -> GetServerURIForPath @ 18005fd20 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- EXTERNAL:00000093 ToURI

## Strings referenciadas
- 1800c1738 : 0x0
- 180085800 : 000ae9f4

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::optional<class boost::network::uri::uri> __cdecl
   DocumentAutomationEngine::MapPathToDataCenterURI(class boost::filesystem::path const & __ptr64)
    */

path * __cdecl DocumentAutomationEngine::MapPathToDataCenterURI(path *param_1)

{
                    /* 0x546f0  54
                       ?MapPathToDataCenterURI@DocumentAutomationEngine@@YA?AV?$optional@Vuri@1network@boost@@@std@@AEBVpath@filesystem@boost@@@Z
                        */
  if (DAT_1800c1738 == 0) {
    param_1[200] = (path)0x0;
    return param_1;
  }
  ExtraBoostFilesystem::FolderMapping::ToURI((FolderMapping *)DAT_1800c1738,param_1);
  return param_1;
}


```
