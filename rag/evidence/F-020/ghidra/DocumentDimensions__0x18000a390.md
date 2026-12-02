---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000a390
funcao: DocumentDimensions::Box::Box(PrivateKey; BoxProperties)
nome: Box
assinatura: "undefined Box(Box * this, PrivateKey param_1, BoxProperties * param_2)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [18002402c, 18002e66c, Entry]
strings: []
---

# DocumentDimensions.dll :: Box @ 0x18000a390

**Rotulo de trabalho:** `DocumentDimensions::Box::Box(PrivateKey; BoxProperties)`  
**Assinatura (Ghidra):** `undefined Box(Box * this, PrivateKey param_1, BoxProperties * param_2)`  
**Confianca:** alta

## Xrefs de entrada

- 18002402c DATA from <data>
- 18002e66c DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- 1800047a0  FUN_1800047a0
- EXTERNAL:00000052  Group

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: __cdecl DocumentDimensions::Box::Box(class DocumentDimensions::Box::PrivateKey,struct
   DocumentDimensions::BoxProperties const & __ptr64) __ptr64 */

Box * __thiscall DocumentDimensions::Box::Box(Box *this,undefined8 param_2,undefined8 *param_3)

{
                    /* 0xa390  6
                       ??0Box@DocumentDimensions@@QEAA@VPrivateKey@01@AEBUBoxProperties@1@@Z */
  ArtDoc::Group::Group((Group *)this,0x4000018d);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_1800047a0((undefined8 *)(this + 0x370),param_3);
  return this;
}

```
