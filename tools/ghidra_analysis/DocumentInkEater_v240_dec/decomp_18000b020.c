// address: 18000b020
// name: FUN_18000b020
// namespace: Global
// signature: undefined8 * __fastcall FUN_18000b020(undefined8 * param_1, longlong * param_2, undefined8 param_3)
// body_size: 2027
// --- callers ---
//   18000aca0 FUN_18000aca0
// --- callees ---
//   180005fa0 FUN_180005fa0
//   EXTERNAL:0000003c MidpointToExponent
//   180008d90 FUN_180008d90
//   180002240 FUN_180002240
//   1800092c0 FUN_1800092c0
//   EXTERNAL:0000003f ~Factory
//   EXTERNAL:00000036 SetEncode
//   EXTERNAL:00000035 Get
//   EXTERNAL:00000037 ~Factory
//   EXTERNAL:000000a8 _invalid_parameter_noinfo_noreturn
//   EXTERNAL:0000003d Get
//   18000cbc4 free
//   180009160 FUN_180009160
//   18000d050 __security_check_cookie
//   180004b30 FUN_180004b30
//   EXTERNAL:00000025 SetDomain
//   EXTERNAL:0000004b GetComponents
//   EXTERNAL:00000038 Factory
//   180009330 FUN_180009330
//   EXTERNAL:00000044 Factory
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   18000f130  "00014f68"
//   180010248  "0x3fe0000000000000"
//   18000f0b8  "00015458"
//   18000f0f8  "000152dc"
//   18000f000  "00015392"
//   18000f0c0  "000153ea"
//   18000f0d0  "0001535e"
//   18000f5f0  "000161c6"
//   180010250  "0x3ff0000000000000"
//   18000f098  "000155f0"
//   18000f088  "000156ee"
//   18000f080  "00015774"
//   18000f090  "000156bc"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 * FUN_18000b020(undefined8 *param_1,longlong *param_2,undefined8 param_3)

