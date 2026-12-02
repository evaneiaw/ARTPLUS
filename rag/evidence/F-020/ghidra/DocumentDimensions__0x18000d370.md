---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d370
funcao: DocumentDimensions::Box::Factory::SetBoxOrigin
nome: SetBoxOrigin
assinatura: "Factory * SetBoxOrigin(Factory * this, BoxOrigin param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240c8, Entry]
strings: []
---

# DocumentDimensions.dll :: SetBoxOrigin @ 0x18000d370

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetBoxOrigin`  
**Assinatura (Ghidra):** `Factory * SetBoxOrigin(Factory * this, BoxOrigin param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240c8 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetBoxOrigin(enum DocumentDimensions::BoxOrigin) __ptr64 */

Factory * __thiscall DocumentDimensions::Box::Factory::SetBoxOrigin(Factory *this,BoxOrigin param_1)

{
  undefined4 uStackX_c;
  
                    /* 0xd370  45
                       ?SetBoxOrigin@Factory@Box@DocumentDimensions@@QEAAAEAV123@W4BoxOrigin@3@@Z */
  uStackX_c = CONCAT31(uStackX_c._1_3_,1);
  *(ulonglong *)(this + 8) = CONCAT44(uStackX_c,param_1);
  return this;
}

```
