---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800194A0
nome: Visitor<DocumentVariableData::Barcode>
funcao: Visitor<DocumentVariableData::Barcode>
confianca: media
xrefs: []
strings: []
---

# Visitor<DocumentVariableData::Barcode> @ 0x1800194A0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800194A0`
- nome Ghidra: `Visitor<DocumentVariableData::Barcode>`
- assinatura: `undefined Visitor<DocumentVariableData::Barcode>(Visitor<DocumentVariableData::Barcode> * this, Visitor<class_DocumentVariableData::Barcode> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 14 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:Visitor<DocumentVariableData::Barcode>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl ArtDoc::Visitor<class DocumentVariableData::Barcode>::Visitor<class
   DocumentVariableData::Barcode>(class ArtDoc::Visitor<class DocumentVariableData::Barcode> const &
   __ptr64) __ptr64 */

Visitor<DocumentVariableData::Barcode> * __thiscall
ArtDoc::Visitor<DocumentVariableData::Barcode>::Visitor<DocumentVariableData::Barcode>
          (Visitor<DocumentVariableData::Barcode> *this,
          Visitor<class_DocumentVariableData::Barcode> *param_1)

{
                    /* 0x194a0  13
                       ??0?$Visitor@VBarcode@DocumentVariableData@@@ArtDoc@@QEAA@AEBV01@@Z
                       0x194a0  14  ??0?$Visitor@VBarcode@DocumentVariableData@@@ArtDoc@@QEAA@XZ */
  *(undefined ***)this = _vftable_;
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `Visitor<DocumentVariableData::Barcode>`
- evidencias textuais: `name:Visitor<DocumentVariableData::Barcode>`
- leitura sugerida: Barcode binding

