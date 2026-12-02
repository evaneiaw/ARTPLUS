modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18000bb30
nome: GetName
assinatura: basic_string<char,std::char_traits<char>,std::allocator<char>_> GetName(AutomationEngineModule * this)
parametros: 1
retorno: basic_string<char,std::char_traits<char>,std::allocator<char>_>

## Callers (xrefs de entrada)
- 1800a7f3c -> unknown (DATA)
- 1800c4660 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)
- 18000bb2b -> FUN_18000bb24 @ 18000bb24 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- 1800790e0 FUN_1800790e0

## Strings referenciadas
- 18008a428 : Automation Engine module

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: virtual class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> > __cdecl
   DocumentAutomationEngine::AutomationEngineModule::GetName(void)const __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::GetName(AutomationEngineModule *this)

{
  char *pcVar1;
  undefined8 *in_RDX;
  
                    /* 0xbb30  30
                       ?GetName@AutomationEngineModule@DocumentAutomationEngine@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  *in_RDX = 0;
  in_RDX[1] = 0;
  in_RDX[2] = 0;
  in_RDX[3] = 0xf;
  pcVar1 = (char *)FUN_1800790e0(0x20);
  *in_RDX = pcVar1;
  in_RDX[2] = 0x18;
  in_RDX[3] = 0x1f;
  builtin_strncpy(pcVar1,"Automation Engine module",0x19);
  return;
}


```
