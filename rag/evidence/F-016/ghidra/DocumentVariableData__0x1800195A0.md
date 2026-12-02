---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800195A0
nome: Barcode
funcao: Barcode
confianca: media
xrefs: [18001b770]
strings: []
---

# Barcode @ 0x1800195A0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800195A0`
- nome Ghidra: `Barcode`
- assinatura: `undefined Barcode(Barcode * this, Barcode * param_1, CloneStrategy * param_2)`
- simbolo original: sim (nome resolvido)
- tamanho: 496 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18001b770` `Clone`


## Xrefs de saida (chamadas)

- `18004ec60` `Object`
- `18000bbc0` `FUN_18000bbc0`
- `18000bad0` `FUN_18000bad0`
- `180010f40` `FUN_180010f40`
- `18000ca20` `FUN_18000ca20`
- `1800115d0` `FUN_1800115d0`


## Strings associadas

- palavras-chave: `name:Barcode`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: __cdecl DocumentVariableData::Barcode::Barcode(class DocumentVariableData::Barcode
   const & __ptr64,class ArtDoc::CloneStrategy & __ptr64) __ptr64 */

Barcode * __thiscall
DocumentVariableData::Barcode::Barcode(Barcode *this,Barcode *param_1,CloneStrategy *param_2)

{
  Barcode *pBVar1;
  Barcode BVar2;
  char cVar3;
  undefined8 *puVar4;
  undefined8 uVar5;
  ulonglong uVar6;
  undefined8 *puVar7;
  undefined8 *puVar8;
  
                    /* 0x195a0  23
                       ??0Barcode@DocumentVariableData@@IEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z */
  Object::Object((Object *)this,(Object *)param_1,param_2);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_18000bbc0((undefined8 *)(this + 0x7b8),(undefined8 *)(param_1 + 0x7b8));
  FUN_18000bbc0((undefined8 *)(this + 0x7d8),(undefined8 *)(param_1 + 0x7d8));
  FUN_18000bbc0((undefined8 *)(this + 0x7f8),(undefined8 *)(param_1 + 0x7f8));
  FUN_18000bbc0((undefined8 *)(this + 0x818),(undefined8 *)(param_1 + 0x818));
  this[0x838] = param_1[0x838];
  this[0x839] = param_1[0x839];
  this[0x900] = (Barcode)0xff;
  BVar2 = param_1[0x900];
  if (BVar2 != (Barcode)0xff) {
    if (BVar2 == (Barcode)0x0) {
      this[0x900] = (Barcode)0x0;
    }
    else if (BVar2 == (Barcode)0x1) {
      FUN_18000bbc0((undefined8 *)(this + 0x840),(undefined8 *)(param_1 + 0x840));
      *(undefined4 *)(this + 0x860) = *(undefined4 *)(param_1 + 0x860);
      this[0x900] = (Barcode)0x1;
    }
    else {
      FUN_18000bad0((longlong)(this + 0x840),(longlong)(param_1 + 0x840));
      this[0x900] = (Barcode)0x2;
    }
  }
  pBVar1 = this + 0x908;
  *(ulonglong *)pBVar1 = 0;
  *(undefined8 *)(this + 0x910) = 0;
  *(undefined8 *)(this + 0x918) = 0;
  uVar6 = *(longlong *)(param_1 + 0x910) - *(longlong *)(param_1 + 0x908) >> 6;
  if (uVar6 != 0) {
    if (0x3ffffffffffffff < uVar6) {
                    /* WARNING: Subroutine does not return */
      FUN_1800115d0();
    }
    FUN_180010f40((ulonglong *)pBVar1,uVar6);
    puVar7 = *(undefined8 **)pBVar1;
    puVar4 = *(undefined8 **)(param_1 + 0x910);
    for (puVar8 = *(undefined8 **)(param_1 + 0x908); puVar8 != puVar4; puVar8 = puVar8 + 8) {
      *(undefined1 *)(puVar7 + 7) = 0xff;
      cVar3 = *(char *)(puVar8 + 7);
      if (cVar3 != -1) {
        if (cVar3 == '\0') {
          uVar5 = puVar8[1];
          *puVar7 = *puVar8;
          puVar7[1] = uVar5;
          puVar7[2] = puVar8[2];
          *(undefined1 *)(puVar7 + 7) = 0;
        }
        else if (cVar3 == '\x01') {
          FUN_18000ca20((undefined1 *)puVar7,(undefined1 *)puVar8);
          *(undefined1 *)(puVar7 + 7) = 1;
        }
        else {
          *puVar7 = *puVar8;
          *(undefined1 *)(puVar7 + 7) = 2;
        }
      }
      puVar7 = puVar7 + 8;
    }
    *(undefined8 **)(this + 0x910) = puVar7;
  }
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `Barcode`
- evidencias textuais: `name:Barcode`
- leitura sugerida: Barcode binding

