---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000CEC0
nome: ~Visitor<DocumentVariableData::Object>
funcao: ~Visitor<DocumentVariableData::Object>
confianca: media
xrefs: [18000e160]
strings: []
---

# ~Visitor<DocumentVariableData::Object> @ 0x18000CEC0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000CEC0`
- nome Ghidra: `~Visitor<DocumentVariableData::Object>`
- assinatura: `void ~Visitor<DocumentVariableData::Object>(Visitor<DocumentVariableData::Object> * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 11 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18000e160` `FUN_18000e160`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:~Visitor<DocumentVariableData::Object>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: virtual __cdecl ArtDoc::Visitor<class DocumentVariableData::Object>::~Visitor<class
   DocumentVariableData::Object>(void) __ptr64 */

void __thiscall
ArtDoc::Visitor<DocumentVariableData::Object>::~Visitor<DocumentVariableData::Object>
          (Visitor<DocumentVariableData::Object> *this)

{
                    /* 0xcec0  66  ??1?$Visitor@VObject@DocumentVariableData@@@ArtDoc@@MEAA@XZ */
  *(undefined ***)this = _vftable_;
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~Visitor<DocumentVariableData::Object>`
- evidencias textuais: `name:~Visitor<DocumentVariableData::Object>`
- leitura sugerida: nucleo Variable

