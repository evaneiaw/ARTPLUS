---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x180047820
nome: FUN_180047820
assinatura: "undefined FUN_180047820(Grid * param_1, GAObject * param_2)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Cell"
---

# DocumentLayout :: FUN_180047820 @ 0x180047820

## Xrefs de entrada

- 18009d4f8  DATA  from <data>
- 180047e73  UNCONDITIONAL_CALL  from FUN_180047e40 @ 180047e40

## Callees

- 180009f90  FUN_180009f90
- 1800219a0  thunk_FUN_1800237c0
- 180026460  GetCellProperties
- 180026910  GetGridProperties
- 180046f10  FUN_180046f10
- 180051210  free
- EXTERNAL:00000199  ~GAArray
- EXTERNAL:0000019f  GAArray
- EXTERNAL:000001a0  Add
- EXTERNAL:000001ac  ~GAObject
- EXTERNAL:000001ad  ~GANumber
- EXTERNAL:000001af  GANumber
- EXTERNAL:000001b3  GetDoc
- EXTERNAL:000001b4  GADict
- EXTERNAL:000001b5  Put
- EXTERNAL:000001b6  Remove
- EXTERNAL:000001b8  ~GADoc
- EXTERNAL:000001b9  ~GADict
- EXTERNAL:000001da  GName

## Strings referenciadas no corpo

- `Bounds`
- `Angle`
- `Rotate`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_180047820(Grid *param_1,GAObject *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  double dVar4;
  double dVar5;
  longlong lVar6;
  longlong *plVar7;
  GridProperties *pGVar8;
  GridCellProperties *pGVar9;
  GAObject *pGVar10;
  GName *pGVar11;
  undefined8 *puVar12;
  GADoc local_res18 [8];
  GADict local_res20 [8];
  GAObject *local_128;
  GAArray local_120 [8];
  GName local_118 [16];
  uint local_108 [8];
  undefined1 local_e8;
  double local_e0;
  undefined8 local_d8;
  longlong *plStack_d0;
  undefined8 local_c8;
  undefined8 uStack_c0;
  undefined8 local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  undefined8 local_a0;
  longlong *local_98;
  
  pGVar8 = DocumentLayout::Grid::GetGridProperties(param_1);
  dVar4 = *(double *)(pGVar8 + 0x20);
  dVar5 = *(double *)(pGVar8 + 0x28);
  pGVar9 = DocumentLayout::Grid::GetCellProperties(param_1);
  local_128 = (GAObject *)local_108;
  local_e8 = 0xff;
  if (pGVar9[0x20] != (GridCellProperties)0xff) {
    if (pGVar9[0x20] == (GridCellProperties)0x0) {
      local_108[0] = *(uint *)pGVar9;
      local_e8 = 0;
    }
    else {
      FUN_180009f90((undefined8 *)local_108,(undefined8 *)pGVar9);
      local_e8 = 1;
    }
  }
  local_e0 = *(double *)(pGVar9 + 0x28);
  if (*(longlong *)(pGVar9 + 0x38) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(pGVar9 + 0x38) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_d8 = *(undefined8 *)(pGVar9 + 0x30);
  plStack_d0 = *(longlong **)(pGVar9 + 0x38);
  local_c8 = *(undefined8 *)(pGVar9 + 0x40);
  uStack_c0 = *(undefined8 *)(pGVar9 + 0x48);
  local_b8 = *(undefined8 *)(pGVar9 + 0x50);
  uStack_b0 = *(undefined8 *)(pGVar9 + 0x58);
  local_a8 = *(undefined8 *)(pGVar9 + 0x60);
  if (*(longlong *)(pGVar9 + 0x70) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(pGVar9 + 0x70) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_a0 = *(undefined8 *)(pGVar9 + 0x68);
  local_98 = *(longlong **)(pGVar9 + 0x70);
  GAObject::GetDoc(param_2);
  GADict::GADict(local_res20,local_res18,0);
  GAArray::GAArray(local_120,local_res18,0);
  pGVar10 = (GAObject *)
            GANumber::GANumber((GANumber *)&local_128,local_res18,dVar4 / DAT_18005a958,0);
  GAArray::Add(local_120,pGVar10);
  GANumber::~GANumber((GANumber *)&local_128);
  pGVar10 = (GAObject *)
            GANumber::GANumber((GANumber *)&local_128,local_res18,dVar5 / DAT_18005a958,0);
  GAArray::Add(local_120,pGVar10);
  GANumber::~GANumber((GANumber *)&local_128);
  pGVar11 = (GName *)GName::GName((GName *)&local_128,"Bounds");
  GADict::Put(local_res20,pGVar11,(GAObject *)local_120);
  pGVar11 = (GName *)GName::GName((GName *)&local_128,"Angle");
  GADict::Remove(local_res20,pGVar11);
  if (local_e0 != 0.0) {
    pGVar10 = (GAObject *)
              GANumber::GANumber((GANumber *)&local_128,local_res18,
                                 (double)CONCAT44((uint)((ulonglong)local_e0 >> 0x20) ^
                                                  DAT_18005a9b0._4_4_,
                                                  SUB84(local_e0,0) ^ (uint)DAT_18005a9b0) *
                                 _DAT_18005e9f0,0);
    pGVar11 = (GName *)GName::GName(local_118,"Rotate");
    GADict::Put(local_res20,pGVar11,pGVar10);
    GANumber::~GANumber((GANumber *)&local_128);
  }
  puVar12 = FUN_180046f10(&local_128,local_108,local_res18);
  pGVar10 = (GAObject *)*puVar12;
  pGVar11 = (GName *)GName::GName(local_118,"Mask");
  GADict::Put(local_res20,pGVar11,pGVar10);
  pGVar10 = local_128;
  if (local_128 != (GAObject *)0x0) {
    GAObject::~GAObject(local_128);
    free(pGVar10);
  }
  pGVar11 = (GName *)GName::GName(local_118,"Cell");
  GADict::Put((GADict *)param_2,pGVar11,(GAObject *)local_res20);
  GAArray::~GAArray(local_120);
  GADict::~GADict(local_res20);
  GADoc::~GADoc(local_res18);
  plVar7 = local_98;
  if (local_98 != (longlong *)0x0) {
    LOCK();
    plVar2 = local_98 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*local_98)(local_98);
      LOCK();
      piVar1 = (int *)((longlong)plVar7 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar7 + 8))(plVar7);
      }
    }
  }
  plVar7 = plStack_d0;
  if (plStack_d0 != (longlong *)0x0) {
    LOCK();
    plVar2 = plStack_d0 + 1;
    lVar6 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar6 == 1) {
      (**(code **)*plStack_d0)(plStack_d0);
      LOCK();
      piVar1 = (int *)((longlong)plVar7 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar7 + 8))(plVar7);
      }
    }
  }
  thunk_FUN_1800237c0((longlong *)local_108);
  return;
}

```
