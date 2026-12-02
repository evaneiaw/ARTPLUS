---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000FCC0
nome: GetVariableSeparationName
funcao: GetVariableSeparationName
confianca: media
xrefs: [1800609c0, 18006f580]
strings: []
---

# GetVariableSeparationName @ 0x18000FCC0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000FCC0`
- nome Ghidra: `GetVariableSeparationName`
- assinatura: `optional<DocumentVariableData::VariableSeparationName> * GetVariableSeparationName(AreaText * this, PaintAttribute param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 24 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `1800609c0` `FUN_1800609c0`
- `18006f580` `FUN_18006f580`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:GetVariableSeparationName`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: class std::optional<struct DocumentVariableData::VariableSeparationName> const & __ptr64
   __cdecl DocumentVariableData::AreaText::GetVariableSeparationName(enum
   DocumentVariableData::PaintAttribute)const __ptr64 */

optional<DocumentVariableData::VariableSeparationName> * __thiscall
DocumentVariableData::AreaText::GetVariableSeparationName(AreaText *this,PaintAttribute param_1)

{
  optional<DocumentVariableData::VariableSeparationName> *poVar1;
  
                    /* 0xfcc0  286
                       ?GetVariableSeparationName@AreaText@DocumentVariableData@@QEBAAEBV?$optional@UVariableSeparationName@DocumentVariableData@@@std@@W4PaintAttribute@2@@Z
                        */
  if ((param_1 == 0) ||
     (poVar1 = (optional<DocumentVariableData::VariableSeparationName> *)(this + 0x808),
     param_1 != 1)) {
    poVar1 = (optional<DocumentVariableData::VariableSeparationName> *)(this + 0x7d8);
  }
  return poVar1;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `GetVariableSeparationName`
- evidencias textuais: `name:GetVariableSeparationName`
- leitura sugerida: nucleo Variable

