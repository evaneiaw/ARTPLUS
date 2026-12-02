---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 18001bf80
nome: GetClassType
assinatura: GOObjectType * GetClassType(void)
parametros: 0
retorno: GOObjectType *
confianca: media

## Callers (xrefs de entrada)
- 1801b6a4c -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)

## Callees (xrefs de saida)
(nenhum)

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: static class GOObjectType const & __ptr64 __cdecl GODeviceCMYKSpace::GetClassType(void)
    */

GOObjectType * __cdecl GODeviceCMYKSpace::GetClassType(void)

{
                    /* 0x1bf80  2678  ?GetClassType@GODeviceCMYKSpace@@SAAEBVGOObjectType@@XZ */
  return &sType;
}


```
