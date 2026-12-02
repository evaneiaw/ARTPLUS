modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18000bbb0
nome: RegisterWorkflowCategory
assinatura: void RegisterWorkflowCategory(AutomationEngineModule * this)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7fb8 -> unknown (DATA)
- 1800c466c -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)

## Callees (xrefs de saida)
- 180066220 FUN_180066220

## Strings referenciadas
- 180085e70 : 000adcae

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: void __cdecl
   DocumentAutomationEngine::AutomationEngineModule::RegisterWorkflowCategory(void) __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::RegisterWorkflowCategory
          (AutomationEngineModule *this)

{
  CDataCategory *pCVar1;
  
                    /* 0xbbb0  61
                       ?RegisterWorkflowCategory@AutomationEngineModule@DocumentAutomationEngine@@QEAAXXZ
                        */
  pCVar1 = (CDataCategory *)FUN_180066220();
                    /* WARNING: Could not recover jumptable at 0x00018000bbc2. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  VariableEngine::CCategoryPool::RegisterCategory(pCVar1,true);
  return;
}


```
