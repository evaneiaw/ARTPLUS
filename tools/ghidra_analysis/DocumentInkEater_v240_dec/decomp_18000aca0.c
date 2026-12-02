// address: 18000aca0
// name: FUN_18000aca0
// namespace: Global
// signature: undefined8 __fastcall FUN_18000aca0(undefined8 param_1, longlong * param_2)
// body_size: 444
// --- callers ---
//   18000bca0 GetInkEaterPaint
// --- callees ---
//   EXTERNAL:00000046 SetFunction
//   18000c8d0 FUN_18000c8d0
//   EXTERNAL:00000049 ~Factory
//   180006970 FUN_180006970
//   1800098f0 FUN_1800098f0
//   18000d050 __security_check_cookie
//   EXTERNAL:00000047 SetPoints
//   EXTERNAL:00000048 SetExtends
//   18000b820 FUN_18000b820
//   EXTERNAL:0000004a Factory
//   EXTERNAL:00000045 Get
//   18000b020 FUN_18000b020
//   18000d09c `eh_vector_destructor_iterator'
// --- strings referenced ---
//   1800170c0  "0x2b992ddfa232"
//   18000f128  "00015038"
//   18000f118  "0001511c"
//   180010250  "0x3ff0000000000000"
//   18000f110  "00015174"
//   18000f108  "00015200"
//   18000f100  "00015272"
//   18000f120  "000150ea"
// --- decompiled ---

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

undefined8 FUN_18000aca0(undefined8 param_1,longlong *param_2)

{
  longlong *plVar1;
  int *piVar2;
  longlong *plVar3;
  int iVar4;
  longlong lVar5;
  Factory *pFVar6;
  shared_ptr<ArtPaint::Function_const_> *psVar7;
  undefined1 auStack_438 [32];
  undefined2 local_418 [4];
  undefined8 local_410;
  longlong *local_408;
  undefined8 local_400;
  longlong *plStack_3f8;
  undefined1 local_3e8 [8];
  longlong local_3e0 [3];
  undefined1 local_3c8 [160];
  undefined1 local_328 [192];
  array<YAGL::PointBase<YAGL::MilliPointCoordinateSystem>,2> local_268 [8];
  undefined8 local_260;
  undefined8 local_250;
  undefined8 local_240;
  undefined8 local_230;
  Factory local_228 [512];
  ulonglong local_28;
  
  local_28 = DAT_1800170c0 ^ (ulonglong)auStack_438;
  local_410 = param_1;
  FUN_18000b820((longlong)local_3e8,param_2);
  local_400 = 0;
  plStack_3f8 = (longlong *)0x0;
  lVar5 = FUN_1800098f0((longlong)local_328,(longlong)local_3e8);
  pFVar6 = (Factory *)ArtPaint::AxialShadingPaint::Factory::Factory(local_228,lVar5,0,&local_400);
  local_418[0] = 0x101;
  pFVar6 = ArtPaint::AxialShadingPaint::Factory::SetExtends(pFVar6,(array<bool,2> *)local_418);
  local_260 = 0;
  local_250 = 0;
  local_240 = 0x3ff0000000000000;
  local_230 = 0;
  pFVar6 = ArtPaint::AxialShadingPaint::Factory::SetPoints(pFVar6,local_268);
  psVar7 = (shared_ptr<ArtPaint::Function_const_> *)FUN_18000b020(&local_410,param_2,local_3e8);
  pFVar6 = ArtPaint::AxialShadingPaint::Factory::SetFunction(pFVar6,psVar7);
  ArtPaint::AxialShadingPaint::Factory::Get(pFVar6);
  if (local_408 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_408 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_408)(local_408);
      LOCK();
      piVar2 = (int *)((longlong)local_408 + 0xc);
      iVar4 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*local_408 + 8))(local_408);
      }
    }
  }
  _eh_vector_destructor_iterator_(local_268,0x20,2,_guard_check_icall);
  ArtPaint::AxialShadingPaint::Factory::~Factory(local_228);
  plVar1 = plStack_3f8;
  if (plStack_3f8 != (longlong *)0x0) {
    LOCK();
    plVar3 = plStack_3f8 + 1;
    lVar5 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plStack_3f8)(plStack_3f8);
      LOCK();
      piVar2 = (int *)((longlong)plVar1 + 0xc);
      iVar4 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plVar1 + 8))(plVar1);
      }
    }
  }
  FUN_180006970((longlong)local_3c8);
  FUN_18000c8d0(local_3e0);
  return param_1;
}


