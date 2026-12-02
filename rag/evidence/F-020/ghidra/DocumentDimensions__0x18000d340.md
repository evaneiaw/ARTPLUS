---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d340
funcao: DocumentDimensions::Box::Factory::SetArrowHead
nome: SetArrowHead
assinatura: "Factory * SetArrowHead(Factory * this, ArrowHead param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240bc, Entry]
strings: []
---

# DocumentDimensions.dll :: SetArrowHead @ 0x18000d340

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetArrowHead`  
**Assinatura (Ghidra):** `Factory * SetArrowHead(Factory * this, ArrowHead param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240bc DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetArrowHead(enum DocumentDimensions::ArrowHead) __ptr64 */

Factory * __thiscall DocumentDimensions::Box::Factory::SetArrowHead(Factory *this,ArrowHead param_1)

{
                    /* 0xd340  42
                       ?SetArrowHead@Factory@Box@DocumentDimensions@@QEAAAEAV123@W4ArrowHead@3@@Z */
  *(ArrowHead *)(this + 200) = param_1;
  return this;
}

```
