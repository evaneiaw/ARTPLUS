---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x180019A40
nome: ~Barcode
funcao: ~Barcode
confianca: media
xrefs: [18001ae50, 18005e730]
strings: []
---

# ~Barcode @ 0x180019A40

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x180019A40`
- nome Ghidra: `~Barcode`
- assinatura: `void ~Barcode(Barcode * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 440 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18001ae50` `FUN_18001ae50`
- `18005e730` `FUN_18005e730`


## Xrefs de saida (chamadas)

- `1800113e0` `FUN_1800113e0`
- `18000d270` `FUN_18000d270`
- `1800be870` `free`
- `18004f480` `~Object`
- `EXTERNAL:0000033a` `_invalid_parameter_noinfo_noreturn`


## Strings associadas

- palavras-chave: `name:~Barcode`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: virtual __cdecl DocumentVariableData::Barcode::~Barcode(void) __ptr64 */

void __thiscall DocumentVariableData::Barcode::~Barcode(Barcode *this)

{
  void *pvVar1;
  void *pvVar2;
  
                    /* 0x19a40  69  ??1Barcode@DocumentVariableData@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_1800113e0((longlong *)(this + 0x908));
  FUN_18000d270((longlong *)(this + 0x840));
  if (0xf < *(ulonglong *)(this + 0x830)) {
    pvVar1 = *(void **)(this + 0x818);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 0x830) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180019bf2;
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x830) = 0xf;
  *(undefined8 *)(this + 0x828) = 0;
  this[0x818] = (Barcode)0x0;
  if (0xf < *(ulonglong *)(this + 0x810)) {
    pvVar1 = *(void **)(this + 0x7f8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 0x810) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180019bf2;
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x808) = 0;
  *(undefined8 *)(this + 0x810) = 0xf;
  this[0x7f8] = (Barcode)0x0;
  if (0xf < *(ulonglong *)(this + 0x7f0)) {
    pvVar1 = *(void **)(this + 0x7d8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 0x7f0) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180019bf2;
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x7e8) = 0;
  *(undefined8 *)(this + 0x7f0) = 0xf;
  this[0x7d8] = (Barcode)0x0;
  if (0xf < *(ulonglong *)(this + 2000)) {
    pvVar1 = *(void **)(this + 0x7b8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 2000) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_180019bf2:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x7c8) = 0;
  *(undefined8 *)(this + 2000) = 0xf;
  this[0x7b8] = (Barcode)0x0;
  Object::~Object((Object *)this);
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `~Barcode`
- evidencias textuais: `name:~Barcode`
- leitura sugerida: Barcode binding

