---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000a290
funcao: DocumentDimensions::Box::Box(clone)
nome: Box
assinatura: "undefined Box(Box * this, Box * param_1, CloneStrategy * param_2)"
confianca: media
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024028, 18002e660, Entry, 18000b38d]
strings: []
---

# DocumentDimensions.dll :: Box @ 0x18000a290

**Rotulo de trabalho:** `DocumentDimensions::Box::Box(clone)`  
**Assinatura (Ghidra):** `undefined Box(Box * this, Box * param_1, CloneStrategy * param_2)`  
**Confianca:** media

## Xrefs de entrada

- 180024028 DATA from <data>
- 18002e660 DATA from <data>
- Entry Point EXTERNAL from <data>
- 18000b38d UNCONDITIONAL_CALL from Clone@18000b360

## Callees

- 1800047a0  FUN_1800047a0
- EXTERNAL:0000002c  GetFont
- EXTERNAL:00000051  Group

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* protected: __cdecl DocumentDimensions::Box::Box(class DocumentDimensions::Box const &
   __ptr64,class ArtDoc::CloneStrategy & __ptr64) __ptr64 */

Box * __thiscall DocumentDimensions::Box::Box(Box *this,Box *param_1,CloneStrategy *param_2)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong *plVar6;
  longlong lVar7;
  undefined8 *puVar8;
  shared_ptr<class_ArtFont::Font_const_> local_18 [8];
  longlong *local_10;
  
                    /* 0xa290  5
                       ??0Box@DocumentDimensions@@IEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z */
  ArtDoc::Group::Group((Group *)this,(Group *)param_1,param_2);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_1800047a0((undefined8 *)(this + 0x370),(undefined8 *)(param_1 + 0x370));
  puVar8 = (undefined8 *)ArtDoc::CloneStrategy::GetFont(param_2,local_18);
  uVar4 = *puVar8;
  uVar5 = puVar8[1];
  *puVar8 = 0;
  puVar8[1] = 0;
  *(undefined8 *)(this + 0x490) = uVar4;
  plVar6 = *(longlong **)(this + 0x498);
  *(undefined8 *)(this + 0x498) = uVar5;
  if (plVar6 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar6 + 1;
    lVar7 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*plVar6)(plVar6);
      LOCK();
      piVar2 = (int *)((longlong)plVar6 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar6 + 8))(plVar6);
      }
    }
  }
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar6 = local_10 + 1;
    lVar7 = *plVar6;
    *(int *)plVar6 = (int)*plVar6 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar2 = (int *)((longlong)local_10 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  return this;
}

```
