modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18005fd20
nome: GetServerURIForPath
assinatura: optional<boost::network::uri::uri> GetServerURIForPath(path * param_1)
parametros: 1
retorno: optional<boost::network::uri::uri>

## Callers (xrefs de entrada)
- 1800a7f68 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7bd0 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)
- 18006125e -> FUN_180061230 @ 180061230 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- 1800546f0 MapPathToDataCenterURI
- 18000b400 FUN_18000b400
- EXTERNAL:00000092 ToURI
- 1800795b0 __security_check_cookie
- 18004c350 FUN_18004c350
- 180054200 FUN_180054200
- 180010100 FUN_180010100

## Strings referenciadas
- 1800b3600 : 0x2b992ddfa232
- 1800857f8 : 000ae3fa

## Pseudocodigo (Ghidra Decompiler)
```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* class std::optional<class boost::network::uri::uri> __cdecl
   DocumentAutomationEngine::GetServerURIForPath(class boost::filesystem::path const & __ptr64) */

path * __cdecl DocumentAutomationEngine::GetServerURIForPath(path *param_1)

{
  bool bVar1;
  undefined8 *puVar2;
  undefined1 auStack_118 [40];
  path *local_f0;
  path local_e8 [208];
  ulonglong local_18;
  
                    /* 0x5fd20  41
                       ?GetServerURIForPath@DocumentAutomationEngine@@YA?AV?$optional@Vuri@1network@boost@@@std@@AEBVpath@filesystem@boost@@@Z
                        */
  local_18 = DAT_1800b3600 ^ (ulonglong)auStack_118;
  local_f0 = param_1;
  bVar1 = FUN_180054200();
  if (bVar1) {
    MapPathToDataCenterURI(param_1);
  }
  else {
    puVar2 = (undefined8 *)ExtraBoostFilesystem::ToURI(local_e8);
    local_f0 = param_1;
    FUN_180010100((undefined8 *)param_1,puVar2);
    *(undefined8 *)(param_1 + 0x20) = 0;
    *(undefined8 *)(param_1 + 0x28) = 0;
    param_1[0x30] = (path)0x0;
    param_1[0x48] = (path)0x0;
    param_1[0x60] = (path)0x0;
    param_1[0x78] = (path)0x0;
    param_1[0x90] = (path)0x0;
    param_1[0xa8] = (path)0x0;
    FUN_18004c350((undefined8 *)param_1);
    param_1[200] = (path)0x1;
    FUN_18000b400((longlong *)local_e8);
  }
  return param_1;
}


```
