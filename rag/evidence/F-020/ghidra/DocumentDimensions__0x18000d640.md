---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d640
funcao: DocumentDimensions::Box::Factory::SetUnit
nome: SetUnit
assinatura: "Factory * SetUnit(Factory * this, Unit * param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024120, 18002e7d4, Entry]
strings: []
---

# DocumentDimensions.dll :: SetUnit @ 0x18000d640

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetUnit`  
**Assinatura (Ghidra):** `Factory * SetUnit(Factory * this, Unit * param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 180024120 DATA from <data>
- 18002e7d4 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- EXTERNAL:00000069  operator=

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetUnit(class Localization::Unit const & __ptr64) __ptr64 */

Factory * __thiscall DocumentDimensions::Box::Factory::SetUnit(Factory *this,Unit *param_1)

{
                    /* 0xd640  67
                       ?SetUnit@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBVUnit@Localization@@@Z
                        */
  Localization::Unit::operator=((Unit *)(this + 0xa0),param_1);
  return this;
}

```
