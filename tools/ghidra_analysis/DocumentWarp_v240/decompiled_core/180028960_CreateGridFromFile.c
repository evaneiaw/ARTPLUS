// 180028960  CreateGridFromFile
// shared_ptr<DocumentWarp::WarpGrid_const_> CreateGridFromFile(path * param_1)

/* class std::shared_ptr<class DocumentWarp::WarpGrid const > __cdecl
   DocumentWarp::CreateGridFromFile(class boost::filesystem::path const & __ptr64) */

path * __cdecl DocumentWarp::CreateGridFromFile(path *param_1)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  longlong *plVar6;
  _Facet_base *p_Var7;
  _Facet_base *p_Var8;
  longlong lVar9;
  ulonglong uVar10;
  locale *plVar11;
  _Facet_base **pp_Var12;
  wchar_t *in_RDX;
  locale local_40 [8];
  longlong *local_38;
  _Facet_base *local_30;
  longlong *local_28;
  
                    /* 0x28960  99
                       ?CreateGridFromFile@DocumentWarp@@YA?AV?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@AEBVpath@filesystem@boost@@@Z
                        */
  *(undefined8 *)param_1 = 0;
  *(undefined8 *)(param_1 + 8) = 0;
  uVar10 = FUN_18000e0c0(in_RDX);
  if ((char)uVar10 != '\0') {
    plVar11 = FUN_18000c2f0(local_40,in_RDX);
    uVar4 = *(undefined8 *)plVar11;
    uVar5 = *(undefined8 *)(plVar11 + 8);
    *(undefined8 *)plVar11 = 0;
    *(undefined8 *)(plVar11 + 8) = 0;
    *(undefined8 *)param_1 = uVar4;
    plVar6 = *(longlong **)(param_1 + 8);
    *(undefined8 *)(param_1 + 8) = uVar5;
    if (plVar6 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar6 + 1;
      lVar9 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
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
    if (local_38 != (longlong *)0x0) {
      LOCK();
      plVar6 = local_38 + 1;
      lVar9 = *plVar6;
      *(int *)plVar6 = (int)*plVar6 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_38)(local_38);
        LOCK();
        piVar2 = (int *)((longlong)local_38 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_38 + 8))(local_38);
        }
      }
    }
  }
  if (*(longlong *)param_1 == 0) {
    pp_Var12 = FUN_180030880(&local_30,in_RDX);
    p_Var7 = *pp_Var12;
    p_Var8 = pp_Var12[1];
    *pp_Var12 = (_Facet_base *)0x0;
    pp_Var12[1] = (_Facet_base *)0x0;
    *(_Facet_base **)param_1 = p_Var7;
    plVar6 = *(longlong **)(param_1 + 8);
    *(_Facet_base **)(param_1 + 8) = p_Var8;
    if (plVar6 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar6 + 1;
      lVar9 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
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
    if (local_28 != (longlong *)0x0) {
      LOCK();
      plVar6 = local_28 + 1;
      lVar9 = *plVar6;
      *(int *)plVar6 = (int)*plVar6 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_28)(local_28);
        LOCK();
        piVar2 = (int *)((longlong)local_28 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_28 + 8))(local_28);
        }
      }
    }
  }
  return param_1;
}

