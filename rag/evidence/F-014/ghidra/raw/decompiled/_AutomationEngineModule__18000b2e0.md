modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18000b2e0
nome: ~AutomationEngineModule
assinatura: void ~AutomationEngineModule(AutomationEngineModule * this)
parametros: 1
retorno: void

## Callers (xrefs de entrada)
- 1800a7ecc -> unknown (DATA)
- 1800c45a0 -> unknown (DATA)
- 18009af18 -> unknown (DATA)
- 18009af28 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)
- 18000b5cd -> `vbase_destructor' @ 18000b5c0 (UNCONDITIONAL_CALL)
- 18000b676 -> FUN_18000b610 @ 18000b610 (UNCONDITIONAL_CALL)

## Callees (xrefs de saida)
- 180067ec0 FUN_180067ec0
- 1800671d0 FUN_1800671d0
- 1800099e0 FUN_1800099e0
- 18007911c free
- EXTERNAL:00000041 ~DocumentListener

## Strings referenciadas
- 1800beeb8 : 0x0
- 180085550 : 000acce4

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: virtual __cdecl
   DocumentAutomationEngine::AutomationEngineModule::~AutomationEngineModule(void) __ptr64 */

void __thiscall
DocumentAutomationEngine::AutomationEngineModule::~AutomationEngineModule
          (AutomationEngineModule *this)

{
  void *this_00;
  
                    /* 0xb2e0  2  ??1AutomationEngineModule@DocumentAutomationEngine@@UEAA@XZ */
  *(undefined ***)(this + (longlong)*(int *)(*(longlong *)(this + -0x10) + 4) + -0x10) = _vftable_;
  *(int *)(this + (longlong)*(int *)(*(longlong *)(this + -0x10) + 4) + -0x14) =
       *(int *)(*(longlong *)(this + -0x10) + 4) + -0x10;
  this_00 = DAT_1800beeb8;
  DAT_1800beeb8 = (void *)0x0;
  if (this_00 != (void *)0x0) {
    FUN_180067ec0((undefined8 *)((longlong)this_00 + 0x200));
    FUN_1800671d0((undefined8 *)((longlong)this_00 + 0x18));
    FUN_1800099e0((longlong)this_00 + 8,(longlong)this_00 + 8,
                  *(longlong **)(*(longlong *)((longlong)this_00 + 8) + 8));
    free(*(void **)((longlong)this_00 + 8));
    ArtDoc::DocumentListener::~DocumentListener(this_00);
    free(this_00);
  }
  return;
}


```
