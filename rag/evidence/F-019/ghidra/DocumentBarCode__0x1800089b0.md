---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x1800089b0
funcao: DocumentBarCode::AddBarCodeAction::GetBarCode
nome: Ghidra `AddBarCodeAction` (namespace demangled)
confianca: alta
xrefs: []
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::AddBarCodeAction::GetBarCode

**Endereço:** `0x1800089b0`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `BarCode * __thiscall GetBarCode(void)`  
**Confiança:** alta

## Interpretação

Getter de uma linha: devolve o BarCode criado em this+0x60. Usado para encadear ações depois da inserção (ex.: aplicar parâmetros no objeto recém-criado).

## Xrefs

- chamadores: ``
- chamados: ``

## Símbolo demangled (comentário do decompilador)

```
?GetBarCode@AddBarCodeAction@DocumentBarCode@@QEBAAEAVBarCode@2@XZ */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: class DocumentBarCode::BarCode & __ptr64 __cdecl
   DocumentBarCode::AddBarCodeAction::GetBarCode(void)const __ptr64 */

BarCode * __thiscall DocumentBarCode::AddBarCodeAction::GetBarCode(AddBarCodeAction *this)

{
                    /* 0x89b0  137
                       ?GetBarCode@AddBarCodeAction@DocumentBarCode@@QEBAAEAVBarCode@2@XZ */
  return *(BarCode **)(this + 0x60);
}


```
