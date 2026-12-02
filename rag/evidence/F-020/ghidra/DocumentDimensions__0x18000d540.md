---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d540
funcao: DocumentDimensions::Box::Factory::SetPrecision
nome: SetPrecision
assinatura: "Factory * SetPrecision(Factory * this, __uint64 param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240fc, Entry]
strings: []
---

# DocumentDimensions.dll :: SetPrecision @ 0x18000d540

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetPrecision`  
**Assinatura (Ghidra):** `Factory * SetPrecision(Factory * this, __uint64 param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240fc DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetPrecision(unsigned __int64) __ptr64 */

Factory * __thiscall DocumentDimensions::Box::Factory::SetPrecision(Factory *this,__uint64 param_1)

{
                    /* 0xd540  58  ?SetPrecision@Factory@Box@DocumentDimensions@@QEAAAEAV123@_K@Z */
  *(__uint64 *)(this + 0xc0) = param_1;
  return this;
}

```
