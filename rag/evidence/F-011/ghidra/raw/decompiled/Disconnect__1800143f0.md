modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 1800143f0
nome: Disconnect
assinatura: void Disconnect(void)
parametros: 0
retorno: void

## Callers (xrefs de entrada)
- 1800a7f04 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
(nenhum)

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* void __cdecl DocumentAutomationEngine::Disconnect(void) */

void __cdecl DocumentAutomationEngine::Disconnect(void)

{
  longlong *_Memory;
  int iVar1;
  Category *pCVar2;
  
                    /* 0x143f0  16  ?Disconnect@DocumentAutomationEngine@@YAXXZ */
  iVar1 = _Mtx_lock(&DAT_1800bfda0);
  if (iVar1 != 0) {
                    /* WARNING: Subroutine does not return */
    std::_Throw_Cpp_error(5);
  }
  if (DAT_1800bfdec == 0x7fffffff) {
    DAT_1800bfdec = 0x7ffffffe;
                    /* WARNING: Subroutine does not return */
    std::_Throw_Cpp_error(6);
  }
  BGM_TAuthenticator::Reset();
  _Memory = DAT_1800c0bb0;
  DAT_1800c0bb0 = (longlong *)0x0;
  if (_Memory != (longlong *)0x0) {
    FUN_180023a30(_Memory);
    free(_Memory);
  }
  pCVar2 = FUN_180058570();
  VariableEngine::CCategoryPool::RegisterCategory((CDataCategory *)pCVar2,true);
  _Mtx_unlock(&DAT_1800bfda0);
  return;
}


```
