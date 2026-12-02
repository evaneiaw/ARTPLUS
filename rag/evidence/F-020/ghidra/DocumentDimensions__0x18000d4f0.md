---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d4f0
funcao: DocumentDimensions::Box::Factory::SetFontSize
nome: SetFontSize
assinatura: "Factory * SetFontSize(Factory * this, double param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240e8, Entry]
strings: []
---

# DocumentDimensions.dll :: SetFontSize @ 0x18000d4f0

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetFontSize`  
**Assinatura (Ghidra):** `Factory * SetFontSize(Factory * this, double param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240e8 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- (nenhuma)

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetFontSize(double) __ptr64 */

Factory * __thiscall DocumentDimensions::Box::Factory::SetFontSize(Factory *this,double param_1)

{
                    /* 0xd4f0  53  ?SetFontSize@Factory@Box@DocumentDimensions@@QEAAAEAV123@N@Z */
  *(double *)(this + 0x138) = param_1;
  return this;
}

```
