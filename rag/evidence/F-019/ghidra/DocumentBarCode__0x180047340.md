---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180047340
funcao: DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf
nome: Ghidra `ParametersAction` (namespace demangled)
confianca: alta
xrefs: [0x18000ce00]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf

**Endereço:** `0x180047340`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `optional<ArtColor::ColorList<ArtColor::ColorSpacePolicy>_> __thiscall ConvertMulticolorSeparationsSelf(BarCode * param_1, optional<class_ArtColor::ColorList<struct_ArtColor::ColorSpacePolicy>_> * param_2)`  
**Confiança:** alta

## Interpretação

Virtual protegida: copia o optional<ColorList> recebido (flag no byte +0xc0) para o parâmetro de saída em param_1[0xc0], chamando FUN_18000ce00 (copy-ctor do ColorList). Hook usado para reescrever as separações de multicolor durante undo/redo.

## Xrefs

- chamadores: ``
- chamados: `18000ce00 FUN_18000ce00`

## Símbolo demangled (comentário do decompilador)

```
?ConvertMulticolorSeparationsSelf@ParametersAction@DocumentBarCode@@MEAA?AV?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@AEBVBarCode@2@AEBV34@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* protected: virtual class std::optional<class ArtColor::ColorList<struct
   ArtColor::ColorSpacePolicy> > __cdecl
   DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf(class
   DocumentBarCode::BarCode const & __ptr64,class std::optional<class ArtColor::ColorList<struct
   ArtColor::ColorSpacePolicy> > const & __ptr64) __ptr64 */

BarCode * __thiscall
DocumentBarCode::ParametersAction::ConvertMulticolorSeparationsSelf
          (ParametersAction *this,BarCode *param_1,
          optional<class_ArtColor::ColorList<struct_ArtColor::ColorSpacePolicy>_> *param_2)

{
  longlong in_R9;
  
                    /* 0x47340  120
                       ?ConvertMulticolorSeparationsSelf@ParametersAction@DocumentBarCode@@MEAA?AV?$optional@V?$ColorList@UColorSpacePolicy@ArtColor@@@ArtColor@@@std@@AEBVBarCode@2@AEBV34@@Z
                        */
  param_1[0xc0] = (BarCode)0x0;
  if (*(char *)(in_R9 + 0xc0) != '\0') {
    FUN_18000ce00((longlong)param_1,in_R9);
    param_1[0xc0] = (BarCode)0x1;
  }
  return param_1;
}


```
