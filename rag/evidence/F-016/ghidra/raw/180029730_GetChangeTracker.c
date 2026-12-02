
/* struct DocumentVariableData::ChangeTracker & __ptr64 __cdecl
   DocumentVariableData::GetChangeTracker(class ArtDoc::Document & __ptr64) */

ChangeTracker * __cdecl DocumentVariableData::GetChangeTracker(Document *param_1)

{
  longlong *plVar1;
  int *piVar2;
  ChangeTracker *pCVar3;
  longlong lVar4;
  undefined *_Buf1;
  int iVar5;
  Properties *pPVar6;
  TypeDescriptor *pTVar7;
  undefined8 *puVar8;
  undefined8 *_Buf2;
  undefined8 *puVar9;
  longlong *plVar10;
  longlong *local_18;
  longlong *local_10;
  
                    /* 0x29730  213
                       ?GetChangeTracker@DocumentVariableData@@YAAEAUChangeTracker@1@AEAVDocument@ArtDoc@@@Z
                        */
  pPVar6 = ArtDoc::Document::GetProperties(param_1);
  _Buf1 = PTR_s_DocumentVariableData_ChangeTrack_1800d2ed0;
  puVar9 = *(undefined8 **)pPVar6;
  puVar8 = puVar9 + *(longlong *)(pPVar6 + 8) * 5;
  if (puVar9 == puVar8) goto LAB_1800297ed;
  do {
    _Buf2 = puVar9;
    if (0xf < (ulonglong)puVar9[3]) {
      _Buf2 = (undefined8 *)*puVar9;
    }
  } while (((puVar9[2] != 0x22) || (iVar5 = memcmp(_Buf1,_Buf2,0x22), iVar5 != 0)) &&
          (puVar9 = puVar9 + 5, puVar9 != puVar8));
  if (puVar9 == puVar8) goto LAB_1800297ed;
  plVar10 = puVar9 + 4;
  if (plVar10 == (longlong *)0x0) {
LAB_1800297de:
    puVar8 = (undefined8 *)0x0;
  }
  else {
    if ((longlong *)*plVar10 == (longlong *)0x0) {
      pTVar7 = &.X::RTTI_Type_Descriptor;
    }
    else {
      pTVar7 = (TypeDescriptor *)(**(code **)(*(longlong *)*plVar10 + 8))();
    }
    iVar5 = __std_type_info_compare(&pTVar7->spare,0x1801232a8);
    if (iVar5 != 0) goto LAB_1800297de;
    puVar8 = (undefined8 *)(*plVar10 + 8);
  }
  if (puVar8 != (undefined8 *)0x0) {
    return (ChangeTracker *)*puVar8;
  }
LAB_1800297ed:
  pPVar6 = ArtDoc::Document::GetProperties(param_1);
  local_10 = (longlong *)FUN_1800be834(0x30);
  if (local_10 == (longlong *)0x0) {
    local_10 = (longlong *)0x0;
  }
  else {
    *local_10 = 0;
    local_10[1] = 0;
    *(undefined4 *)(local_10 + 1) = 1;
    *(undefined4 *)((longlong)local_10 + 0xc) = 1;
    *local_10 = (longlong)std::_Ref_count_obj2<DocumentVariableData::ChangeTracker>::vftable;
    *(undefined8 *)(local_10 + 2) = 0;
    local_10[3] = 0;
    local_10[4] = 0;
    local_10[5] = 0;
    ChangeTracker::ChangeTracker((ChangeTracker *)(local_10 + 2));
  }
  local_18 = local_10 + 2;
  puVar8 = (undefined8 *)
           FUN_180028d40((longlong *)pPVar6,&PTR_s_DocumentVariableData_ChangeTrack_1800d2ed0,
                         &local_18);
  plVar10 = local_10;
  pCVar3 = (ChangeTracker *)*puVar8;
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_10 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar2 = (int *)((longlong)plVar10 + 0xc);
      iVar5 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar5 == 1) {
        (**(code **)(*plVar10 + 8))(plVar10);
      }
    }
  }
  return pCVar3;
}

