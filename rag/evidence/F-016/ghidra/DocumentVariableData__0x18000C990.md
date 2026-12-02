---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000C990
nome: AreaText
funcao: AreaText
confianca: media
xrefs: [180063360]
strings: []
---

# AreaText @ 0x18000C990

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000C990`
- nome Ghidra: `AreaText`
- assinatura: `undefined AreaText(AreaText * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 136 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `180063360` `FUN_180063360`


## Xrefs de saida (chamadas)

- `18004ef60` `Object`
- `EXTERNAL:00000241` `ErrorReporter`


## Strings associadas

- palavras-chave: `name:AreaText`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl DocumentVariableData::AreaText::AreaText(void) __ptr64 */

AreaText * __thiscall DocumentVariableData::AreaText::AreaText(AreaText *this)

{
                    /* 0xc990  22  ??0AreaText@DocumentVariableData@@QEAA@XZ */
  Object::Object((Object *)this);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  ArtSys::Core::ErrorReporter::ErrorReporter((ErrorReporter *)(this + 0x7b8));
  *(undefined ***)(this + 0x7b8) = AreaTextErrorReporter::vftable;
  *(undefined8 *)(this + 0x7c0) = 0;
  *(undefined8 *)(this + 0x7c8) = 0;
  *(undefined8 *)(this + 2000) = 0;
  this[0x800] = (AreaText)0x0;
  this[0x830] = (AreaText)0x0;
  *(undefined8 *)(this + 0x838) = 0;
  *(undefined8 *)(this + 0x840) = 0;
  *(undefined8 *)(this + 0x848) = 0;
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `AreaText`
- evidencias textuais: `name:AreaText`
- leitura sugerida: AreaText binding