{
  longlong *plVar1;
  int *piVar2;
  longlong *plVar3;
  int iVar4;
  double dVar5;
  longlong lVar6;
  Factory *pFVar7;
  undefined8 *puVar8;
  Factory *pFVar9;
  void *pvVar10;
  double *pdVar11;
  ulonglong uVar12;
  longlong lVar13;
  ulonglong uVar14;
  undefined1 auStack_3b8 [32];
  longlong local_398;
  double *pdStack_390;
  double *local_388;
  longlong *local_380 [2];
  longlong local_370;
  undefined8 *puStack_368;
  undefined8 *local_360;
  longlong local_358;
  undefined8 *puStack_350;
  undefined8 *local_348;
  void *local_340;
  undefined8 uStack_338;
  longlong local_330;
  void *local_328;
  undefined8 uStack_320;
  longlong local_318;
  undefined8 local_310;
  longlong *plStack_308;
  undefined8 *local_300;
  void *local_2f8;
  undefined8 local_2f0;
  longlong local_2e8;
  void *local_2e0;
  undefined8 local_2d8;
  longlong local_2d0;
  ulonglong local_2c0;
  ulonglong local_2b8;
  ulonglong local_2b0;
  undefined8 local_2a8;
  undefined8 local_2a0;
  undefined8 local_298;
  undefined8 local_290;
  undefined8 local_288;
  undefined8 local_280;
  void *local_278;
  undefined8 local_270;
  longlong local_268;
  void *local_260;
  undefined8 local_258;
  longlong local_250;
  longlong local_248;
  double *local_240;
  double *local_238;
  longlong local_230;
  undefined8 *local_228;
  undefined8 *local_220;
  longlong local_218;
  undefined8 *local_210;
  undefined8 *local_208;
  longlong *local_1f8;
  undefined8 local_1f0;
  undefined8 uStack_1e8;
  longlong *local_1d8;
  longlong *local_1c8;
  Factory local_1c0 [104];
  Factory local_158 [104];
  Factory local_f0 [120];
  undefined8 local_78;
  undefined8 uStack_70;
  ulonglong local_68;
  
  local_68 = DAT_1800170c0 ^ (ulonglong)auStack_3b8;
  lVar13 = 0;
  uVar12 = (param_2[1] - *param_2) / 0xc0;
  uVar14 = uVar12 - 1;
  if (uVar14 == 0) {
    *param_1 = 0;
    param_1[1] = 0;
    *param_1 = 0;
    param_1[1] = 0;
  }
  else {
    local_380[0] = param_2;
    local_300 = param_1;
    local_78 = param_3;
    if (uVar14 == 1) {
      ArtColor::GetComponents
                ((ColorList<ArtColor::ColorPolicy> *)&local_2f8,
                 (ColorList<ArtColor::SeparationMappingPolicy> *)*param_2);
      ArtColor::GetComponents
                ((ColorList<ArtColor::ColorPolicy> *)&local_340,
                 (ColorList<ArtColor::SeparationMappingPolicy> *)(*param_2 + 0xc0));
      dVar5 = ArtPaint::MidpointToExponent(0.5);
      local_280 = local_2e8;
      local_288 = local_2f0;
      local_290 = local_2f8;
      local_298 = local_330;
      local_2a0 = uStack_338;
      local_2a8 = local_340;
      local_330 = 0;
      uStack_338 = 0;
      local_340 = (void *)0x0;
      local_2e8 = 0;
      local_2f0 = 0;
      local_2f8 = (void *)0x0;
      pFVar7 = (Factory *)
               ArtPaint::ExponentialFunction::Factory::Factory
                         (local_1c0,&local_290,&local_2a8,SUB84(dVar5,0));
      local_78 = 0;
      uStack_70 = 0x3ff0000000000000;
      pFVar7 = ArtPaint::ExponentialFunction::Factory::SetDomain
                         (pFVar7,(array<double,2> *)&local_78);
      puVar8 = (undefined8 *)ArtPaint::ExponentialFunction::Factory::Get(pFVar7);
      *param_1 = 0;
      param_1[1] = 0;
      *param_1 = *puVar8;
      param_1[1] = puVar8[1];
      *puVar8 = 0;
      puVar8[1] = 0;
      if (local_1f8 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_1f8 + 1;
        lVar13 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*local_1f8)(local_1f8);
          LOCK();
          piVar2 = (int *)((longlong)local_1f8 + 0xc);
          iVar4 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*local_1f8 + 8))(local_1f8);
          }
        }
      }
      ArtPaint::ExponentialFunction::Factory::~Factory(local_1c0);
      if (local_340 != (void *)0x0) {
        pvVar10 = local_340;
        if ((0xfff < (ulonglong)((local_330 - (longlong)local_340 >> 2) * 4)) &&
           (pvVar10 = *(void **)((longlong)local_340 + -8),
           0x1f < (ulonglong)((longlong)local_340 + (-8 - (longlong)pvVar10)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar10);
        local_340 = (void *)0x0;
        uStack_338 = 0;
        local_330 = 0;
      }
      if (local_2f8 != (void *)0x0) {
        pvVar10 = local_2f8;
        if ((0xfff < (local_2e8 - (longlong)local_2f8 & 0xfffffffffffffffcU)) &&
           (pvVar10 = *(void **)((longlong)local_2f8 + -8),
           0x1f < (ulonglong)((longlong)local_2f8 + (-8 - (longlong)pvVar10)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar10);
      }
    }
    else {
      local_370 = 0;
      puStack_368 = (undefined8 *)0x0;
      local_360 = (undefined8 *)0x0;
      local_2c0 = uVar14;
      if (0xfffffffffffffff < uVar14) {
                    /* WARNING: Subroutine does not return */
        FUN_180004b30();
      }
      FUN_180009330(&local_370,&local_2c0);
      local_398 = 0;
      pdStack_390 = (double *)0x0;
      local_388 = (double *)0x0;
      local_2b8 = uVar12;
      if (uVar12 != 0) {
        if (0x1fffffffffffffff < uVar12) {
                    /* WARNING: Subroutine does not return */
          FUN_180004b30();
        }
        FUN_1800092c0(&local_398,&local_2b8);
      }
      local_358 = 0;
      puStack_350 = (undefined8 *)0x0;
      local_348 = (undefined8 *)0x0;
      local_2b0 = uVar14;
      FUN_180005fa0(&local_358,&local_2b0);
      uVar12 = 0;
      pdVar11 = pdStack_390;
      if (uVar14 != 0) {
        while( true ) {
          local_300 = (undefined8 *)((double)uVar12 / (double)uVar14);
          if (pdVar11 == local_388) {
            FUN_180008d90(&local_398,pdVar11,(__uint64 *)&local_300);
          }
          else {
            *pdVar11 = (double)local_300;
            pdStack_390 = pdVar11 + 1;
          }
          pdVar11 = pdStack_390;
          ArtColor::GetComponents
                    ((ColorList<ArtColor::ColorPolicy> *)&local_2e0,
                     (ColorList<ArtColor::SeparationMappingPolicy> *)(*param_2 + lVar13));
          ArtColor::GetComponents
                    ((ColorList<ArtColor::ColorPolicy> *)&local_328,
                     (ColorList<ArtColor::SeparationMappingPolicy> *)(*param_2 + 0xc0 + lVar13));
          local_1f0 = 0;
          uStack_1e8 = 0x3ff0000000000000;
          if (puStack_350 == local_348) {
            FUN_180009160(&local_358,puStack_350,&local_1f0);
          }
          else {
            *puStack_350 = 0;
            puStack_350[1] = 0x3ff0000000000000;
            puStack_350 = puStack_350 + 2;
          }
          dVar5 = ArtPaint::MidpointToExponent(0.5);
          local_250 = local_2d0;
          local_258 = local_2d8;
          local_260 = local_2e0;
          local_268 = local_318;
          local_270 = uStack_320;
          local_278 = local_328;
          local_318 = 0;
          uStack_320 = 0;
          local_328 = (void *)0x0;
          local_2d0 = 0;
          local_2d8 = 0;
          local_2e0 = (void *)0x0;
          pFVar7 = (Factory *)
                   ArtPaint::ExponentialFunction::Factory::Factory
                             (local_158,&local_260,&local_278,SUB84(dVar5,0));
          puVar8 = (undefined8 *)ArtPaint::ExponentialFunction::Factory::Get(pFVar7);
          local_310 = *puVar8;
          plStack_308 = (longlong *)puVar8[1];
          *puVar8 = 0;
          puVar8[1] = 0;
          if (puStack_368 == local_360) {
            FUN_180002240(&local_370,(longlong)puStack_368,&local_310);
          }
          else {
            *puStack_368 = local_310;
            puStack_368[1] = plStack_308;
            local_310 = 0;
            plStack_308 = (longlong *)0x0;
            puStack_368 = puStack_368 + 2;
          }
          plVar1 = plStack_308;
          if (plStack_308 != (longlong *)0x0) {
            LOCK();
            plVar3 = plStack_308 + 1;
            lVar6 = *plVar3;
            *(int *)plVar3 = (int)*plVar3 + -1;
            UNLOCK();
            if ((int)lVar6 == 1) {
              (**(code **)*plStack_308)(plStack_308);
              LOCK();
              piVar2 = (int *)((longlong)plVar1 + 0xc);
              iVar4 = *piVar2;
              *piVar2 = *piVar2 + -1;
              UNLOCK();
              if (iVar4 == 1) {
                (**(code **)(*plStack_308 + 8))();
              }
            }
            pdVar11 = pdStack_390;
          }
          plVar1 = local_1d8;
          if (local_1d8 != (longlong *)0x0) {
            LOCK();
            plVar3 = local_1d8 + 1;
            lVar6 = *plVar3;
            *(int *)plVar3 = (int)*plVar3 + -1;
            UNLOCK();
            if ((int)lVar6 == 1) {
              (**(code **)*local_1d8)(local_1d8);
              LOCK();
              piVar2 = (int *)((longlong)plVar1 + 0xc);
              iVar4 = *piVar2;
              *piVar2 = *piVar2 + -1;
              UNLOCK();
              if (iVar4 == 1) {
                (**(code **)(*plVar1 + 8))(plVar1);
              }
            }
            pdVar11 = pdStack_390;
          }
          ArtPaint::ExponentialFunction::Factory::~Factory(local_158);
          if (local_328 != (void *)0x0) {
            pvVar10 = local_328;
            if ((0xfff < (ulonglong)((local_318 - (longlong)local_328 >> 2) * 4)) &&
               (pvVar10 = *(void **)((longlong)local_328 + -8),
               0x1f < (ulonglong)((longlong)local_328 + (-8 - (longlong)pvVar10)))) {
                    /* WARNING: Subroutine does not return */
              _invalid_parameter_noinfo_noreturn();
            }
            free(pvVar10);
            local_328 = (void *)0x0;
            uStack_320 = 0;
            local_318 = 0;
          }
          if (local_2e0 != (void *)0x0) {
            pvVar10 = local_2e0;
            if ((0xfff < (ulonglong)((local_2d0 - (longlong)local_2e0 >> 2) * 4)) &&
               (pvVar10 = *(void **)((longlong)local_2e0 + -8),
               0x1f < (ulonglong)((longlong)local_2e0 + (-8 - (longlong)pvVar10)))) {
                    /* WARNING: Subroutine does not return */
              _invalid_parameter_noinfo_noreturn();
            }
            free(pvVar10);
          }
          uVar12 = uVar12 + 1;
          lVar13 = lVar13 + 0xc0;
          if (uVar14 <= uVar12) break;
          param_2 = local_380[0];
        }
      }
      local_380[0] = (longlong *)0x3ff0000000000000;
      if (pdVar11 == local_388) {
        FUN_180008d90(&local_398,pdVar11,(__uint64 *)local_380);
        local_240 = pdStack_390;
      }
      else {
        *pdVar11 = 1.0;
        local_240 = pdVar11 + 1;
      }
      local_220 = local_360;
      local_228 = puStack_368;
      local_230 = local_370;
      local_238 = local_388;
      local_248 = local_398;
      local_388 = (double *)0x0;
      pdStack_390 = (double *)0x0;
      local_398 = 0;
      local_360 = (undefined8 *)0x0;
      puStack_368 = (undefined8 *)0x0;
      local_370 = 0;
      pFVar9 = (Factory *)
               ArtPaint::StitchingFunction::Factory::Factory(local_f0,&local_230,&local_248);
      local_208 = local_348;
      local_210 = puStack_350;
      local_218 = local_358;
      local_348 = (undefined8 *)0x0;
      puStack_350 = (undefined8 *)0x0;
      local_358 = 0;
      pFVar9 = ArtPaint::StitchingFunction::Factory::SetEncode(pFVar9,&local_218);
      puVar8 = (undefined8 *)ArtPaint::StitchingFunction::Factory::Get(pFVar9);
      *param_1 = 0;
      param_1[1] = 0;
      *param_1 = *puVar8;
      param_1[1] = puVar8[1];
      *puVar8 = 0;
      puVar8[1] = 0;
      if (local_1c8 != (longlong *)0x0) {
        LOCK();
        plVar1 = local_1c8 + 1;
        lVar13 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar13 == 1) {
          (**(code **)*local_1c8)(local_1c8);
          LOCK();
          piVar2 = (int *)((longlong)local_1c8 + 0xc);
          iVar4 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*local_1c8 + 8))(local_1c8);
          }
        }
      }
      ArtPaint::StitchingFunction::Factory::~Factory(local_f0);
    }
  }
  return param_1;
}


