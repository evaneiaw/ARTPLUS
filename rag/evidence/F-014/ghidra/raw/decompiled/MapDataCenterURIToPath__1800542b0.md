modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 1800542b0
nome: MapDataCenterURIToPath
assinatura: optional<boost::filesystem::path> MapDataCenterURIToPath(Document * param_1, uri * param_2, bool param_3)
parametros: 3
retorno: optional<boost::filesystem::path>

## Callers (xrefs de entrada)
- 1800a7f94 -> DATA/IAT reference (no containing function) (DATA)
- 1800c7624 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)
- 18000bd11 -> FUN_18000bcf0 @ 18000bcf0 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- 18000b400 FUN_18000b400
- 18007911c free
- 1800514b0 FUN_1800514b0
- 180079010 `eh_vector_destructor_iterator'
- 1800480f0 FUN_1800480f0
- 180045550 FUN_180045550
- EXTERNAL:0000020f _invalid_parameter_noinfo_noreturn
- 1800795b0 __security_check_cookie
- 180053a30 FUN_180053a30
- EXTERNAL:00000080 ToPath
- 180054730 OnFileSyncing
- 18004c350 FUN_18004c350
- 18002e520 FUN_18002e520
- 180022260 FUN_180022260
- 180010100 FUN_180010100

## Strings referenciadas
- 1800b3600 : 0x2b992ddfa232
- 1800c1738 : 0x0
- 180085768 : 000ae97a
- 180086120 : 000b244c

## Pseudocodigo (Ghidra Decompiler)
```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Removing unreachable block (ram,0x000180054565) */
/* WARNING: Removing unreachable block (ram,0x00018005457e) */
/* WARNING: Removing unreachable block (ram,0x000180054593) */
/* WARNING: Removing unreachable block (ram,0x00018005459a) */
/* class std::optional<class boost::filesystem::path> __cdecl
   DocumentAutomationEngine::MapDataCenterURIToPath(class ArtDoc::Document const * __ptr64,class
   boost::network::uri::uri const & __ptr64,bool) */

Document * __cdecl
DocumentAutomationEngine::MapDataCenterURIToPath(Document *param_1,uri *param_2,bool param_3)

{
  longlong *plVar1;
  longlong lVar2;
  signal<void___cdecl(ArtDoc::Document_const*___ptr64,boost::network::uri::uri),boost::signals2::optional_last_value<void>,int,std::less<int>,boost::function<void___cdecl(ArtDoc::Document_const*___ptr64,boost::network::uri::uri)>,boost::function<void___cdecl(boost::signals2::connection_const&___ptr64,ArtDoc::Document_const*___ptr64,boost::network::uri::uri)>,boost::signals2::mutex>
  *psVar3;
  Document *pDVar4;
  longlong *plVar5;
  undefined7 in_register_00000081;
  char cVar6;
  longlong *in_R9;
  undefined1 auStack_278 [32];
  Document *local_258;
  longlong *local_250;
  longlong *plStack_248;
  longlong local_240;
  Document *local_238 [2];
  undefined2 local_228;
  undefined6 uStack_226;
  undefined8 uStack_220;
  undefined8 local_218;
  undefined8 uStack_210;
  char local_208;
  longlong local_200 [3];
  undefined8 local_1e8 [26];
  Document local_118 [32];
  undefined8 local_f8;
  undefined8 uStack_f0;
  undefined1 local_e8;
  undefined1 local_d0;
  undefined1 local_b8;
  undefined1 local_a0;
  undefined1 local_88;
  undefined1 local_70;
  Document local_50 [8];
  ulonglong local_48;
  
                    /* 0x542b0  52
                       ?MapDataCenterURIToPath@DocumentAutomationEngine@@YA?AV?$optional@Vpath@filesystem@boost@@@std@@PEBVDocument@ArtDoc@@AEBVuri@6network@boost@@_N@Z
                        */
  local_48 = DAT_1800b3600 ^ (ulonglong)auStack_278;
  cVar6 = (char)in_R9;
  if (DAT_1800c1738 == 0) {
    param_1[0x20] = (Document)0x0;
    return param_1;
  }
  local_258 = param_1;
  ExtraBoostFilesystem::FolderMapping::ToPath((FolderMapping *)DAT_1800c1738,(uri *)&local_228);
  if (((cVar6 != '\0') && (local_208 != '\0')) && (lVar2 = FUN_18002e520(), lVar2 != 0)) {
    psVar3 = OnFileSyncing();
    pDVar4 = (Document *)
             FUN_180022260(local_1e8,(undefined8 *)CONCAT71(in_register_00000081,param_3));
    plVar5 = *(longlong **)(psVar3 + 0x10);
    local_238[0] = local_118;
    local_258 = pDVar4;
    FUN_180010100((undefined8 *)local_118,(undefined8 *)pDVar4);
    local_f8 = 0;
    uStack_f0 = 0;
    local_e8 = 0;
    local_d0 = 0;
    local_b8 = 0;
    local_a0 = 0;
    local_88 = 0;
    local_70 = 0;
    FUN_18004c350((undefined8 *)local_118);
    FUN_180053a30(plVar5,param_2,(longlong *)local_118,in_R9);
    FUN_18000b400((longlong *)pDVar4);
    FUN_180010100((undefined8 *)local_118,(undefined8 *)CONCAT71(in_register_00000081,param_3));
    local_f8 = 0;
    uStack_f0 = 0;
    local_e8 = 0;
    local_d0 = 0;
    local_b8 = 0;
    local_a0 = 0;
    local_88 = 0;
    local_70 = 0;
    FUN_18004c350((undefined8 *)local_118);
    local_250 = (longlong *)0x0;
    plStack_248 = (longlong *)0x0;
    local_240 = 0;
    local_238[0] = local_50;
    local_258 = local_118;
    FUN_1800514b0(&local_250,1,&local_258,(longlong *)local_238);
    FUN_180045550(lVar2,local_200,(longlong *)&local_250);
    FUN_1800480f0(local_200);
    plVar1 = plStack_248;
    plVar5 = local_250;
    if (local_250 != (longlong *)0x0) {
      for (; plVar5 != plVar1; plVar5 = plVar5 + 0x19) {
        FUN_18000b400(plVar5);
      }
      lVar2 = SUB168(SEXT816(-0x5c28f5c28f5c28f5) * SEXT816(local_240 - (longlong)local_250),8) +
              (local_240 - (longlong)local_250);
      plVar5 = local_250;
      if ((0xfff < (ulonglong)(((lVar2 >> 7) - (lVar2 >> 0x3f)) * 200)) &&
         (plVar5 = (longlong *)local_250[-1],
         0x1f < (ulonglong)((longlong)local_250 + (-8 - (longlong)plVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(plVar5);
      local_250 = (longlong *)0x0;
      plStack_248 = (longlong *)0x0;
      local_240 = 0;
    }
    _eh_vector_destructor_iterator_(local_118,200,1,FUN_18000b400);
  }
  param_1[0x20] = (Document)0x0;
  if (local_208 != '\0') {
    *(ulonglong *)param_1 = CONCAT62(uStack_226,local_228);
    *(undefined8 *)(param_1 + 8) = uStack_220;
    *(undefined8 *)(param_1 + 0x10) = local_218;
    *(undefined8 *)(param_1 + 0x18) = uStack_210;
    param_1[0x20] = (Document)0x1;
  }
  return param_1;
}


```
