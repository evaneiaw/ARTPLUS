---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800198F0
nome: ~Visitor<DocumentVariableData::Barcode>
funcao: ~Visitor<DocumentVariableData::Barcode>
confianca: media
xrefs: [18001adc0]
strings: []
---

# ~Visitor<DocumentVariableData::Barcode> @ 0x1800198F0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800198F0`
- nome Ghidra: `~Visitor<DocumentVariableData::Barcode>`
- assinatura: `void ~Visitor<DocumentVariableData::Barcode>(Visitor<DocumentVariableData::Barcode> * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 11 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18001adc0` `FUN_18001adc0`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:~Visitor<DocumentVariableData::Barcode>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: virtual __cdecl ArtDoc::Visitor<class DocumentVariableData::Barcode>::~Visitor<class
   DocumentVariableData::Barcode>(void) __ptr64 */

void __thiscall
ArtDoc::Visitor<DocumentVariableData::Barcode>::~Visitor<DocumentVariableData::Barcode>
          (Visitor<DocumentVariableData::Barcode> *this)

{
                    /* 0x198f0  64  ??1?$Visitor@VBarcode@DocumentVariableData@@@ArtDoc@@MEAA@XZ */
  *(undefined ***)this = _vftable_;
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~Visitor<DocumentVariableData::Barcode>`
- evidencias textuais: `name:~Visitor<DocumentVariableData::Barcode>`
- leitura sugerida: Barcode binding

