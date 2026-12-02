---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000CE90
nome: ~ConstVisitor<DocumentVariableData::AreaText>
funcao: ~ConstVisitor<DocumentVariableData::AreaText>
confianca: media
xrefs: [18000dfb0]
strings: []
---

# ~ConstVisitor<DocumentVariableData::AreaText> @ 0x18000CE90

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000CE90`
- nome Ghidra: `~ConstVisitor<DocumentVariableData::AreaText>`
- assinatura: `void ~ConstVisitor<DocumentVariableData::AreaText>(ConstVisitor<DocumentVariableData::AreaText> * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 11 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18000dfb0` `FUN_18000dfb0`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:~ConstVisitor<DocumentVariableData::AreaText>`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: virtual __cdecl ArtDoc::ConstVisitor<class
   DocumentVariableData::AreaText>::~ConstVisitor<class DocumentVariableData::AreaText>(void)
   __ptr64 */

void __thiscall
ArtDoc::ConstVisitor<DocumentVariableData::AreaText>::~ConstVisitor<DocumentVariableData::AreaText>
          (ConstVisitor<DocumentVariableData::AreaText> *this)

{
                    /* 0xce90  58
                       ??1?$ConstVisitor@VAreaText@DocumentVariableData@@@ArtDoc@@MEAA@XZ */
  *(undefined ***)this = _vftable_;
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~ConstVisitor<DocumentVariableData::AreaText>`
- evidencias textuais: `name:~ConstVisitor<DocumentVariableData::AreaText>`
- leitura sugerida: AreaText binding

