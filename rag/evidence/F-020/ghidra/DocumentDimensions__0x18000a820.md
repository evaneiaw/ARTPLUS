---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000a820
funcao: DocumentDimensions::Box::~Box
nome: ~Box
assinatura: "void ~Box(Box * this)"
confianca: media
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [18002404c, 18002e6b4, Entry, 18000ac7c]
strings: []
---

# DocumentDimensions.dll :: ~Box @ 0x18000a820

**Rotulo de trabalho:** `DocumentDimensions::Box::~Box`  
**Assinatura (Ghidra):** `void ~Box(Box * this)`  
**Confianca:** media

## Xrefs de entrada

- 18002404c DATA from <data>
- 18002e6b4 DATA from <data>
- Entry Point EXTERNAL from <data>
- 18000ac7c DATA from FUN_18000ac60@18000ac60

## Callees

- 1800055f0  FUN_1800055f0

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: virtual __cdecl DocumentDimensions::Box::~Box(void) __ptr64 */

void __thiscall DocumentDimensions::Box::~Box(Box *this)

{
                    /* 0xa820  14  ??1Box@DocumentDimensions@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_1800055f0((longlong)(this + 0x370));
                    /* WARNING: Could not recover jumptable at 0x00018000a852. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::Group::~Group((Group *)this);
  return;
}

```
