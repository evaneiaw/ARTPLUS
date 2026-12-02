---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BE90
nome: RegenerateBarcode
funcao: RegenerateBarcode
confianca: media
xrefs: []
strings: []
---

# RegenerateBarcode @ 0x18001BE90

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BE90`
- nome Ghidra: `RegenerateBarcode`
- assinatura: `void RegenerateBarcode(Barcode * this, BarCode * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 44 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

- `180052b30` `GetMode`


## Strings associadas

- palavras-chave: `name:RegenerateBarcode`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* private: void __cdecl DocumentVariableData::Barcode::RegenerateBarcode(class
   DocumentBarCode::BarCode & __ptr64) __ptr64 */

void __thiscall DocumentVariableData::Barcode::RegenerateBarcode(Barcode *this,BarCode *param_1)

{
  Mode MVar1;
  
                    /* 0x1be90  296
                       ?RegenerateBarcode@Barcode@DocumentVariableData@@AEAAXAEAVBarCode@DocumentBarCode@@@Z
                        */
  MVar1 = Object::GetMode((Object *)this);
  if ((MVar1 == 0) || (MVar1 != 1)) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00018001beaf. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DocumentBarCode::Direct::Regenerate(param_1);
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `RegenerateBarcode`
- evidencias textuais: `name:RegenerateBarcode`
- leitura sugerida: Barcode binding

