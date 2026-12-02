---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000CEA0
nome: ~ConstVisitor<DocumentVariableData::Object>
funcao: ~ConstVisitor<DocumentVariableData::Object>
confianca: media
xrefs: [18000e040]
strings: []
---

# ~ConstVisitor<DocumentVariableData::Object> @ 0x18000CEA0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000CEA0`
- nome Ghidra: `~ConstVisitor<DocumentVariableData::Object>`
- assinatura: `void ~ConstVisitor<DocumentVariableData::Object>(ConstVisitor<DocumentVariableData::Object> * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 11 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18000e040` `FUN_18000e040`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:~ConstVisitor<DocumentVariableData::Object>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: virtual __cdecl ArtDoc::ConstVisitor<class
   DocumentVariableData::Object>::~ConstVisitor<class DocumentVariableData::Object>(void) __ptr64 */

void __thiscall
ArtDoc::ConstVisitor<DocumentVariableData::Object>::~ConstVisitor<DocumentVariableData::Object>
          (ConstVisitor<DocumentVariableData::Object> *this)

{
                    /* 0xcea0  61  ??1?$ConstVisitor@VObject@DocumentVariableData@@@ArtDoc@@MEAA@XZ
                        */
  *(undefined ***)this = _vftable_;
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~ConstVisitor<DocumentVariableData::Object>`
- evidencias textuais: `name:~ConstVisitor<DocumentVariableData::Object>`
- leitura sugerida: nucleo Variable

