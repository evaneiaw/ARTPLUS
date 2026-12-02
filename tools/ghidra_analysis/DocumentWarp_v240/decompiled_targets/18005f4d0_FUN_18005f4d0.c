// 18005f4d0  FUN_18005f4d0
// undefined8 * FUN_18005f4d0(MarkReader * param_1, undefined8 * param_2)

undefined8 * FUN_18005f4d0(MarkReader *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  GridObject *pGVar6;
  undefined8 uVar7;
  GName local_res18 [8];
  GADict local_res20 [8];
  undefined1 local_38 [16];
  longlong local_28;
  undefined4 uStack_20;
  undefined4 uStack_1c;
  
  uVar7 = 0;
  ArtDoc::MarkReader::GetProperties(param_1);
  GADict::GetDict(local_res20,local_res18);
  FUN_180061c90(&local_28,(GADict *)local_res18,*(Document **)(param_1 + 0x28));
  pGVar6 = (GridObject *)FUN_18008dd7c(0x3b8);
  if (pGVar6 != (GridObject *)0x0) {
    if (CONCAT44(uStack_1c,uStack_20) != 0) {
      LOCK();
      piVar1 = (int *)(CONCAT44(uStack_1c,uStack_20) + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    uVar7 = DocumentWarp::GridObject::GridObject(pGVar6,local_38);
  }
  *param_2 = uVar7;
  plVar4 = (longlong *)CONCAT44(uStack_1c,uStack_20);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar2 = plVar4 + 1;
    lVar5 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar1 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  GADict::~GADict((GADict *)local_res18);
  GADict::~GADict(local_res20);
  return param_2;
}

