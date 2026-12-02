---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18005db90
funcao: DocumentBarCode::GetDataMatrixSymbolSize
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: alta
xrefs: [0x1800665a4, 0x18000fde0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::GetDataMatrixSymbolSize

**Endereço:** `0x18005db90`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `optional<BarCodeWrapper::DataMatrixParameters::SymbolSize> __cdecl GetDataMatrixSymbolSize(BarCode * param_1)`  
**Confiança:** alta

## Interpretação

__RTDynamicCast dos Parameters para DataMatrixParameters e devolve optional<SymbolSize>; nullopt quando o barcode não é DataMatrix. Par de GetQRErrorCorrection/GetMicroQRSymbolSize (mesmo padrão, outros endereços).

## Xrefs

- chamadores: ``
- chamados: `1800665a4 __RTDynamicCast; 18000fde0 GetParameters; EXTERNAL:000001b3 GetSymbolSize`

## Símbolo demangled (comentário do decompilador)

```
?GetDataMatrixSymbolSize@DocumentBarCode@@YA?AV?$optional@W4SymbolSize@DataMatrixParameters@BarCodeWrapper@@@std@@AEBVBarCode@1@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* class std::optional<enum BarCodeWrapper::DataMatrixParameters::SymbolSize> __cdecl
   DocumentBarCode::GetDataMatrixSymbolSize(class DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetDataMatrixSymbolSize(BarCode *param_1)

{
  SymbolSize SVar1;
  Parameters *pPVar2;
  DataMatrixParameters *this;
  BarCode *in_RDX;
  
                    /* 0x5db90  147
                       ?GetDataMatrixSymbolSize@DocumentBarCode@@YA?AV?$optional@W4SymbolSize@DataMatrixParameters@BarCodeWrapper@@@std@@AEBVBarCode@1@@Z
                        */
  pPVar2 = BarCode::GetParameters(in_RDX);
  this = (DataMatrixParameters *)
         __RTDynamicCast(pPVar2,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::DataMatrixParameters::RTTI_Type_Descriptor,0);
  if (this == (DataMatrixParameters *)0x0) {
    param_1[4] = (BarCode)0x0;
    return param_1;
  }
  SVar1 = BarCodeWrapper::DataMatrixParameters::GetSymbolSize(this);
  *(SymbolSize *)param_1 = SVar1;
  param_1[4] = (BarCode)0x1;
  return param_1;
}


```
