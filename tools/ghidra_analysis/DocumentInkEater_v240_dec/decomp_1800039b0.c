// address: 1800039b0
// name: FUN_1800039b0
// namespace: Global
// signature: undefined8 * __fastcall FUN_1800039b0(undefined8 * param_1, longlong param_2, int param_3)
// body_size: 1903
// --- callers ---
//   1800046d0 FUN_1800046d0
// --- callees ---
//   18000db7e atan2
//   180001650 FUN_180001650
//   EXTERNAL:00000053 GetAbsoluteTransformation
//   18000db84 cos
//   EXTERNAL:00000012 GetStationMask
//   EXTERNAL:00000013 GetFormInstance
//   EXTERNAL:00000080 GetBoundingBox
//   18000db8a sin
//   180002aa0 FUN_180002aa0
//   EXTERNAL:00000054 GetFillPaint
//   EXTERNAL:0000007b operator*
//   EXTERNAL:00000018 GetPageBox
//   EXTERNAL:00000011 GetPrintSide
//   EXTERNAL:0000007a GetRectangleCompound
// --- strings referenced ---
//   18000f398  "00013912"
//   18000f178  "0001424e"
//   18000f268  "00013c32"
//   18000f540  "00015bc6"
//   18000f170  "000141ce"
//   18000f548  "00015b4a"
//   18000f388  "000139c6"
//   18000f390  "00013960"
//   18000f570  "000159e2"
//   180010248  "0x3fe0000000000000"
//   1800102b0  "-0x8000000000000000"
// --- decompiled ---

