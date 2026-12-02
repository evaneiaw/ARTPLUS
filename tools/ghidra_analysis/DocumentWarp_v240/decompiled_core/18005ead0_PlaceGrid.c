// 18005ead0  PlaceGrid
// ContentObject * PlaceGrid(Content * param_1, path * param_2, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_3, optional<YAGL::Anchor> param_4, TransformationBase<YAGL::MilliPointCoordinateSystem> * param_5)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* class ArtDoc::ContentObject * __ptr64 __cdecl DocumentWarp::PlaceGrid(class ArtDoc::Content &
   __ptr64,class boost::filesystem::path const & __ptr64,class std::basic_string<char,struct
   std::char_traits<char>,class std::allocator<char> > const & __ptr64,class std::optional<enum
   YAGL::Anchor>,class YAGL::TransformationBase<struct YAGL::MilliPointCoordinateSystem> const &
   __ptr64) */

ContentObject * __cdecl
DocumentWarp::PlaceGrid
          (Content *param_1,undefined8 param_2,
          basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *param_3,
          undefined8 param_4,double *param_5)

{
  int *piVar1;
  longlong *plVar2;
  longlong *plVar3;
  int iVar4;
  longlong *plVar5;
  double dVar6;
  double dVar7;
  undefined8 uVar8;
  longlong lVar9;
  Document *this;
  shared_ptr<DocumentWarp::Grid_const_> *psVar10;
  GridFactory *pGVar11;
  undefined8 *puVar12;
  ConstVisitor<class_DocumentWarp::GridObject> *pCVar13;
  undefined8 *puVar14;
  WarpGridFactory *pWVar15;
  GridInfoFactory *pGVar16;
  uri *puVar17;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar18;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar19;
  undefined8 uVar20;
  void *pvVar21;
  uint uVar22;
  uint uVar23;
  uint uVar24;
  uint uVar25;
  undefined8 local_res20;
  undefined1 auStack_4f8 [32];
  WarpGrid *local_4d8;
  longlong *local_4d0;
  undefined8 local_4c8;
  double dStack_4c0;
  undefined4 local_4b8;
  undefined4 local_4b4;
  undefined4 local_4b0;
  undefined8 local_4a8;
  longlong *plStack_4a0;
  double local_498;
  double dStack_490;
  double local_488;
  double dStack_480;
  double local_478;
  double dStack_470;
  basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *local_468;
  double dStack_460;
  undefined8 local_458;
  longlong *plStack_450;
  shared_ptr<DocumentWarp::Grid_const_> local_448 [8];
  longlong *local_440;
  ulonglong local_438;
  ulonglong local_430;
  Transformable *local_420;
  undefined8 local_418;
  double dStack_410;
  undefined8 local_408;
  double dStack_400;
  longlong *local_3f0;
  GridInfoFactory local_3e8 [8];
  longlong *local_3e0;
  undefined4 local_3d8;
  undefined4 uStack_3d4;
  int iStack_3ac;
  undefined *local_3a8 [2];
  basic_streambuf<char,std::char_traits<char>_> local_398 [8];
  basic_istream<char,std::char_traits<char>_> local_390 [120];
  basic_ios<char,std::char_traits<char>_> local_318 [96];
  GridFactory local_2b8 [8];
  longlong *local_2b0;
  WarpGridFactory local_2a0 [8];
  longlong *local_298;
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  local_288 [24];
  undefined8 local_270;
  undefined8 uStack_268;
  undefined8 local_260;
  undefined8 uStack_258;
  undefined4 local_250;
  undefined4 uStack_24c;
  double dStack_248;
  undefined4 local_240;
  undefined4 uStack_23c;
  double dStack_238;
  undefined8 local_230 [4];
  undefined8 local_210 [4];
  undefined8 local_1f0 [4];
  void *local_1d0 [3];
  ulonglong local_1b8;
  basic_istream<char,std::char_traits<char>_> local_1b0 [56];
  path local_178 [208];
  ulonglong local_a8;
  
                    /* 0x5ead0  152
                       ?PlaceGrid@DocumentWarp@@YAPEAVContentObject@ArtDoc@@AEAVContent@3@AEBVpath@filesystem@boost@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@V?$optional@W4Anchor@YAGL@@@9@AEBV?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z
                        */
  local_a8 = DAT_1800d04c0 ^ (ulonglong)auStack_4f8;
  local_4b0 = 0;
  local_res20 = param_4;
  local_4c8 = param_3;
  CreateGridFromFile((path *)&local_4d8);
  if (local_4d8 != (WarpGrid *)0x0) {
    this = ArtDoc::Content::GetDocument(param_1);
    psVar10 = WarpGrid::GetDestination(local_4d8);
    pGVar11 = (GridFactory *)GridFactory::GridFactory(local_2b8,psVar10);
    local_4b8 = 4;
    psVar10 = WarpGrid::GetDestination(local_4d8);
    puVar12 = FUN_18005e7f0(local_230,(undefined8 *)psVar10,&local_4b8);
    local_4b4 = 4;
    pCVar13 = ArtDoc::ConstVisitor<DocumentWarp::GridObject>::operator=
                        ((ConstVisitor<DocumentWarp::GridObject> *)local_4d8,
                         (ConstVisitor<class_DocumentWarp::GridObject> *)psVar10);
    puVar14 = FUN_18005e7f0(local_210,(undefined8 *)pCVar13,&local_4b4);
    uVar20 = *puVar14;
    uVar8 = puVar14[2];
    dStack_410 = (double)puVar14[1] - (double)puVar12[1];
    dStack_400 = (double)puVar14[3] - (double)puVar12[3];
    local_270 = _DAT_18009cc60;
    uStack_268 = _UNK_18009cc68;
    local_260 = _DAT_18009cc80;
    uStack_258 = _UNK_18009cc88;
    local_418._0_4_ = (undefined4)uVar20;
    local_418._4_4_ = (undefined4)((ulonglong)uVar20 >> 0x20);
    local_250 = (undefined4)local_418;
    uStack_24c = local_418._4_4_;
    local_408._0_4_ = (undefined4)uVar8;
    local_408._4_4_ = (undefined4)((ulonglong)uVar8 >> 0x20);
    local_240 = (undefined4)local_408;
    uStack_23c = local_408._4_4_;
    local_418 = uVar20;
    local_408 = uVar8;
    dStack_248 = dStack_410;
    dStack_238 = dStack_400;
    pGVar11 = GridFactory::Transform
                        (pGVar11,(TransformationBase<YAGL::MilliPointCoordinateSystem> *)&local_270)
    ;
    pGVar11 = GridFactory::Smooth(pGVar11);
    GridFactory::Get(pGVar11);
    if (local_2b0 != (longlong *)0x0) {
      LOCK();
      plVar5 = local_2b0 + 1;
      lVar9 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_2b0)(local_2b0);
        LOCK();
        piVar1 = (int *)((longlong)local_2b0 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_2b0 + 8))(local_2b0);
        }
      }
    }
    pWVar15 = (WarpGridFactory *)
              WarpGridFactory::WarpGridFactory
                        (local_2a0,(shared_ptr<DocumentWarp::WarpGrid_const_> *)&local_4d8);
    pWVar15 = WarpGridFactory::SetDestination(pWVar15,local_448);
    puVar12 = (undefined8 *)WarpGridFactory::Get(pWVar15);
    plVar3 = local_4d0;
    local_4d8 = (WarpGrid *)*puVar12;
    plVar5 = (longlong *)puVar12[1];
    *puVar12 = 0;
    puVar12[1] = 0;
    if (local_4d0 != (longlong *)0x0) {
      LOCK();
      plVar2 = local_4d0 + 1;
      lVar9 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        puVar12 = (undefined8 *)*local_4d0;
        local_4d0 = plVar5;
        (*(code *)*puVar12)(plVar3);
        LOCK();
        piVar1 = (int *)((longlong)plVar3 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        plVar5 = local_4d0;
        if (iVar4 == 1) {
          (**(code **)(*plVar3 + 8))(plVar3);
          plVar5 = local_4d0;
        }
      }
    }
    local_4d0 = plVar5;
    if (local_3f0 != (longlong *)0x0) {
      LOCK();
      plVar5 = local_3f0 + 1;
      lVar9 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_3f0)(local_3f0);
        LOCK();
        piVar1 = (int *)((longlong)local_3f0 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_3f0 + 8))(local_3f0);
        }
      }
    }
    if (local_298 != (longlong *)0x0) {
      LOCK();
      plVar5 = local_298 + 1;
      lVar9 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_298)(local_298);
        LOCK();
        piVar1 = (int *)((longlong)local_298 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_298 + 8))(local_298);
        }
      }
    }
    pGVar16 = (GridInfoFactory *)
              GridInfoFactory::GridInfoFactory
                        (local_3e8,(shared_ptr<DocumentWarp::WarpGrid_const_> *)&local_4d8);
    puVar17 = (uri *)ExtraBoostFilesystem::ToURI(local_178);
    pGVar16 = GridInfoFactory::SetUri(pGVar16,puVar17);
    GridInfoFactory::Get(pGVar16);
    FUN_18001e240((longlong *)local_178);
    if (local_3e0 != (longlong *)0x0) {
      LOCK();
      plVar5 = local_3e0 + 1;
      lVar9 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_3e0)(local_3e0);
        LOCK();
        piVar1 = (int *)((longlong)local_3e0 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_3e0 + 8))(local_3e0);
        }
      }
    }
    pbVar18 = ValidateImportProfile(local_4c8);
    FUN_18001cfb0(local_1d0,(undefined8 *)pbVar18);
    local_3a8[0] = &DAT_18009d690;
    std::basic_ios<char,std::char_traits<char>_>::basic_ios<char,std::char_traits<char>_>(local_318)
    ;
    local_4b0 = 1;
    std::basic_istream<char,std::char_traits<char>_>::basic_istream<char,std::char_traits<char>_>
              ((basic_istream<char,std::char_traits<char>_> *)local_3a8,local_398,false);
    *(undefined ***)((longlong)local_3a8 + (longlong)*(int *)(local_3a8[0] + 4)) =
         std::basic_istringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
    *(int *)((longlong)local_3a8 + (longlong)*(int *)(local_3a8[0] + 4) + -4) =
         *(int *)(local_3a8[0] + 4) + -0x90;
    FUN_18001d200(local_398,local_1d0,1);
    StructuralDesignImportProfile::ReadProfile(local_1b0);
    if (plStack_4a0 != (longlong *)0x0) {
      LOCK();
      *(int *)(plStack_4a0 + 1) = (int)plStack_4a0[1] + 1;
      UNLOCK();
    }
    local_458 = local_4a8;
    plStack_450 = plStack_4a0;
    pCVar13 = (ConstVisitor<class_DocumentWarp::GridObject> *)&local_458;
    FUN_18002b890(&local_438,(undefined8 *)pCVar13,
                  (basic_string_view<char,std::char_traits<char>_> *)local_1b0,param_1);
    if (local_420 != (Transformable *)0x0) {
      local_498 = *param_5;
      dStack_490 = param_5[1];
      local_488 = param_5[2];
      dStack_480 = param_5[3];
      local_478 = param_5[4];
      dStack_470 = param_5[5];
      local_468 = (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *)
                  param_5[6];
      dStack_460 = param_5[7];
      if (local_res20._4_1_ != '\0') {
        pCVar13 = ArtDoc::ConstVisitor<DocumentWarp::GridObject>::operator=
                            ((ConstVisitor<DocumentWarp::GridObject> *)local_4d8,pCVar13);
        puVar12 = FUN_18005e7f0(local_1f0,(undefined8 *)pCVar13,(undefined4 *)&local_res20);
        uVar24 = (uint)puVar12[3] ^ (uint)DAT_18009cb40;
        uVar25 = (uint)((ulonglong)puVar12[3] >> 0x20) ^ DAT_18009cb40._4_4_;
        uVar22 = (uint)puVar12[1] ^ (uint)DAT_18009cb40;
        uVar23 = (uint)((ulonglong)puVar12[1] >> 0x20) ^ DAT_18009cb40._4_4_;
        dVar6 = local_498 * 0.0;
        dVar7 = dStack_490 * 0.0;
        local_4c8 = (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *)
                    CONCAT44(uStack_3d4,local_3d8);
        dStack_470 = local_488 * (double)CONCAT44(uVar25,uVar24) +
                     (double)CONCAT44(uVar23,uVar22) * local_498 + dStack_470;
        local_478 = (double)local_4c8;
        dStack_4c0 = dStack_480 * (double)CONCAT44(uVar25,uVar24) +
                     (double)CONCAT44(uVar23,uVar22) * dStack_490;
        local_4c8 = (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *)
                    CONCAT44(uStack_3d4,local_3d8);
        dStack_460 = dStack_460 + dStack_4c0;
        local_468 = local_4c8;
        local_498 = local_498 + local_488 * 0.0;
        dStack_490 = dStack_480 * 0.0 + dStack_490;
        local_488 = dVar6 + local_488;
        dStack_480 = dVar7 + dStack_480;
      }
      ArtDoc::Transformable::SetTransformation
                (local_420,(TransformationBase<YAGL::MilliPointCoordinateSystem> *)&local_498,0);
      if (local_438 != local_430) {
        pvVar19 = ArtDoc::Document::GetSeparationInfo(this);
        uVar20 = ArtDoc::Separation::MergeSeparationInfo
                           (local_288,
                            (vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
                             *)pvVar19);
        DocumentEdit::SetSeparationInfo(this,uVar20);
      }
      FUN_180029ab0((longlong *)&local_438);
      StructuralDesignImportProfile::ImportProfile::~ImportProfile((ImportProfile *)local_1b0);
      *(undefined ***)((longlong)local_3a8 + (longlong)*(int *)(local_3a8[0] + 4)) =
           std::basic_istringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
      *(int *)((longlong)local_3a8 + (longlong)*(int *)(local_3a8[0] + 4) + -4) =
           *(int *)(local_3a8[0] + 4) + -0x90;
      FUN_18001dc70(local_398);
      std::basic_istream<char,std::char_traits<char>_>::~basic_istream<char,std::char_traits<char>_>
                (local_390);
      std::basic_ios<char,std::char_traits<char>_>::~basic_ios<char,std::char_traits<char>_>
                (local_318);
      if (0xf < local_1b8) {
        pvVar21 = local_1d0[0];
        if ((0xfff < local_1b8 + 1) &&
           (pvVar21 = *(void **)((longlong)local_1d0[0] + -8),
           0x1f < (ulonglong)((longlong)local_1d0[0] + (-8 - (longlong)pvVar21)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar21);
      }
      if (plStack_4a0 != (longlong *)0x0) {
        LOCK();
        plVar5 = plStack_4a0 + 1;
        lVar9 = *plVar5;
        *(int *)plVar5 = (int)*plVar5 + -1;
        UNLOCK();
        if ((int)lVar9 == 1) {
          (**(code **)*plStack_4a0)(plStack_4a0);
          LOCK();
          piVar1 = (int *)((longlong)plStack_4a0 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*plStack_4a0 + 8))(plStack_4a0);
          }
        }
      }
      if (local_440 != (longlong *)0x0) {
        LOCK();
        plVar5 = local_440 + 1;
        lVar9 = *plVar5;
        *(int *)plVar5 = (int)*plVar5 + -1;
        UNLOCK();
        if ((int)lVar9 == 1) {
          (**(code **)*local_440)(local_440);
          LOCK();
          piVar1 = (int *)((longlong)local_440 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*local_440 + 8))(local_440);
          }
        }
      }
      plVar5 = local_4d0;
      if (local_4d0 != (longlong *)0x0) {
        LOCK();
        plVar3 = local_4d0 + 1;
        lVar9 = *plVar3;
        *(int *)plVar3 = (int)*plVar3 + -1;
        UNLOCK();
        if ((int)lVar9 == 1) {
          (**(code **)*local_4d0)(local_4d0);
          LOCK();
          piVar1 = (int *)((longlong)plVar5 + 0xc);
          iVar4 = *piVar1;
          *piVar1 = *piVar1 + -1;
          UNLOCK();
          if (iVar4 == 1) {
            (**(code **)(*plVar5 + 8))(plVar5);
          }
        }
      }
      return (ContentObject *)local_420;
    }
    FUN_180029ab0((longlong *)&local_438);
    StructuralDesignImportProfile::ImportProfile::~ImportProfile((ImportProfile *)local_1b0);
    *(undefined ***)((longlong)local_3a8 + (longlong)*(int *)(local_3a8[0] + 4)) =
         std::basic_istringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
    *(int *)((longlong)local_3a8 + (longlong)*(int *)(local_3a8[0] + 4) + -4) =
         *(int *)(local_3a8[0] + 4) + -0x90;
    FUN_18001dc70(local_398);
    std::basic_istream<char,std::char_traits<char>_>::~basic_istream<char,std::char_traits<char>_>
              (local_390);
    std::basic_ios<char,std::char_traits<char>_>::~basic_ios<char,std::char_traits<char>_>
              (local_318);
    if (0xf < local_1b8) {
      pvVar21 = local_1d0[0];
      if ((0xfff < local_1b8 + 1) &&
         (pvVar21 = *(void **)((longlong)local_1d0[0] + -8),
         0x1f < (ulonglong)((longlong)local_1d0[0] + (-8 - (longlong)pvVar21)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar21);
    }
    if (plStack_4a0 != (longlong *)0x0) {
      LOCK();
      plVar5 = plStack_4a0 + 1;
      lVar9 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*plStack_4a0)(plStack_4a0);
        LOCK();
        piVar1 = (int *)((longlong)plStack_4a0 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*plStack_4a0 + 8))(plStack_4a0);
        }
      }
    }
    if (local_440 != (longlong *)0x0) {
      LOCK();
      plVar5 = local_440 + 1;
      lVar9 = *plVar5;
      *(int *)plVar5 = (int)*plVar5 + -1;
      UNLOCK();
      if ((int)lVar9 == 1) {
        (**(code **)*local_440)(local_440);
        LOCK();
        piVar1 = (int *)((longlong)local_440 + 0xc);
        iVar4 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar4 == 1) {
          (**(code **)(*local_440 + 8))(local_440);
        }
      }
    }
  }
  plVar5 = local_4d0;
  if (local_4d0 != (longlong *)0x0) {
    LOCK();
    plVar3 = local_4d0 + 1;
    lVar9 = *plVar3;
    *(int *)plVar3 = (int)*plVar3 + -1;
    UNLOCK();
    if ((int)lVar9 == 1) {
      (**(code **)*local_4d0)(local_4d0);
      LOCK();
      piVar1 = (int *)((longlong)plVar5 + 0xc);
      iVar4 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar4 == 1) {
        (**(code **)(*plVar5 + 8))(plVar5);
      }
    }
  }
  return (ContentObject *)0x0;
}

