---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000b360
funcao: DocumentDimensions::Box::Clone
nome: Clone
assinatura: "Box * Clone(Box * this, CloneStrategy * param_1)"
confianca: media
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024098, 18002e780, Entry, 18001e420]
strings: []
---

# DocumentDimensions.dll :: Clone @ 0x18000b360

**Rotulo de trabalho:** `DocumentDimensions::Box::Clone`  
**Assinatura (Ghidra):** `Box * Clone(Box * this, CloneStrategy * param_1)`  
**Confianca:** media

## Xrefs de entrada

- 180024098 DATA from <data>
- 18002e780 DATA from <data>
- Entry Point EXTERNAL from <data>
- 18001e420 DATA from <data>

## Callees

- 18000a290  Box
- 180018428  FUN_180018428

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: virtual class DocumentDimensions::Box * __ptr64 __cdecl
   DocumentDimensions::Box::Clone(class ArtDoc::CloneStrategy & __ptr64)const __ptr64 */

Box * __thiscall DocumentDimensions::Box::Clone(Box *this,CloneStrategy *param_1)

{
  Box *pBVar1;
  
                    /* 0xb360  33
                       ?Clone@Box@DocumentDimensions@@UEBAPEAV12@AEAVCloneStrategy@ArtDoc@@@Z */
  pBVar1 = (Box *)FUN_180018428(0x520);
  if (pBVar1 == (Box *)0x0) {
    return (Box *)0x0;
  }
  pBVar1 = (Box *)Box(pBVar1,this,param_1);
  return pBVar1;
}

```
