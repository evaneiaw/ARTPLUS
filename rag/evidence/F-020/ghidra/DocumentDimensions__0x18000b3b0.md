---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000b3b0
funcao: DocumentDimensions::Box::GetBoxProperties
nome: GetBoxProperties
assinatura: "BoxProperties * GetBoxProperties(Box * this)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240ac, Entry, 180015eab]
strings: []
---

# DocumentDimensions.dll :: GetBoxProperties @ 0x18000b3b0

**Rotulo de trabalho:** `DocumentDimensions::Box::GetBoxProperties`  
**Assinatura (Ghidra):** `BoxProperties * GetBoxProperties(Box * this)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240ac DATA from <data>
- Entry Point EXTERNAL from <data>
- 180015eab UNCONDITIONAL_CALL from FUN_180015e20@180015e20

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: struct DocumentDimensions::BoxProperties const & __ptr64 __cdecl
   DocumentDimensions::Box::GetBoxProperties(void)const __ptr64 */

BoxProperties * __thiscall DocumentDimensions::Box::GetBoxProperties(Box *this)

{
                    /* 0xb3b0  38
                       ?GetBoxProperties@Box@DocumentDimensions@@QEBAAEBUBoxProperties@2@XZ */
  return (BoxProperties *)(this + 0x370);
}

```
