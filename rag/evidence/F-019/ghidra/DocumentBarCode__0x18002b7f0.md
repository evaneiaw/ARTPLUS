---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18002b7f0
funcao: DocumentBarCode::GetQRErrorCorrection
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: alta
xrefs: [0x1800665a4, 0x18000fde0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::GetQRErrorCorrection

**Endereço:** `0x18002b7f0`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `optional<BarCodeWrapper::QRErrorCorrection::ErrorCorrection> __cdecl GetQRErrorCorrection(BarCode * param_1)`  
**Confiança:** alta

## Interpretação

Faz __RTDynamicCast dos Parameters para BarCodeWrapper::QRErrorCorrection e devolve optional<ErrorCorrection>; retorna nullopt quando o symbology atual não expõe correção de erro. Padrão idêntico ao de GetDataMatrixSymbolSize.

## Xrefs

- chamadores: ``
- chamados: `1800665a4 __RTDynamicCast; 18000fde0 GetParameters; EXTERNAL:000001dc GetErrorCorrection`

## Símbolo demangled (comentário do decompilador)

```
?GetQRErrorCorrection@DocumentBarCode@@YA?AV?$optional@W4ErrorCorrection@QRErrorCorrection@BarCodeWrapper@@@std@@AEBVBarCode@1@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* class std::optional<enum BarCodeWrapper::QRErrorCorrection::ErrorCorrection> __cdecl
   DocumentBarCode::GetQRErrorCorrection(class DocumentBarCode::BarCode const & __ptr64) */

BarCode * __cdecl DocumentBarCode::GetQRErrorCorrection(BarCode *param_1)

{
  ErrorCorrection EVar1;
  Parameters *pPVar2;
  QRErrorCorrection *this;
  BarCode *in_RDX;
  
                    /* 0x2b7f0  176
                       ?GetQRErrorCorrection@DocumentBarCode@@YA?AV?$optional@W4ErrorCorrection@QRErrorCorrection@BarCodeWrapper@@@std@@AEBVBarCode@1@@Z
                        */
  pPVar2 = BarCode::GetParameters(in_RDX);
  this = (QRErrorCorrection *)
         __RTDynamicCast(pPVar2,0,&BarCodeWrapper::Parameters::RTTI_Type_Descriptor,
                         &BarCodeWrapper::QRErrorCorrection::RTTI_Type_Descriptor,0);
  if (this == (QRErrorCorrection *)0x0) {
    param_1[4] = (BarCode)0x0;
    return param_1;
  }
  EVar1 = BarCodeWrapper::QRErrorCorrection::GetErrorCorrection(this);
  *(ErrorCorrection *)param_1 = EVar1;
  param_1[4] = (BarCode)0x1;
  return param_1;
}


```
