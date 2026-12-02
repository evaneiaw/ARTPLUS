---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x180047b80
nome: FUN_180047b80
assinatura: "undefined FUN_180047b80(StaticGrid * param_1, GAObject * param_2, longlong * param_3)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Cell"
---

# DocumentLayout :: FUN_180047b80 @ 0x180047b80

## Xrefs de entrada

- 18009d504  DATA  from <data>
- 18004752e  UNCONDITIONAL_CALL  from FUN_180047420 @ 180047420

## Callees

- 180026460  GetCellProperties
- 1800471f0  FUN_1800471f0
- 18004c9f0  GetGridProperties
- 180051210  free
- EXTERNAL:000000a8  GetDocument
- EXTERNAL:00000128  GetContent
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

void FUN_180047b80(StaticGrid *param_1,GAObject *param_2,longlong *param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  longlong lVar7;
  longlong *plVar8;
  GridProperties *pGVar9;
  GridCellProperties *pGVar10;
  GAObject *pGVar11;
  GName *pGVar12;
  Content *this;
  Document *pDVar13;
  Path *pPVar14;
  GADict local_res20 [8];
  GAObject *local_e8;
  GADoc local_e0 [8];
  GAArray local_d8 [8];
  GName local_d0 [8];
  undefined8 local_c8;
  longlong *local_c0;
  double local_b8;
  
  pGVar9 = DocumentLayout::StaticGrid::GetGridProperties(param_1);
  dVar5 = *(double *)(pGVar9 + 0x20);
  dVar6 = *(double *)(pGVar9 + 0x28);
  pGVar10 = DocumentLayout::Grid::GetCellProperties((Grid *)param_1);
  if (*(longlong *)(pGVar10 + 8) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(pGVar10 + 8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_c8 = *(undefined8 *)pGVar10;
  local_c0 = *(longlong **)(pGVar10 + 8);
  dVar4 = *(double *)(pGVar10 + 0x10);
  local_b8 = dVar4;
  GAObject::GetDoc(param_2);
  GADict::GADict(local_res20,local_e0,0);
  GAArray::GAArray(local_d8,local_e0,0);
  pGVar11 = (GAObject *)GANumber::GANumber((GANumber *)&local_e8,local_e0,dVar5 / DAT_18005a958,0);
  GAArray::Add(local_d8,pGVar11);
  GANumber::~GANumber((GANumber *)&local_e8);
  pGVar11 = (GAObject *)GANumber::GANumber((GANumber *)&local_e8,local_e0,dVar6 / DAT_18005a958,0);
  GAArray::Add(local_d8,pGVar11);
  GANumber::~GANumber((GANumber *)&local_e8);
  pGVar12 = (GName *)GName::GName((GName *)&local_e8,"Bounds");
  GADict::Put(local_res20,pGVar12,(GAObject *)local_d8);
  pGVar12 = (GName *)GName::GName((GName *)&local_e8,"Angle");
  GADict::Remove(local_res20,pGVar12);
  if (dVar4 != 0.0) {
    pGVar11 = (GAObject *)
              GANumber::GANumber((GANumber *)&local_e8,local_e0,
                                 (double)CONCAT44((uint)((ulonglong)dVar4 >> 0x20) ^
                                                  DAT_18005a9b0._4_4_,
                                                  SUB84(dVar4,0) ^ (uint)DAT_18005a9b0) *
                                 _DAT_18005e9f0,0);
    pGVar12 = (GName *)GName::GName(local_d0,"Rotate");
    GADict::Put(local_res20,pGVar12,pGVar11);
    GANumber::~GANumber((GANumber *)&local_e8);
  }
  this = ArtDoc::ContentObject::GetContent((ContentObject *)param_1);
  pDVar13 = ArtDoc::Content::GetDocument(this);
  pPVar14 = FUN_1800471f0((Path *)&local_e8,&local_c8,param_3,pDVar13);
  pGVar11 = *(GAObject **)pPVar14;
  pGVar12 = (GName *)GName::GName(local_d0,"Mask");
  GADict::Put(local_res20,pGVar12,pGVar11);
  if (local_e8 != (GAObject *)0x0) {
    GAObject::~GAObject(local_e8);
    free(local_e8);
  }
  pGVar12 = (GName *)GName::GName(local_d0,"Cell");
  GADict::Put((GADict *)param_2,pGVar12,(GAObject *)local_res20);
  GAArray::~GAArray(local_d8);
  GADict::~GADict(local_res20);
  GADoc::~GADoc(local_e0);
  plVar8 = local_c0;
  if (local_c0 != (longlong *)0x0) {
    LOCK();
    plVar2 = local_c0 + 1;
    lVar7 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar7 == 1) {
      (**(code **)*local_c0)(local_c0);
      LOCK();
      piVar1 = (int *)((longlong)plVar8 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar8 + 8))(plVar8);
      }
    }
  }
  return;
}

```
