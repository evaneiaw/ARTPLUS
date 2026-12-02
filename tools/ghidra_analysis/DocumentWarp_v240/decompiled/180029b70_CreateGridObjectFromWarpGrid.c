// 180029b70  CreateGridObjectFromWarpGrid
// ContentObject * CreateGridObjectFromWarpGrid(Content * param_1, shared_ptr<DocumentWarp::WarpGrid_const_> * param_2, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_3, optional<YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem>_> param_4)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* class ArtDoc::ContentObject * __ptr64 __cdecl DocumentWarp::CreateGridObjectFromWarpGrid(class
   ArtDoc::Content & __ptr64,class std::shared_ptr<class DocumentWarp::WarpGrid const > const &
   __ptr64,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   const & __ptr64,class std::optional<class YAGL::TransformationBase<struct
   YAGL::MilliPointCoordinateSystem> >) */

ContentObject * __cdecl
DocumentWarp::CreateGridObjectFromWarpGrid
          (Content *param_1,shared_ptr<DocumentWarp::WarpGrid_const_> *param_2,
          basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *param_3,
          undefined8 *param_4)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  double dVar4;
  double dVar5;
  double dVar6;
  GridInfoFactory *this;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar7;
  ConstVisitor<class_DocumentWarp::GridObject> *pCVar8;
  undefined8 *puVar9;
  longlong lVar10;
  Document *this_00;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar11;
  undefined8 uVar12;
  void *_Memory;
  Content *pCVar13;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar14;
  undefined1 auStack_418 [32];
  undefined4 local_3f8;
  undefined8 local_3e8;
  longlong *plStack_3e0;
  undefined8 local_3d8;
  longlong *plStack_3d0;
  ulonglong local_3c8;
  ulonglong local_3c0;
  Transformable *local_3b0;
  GridInfoFactory local_3a8 [8];
  longlong *local_3a0;
  longlong *local_390;
  undefined4 local_388;
  undefined4 uStack_384;
  double dStack_380;
  undefined4 local_378;
  undefined4 uStack_374;
  double dStack_370;
  undefined4 local_368;
  undefined4 uStack_364;
  double dStack_360;
  undefined4 local_358;
  undefined4 uStack_354;
  double dStack_350;
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  local_348 [24];
  undefined8 local_330;
  undefined8 uStack_328;
  undefined8 local_320;
  undefined8 uStack_318;
  undefined8 local_310;
  undefined8 uStack_308;
  undefined8 local_300;
  undefined8 uStack_2f8;
  undefined8 local_2f0;
  undefined8 uStack_2e8;
  undefined8 local_2e0;
  undefined8 uStack_2d8;
  undefined4 local_2d0;
  undefined4 uStack_2cc;
  double dStack_2c8;
  undefined4 local_2c0;
  undefined4 uStack_2bc;
  double dStack_2b8;
  int iStack_2ac;
  undefined *local_2a8 [2];
  basic_streambuf<char,std::char_traits<char>_> local_298 [8];
  basic_istream<char,std::char_traits<char>_> local_290 [120];
  basic_ios<char,std::char_traits<char>_> local_218 [96];
  undefined8 local_1b8;
  double dStack_1b0;
  undefined8 local_1a8;
  double dStack_1a0;
  undefined4 local_198;
  undefined4 uStack_194;
  double dStack_190;
  undefined4 local_188;
  undefined4 uStack_184;
  double dStack_180;
  Content local_178 [8];
  undefined4 local_170;
  undefined4 uStack_16c;
  double dStack_168;
  undefined4 local_160;
  undefined4 uStack_15c;
  double dStack_158;
  double local_148;
  double local_138;
  void *local_d8 [3];
  ulonglong local_c0;
  basic_istream<char,std::char_traits<char>_> local_b8 [56];
  ulonglong local_80;
  
                    /* 0x29b70  100
                       ?CreateGridObjectFromWarpGrid@DocumentWarp@@YAPEAVContentObject@ArtDoc@@AEAVContent@3@AEBV?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@6@V?$optional@V?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@6@@Z
                        */
  local_80 = DAT_1800d04c0 ^ (ulonglong)auStack_418;
  local_3f8 = 0;
  this = (GridInfoFactory *)GridInfoFactory::GridInfoFactory(local_3a8,param_2);
  GridInfoFactory::Get(this);
  if (local_3a0 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_3a0 + 1;
    lVar10 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar10 == 1) {
      (**(code **)*local_3a0)(local_3a0);
      LOCK();
      piVar2 = (int *)((longlong)local_3a0 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_3a0 + 8))(local_3a0);
      }
    }
  }
  pbVar7 = ValidateImportProfile(param_3);
  FUN_18001cfb0(local_d8,(undefined8 *)pbVar7);
  local_2a8[0] = &DAT_18009d690;
  std::basic_ios<char,std::char_traits<char>_>::basic_ios<char,std::char_traits<char>_>(local_218);
  local_3f8 = 1;
  std::basic_istream<char,std::char_traits<char>_>::basic_istream<char,std::char_traits<char>_>
            ((basic_istream<char,std::char_traits<char>_> *)local_2a8,local_298,false);
  *(undefined ***)((longlong)local_2a8 + (longlong)*(int *)(local_2a8[0] + 4)) =
       std::basic_istringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(int *)((longlong)local_2a8 + (longlong)*(int *)(local_2a8[0] + 4) + -4) =
       *(int *)(local_2a8[0] + 4) + -0x90;
  FUN_18001d200(local_298,local_d8,1);
  StructuralDesignImportProfile::ReadProfile(local_b8);
  if (plStack_3d0 != (longlong *)0x0) {
    LOCK();
    *(int *)(plStack_3d0 + 1) = (int)plStack_3d0[1] + 1;
    UNLOCK();
  }
  local_3e8 = local_3d8;
  plStack_3e0 = plStack_3d0;
  FUN_18002b890(&local_3c8,&local_3e8,(basic_string_view<char,std::char_traits<char>_> *)local_b8,
                param_1);
  if (*(char *)(param_4 + 8) == '\0') {
    pCVar13 = param_1;
    FUN_180029fd0(local_178,param_1,3);
    pCVar8 = ArtDoc::ConstVisitor<DocumentWarp::GridObject>::operator=
                       (*(ConstVisitor<DocumentWarp::GridObject> **)param_2,
                        (ConstVisitor<class_DocumentWarp::GridObject> *)pCVar13);
    puVar9 = (undefined8 *)Grid::GetBoundaryCompound(*(Grid **)pCVar8);
    lVar10 = YAGL::Compound::GetBoundingBox((Compound *)*puVar9);
    dVar6 = DAT_18009cc18;
    local_1b8 = *(undefined8 *)(lVar10 + 0x18);
    dStack_1b0 = *(double *)(lVar10 + 0x20);
    dVar4 = *(double *)(lVar10 + 0x40) * DAT_18009cc18 + dStack_1b0;
    local_1a8 = *(undefined8 *)(lVar10 + 8);
    dStack_1a0 = *(double *)(lVar10 + 0x10);
    dVar5 = *(double *)(lVar10 + 0x30) * DAT_18009cc18 + dStack_1a0;
    if (local_390 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_390 + 1;
      lVar10 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar10 == 1) {
        (**(code **)*local_390)(local_390);
        LOCK();
        piVar2 = (int *)((longlong)local_390 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_390 + 8))(local_390);
        }
      }
    }
    dStack_370 = local_138 * dVar6 + dStack_158;
    dStack_380 = dStack_168 + local_148 * dVar6;
    local_388 = local_170;
    uStack_384 = uStack_16c;
    local_198 = local_170;
    uStack_194 = uStack_16c;
    local_378 = local_160;
    uStack_374 = uStack_15c;
    local_188 = local_160;
    uStack_184 = uStack_15c;
    dStack_360 = dStack_380 - dVar5;
    dStack_350 = dStack_370 - dVar4;
    local_2f0 = _DAT_18009cc60;
    uStack_2e8 = _UNK_18009cc68;
    local_2e0 = _DAT_18009cc80;
    uStack_2d8 = _UNK_18009cc88;
    local_368 = local_170;
    uStack_364 = uStack_16c;
    local_2d0 = local_170;
    uStack_2cc = uStack_16c;
    local_358 = local_160;
    uStack_354 = uStack_15c;
    local_2c0 = local_160;
    uStack_2bc = uStack_15c;
    pTVar14 = (TransformationBase<YAGL::MilliPointCoordinateSystem> *)&local_2f0;
    dStack_2c8 = dStack_360;
    dStack_2b8 = dStack_350;
    dStack_190 = dStack_380;
    dStack_180 = dStack_370;
  }
  else {
    local_330 = *param_4;
    uStack_328 = param_4[1];
    local_320 = param_4[2];
    uStack_318 = param_4[3];
    local_310 = param_4[4];
    uStack_308 = param_4[5];
    local_300 = param_4[6];
    uStack_2f8 = param_4[7];
    pTVar14 = (TransformationBase<YAGL::MilliPointCoordinateSystem> *)&local_330;
  }
  ArtDoc::Transformable::SetTransformation(local_3b0,pTVar14,0);
  if (local_3c8 != local_3c0) {
    this_00 = ArtDoc::Content::GetDocument(param_1);
    pvVar11 = ArtDoc::Document::GetSeparationInfo(this_00);
    uVar12 = ArtDoc::Separation::MergeSeparationInfo
                       (local_348,
                        (vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
                         *)pvVar11);
    DocumentEdit::SetSeparationInfo(this_00,uVar12);
  }
  FUN_180029ab0((longlong *)&local_3c8);
  StructuralDesignImportProfile::ImportProfile::~ImportProfile((ImportProfile *)local_b8);
  *(undefined ***)((longlong)local_2a8 + (longlong)*(int *)(local_2a8[0] + 4)) =
       std::basic_istringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(int *)((longlong)local_2a8 + (longlong)*(int *)(local_2a8[0] + 4) + -4) =
       *(int *)(local_2a8[0] + 4) + -0x90;
  FUN_18001dc70(local_298);
  std::basic_istream<char,std::char_traits<char>_>::~basic_istream<char,std::char_traits<char>_>
            (local_290);
  std::basic_ios<char,std::char_traits<char>_>::~basic_ios<char,std::char_traits<char>_>(local_218);
  if (0xf < local_c0) {
    _Memory = local_d8[0];
    if ((0xfff < local_c0 + 1) &&
       (_Memory = *(void **)((longlong)local_d8[0] + -8),
       0x1f < (ulonglong)((longlong)local_d8[0] + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  if (plStack_3d0 != (longlong *)0x0) {
    LOCK();
    plVar1 = plStack_3d0 + 1;
    lVar10 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar10 == 1) {
      (**(code **)*plStack_3d0)(plStack_3d0);
      LOCK();
      piVar2 = (int *)((longlong)plStack_3d0 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plStack_3d0 + 8))(plStack_3d0);
      }
    }
  }
  return (ContentObject *)local_3b0;
}

