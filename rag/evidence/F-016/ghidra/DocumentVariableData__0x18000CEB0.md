---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000CEB0
nome: ~Visitor<DocumentVariableData::AreaText>
funcao: ~Visitor<DocumentVariableData::AreaText>
confianca: media
xrefs: [18000e0d0]
strings: []
---

# ~Visitor<DocumentVariableData::AreaText> @ 0x18000CEB0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000CEB0`
- nome Ghidra: `~Visitor<DocumentVariableData::AreaText>`
- assinatura: `void ~Visitor<DocumentVariableData::AreaText>(Visitor<DocumentVariableData::AreaText> * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 11 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18000e0d0` `FUN_18000e0d0`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:~Visitor<DocumentVariableData::AreaText>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: virtual __cdecl ArtDoc::Visitor<class DocumentVariableData::AreaText>::~Visitor<class
   DocumentVariableData::AreaText>(void) __ptr64 */

void __thiscall
ArtDoc::Visitor<DocumentVariableData::AreaText>::~Visitor<DocumentVariableData::AreaText>
          (Visitor<DocumentVariableData::AreaText> *this)

{
                    /* 0xceb0  63  ??1?$Visitor@VAreaText@DocumentVariableData@@@ArtDoc@@MEAA@XZ */
  *(undefined ***)this = _vftable_;
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~Visitor<DocumentVariableData::AreaText>`
- evidencias textuais: `name:~Visitor<DocumentVariableData::AreaText>`
- leitura sugerida: AreaText binding

