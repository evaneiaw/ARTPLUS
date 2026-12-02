modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180054de0
nome: SyncURIFromServer
assinatura: bool SyncURIFromServer(uri * param_1)
parametros: 1
retorno: bool

## Callers (xrefs de entrada)
- 1800a7fdc -> DATA/IAT reference (no containing function) (DATA)
- 1800c766c -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 180045550 FUN_180045550
- 18000b400 FUN_18000b400
- 18007911c free
- EXTERNAL:0000020f _invalid_parameter_noinfo_noreturn
- 1800514b0 FUN_1800514b0
- 180079010 `eh_vector_destructor_iterator'
- 1800795b0 __security_check_cookie
- 18004c350 FUN_18004c350
- 18002e520 FUN_18002e520
- 180010100 FUN_180010100
- 1800480f0 FUN_1800480f0

## Strings referenciadas
- 1800b3600 : 0x2b992ddfa232
- 1800c1738 : 0x0
- 180086120 : 000b244c

## Pseudocodigo (Ghidra Decompiler)
```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* bool __cdecl DocumentAutomationEngine::SyncURIFromServer(class boost::network::uri::uri const &
   __ptr64) */

bool __cdecl DocumentAutomationEngine::SyncURIFromServer(uri *param_1)

{
  longlong *plVar1;
  longlong lVar2;
  longlong *plVar3;
  bool bVar4;
  undefined1 auStack_148 [32];
  longlong *local_128;
  longlong *plStack_120;
  longlong local_118;
  undefined1 *local_110;
  undefined8 *local_108;
  longlong local_100;
  longlong local_f8;
  undefined8 local_e8 [4];
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined1 local_b8;
  undefined1 local_a0;
  undefined1 local_88;
  undefined1 local_70;
  undefined1 local_58;
  undefined1 local_40;
  undefined1 local_20 [8];
  ulonglong local_18;
  
                    /* 0x54de0  70
                       ?SyncURIFromServer@DocumentAutomationEngine@@YA_NAEBVuri@2network@boost@@@Z
                        */
  local_18 = DAT_1800b3600 ^ (ulonglong)auStack_148;
  if ((DAT_1800c1738 == 0) || (lVar2 = FUN_18002e520(), lVar2 == 0)) {
    bVar4 = false;
  }
  else {
    FUN_180010100(local_e8,(undefined8 *)param_1);
    local_c8 = 0;
    uStack_c0 = 0;
    local_b8 = 0;
    local_a0 = 0;
    local_88 = 0;
    local_70 = 0;
    local_58 = 0;
    local_40 = 0;
    FUN_18004c350(local_e8);
    local_128 = (longlong *)0x0;
    plStack_120 = (longlong *)0x0;
    local_118 = 0;
    local_110 = local_20;
    local_108 = local_e8;
    FUN_1800514b0(&local_128,1,&local_108,(longlong *)&local_110);
    FUN_180045550(lVar2,&local_100,(longlong *)&local_128);
    plVar1 = plStack_120;
    plVar3 = local_128;
    if (local_128 != (longlong *)0x0) {
      for (; plVar3 != plVar1; plVar3 = plVar3 + 0x19) {
        FUN_18000b400(plVar3);
      }
      lVar2 = SUB168(SEXT816(-0x5c28f5c28f5c28f5) * SEXT816(local_118 - (longlong)local_128),8) +
              (local_118 - (longlong)local_128);
      plVar3 = local_128;
      if ((0xfff < (ulonglong)(((lVar2 >> 7) - (lVar2 >> 0x3f)) * 200)) &&
         (plVar3 = (longlong *)local_128[-1],
         0x1f < (ulonglong)((longlong)local_128 + (-8 - (longlong)plVar3)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(plVar3);
      local_128 = (longlong *)0x0;
      plStack_120 = (longlong *)0x0;
      local_118 = 0;
    }
    _eh_vector_destructor_iterator_(local_e8,200,1,FUN_18000b400);
    bVar4 = local_100 == local_f8;
    FUN_1800480f0(&local_100);
  }
  return bVar4;
}


```
