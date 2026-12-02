---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x180019490
nome: ConstVisitor<DocumentVariableData::Barcode>
funcao: ConstVisitor<DocumentVariableData::Barcode>
confianca: media
xrefs: []
strings: []
---

# ConstVisitor<DocumentVariableData::Barcode> @ 0x180019490

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x180019490`
- nome Ghidra: `ConstVisitor<DocumentVariableData::Barcode>`
- assinatura: `undefined ConstVisitor<DocumentVariableData::Barcode>(ConstVisitor<DocumentVariableData::Barcode> * this, ConstVisitor<class_DocumentVariableData::Barcode> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 14 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:ConstVisitor<DocumentVariableData::Barcode>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl ArtDoc::ConstVisitor<class DocumentVariableData::Barcode>::ConstVisitor<class
   DocumentVariableData::Barcode>(class ArtDoc::ConstVisitor<class DocumentVariableData::Barcode>
   const & __ptr64) __ptr64 */

ConstVisitor<DocumentVariableData::Barcode> * __thiscall
ArtDoc::ConstVisitor<DocumentVariableData::Barcode>::ConstVisitor<DocumentVariableData::Barcode>
          (ConstVisitor<DocumentVariableData::Barcode> *this,
          ConstVisitor<class_DocumentVariableData::Barcode> *param_1)

{
                    /* 0x19490  3
                       ??0?$ConstVisitor@VBarcode@DocumentVariableData@@@ArtDoc@@QEAA@AEBV01@@Z
                       0x19490  4  ??0?$ConstVisitor@VBarcode@DocumentVariableData@@@ArtDoc@@QEAA@XZ
                        */
  *(undefined ***)this = _vftable_;
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `ConstVisitor<DocumentVariableData::Barcode>`
- evidencias textuais: `name:ConstVisitor<DocumentVariableData::Barcode>`
- leitura sugerida: Barcode binding

