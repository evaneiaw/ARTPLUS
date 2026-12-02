---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000BBA0
nome: Visitor<DocumentVariableData::AreaText>
funcao: Visitor<DocumentVariableData::AreaText>
confianca: media
xrefs: []
strings: []
---

# Visitor<DocumentVariableData::AreaText> @ 0x18000BBA0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000BBA0`
- nome Ghidra: `Visitor<DocumentVariableData::AreaText>`
- assinatura: `undefined Visitor<DocumentVariableData::AreaText>(Visitor<DocumentVariableData::AreaText> * this, Visitor<class_DocumentVariableData::AreaText> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 14 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:Visitor<DocumentVariableData::AreaText>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl ArtDoc::Visitor<class DocumentVariableData::AreaText>::Visitor<class
   DocumentVariableData::AreaText>(class ArtDoc::Visitor<class DocumentVariableData::AreaText> const
   & __ptr64) __ptr64 */

Visitor<DocumentVariableData::AreaText> * __thiscall
ArtDoc::Visitor<DocumentVariableData::AreaText>::Visitor<DocumentVariableData::AreaText>
          (Visitor<DocumentVariableData::AreaText> *this,
          Visitor<class_DocumentVariableData::AreaText> *param_1)

{
                    /* 0xbba0  11
                       ??0?$Visitor@VAreaText@DocumentVariableData@@@ArtDoc@@QEAA@AEBV01@@Z
                       0xbba0  12  ??0?$Visitor@VAreaText@DocumentVariableData@@@ArtDoc@@QEAA@XZ */
  *(undefined ***)this = _vftable_;
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `Visitor<DocumentVariableData::AreaText>`
- evidencias textuais: `name:Visitor<DocumentVariableData::AreaText>`
- leitura sugerida: AreaText binding

