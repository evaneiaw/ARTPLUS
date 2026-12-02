---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000BBB0
nome: Visitor<DocumentVariableData::Object>
funcao: Visitor<DocumentVariableData::Object>
confianca: media
xrefs: []
strings: []
---

# Visitor<DocumentVariableData::Object> @ 0x18000BBB0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000BBB0`
- nome Ghidra: `Visitor<DocumentVariableData::Object>`
- assinatura: `undefined Visitor<DocumentVariableData::Object>(Visitor<DocumentVariableData::Object> * this, Visitor<class_DocumentVariableData::Object> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 14 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:Visitor<DocumentVariableData::Object>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl ArtDoc::Visitor<class DocumentVariableData::Object>::Visitor<class
   DocumentVariableData::Object>(class ArtDoc::Visitor<class DocumentVariableData::Object> const &
   __ptr64) __ptr64 */

Visitor<DocumentVariableData::Object> * __thiscall
ArtDoc::Visitor<DocumentVariableData::Object>::Visitor<DocumentVariableData::Object>
          (Visitor<DocumentVariableData::Object> *this,
          Visitor<class_DocumentVariableData::Object> *param_1)

{
                    /* 0xbbb0  17
                       ??0?$Visitor@VObject@DocumentVariableData@@@ArtDoc@@QEAA@AEBV01@@Z
                       0xbbb0  18  ??0?$Visitor@VObject@DocumentVariableData@@@ArtDoc@@QEAA@XZ */
  *(undefined ***)this = _vftable_;
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `Visitor<DocumentVariableData::Object>`
- evidencias textuais: `name:Visitor<DocumentVariableData::Object>`
- leitura sugerida: nucleo Variable

