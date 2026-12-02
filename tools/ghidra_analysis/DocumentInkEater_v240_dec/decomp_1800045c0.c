// address: 1800045c0
// name: FUN_1800045c0
// namespace: Global
// signature: ulonglong __fastcall FUN_1800045c0(longlong param_1, StaticGrid * param_2)
// body_size: 269
// --- callers ---
// --- callees ---
//   EXTERNAL:00000051 GetBoundingBox
//   EXTERNAL:0000000b GetGridProperties
//   1800030e0 FUN_1800030e0
//   EXTERNAL:0000007a GetRectangleCompound
// --- strings referenced ---
//   18000f2d8  "0001356e"
//   18000f160  "00014118"
//   18000f540  "00015bc6"
// --- decompiled ---

ulonglong FUN_1800045c0(longlong param_1,StaticGrid *param_2)

{
  longlong *plVar1;
  int *piVar2;
  uint *puVar3;
  int iVar4;
  uint uVar5;
  longlong lVar6;
  GridProperties *pGVar7;
  undefined8 *puVar8;
  ulonglong uVar9;
  undefined8 local_78;
  longlong *plStack_70;
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_68 [8];
  longlong *local_60;
  undefined1 local_58 [80];
  
  local_78 = 0;
  plStack_70 = (longlong *)0x0;
  pGVar7 = DocumentLayout::StaticGrid::GetGridProperties(param_2);
  if (pGVar7[0x70] != (GridProperties)0x0) {
    ArtDoc::ContentObject::GetBoundingBox((ContentObject *)param_2,(BoxKind)local_58);
    puVar8 = (undefined8 *)YAGL::GetRectangleCompound(local_68);
    local_78 = *puVar8;
    plStack_70 = (longlong *)puVar8[1];
    *puVar8 = 0;
    puVar8[1] = 0;
    if (local_60 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_60 + 1;
      lVar6 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar6 == 1) {
        (**(code **)*local_60)(local_60);
        LOCK();
        piVar2 = (int *)((longlong)local_60 + 0xc);
        iVar4 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_60 + 8))(local_60);
        }
      }
    }
  }
  uVar9 = FUN_1800030e0(param_1 + -0x10,(longlong)param_2,&local_78);
  plVar1 = plStack_70;
  if (plStack_70 != (longlong *)0x0) {
    LOCK();
    puVar3 = (uint *)(plStack_70 + 1);
    uVar5 = *puVar3;
    uVar9 = (ulonglong)uVar5;
    *puVar3 = *puVar3 - 1;
    UNLOCK();
    if (uVar5 == 1) {
      uVar9 = (**(code **)*plStack_70)(plStack_70);
      LOCK();
      piVar2 = (int *)((longlong)plVar1 + 0xc);
      iVar4 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        uVar9 = (**(code **)(*plStack_70 + 8))();
      }
    }
  }
  return uVar9 & 0xffffffffffffff00;
}


