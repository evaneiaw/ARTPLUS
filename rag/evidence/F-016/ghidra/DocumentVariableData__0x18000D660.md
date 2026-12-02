---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000D660
nome: ~AreaText
funcao: ~AreaText
confianca: media
xrefs: [18000e210, 18005e700]
strings: []
---

# ~AreaText @ 0x18000D660

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000D660`
- nome Ghidra: `~AreaText`
- assinatura: `void ~AreaText(AreaText * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 113 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18000e210` `FUN_18000e210`
- `18005e700` `FUN_18005e700`


## Xrefs de saida (chamadas)

- `1800113e0` `FUN_1800113e0`
- `18000cf30` `FUN_18000cf30`
- `180011370` `FUN_180011370`
- `EXTERNAL:00000242` `~ErrorReporter`
- `18004f480` `~Object`


## Strings associadas

- palavras-chave: `name:~AreaText`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: virtual __cdecl DocumentVariableData::AreaText::~AreaText(void) __ptr64 */

void __thiscall DocumentVariableData::AreaText::~AreaText(AreaText *this)

{
                    /* 0xd660  68  ??1AreaText@DocumentVariableData@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_1800113e0((longlong *)(this + 0x838));
  FUN_18000cf30((longlong *)(this + 0x808));
  FUN_18000cf30((longlong *)(this + 0x7d8));
  FUN_180011370((longlong *)(this + 0x7c0));
  ArtSys::Core::ErrorReporter::~ErrorReporter((ErrorReporter *)(this + 0x7b8));
  Object::~Object((Object *)this);
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~AreaText`
- evidencias textuais: `name:~AreaText`
- leitura sugerida: AreaText binding

