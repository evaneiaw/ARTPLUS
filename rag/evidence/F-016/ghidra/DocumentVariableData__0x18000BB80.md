---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000BB80
nome: ConstVisitor<DocumentVariableData::AreaText>
funcao: ConstVisitor<DocumentVariableData::AreaText>
confianca: media
xrefs: []
strings: []
---

# ConstVisitor<DocumentVariableData::AreaText> @ 0x18000BB80

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000BB80`
- nome Ghidra: `ConstVisitor<DocumentVariableData::AreaText>`
- assinatura: `undefined ConstVisitor<DocumentVariableData::AreaText>(ConstVisitor<DocumentVariableData::AreaText> * this, ConstVisitor<class_DocumentVariableData::AreaText> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 14 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:ConstVisitor<DocumentVariableData::AreaText>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl ArtDoc::ConstVisitor<class DocumentVariableData::AreaText>::ConstVisitor<class
   DocumentVariableData::AreaText>(class ArtDoc::ConstVisitor<class DocumentVariableData::AreaText>
   const & __ptr64) __ptr64 */

ConstVisitor<DocumentVariableData::AreaText> * __thiscall
ArtDoc::ConstVisitor<DocumentVariableData::AreaText>::ConstVisitor<DocumentVariableData::AreaText>
          (ConstVisitor<DocumentVariableData::AreaText> *this,
          ConstVisitor<class_DocumentVariableData::AreaText> *param_1)

{
                    /* 0xbb80  1
                       ??0?$ConstVisitor@VAreaText@DocumentVariableData@@@ArtDoc@@QEAA@AEBV01@@Z
                       0xbb80  2  ??0?$ConstVisitor@VAreaText@DocumentVariableData@@@ArtDoc@@QEAA@XZ
                        */
  *(undefined ***)this = _vftable_;
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `ConstVisitor<DocumentVariableData::AreaText>`
- evidencias textuais: `name:ConstVisitor<DocumentVariableData::AreaText>`
- leitura sugerida: AreaText binding

