---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18000fd40
funcao: DocumentBarCode::BarCode::GetMulticolorSeparations
nome: Ghidra `BarCode` (namespace demangled)
confianca: alta
xrefs: [0x180040760, 0x1800598c0, 0x180051760, 0x18005b600, 0x18005ac40]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::BarCode::GetMulticolorSeparations

**Endereço:** `0x18000fd40`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> * __thiscall GetMulticolorSeparations(void)`  
**Confiança:** alta

## Interpretação

Getter trivial: retorna referência para o std::optional<ArtColor::ColorList<ColorSpacePolicy>> em this+0x388. Confirma o offset exato do campo e que o dado é guardado no próprio objeto de conteúdo, não em Parameters.

## Xrefs

- chamadores: `180040760 FUN_180040760; 1800598c0 FUN_1800598c0; 180051760 FUN_180051760; 18005b600 Regenerate; 18005ac40 FUN_18005ac40`
- chamados: ``

## Símbolo demangled (comentário do decompilador)

```
?GetMulticolorSeparations@BarCode@DocumentBarCode@@QEBAAEBV?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@XZ
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: class std::optional<class ArtColor::ColorList<struct ArtColor::ColorSpacePolicy> > const
   & __ptr64 __cdecl DocumentBarCode::BarCode::GetMulticolorSeparations(void)const __ptr64 */

optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> * __thiscall
DocumentBarCode::BarCode::GetMulticolorSeparations(BarCode *this)

{
                    /* 0xfd40  167
                       ?GetMulticolorSeparations@BarCode@DocumentBarCode@@QEBAAEBV?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@XZ
                        */
  return (optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> *)(this + 0x388);
}


```
