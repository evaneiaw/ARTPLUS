---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180030790
funcao: DocumentBarCode::GetNarrowBarWidth
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: alta
xrefs: [0x180030bc0, 0x1800626d0, 0x1800665a4, 0x18000fde0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::GetNarrowBarWidth

**Endereço:** `0x180030790`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `optional<double> __cdecl GetNarrowBarWidth(BarCode * param_1)`  
**Confiança:** alta

## Interpretação

Igual ao anterior, mas com NarrowBarWidth::GetNarrowBarWidth e multiplicação por FUN_1800626d0 (fator de conversão de unidade do wrapper). O valor devolvido é o narrow bar width já convertido, em ponto de milímetro.

## Xrefs

- chamadores: `180030bc0 FUN_180030bc0`
- chamados: `1800626d0 FUN_1800626d0; 1800665a4 __RTDynamicCast; 18000fde0 GetParameters; EXTERNAL:00000213 GetNarrowBarWidth`

## Símbolo demangled (comentário do decompilador)

```
?GetNarrowBarWidth@DocumentBarCode@@YA?AV?$optional@N@std@@AEBVBarCode@1@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* class std::optional<double> __cdecl DocumentBarCode::GetNarrowBarWidth(class
   DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetNarrowBarWidth(BarCode *param_1)

{
  double dVar1;
  Parameters *pPVar2;
  NarrowBarWidth *this;
  longlong lVar3;
  double *pdVar4;
  BarCode *in_RDX;
  double dVar5;
  
                    /* 0x30790  170
                       ?GetNarrowBarWidth@DocumentBarCode@@YA?AV?$optional@N@std@@AEBVBarCode@1@@Z
                        */
  pPVar2 = BarCode::GetParameters(in_RDX);
  this = (NarrowBarWidth *)
         __RTDynamicCast(pPVar2,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::NarrowBarWidth::RTTI_Type_Descriptor,0);
  if (this != (NarrowBarWidth *)0x0) {
    lVar3 = BarCodeWrapper::NarrowBarWidth::GetNarrowBarWidth(this);
    if (*(char *)(lVar3 + 8) != '\0') {
      pdVar4 = (double *)BarCodeWrapper::NarrowBarWidth::GetNarrowBarWidth(this);
      dVar5 = FUN_1800626d0();
      dVar1 = *pdVar4;
      param_1[8] = (BarCode)0x1;
      *(double *)param_1 = dVar5 * dVar1;
      return param_1;
    }
  }
  param_1[8] = (BarCode)0x0;
  return param_1;
}


```
