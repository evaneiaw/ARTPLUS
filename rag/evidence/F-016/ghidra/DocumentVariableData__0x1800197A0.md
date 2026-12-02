---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800197A0
nome: Barcode
funcao: Barcode
confianca: media
xrefs: [180063360]
strings: []
---

# Barcode @ 0x1800197A0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800197A0`
- nome Ghidra: `Barcode`
- assinatura: `undefined Barcode(Barcode * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 230 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `180063360` `FUN_180063360`


## Xrefs de saida (chamadas)

- `18004ef60` `Object`
- `EXTERNAL:00000023` `setColorType`


## Strings associadas

- palavras-chave: `name:Barcode`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: __cdecl DocumentVariableData::Barcode::Barcode(void) __ptr64 */

Barcode * __thiscall DocumentVariableData::Barcode::Barcode(Barcode *this)

{
                    /* 0x197a0  24  ??0Barcode@DocumentVariableData@@QEAA@XZ */
  Object::Object((Object *)this);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(undefined8 *)(this + 0x7b8) = 0;
  *(undefined8 *)(this + 0x7c0) = 0;
  *(undefined8 *)(this + 0x7c8) = 0;
  *(undefined8 *)(this + 2000) = 0xf;
  this[0x7b8] = (Barcode)0x0;
  *(undefined8 *)(this + 0x7d8) = 0;
  *(undefined8 *)(this + 0x7e0) = 0;
  *(undefined8 *)(this + 0x7e8) = 0;
  *(undefined8 *)(this + 0x7f0) = 0xf;
  this[0x7d8] = (Barcode)0x0;
  *(undefined8 *)(this + 0x7f8) = 0;
  *(undefined8 *)(this + 0x800) = 0;
  *(undefined8 *)(this + 0x808) = 0;
  *(undefined8 *)(this + 0x810) = 0xf;
  this[0x7f8] = (Barcode)0x0;
  *(undefined8 *)(this + 0x818) = 0;
  *(undefined8 *)(this + 0x820) = 0;
  *(undefined8 *)(this + 0x828) = 0;
  *(undefined8 *)(this + 0x830) = 0xf;
  this[0x818] = (Barcode)0x0;
  *(undefined2 *)(this + 0x838) = 1;
  this[0x900] = (Barcode)0x0;
  *(undefined8 *)(this + 0x908) = 0;
  *(undefined8 *)(this + 0x910) = 0;
  *(undefined8 *)(this + 0x918) = 0;
  DocumentMarks::DynamicObject::setColorType((DynamicObject *)this,1,0);
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `Barcode`
- evidencias textuais: `name:Barcode`
- leitura sugerida: Barcode binding

