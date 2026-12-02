---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000db60
funcao: DocumentDimensions::DimensionsModule::Create
nome: Create
assinatura: "unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> Create(void)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240a0, 18002e870, Entry]
strings: []
---

# DocumentDimensions.dll :: Create @ 0x18000db60

**Rotulo de trabalho:** `DocumentDimensions::DimensionsModule::Create`  
**Assinatura (Ghidra):** `unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> Create(void)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240a0 DATA from <data>
- 18002e870 DATA from <data>
- Entry Point EXTERNAL from <data>

## Callees

- 18000d930  DimensionsModule
- 180018428  FUN_180018428

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: static class std::unique_ptr<class ArtDoc::Module,struct std::default_delete<class
   ArtDoc::Module> > __cdecl DocumentDimensions::DimensionsModule::Create(void) */

void __cdecl DocumentDimensions::DimensionsModule::Create(void)

{
  DimensionsModule *this;
  longlong *plVar1;
  longlong *in_RCX;
  
                    /* 0xdb60  35
                       ?Create@DimensionsModule@DocumentDimensions@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ
                        */
  this = (DimensionsModule *)FUN_180018428(0x18);
  if (this == (DimensionsModule *)0x0) {
    plVar1 = (longlong *)0x0;
  }
  else {
    plVar1 = (longlong *)DimensionsModule(this);
  }
  if (plVar1 == (longlong *)0x0) {
    *in_RCX = 0;
    return;
  }
  *in_RCX = (longlong)*(int *)(*plVar1 + 4) + (longlong)plVar1;
  return;
}

```
