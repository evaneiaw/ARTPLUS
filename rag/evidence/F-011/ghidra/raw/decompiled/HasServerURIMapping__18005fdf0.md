modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 18005fdf0
nome: HasServerURIMapping
assinatura: bool HasServerURIMapping(void)
parametros: 0
retorno: bool

## Callers (xrefs de entrada)
- 1800a7f78 -> DATA/IAT reference (no containing function) (DATA)
- Entry Point -> DATA/IAT reference (no containing function) (EXTERNAL)

## Callees (xrefs de saida)
(nenhum)

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* bool __cdecl DocumentAutomationEngine::HasServerURIMapping(void) */

bool __cdecl DocumentAutomationEngine::HasServerURIMapping(void)

{
  return DAT_1800c1738 != 0;
                    /* 0x5fdf0  45  ?HasServerURIMapping@DocumentAutomationEngine@@YA_NXZ */
}


```
