---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000C7A0
nome: AreaText
funcao: AreaText
confianca: media
xrefs: [18000f310]
strings: []
---

# AreaText @ 0x18000C7A0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000C7A0`
- nome Ghidra: `AreaText`
- assinatura: `undefined AreaText(AreaText * this, AreaText * param_1, CloneStrategy * param_2)`
- simbolo original: sim (nome resolvido)
- tamanho: 481 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18000f310` `Clone`


## Xrefs de saida (chamadas)

- `18004ec60` `Object`
- `EXTERNAL:00000241` `ErrorReporter`
- `18000bbc0` `FUN_18000bbc0`
- `180010f40` `FUN_180010f40`
- `18000ca20` `FUN_18000ca20`
- `1800115d0` `FUN_1800115d0`


## Strings associadas

- palavras-chave: `name:AreaText`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* protected: __cdecl DocumentVariableData::AreaText::AreaText(class DocumentVariableData::AreaText
   const & __ptr64,class ArtDoc::CloneStrategy & __ptr64) __ptr64 */

AreaText * __thiscall
DocumentVariableData::AreaText::AreaText(AreaText *this,AreaText *param_1,CloneStrategy *param_2)

{
  AreaText *pAVar1;
  char cVar2;
  undefined8 *puVar3;
  undefined8 uVar4;
  ulonglong uVar5;
  undefined8 *puVar6;
  undefined8 *puVar7;
  
                    /* 0xc7a0  21
                       ??0AreaText@DocumentVariableData@@IEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z */
  Object::Object((Object *)this,(Object *)param_1,param_2);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  ArtSys::Core::ErrorReporter::ErrorReporter((ErrorReporter *)(this + 0x7b8));
  *(undefined ***)(this + 0x7b8) = AreaTextErrorReporter::vftable;
  *(undefined8 *)(this + 0x7c0) = 0;
  *(undefined8 *)(this + 0x7c8) = 0;
  *(undefined8 *)(this + 2000) = 0;
  this[0x800] = (AreaText)0x0;
  if (param_1[0x800] != (AreaText)0x0) {
    FUN_18000bbc0((undefined8 *)(this + 0x7d8),(undefined8 *)(param_1 + 0x7d8));
    *(undefined4 *)(this + 0x7f8) = *(undefined4 *)(param_1 + 0x7f8);
    this[0x800] = (AreaText)0x1;
  }
  this[0x830] = (AreaText)0x0;
  if (param_1[0x830] != (AreaText)0x0) {
    FUN_18000bbc0((undefined8 *)(this + 0x808),(undefined8 *)(param_1 + 0x808));
    *(undefined4 *)(this + 0x828) = *(undefined4 *)(param_1 + 0x828);
    this[0x830] = (AreaText)0x1;
  }
  pAVar1 = this + 0x838;
  *(ulonglong *)pAVar1 = 0;
  *(undefined8 *)(this + 0x840) = 0;
  *(undefined8 *)(this + 0x848) = 0;
  uVar5 = *(longlong *)(param_1 + 0x840) - *(longlong *)(param_1 + 0x838) >> 6;
  if (uVar5 != 0) {
    if (0x3ffffffffffffff < uVar5) {
                    /* WARNING: Subroutine does not return */
      FUN_1800115d0();
    }
    FUN_180010f40((ulonglong *)pAVar1,uVar5);
    puVar6 = *(undefined8 **)pAVar1;
    puVar3 = *(undefined8 **)(param_1 + 0x840);
    for (puVar7 = *(undefined8 **)(param_1 + 0x838); puVar7 != puVar3; puVar7 = puVar7 + 8) {
      *(undefined1 *)(puVar6 + 7) = 0xff;
      cVar2 = *(char *)(puVar7 + 7);
      if (cVar2 != -1) {
        if (cVar2 == '\0') {
          uVar4 = puVar7[1];
          *puVar6 = *puVar7;
          puVar6[1] = uVar4;
          puVar6[2] = puVar7[2];
          *(undefined1 *)(puVar6 + 7) = 0;
        }
        else if (cVar2 == '\x01') {
          FUN_18000ca20((undefined1 *)puVar6,(undefined1 *)puVar7);
          *(undefined1 *)(puVar6 + 7) = 1;
        }
        else {
          uVar4 = puVar7[1];
          *puVar6 = *puVar7;
          puVar6[1] = uVar4;
          if (cVar2 == '\x02') {
            *(undefined1 *)(puVar6 + 7) = 2;
          }
          else {
            uVar4 = puVar7[3];
            puVar6[2] = puVar7[2];
            puVar6[3] = uVar4;
            puVar6[4] = puVar7[4];
            *(undefined1 *)(puVar6 + 7) = 3;
          }
        }
      }
      puVar6 = puVar6 + 8;
    }
    *(undefined8 **)(this + 0x840) = puVar6;
  }
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `AreaText`
- evidencias textuais: `name:AreaText`
- leitura sugerida: AreaText binding

