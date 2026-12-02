// 180064880  FUN_180064880
// undefined8 * FUN_180064880(MarkReader * param_1, undefined8 * param_2)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_180064880(MarkReader *param_1,undefined8 *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  Document *pDVar4;
  longlong *plVar5;
  longlong lVar6;
  bool bVar7;
  undefined8 uVar8;
  undefined1 auStack_108 [32];
  GName local_e8 [8];
  GName local_e0 [8];
  GADict local_d8 [16];
  undefined1 local_c8 [24];
  GName local_b0 [8];
  undefined8 *local_a8;
  longlong local_98;
  undefined4 uStack_90;
  undefined4 uStack_8c;
  WarpedArt *local_88;
  undefined8 local_78;
  undefined8 uStack_70;
  double local_68 [8];
  undefined8 local_28;
  undefined8 uStack_20;
  ulonglong local_18;
  
  local_18 = DAT_1800d04c0 ^ (ulonglong)auStack_108;
  uVar8 = 0;
  local_a8 = param_2;
  ArtDoc::MarkReader::GetProperties(param_1);
  GADict::GetDict(local_d8,local_e8);
  pDVar4 = *(Document **)(param_1 + 0x28);
  bVar7 = GADict::Has((GADict *)local_e8,(GName *)&DAT_1800decc8);
  if (bVar7) {
    GADict::GetDict((GADict *)local_e8,local_e0);
    FUN_180061c90(&local_98,(GADict *)local_e0,pDVar4);
    GADict::~GADict((GADict *)local_e0);
    FUN_180064b60(local_68,(GADict *)local_e8);
    local_78 = 0;
    uStack_70 = 0;
    local_28 = 0;
    uStack_20 = 0;
    local_88 = (WarpedArt *)FUN_18008dd7c(0x3d0);
    if (local_88 != (WarpedArt *)0x0) {
      if (CONCAT44(uStack_8c,uStack_90) != 0) {
        LOCK();
        piVar1 = (int *)(CONCAT44(uStack_8c,uStack_90) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      uVar8 = DocumentWarp::WarpedArt::WarpedArt(local_88,local_c8,local_68,&local_28);
    }
    *param_2 = uVar8;
    plVar5 = (longlong *)CONCAT44(uStack_8c,uStack_90);
    if (plVar5 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar5 + 1;
      lVar6 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar6 == 1) {
        (**(code **)*plVar5)(plVar5);
        LOCK();
        piVar1 = (int *)((longlong)plVar5 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar5 + 8))(plVar5);
        }
      }
    }
    GADict::~GADict((GADict *)local_e8);
    GADict::~GADict(local_d8);
    return param_2;
  }
  GName::GName(local_b0,(GName *)&DAT_1800decc8);
                    /* WARNING: Subroutine does not return */
  _CxxThrowException(local_b0,(ThrowInfo *)&DAT_1800bb338);
}

