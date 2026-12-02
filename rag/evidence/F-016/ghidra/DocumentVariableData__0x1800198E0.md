---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800198E0
nome: ~ConstVisitor<DocumentVariableData::Barcode>
funcao: ~ConstVisitor<DocumentVariableData::Barcode>
confianca: media
xrefs: [18001ad30]
strings: []
---

# ~ConstVisitor<DocumentVariableData::Barcode> @ 0x1800198E0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800198E0`
- nome Ghidra: `~ConstVisitor<DocumentVariableData::Barcode>`
- assinatura: `void ~ConstVisitor<DocumentVariableData::Barcode>(ConstVisitor<DocumentVariableData::Barcode> * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 11 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18001ad30` `FUN_18001ad30`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:~ConstVisitor<DocumentVariableData::Barcode>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: virtual __cdecl ArtDoc::ConstVisitor<class
   DocumentVariableData::Barcode>::~ConstVisitor<class DocumentVariableData::Barcode>(void) __ptr64
    */

void __thiscall
ArtDoc::ConstVisitor<DocumentVariableData::Barcode>::~ConstVisitor<DocumentVariableData::Barcode>
          (ConstVisitor<DocumentVariableData::Barcode> *this)

{
                    /* 0x198e0  59
                       ??1?$ConstVisitor@VBarcode@DocumentVariableData@@@ArtDoc@@MEAA@XZ */
  *(undefined ***)this = _vftable_;
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~ConstVisitor<DocumentVariableData::Barcode>`
- evidencias textuais: `name:~ConstVisitor<DocumentVariableData::Barcode>`
- leitura sugerida: Barcode binding

