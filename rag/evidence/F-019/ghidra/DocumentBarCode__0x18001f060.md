---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18001f060
funcao: DocumentBarCode::BarCodeModule::Create
nome: Ghidra `BarCodeModule` (namespace demangled)
confianca: alta
xrefs: [0x180065574, 0x18001eac0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::BarCodeModule::Create

**Endereço:** `0x18001f060`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> __cdecl Create(void)`  
**Confiança:** alta

## Interpretação

Fábrica estática do módulo: aloca 0x28 bytes, constrói BarCodeModule e devolve unique_ptr<ArtDoc::Module> com ajuste de ponteiro para o vtable (-1). É o entry point de plugin procurado por ArtDoc::Document::FindModule.

## Xrefs

- chamadores: ``
- chamados: `180065574 FUN_180065574; 18001eac0 BarCodeModule`

## Símbolo demangled (comentário do decompilador)

```
?Create@BarCodeModule@DocumentBarCode@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: static class std::unique_ptr<class ArtDoc::Module,struct std::default_delete<class
   ArtDoc::Module> > __cdecl DocumentBarCode::BarCodeModule::Create(void) */

void __cdecl DocumentBarCode::BarCodeModule::Create(void)

{
  BarCodeModule *this;
  longlong *plVar1;
  longlong *in_RCX;
  
                    /* 0x1f060  123
                       ?Create@BarCodeModule@DocumentBarCode@@SA?AV?$unique_ptr@VModule@ArtDoc@@U?$default_delete@VModule@ArtDoc@@@std@@@std@@XZ
                        */
  this = (BarCodeModule *)FUN_180065574(0x28);
  if (this == (BarCodeModule *)0x0) {
    plVar1 = (longlong *)0x0;
  }
  else {
    plVar1 = (longlong *)BarCodeModule(this);
  }
  if (plVar1 == (longlong *)0x0) {
    *in_RCX = 0;
    return;
  }
  *in_RCX = (longlong)*(int *)(*plVar1 + 4) + (longlong)plVar1;
  return;
}


```
