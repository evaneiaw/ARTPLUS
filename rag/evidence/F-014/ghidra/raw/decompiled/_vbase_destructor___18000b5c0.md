modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18000b5c0
nome: `vbase_destructor'
assinatura: void `vbase_destructor'(AutomationEngineModule * this)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7ed8 -> unknown (DATA)
- 1800c45e8 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)
- 18000b62c -> FUN_18000b610 @ 18000b610 (DATA)

## Callees (xrefs de saida)
- 18000b2e0 ~AutomationEngineModule

## Strings referenciadas
- 180085528 : 000acad6

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: void __cdecl DocumentAutomationEngine::AutomationEngineModule::`vbase destructor'(void)
   __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::_vbase_destructor_(AutomationEngineModule *this)

{
                    /* 0xb5c0  5  ??_DAutomationEngineModule@DocumentAutomationEngine@@QEAAXXZ */
  ~AutomationEngineModule(this + 0x10);
                    /* WARNING: Could not recover jumptable at 0x00018000b5da. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::Module::~Module((Module *)(this + 0x10));
  return;
}


```