undefined8 * FUN_1800039b0(undefined8 *param_1,longlong param_2,int param_3)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  double dVar4;
  double dVar5;
  PrintSide PVar6;
  Path *pPVar7;
  shared_ptr<ArtPaint::Paint_const_> *psVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 *puVar11;
  longlong lVar12;
  double *pdVar13;
  FormPaint *pFVar14;
  double _X;
  double dVar15;
  undefined4 uStack_4f4;
  longlong *plStack_4e0;
  longlong *plStack_4d0;
  longlong *plStack_4c0;
  double local_480;
  double dStack_478;
  double local_470;
  double dStack_468;
  undefined8 local_458;
  undefined8 local_448;
  double local_440;
  double dStack_438;
  double local_430;
  double dStack_428;
  undefined8 uStack_418;
  undefined8 uStack_408;
  double local_3f8;
  double local_3f0;
  double local_3e8;
  double local_3e0;
  double dStack_3d0;
  double local_3c0;
  double local_3b8;
  double local_3b0;
  double local_3a8;
  double local_3a0;
  double local_390;
  double local_380;
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_378 [16];
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_368 [16];
  double local_358;
  double local_350;
  double local_348;
  double local_340;
  double local_330;
  double local_320;
  double local_318 [5];
  double dStack_2f0;
  undefined8 local_2e8;
  double dStack_2e0;
  double local_2d8;
  double dStack_2d0;
  double local_2c8;
  double dStack_2c0;
  double local_2b8;
  double dStack_2b0;
  double local_2a8;
  double dStack_2a0;
  double local_298 [4];
  undefined4 local_278;
  undefined4 uStack_274;
  undefined4 uStack_270;
  uint uStack_26c;
  undefined8 local_268;
  double dStack_260;
  Transformable local_258 [64];
  Transformable local_218 [64];
  double local_1d8 [8];
  double local_198 [8];
  double local_158 [18];
  undefined1 local_c8 [176];
  
  if (param_3 == 0) {
    ArtDoc::GetAbsoluteTransformation((Transformable *)&local_3f8);
    PVar6 = DocumentStructuralDesign::Station::GetPrintSide((Station *)(param_2 + 0x370));
    if (PVar6 == 0) {
      uVar9 = DocumentStructuralDesign::Station::GetStationMask((Station *)(param_2 + 0x378));
      pdVar13 = &local_3f8;
    }
    else {
      PVar6 = DocumentStructuralDesign::Station::GetPrintSide((Station *)(param_2 + 0x370));
      if (PVar6 == 1) {
        local_440 = -1.0;
        dStack_438 = 0.0;
        local_430 = 0.0;
        dStack_428 = 1.0;
        uStack_418 = 0;
        uStack_408 = 0;
        pdVar13 = &local_440;
      }
      else {
        local_480 = 1.0;
        dStack_478 = 0.0;
        local_470 = 0.0;
        dStack_468 = -1.0;
        local_458 = 0;
        local_448 = 0;
        pdVar13 = &local_480;
      }
      local_2d8 = *pdVar13;
      dStack_2d0 = pdVar13[1];
      local_2c8 = pdVar13[2];
      dStack_2c0 = pdVar13[3];
      local_2b8 = pdVar13[4];
      dStack_2b0 = pdVar13[5];
      local_2a8 = pdVar13[6];
      dStack_2a0 = pdVar13[7];
      puVar11 = (undefined8 *)
                DocumentStructuralDesign::Station::GetStationMask((Station *)(param_2 + 0x378));
      lVar12 = YAGL::Compound::GetBoundingBox((Compound *)*puVar11);
      lVar12 = FUN_180001650((longlong)local_c8,&local_3f8,lVar12);
      uVar9 = *(undefined8 *)(lVar12 + 0x18);
      dVar4 = *(double *)(lVar12 + 0x20) + *(double *)(lVar12 + 0x40) * 0.5;
      uVar10 = *(undefined8 *)(lVar12 + 8);
      dVar5 = *(double *)(lVar12 + 0x10) + *(double *)(lVar12 + 0x30) * 0.5;
      uStack_4f4 = (undefined4)((ulonglong)uVar9 >> 0x20);
      if (plStack_4e0 != (longlong *)0x0) {
        LOCK();
        plVar2 = plStack_4e0 + 1;
        lVar12 = *plVar2;
        *(int *)plVar2 = (int)*plVar2 + -1;
        UNLOCK();
        if ((int)lVar12 == 1) {
          (**(code **)*plStack_4e0)(plStack_4e0);
          LOCK();
          piVar1 = (int *)((longlong)plStack_4e0 + 0xc);
          iVar3 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar3 == 1) {
            (**(code **)(*plStack_4e0 + 8))(plStack_4e0);
          }
        }
      }
      _X = atan2(local_3f0,local_3f8);
      uStack_26c = (uint)((ulonglong)dVar5 >> 0x20) ^ 0x80000000;
      local_298[0] = 1.0;
      local_298[1] = 0.0;
      local_298[2] = 0.0;
      local_298[3] = 1.0;
      uStack_274 = uStack_4f4;
      dStack_260 = -dVar4;
      local_278 = (int)uVar9;
      uStack_270 = SUB84(dVar5,0);
      local_268 = uVar10;
      dVar15 = cos(-_X);
      dStack_438 = sin(-_X);
      local_430 = -dStack_438;
      uStack_418 = 0;
      uStack_408 = 0;
      local_440 = dVar15;
      dStack_428 = dVar15;
      dVar15 = cos(_X);
      dStack_478 = sin(_X);
      local_470 = -dStack_478;
      local_458 = 0;
      local_448 = 0;
      local_318[0] = 1.0;
      local_318[1] = 0.0;
      local_318[2] = 0.0;
      local_318[3] = 1.0;
      local_480 = dVar15;
      dStack_468 = dVar15;
      local_318[4] = (double)uVar10;
      dStack_2f0 = dVar5;
      local_2e8 = uVar9;
      dStack_2e0 = dVar4;
      pdVar13 = FUN_180002aa0(local_1d8,local_318,&local_480);
      pdVar13 = FUN_180002aa0(local_198,pdVar13,&local_2d8);
      pdVar13 = FUN_180002aa0(local_158,pdVar13,&local_440);
      FUN_180002aa0(&local_358,pdVar13,local_298);
      local_3b8 = local_3f8 * local_358 + local_348 * local_3f0;
      local_3b0 = local_3f8 * local_350 + local_340 * local_3f0;
      local_3a8 = local_348 * local_3e0 + local_358 * local_3e8;
      local_3a0 = local_340 * local_3e0 + local_350 * local_3e8;
      local_390 = local_3c0 * local_348 + dStack_3d0 * local_358 + local_330;
      local_380 = local_3c0 * local_340 + dStack_3d0 * local_350 + local_320;
      uVar9 = DocumentStructuralDesign::Station::GetStationMask((Station *)(param_2 + 0x378));
      pdVar13 = &local_3b8;
    }
    YAGL::operator*(param_1,pdVar13,uVar9);
    return param_1;
  }
  if (param_3 == 1) {
    pPVar7 = DocumentStructuralDesign::Station::GetFormInstance((Station *)(param_2 + 0x378));
    if (pPVar7 == (Path *)0x0) {
      plStack_4c0 = (longlong *)0x0;
      pFVar14 = (FormPaint *)0x0;
    }
    else {
      psVar8 = ArtDoc::Fillable::GetFillPaint((Fillable *)pPVar7);
      pFVar14 = *(FormPaint **)psVar8;
      if (*(longlong *)(psVar8 + 8) != 0) {
        LOCK();
        piVar1 = (int *)(*(longlong *)(psVar8 + 8) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      plStack_4c0 = *(longlong **)(psVar8 + 8);
    }
    if (pFVar14 != (FormPaint *)0x0) {
      DocumentEdit::GetPageBox(pFVar14,3);
      uVar9 = YAGL::GetRectangleCompound(local_368);
      DocumentStructuralDesign::Station::GetFormInstance((Station *)(param_2 + 0x378));
      uVar10 = ArtDoc::GetAbsoluteTransformation(local_218);
      YAGL::operator*(param_1,uVar10,uVar9);
      if (plStack_4c0 == (longlong *)0x0) {
        return param_1;
      }
      LOCK();
      plVar2 = plStack_4c0 + 1;
      lVar12 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar12 != 1) {
        return param_1;
      }
      (**(code **)*plStack_4c0)(plStack_4c0);
      LOCK();
      piVar1 = (int *)((longlong)plStack_4c0 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plStack_4c0 + 8))();
        return param_1;
      }
      return param_1;
    }
    if (plStack_4c0 == (longlong *)0x0) goto LAB_180003ca0;
    LOCK();
    plVar2 = plStack_4c0 + 1;
    lVar12 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar12 != 1) goto LAB_180003ca0;
    (**(code **)*plStack_4c0)(plStack_4c0);
    LOCK();
    piVar1 = (int *)((longlong)plStack_4c0 + 0xc);
    iVar3 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_180003ca0;
    plStack_4d0 = plStack_4c0;
  }
  else {
    if (param_3 != 2) {
      *param_1 = 0;
      param_1[1] = 0;
      *param_1 = 0;
      param_1[1] = 0;
      return param_1;
    }
    pPVar7 = DocumentStructuralDesign::Station::GetFormInstance((Station *)(param_2 + 0x378));
    if (pPVar7 == (Path *)0x0) {
      plStack_4d0 = (longlong *)0x0;
      pFVar14 = (FormPaint *)0x0;
    }
    else {
      psVar8 = ArtDoc::Fillable::GetFillPaint((Fillable *)pPVar7);
      pFVar14 = *(FormPaint **)psVar8;
      if (*(longlong *)(psVar8 + 8) != 0) {
        LOCK();
        piVar1 = (int *)(*(longlong *)(psVar8 + 8) + 8);
        *piVar1 = *piVar1 + 1;
        UNLOCK();
      }
      plStack_4d0 = *(longlong **)(psVar8 + 8);
    }
    if (pFVar14 != (FormPaint *)0x0) {
      DocumentEdit::GetPageBox(pFVar14,0);
      uVar9 = YAGL::GetRectangleCompound(local_378);
      DocumentStructuralDesign::Station::GetFormInstance((Station *)(param_2 + 0x378));
      uVar10 = ArtDoc::GetAbsoluteTransformation(local_258);
      YAGL::operator*(param_1,uVar10,uVar9);
      if (plStack_4d0 == (longlong *)0x0) {
        return param_1;
      }
      LOCK();
      plVar2 = plStack_4d0 + 1;
      lVar12 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar12 != 1) {
        return param_1;
      }
      (**(code **)*plStack_4d0)(plStack_4d0);
      LOCK();
      piVar1 = (int *)((longlong)plStack_4d0 + 0xc);
      iVar3 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plStack_4d0 + 8))();
        return param_1;
      }
      return param_1;
    }
    if (plStack_4d0 == (longlong *)0x0) goto LAB_180003ca0;
    LOCK();
    plVar2 = plStack_4d0 + 1;
    lVar12 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar12 != 1) goto LAB_180003ca0;
    (**(code **)*plStack_4d0)(plStack_4d0);
    LOCK();
    piVar1 = (int *)((longlong)plStack_4d0 + 0xc);
    iVar3 = *piVar1;
    *piVar1 = *piVar1 + -1;
    UNLOCK();
    if (iVar3 != 1) goto LAB_180003ca0;
  }
  (**(code **)(*plStack_4d0 + 8))();
LAB_180003ca0:
  *param_1 = 0;
  param_1[1] = 0;
  *param_1 = 0;
  param_1[1] = 0;
  return param_1;
}


