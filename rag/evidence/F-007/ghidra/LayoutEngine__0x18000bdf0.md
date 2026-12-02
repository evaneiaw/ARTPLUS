---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x18000bdf0
nome: GetGridStation
assinatura: "bool GetGridStation(LayoutEngine * this, int param_1, int param_2, GridStation * param_3)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x18000bdf0"
---

# LayoutEngine :: GetGridStation @ 0x18000bdf0

## Xrefs de entrada

- 1800718b4  DATA  from <data>
- 18007e960  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 18000b230  UNCONDITIONAL_CALL  from CreatePartialGridStation @ 18000b170

## Callees

- 180009d30  operator=

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* private: bool __cdecl LayoutEngine::LayoutEngine::GetGridStation(int,int,class
   LayoutEngine::GridStation & __ptr64) __ptr64 */

bool __thiscall
LayoutEngine::LayoutEngine::GetGridStation
          (LayoutEngine *this,int param_1,int param_2,GridStation *param_3)

{
  int iVar1;
  undefined8 *puVar2;
  int iVar3;
  undefined8 *puVar4;
  undefined8 *puVar5;
  char cVar6;
  undefined8 *puVar7;
  bool bVar8;
  
                    /* 0xbdf0  160  ?GetGridStation@LayoutEngine@1@AEAA_NHHAEAVGridStation@1@@Z */
  puVar2 = *(undefined8 **)(this + 0x90);
  cVar6 = *(char *)((longlong)puVar2[1] + 0x19);
  puVar4 = puVar2;
  puVar7 = (undefined8 *)puVar2[1];
  while (cVar6 == '\0') {
    iVar1 = *(int *)(puVar7 + 4);
    bVar8 = SBORROW4(iVar1,param_1);
    iVar3 = iVar1 - param_1;
    if (iVar1 == param_1) {
      iVar1 = *(int *)((longlong)puVar7 + 0x24);
      bVar8 = SBORROW4(iVar1,param_2);
      iVar3 = iVar1 - param_2;
      if (iVar1 != param_2) goto LAB_18000be2f;
      cVar6 = '\0';
    }
    else {
LAB_18000be2f:
      cVar6 = -1;
      if (bVar8 == iVar3 < 0) {
        cVar6 = '\x01';
      }
    }
    if (cVar6 < '\0') {
      puVar5 = (undefined8 *)puVar7[2];
      puVar7 = puVar4;
    }
    else {
      puVar5 = (undefined8 *)*puVar7;
    }
    puVar4 = puVar7;
    puVar7 = puVar5;
    cVar6 = *(char *)((longlong)puVar5 + 0x19);
  }
  if (*(char *)((longlong)puVar4 + 0x19) != '\0') {
    return true;
  }
  iVar1 = *(int *)(puVar4 + 4);
  bVar8 = SBORROW4(param_1,iVar1);
  iVar3 = param_1 - iVar1;
  if (param_1 == iVar1) {
    iVar1 = *(int *)((longlong)puVar4 + 0x24);
    bVar8 = SBORROW4(param_2,iVar1);
    iVar3 = param_2 - iVar1;
    if (param_2 == iVar1) {
      cVar6 = '\0';
      goto LAB_18000be67;
    }
  }
  cVar6 = -1;
  if (bVar8 == iVar3 < 0) {
    cVar6 = '\x01';
  }
LAB_18000be67:
  if ((cVar6 < '\0') || (puVar4 == puVar2)) {
    return true;
  }
  GridStation::operator=(param_3,(GridStation *)(puVar4 + 5));
  return false;
}

```
