---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180030700
funcao: DocumentBarCode::GetNarrowBarRatio
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: alta
xrefs: [0x1800665a4, 0x18000fde0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::GetNarrowBarRatio

**Endereço:** `0x180030700`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `optional<double> __cdecl GetNarrowBarRatio(BarCode * param_1)`  
**Confiança:** alta

## Interpretação

Obtém Parameters::GetParameters, faz __RTDynamicCast para BarCodeWrapper::NarrowBarRatio, chama GetNarrowToWideRatio e devolve optional<double> (flag no byte +8). Confirma que a razão estreito:largo não fica no DocumentBarCode e sim no objeto por symbology.

## Xrefs

- chamadores: ``
- chamados: `EXTERNAL:000001c7 GetNarrowToWideRatio; 1800665a4 __RTDynamicCast; 18000fde0 GetParameters`

## Símbolo demangled (comentário do decompilador)

```
?GetNarrowBarRatio@DocumentBarCode@@YA?AV?$optional@N@std@@AEBVBarCode@1@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* class std::optional<double> __cdecl DocumentBarCode::GetNarrowBarRatio(class
   DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetNarrowBarRatio(BarCode *param_1)

{
  Parameters *pPVar1;
  NarrowBarRatio *this;
  longlong lVar2;
  undefined8 *puVar3;
  BarCode *in_RDX;
  
                    /* 0x30700  169
                       ?GetNarrowBarRatio@DocumentBarCode@@YA?AV?$optional@N@std@@AEBVBarCode@1@@Z
                        */
  pPVar1 = BarCode::GetParameters(in_RDX);
  this = (NarrowBarRatio *)
         __RTDynamicCast(pPVar1,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::NarrowBarRatio::RTTI_Type_Descriptor,0);
  if (this != (NarrowBarRatio *)0x0) {
    lVar2 = BarCodeWrapper::NarrowBarRatio::GetNarrowToWideRatio(this);
    if (*(char *)(lVar2 + 8) != '\0') {
      puVar3 = (undefined8 *)BarCodeWrapper::NarrowBarRatio::GetNarrowToWideRatio(this);
      param_1[8] = (BarCode)0x1;
      *(undefined8 *)param_1 = *puVar3;
      return param_1;
    }
  }
  param_1[8] = (BarCode)0x0;
  return param_1;
}


```
