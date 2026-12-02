---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000BB90
nome: ConstVisitor<DocumentVariableData::Object>
funcao: ConstVisitor<DocumentVariableData::Object>
confianca: media
xrefs: []
strings: []
---

# ConstVisitor<DocumentVariableData::Object> @ 0x18000BB90

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000BB90`
- nome Ghidra: `ConstVisitor<DocumentVariableData::Object>`
- assinatura: `undefined ConstVisitor<DocumentVariableData::Object>(ConstVisitor<DocumentVariableData::Object> * this, ConstVisitor<class_DocumentVariableData::Object> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 14 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:ConstVisitor<DocumentVariableData::Object>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl ArtDoc::ConstVisitor<class DocumentVariableData::Object>::ConstVisitor<class
   DocumentVariableData::Object>(class ArtDoc::ConstVisitor<class DocumentVariableData::Object>
   const & __ptr64) __ptr64 */

ConstVisitor<DocumentVariableData::Object> * __thiscall
ArtDoc::ConstVisitor<DocumentVariableData::Object>::ConstVisitor<DocumentVariableData::Object>
          (ConstVisitor<DocumentVariableData::Object> *this,
          ConstVisitor<class_DocumentVariableData::Object> *param_1)

{
                    /* 0xbb90  7
                       ??0?$ConstVisitor@VObject@DocumentVariableData@@@ArtDoc@@QEAA@AEBV01@@Z
                       0xbb90  8  ??0?$ConstVisitor@VObject@DocumentVariableData@@@ArtDoc@@QEAA@XZ
                        */
  *(undefined ***)this = _vftable_;
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `ConstVisitor<DocumentVariableData::Object>`
- evidencias textuais: `name:ConstVisitor<DocumentVariableData::Object>`
- leitura sugerida: nucleo Variable

