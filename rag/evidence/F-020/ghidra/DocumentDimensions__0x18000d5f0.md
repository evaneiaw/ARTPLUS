---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000d5f0
funcao: DocumentDimensions::Box::Factory::SetSeparationName
nome: SetSeparationName
assinatura: "Factory * SetSeparationName(Factory * this, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024114, 18002e7c8, Entry]
strings: []
---

# DocumentDimensions.dll :: SetSeparationName @ 0x18000d5f0

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::SetSeparationName`  
**Assinatura (Ghidra):** `Factory * SetSeparationName(Factory * this, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)`  
**Confianca:** alta

## Xrefs de entrada

- 180024114 DATA from <data>
- 18002e7c8 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- 18000d7c0  FUN_18000d7c0

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: class DocumentDimensions::Box::Factory & __ptr64 __cdecl
   DocumentDimensions::Box::Factory::SetSeparationName(class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64) __ptr64 */

Factory * __thiscall
DocumentDimensions::Box::Factory::SetSeparationName
          (Factory *this,basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar1;
  
                    /* 0xd5f0  64
                       ?SetSeparationName@Factory@Box@DocumentDimensions@@QEAAAEAV123@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  if (this + 0x80 != (Factory *)param_1) {
    pbVar1 = param_1 + 0x10;
    if (0xf < *(ulonglong *)(param_1 + 0x18)) {
      param_1 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)param_1;
    }
    FUN_18000d7c0((longlong *)(this + 0x80),param_1,*(size_t *)pbVar1);
  }
  return this;
}

```
