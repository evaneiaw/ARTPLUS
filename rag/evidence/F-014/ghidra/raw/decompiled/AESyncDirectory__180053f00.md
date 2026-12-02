modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 180053f00
nome: AESyncDirectory
assinatura: path AESyncDirectory(void)
parametros: 0
retorno: path

## Callers (xrefs de entrada)
- 1800a7edc -> DATA/IAT reference (no containing function) (DATA)
- 1800c75dc -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
- 18007a2ce _Mtx_lock
- 18007a238 _Mtx_unlock
- 18007a2d4 _Throw_Cpp_error
- 18000a4b0 FUN_18000a4b0

## Strings referenciadas
- 1800c16e0 : 0x0

## Pseudocodigo (Ghidra Decompiler)
```c

/* class boost::filesystem::path __cdecl DocumentAutomationEngine::AESyncDirectory(void) */

void __cdecl DocumentAutomationEngine::AESyncDirectory(void)

{
  int iVar1;
  undefined8 *in_RCX;
  
                    /* 0x53f00  6
                       ?AESyncDirectory@DocumentAutomationEngine@@YA?AVpath@filesystem@boost@@XZ */
  iVar1 = _Mtx_lock(&DAT_1800c16e0);
  if (iVar1 != 0) {
                    /* WARNING: Subroutine does not return */
    std::_Throw_Cpp_error(5);
  }
  if (DAT_1800c172c == 0x7fffffff) {
    DAT_1800c172c = 0x7ffffffe;
                    /* WARNING: Subroutine does not return */
    std::_Throw_Cpp_error(6);
  }
  FUN_18000a4b0(in_RCX,(undefined8 *)&DAT_1800b33b0);
  _Mtx_unlock(&DAT_1800c16e0);
  return;
}


```
