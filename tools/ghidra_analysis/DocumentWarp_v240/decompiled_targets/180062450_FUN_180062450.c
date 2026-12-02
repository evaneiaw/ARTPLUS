// 180062450  FUN_180062450
// longlong * FUN_180062450(Document * param_1)

longlong * FUN_180062450(Document *param_1)

{
  longlong *plVar1;
  int *piVar2;
  longlong lVar3;
  undefined *_Buf1;
  longlong *plVar4;
  int iVar5;
  Properties *pPVar6;
  TypeDescriptor *pTVar7;
  undefined8 *puVar8;
  undefined8 *_Buf2;
  undefined8 *puVar9;
  longlong *plVar10;
  longlong *local_28;
  longlong *local_20;
  
  pPVar6 = ArtDoc::Document::GetProperties(param_1);
  _Buf1 = PTR_s_DocumentWarp_GridInfoResources_1800a2080;
  puVar9 = *(undefined8 **)pPVar6;
  puVar8 = puVar9 + *(longlong *)(pPVar6 + 8) * 5;
  if (puVar9 == puVar8) goto LAB_18006250e;
  do {
    _Buf2 = puVar9;
    if (0xf < (ulonglong)puVar9[3]) {
      _Buf2 = (undefined8 *)*puVar9;
    }
  } while (((puVar9[2] != 0x1f) || (iVar5 = memcmp(_Buf1,_Buf2,0x1f), iVar5 != 0)) &&
          (puVar9 = puVar9 + 5, puVar9 != puVar8));
  if (puVar9 == puVar8) goto LAB_18006250e;
  plVar10 = puVar9 + 4;
  if (plVar10 == (longlong *)0x0) {
LAB_1800624fe:
    puVar8 = (undefined8 *)0x0;
  }
  else {
    if ((longlong *)*plVar10 == (longlong *)0x0) {
      pTVar7 = &.X::RTTI_Type_Descriptor;
    }
    else {
      pTVar7 = (TypeDescriptor *)(**(code **)(*(longlong *)*plVar10 + 8))();
    }
    iVar5 = __std_type_info_compare(&pTVar7->spare,0x1800d19a8);
    if (iVar5 != 0) goto LAB_1800624fe;
    puVar8 = (undefined8 *)(*plVar10 + 8);
  }
  if (puVar8 != (undefined8 *)0x0) {
    return (longlong *)*puVar8;
  }
LAB_18006250e:
  local_20 = (longlong *)FUN_18008dd7c(0x28);
  if (local_20 == (longlong *)0x0) {
    local_20 = (longlong *)0x0;
  }
  else {
    *local_20 = 0;
    local_20[1] = 0;
    *(undefined4 *)(local_20 + 1) = 1;
    *(undefined4 *)((longlong)local_20 + 0xc) = 1;
    *local_20 = (longlong)
                std::
                _Ref_count_obj2<std::vector<_anon_17C9F02B::GridInfoResource,std::allocator<_anon_17C9F02B::GridInfoResource>_>_>
                ::vftable;
    local_20[2] = 0;
    local_20[3] = 0;
    local_20[4] = 0;
  }
  local_28 = local_20 + 2;
  pPVar6 = ArtDoc::Document::GetProperties(param_1);
  FUN_18005fd80((longlong *)pPVar6,&PTR_s_DocumentWarp_GridInfoResources_1800a2080,&local_28);
  plVar4 = local_20;
  plVar10 = local_28;
  if (local_20 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_20 + 1;
    lVar3 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar3 == 1) {
      (**(code **)*local_20)(local_20);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar5 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return plVar10;
}

