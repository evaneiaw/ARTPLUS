modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180014420
nome: GetMyWorkspaceSettings
assinatura: optional<std::pair<boost::network::uri::uri,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_> GetMyWorkspaceSettings(void)
parametros: 0
retorno: optional<std::pair<boost::network::uri::uri,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_>

## Callers (xrefs de entrada)
- 1800a7f38 -> DATA/IAT reference (no containing function) (DATA)
- 1800c4e34 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 1800348c0 FUN_1800348c0
- 18002e520 FUN_18002e520

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* class std::optional<struct std::pair<class boost::network::uri::uri,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > > > __cdecl
   DocumentAutomationEngine::GetMyWorkspaceSettings(void) */

void __cdecl DocumentAutomationEngine::GetMyWorkspaceSettings(void)

{
  longlong lVar1;
  undefined8 *in_RCX;
  
                    /* 0x14420  29
                       ?GetMyWorkspaceSettings@DocumentAutomationEngine@@YA?AV?$optional@U?$pair@Vuri@1network@boost@@V?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@std@@@std@@XZ
                        */
  lVar1 = FUN_18002e520();
  if (lVar1 == 0) {
    *(undefined1 *)(in_RCX + 0x1d) = 0;
    return;
  }
  FUN_1800348c0(lVar1,in_RCX);
  return;
}


```
