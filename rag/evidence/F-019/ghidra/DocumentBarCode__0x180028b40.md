---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180028b40
funcao: DocumentBarCode::ConvertToBarCode
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: media
xrefs: [0x180027300, 0x1800293f0, 0x18002ab70, 0x180006b80, 0x180065a40, 0x180065574, 0x180006a10, 0x1800288a0, 0x180029bb0, 0x18000e340, 0x180007170, 0x180027d80, 0x180008be0, 0x180028160, 0x1800655b0, 0x1800665a4, 0x18000e330, 0x18001f120, 0x180020d10, 0x18002a640]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::ConvertToBarCode

**Endereço:** `0x180028b40`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `ConvertedBarCode * __cdecl ConvertToBarCode(Document * param_1, vector<ArtDoc::Path*___ptr64,std::allocator<ArtDoc::Path*___ptr64>_> * param_2, vector<ArtDoc::Text*___ptr64,std::allocator<ArtDoc::Text*___ptr64>_> * param_3, vector<ArtDoc::Image*___ptr64,std::allocator<ArtDoc::Image*___ptr64>_> * param_4, vector<ArtDoc::ImageMask*___ptr64,std::allocator<ArtDoc::ImageMask*___ptr64>_> * param_5, vector<ArtDoc::ContentObject*___ptr64,std::allocator<ArtDoc::ContentObject*___ptr64>_> * param_6, shared_ptr<ArtPaint::FlatPaint_const_> param_7, shared_ptr<ArtDoc::HalftoneSet> param_8, PointBase<YAGL::MilliPointCoordinateSystem> * param_9, optional<DocumentBarCode::Margins> * param_10)`  
**Confiança:** media

## Interpretação

Conversão outlines/imagem -> barcode: recebe Document, vetores de Path/Text/Image/ImageMask/ContentObject, FlatPaint, HalftoneSet, ponto e Margins; usa FindModule + IsBarCodeTypeSupported, GetBoundingBox, GetTransformation/SetTransformation, GetSeparationInfo e Extract. Retorna ConvertedBarCode*. 30 parâmetros — o maior ponto de acoplamento com ArtDoc do módulo.

## Xrefs

- chamadores: ``
- chamados: `180027300 FUN_180027300; EXTERNAL:0000021a GetType; 1800293f0 FUN_1800293f0; 18002ab70 FUN_18002ab70; 180006b80 FUN_180006b80; EXTERNAL:00000025 FindModule; 180065a40 __security_check_cookie; 180065574 FUN_180065574; 180006a10 FUN_180006a10; EXTERNAL:00000022 GetTransformation; 1800288a0 FUN_1800288a0; 180029bb0 FUN_180029bb0; 18000e340 ~BarCode; 180007170 FUN_180007170; 180027d80 FUN_180027d80; 180008be0 FUN_180008be0; 180028160 FUN_180028160; EXTERNAL:0000015f GetBoundingBox; 1800655b0 free; 1800665a4 __RTDynamicCast; EXTERNAL:00000020 GetSeparationInfo; 18000e330 thunk_FUN_1800109b0; EXTERNAL:0000015e SetTransformation; 18001f120 IsBarCodeTypeSupported; EXTERNAL:0000024c Vector; EXTERNAL:00000026 GetDefault; EXTERNAL:000001de Extract; 180020d10 FUN_180020d10; 18002a640 FUN_18002a640; EXTERNAL:00000223 Margins`

## Símbolo demangled (comentário do decompilador)

```
?ConvertToBarCode@DocumentBarCode@@YAPEAVConvertedBarCode@1@AEAVDocument@ArtDoc@@AEBV?$vector@PEAVPath@ArtDoc@@V?$allocator@PEAVPath@ArtDoc@@@std@@@std@@AEBV?$vector@PEAVText@ArtDoc@@V?$allocator@PEAVText@ArtDoc@@@std@@@6@AEBV?$vector@PEAVImage@ArtDoc@@V?$allocator@PEAVImage@ArtDoc@@@std@@@6@AEBV?$vector@PEAVImageMask@ArtDoc@@V?$allocator@PEAVImageMask@ArtDoc@@@std@@@6@AEBV?$vector@PEAVContentObject@ArtDoc@@V?$allocator@PEAVContentObject@ArtDoc@@@std@@@6@V?$shared_ptr@$$CBVFlatPaint@ArtPaint@@@6@V?$shared_ptr@VHalftoneSet@ArtDoc@@@6@AEBV?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@AEBV?$optional@UMargins@DocumentBarCode@@@6@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* class DocumentBarCode::ConvertedBarCode * __ptr64 __cdecl DocumentBarCode::ConvertToBarCode(class
   ArtDoc::Document & __ptr64,class std::vector<class ArtDoc::Path * __ptr64,class
   std::allocator<class ArtDoc::Path * __ptr64> > const & __ptr64,class std::vector<class
   ArtDoc::Text * __ptr64,class std::allocator<class ArtDoc::Text * __ptr64> > const & __ptr64,class
   std::vector<class ArtDoc::Image * __ptr64,class std::allocator<class ArtDoc::Image * __ptr64> >
   const & __ptr64,class std::vector<class ArtDoc::ImageMask * __ptr64,class std::allocator<class
   ArtDoc::ImageMask * __ptr64> > const & __ptr64,class std::vector<class ArtDoc::ContentObject *
   __ptr64,class std::allocator<class ArtDoc::ContentObject * __ptr64> > const & __ptr64,class
   std::shared_ptr<class ArtPaint::FlatPaint const >,class std::shared_ptr<class
   ArtDoc::HalftoneSet>,class YAGL::PointBase<struct YAGL::MilliPointCoordinateSystem> const &
   __ptr64,class std::optional<struct DocumentBarCode::Margins> const & __ptr64) */

ConvertedBarCode * __cdecl
DocumentBarCode::ConvertToBarCode
          (Document *param_1,longlong *param_2,RotatedRectangle *param_3,longlong *param_4,
          ContentObject *param_5,longlong *param_6,ulonglong *param_7,ulonglong *param_8,
          undefined8 *param_9,double *param_10)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  ContentObject *pCVar6;
  bool bVar7;
  Type TVar8;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar9;
  shared_ptr<ArtBlend::Transparency_const_> *psVar10;
  Module *pMVar11;
  BarCodeModule *this;
  undefined8 *puVar12;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar13;
  undefined8 *puVar14;
  Group *pGVar15;
  undefined8 *puVar16;
  undefined4 uVar17;
  undefined4 uVar18;
  undefined4 uVar19;
  undefined4 uVar20;
  undefined4 uVar21;
  undefined4 uVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined1 auStackY_5a8 [32];
  ContentObject *local_568;
  longlong local_560;
  void *local_558;
  undefined8 local_550;
  RotatedRectangle *local_548;
  longlong *local_540;
  longlong *local_538;
  undefined8 local_530;
  ulonglong local_528;
  ulonglong uStack_520;
  ulonglong *local_518;
  ulonglong local_508;
  longlong *plStack_500;
  undefined8 local_4f8;
  longlong *plStack_4f0;
  undefined8 local_4e8;
  longlong *plStack_4e0;
  double local_4d8;
  undefined8 local_4d0;
  undefined4 local_4c8;
  undefined4 uStack_4c4;
  undefined4 uStack_4c0;
  undefined4 uStack_4bc;
  undefined8 local_4b8;
  undefined8 uStack_4b0;
  char local_4a8;
  ulonglong local_4a0;
  longlong *local_498;
  longlong local_490 [3];
  undefined4 local_478;
  undefined4 uStack_474;
  undefined4 uStack_470;
  undefined4 uStack_46c;
  undefined8 local_468;
  undefined8 uStack_460;
  undefined8 local_458;
  undefined4 local_448;
  undefined4 uStack_444;
  double dStack_440;
  undefined4 local_438;
  undefined4 uStack_434;
  double dStack_430;
  undefined4 local_428;
  undefined4 uStack_424;
  double dStack_420;
  undefined4 local_418;
  undefined4 uStack_414;
  double dStack_410;
  ulonglong *local_408;
  ulonglong *local_400;
  undefined8 local_3f8;
  undefined8 uStack_3f0;
  undefined8 local_3e8;
  undefined8 local_3d8;
  undefined8 uStack_3d0;
  undefined8 local_3c8;
  undefined8 local_3c0;
  undefined8 uStack_3b8;
  undefined8 local_3b0;
  undefined8 uStack_3a8;
  undefined8 local_3a0;
  double dStack_398;
  undefined8 local_390;
  double dStack_388;
  undefined1 local_380;
  undefined4 local_378;
  undefined4 uStack_374;
  double dStack_370;
  undefined4 local_368;
  undefined4 uStack_364;
  double dStack_360;
  undefined4 local_358;
  undefined4 uStack_354;
  double dStack_350;
  undefined4 local_348;
  undefined4 uStack_344;
  double dStack_340;
  Parameters *local_338;
  longlong *local_330;
  char local_2e0;
  double local_2d8;
  undefined8 uStack_2d0;
  undefined8 local_2c8;
  undefined8 uStack_2c0;
  undefined8 local_2b8;
  undefined8 uStack_2b0;
  undefined8 local_2a8;
  undefined8 uStack_2a0;
  undefined8 local_298 [2];
  undefined1 local_288 [8];
  undefined4 local_280;
  undefined4 uStack_27c;
  double dStack_278;
  undefined4 local_270;
  undefined4 uStack_26c;
  double dStack_268;
  double local_258;
  double local_248;
  undefined8 local_238;
  longlong *local_230;
  longlong local_220 [3];
  undefined1 local_208 [160];
  PointBase<struct_YAGL::MilliPointCoordinateSystem> local_168 [32];
  double local_148 [8];
  undefined1 local_108 [80];
  undefined **local_b8;
  undefined8 *local_b0;
  undefined ***local_80;
  ulonglong local_78;
  
                    /* 0x28b40  122
                       ?ConvertToBarCode@DocumentBarCode@@YAPEAVConvertedBarCode@1@AEAVDocument@ArtDoc@@AEBV?$vector@PEAVPath@ArtDoc@@V?$allocator@PEAVPath@ArtDoc@@@std@@@std@@AEBV?$vector@PEAVText@ArtDoc@@V?$allocator@PEAVText@ArtDoc@@@std@@@6@AEBV?$vector@PEAVImage@ArtDoc@@V?$allocator@PEAVImage@ArtDoc@@@std@@@6@AEBV?$vector@PEAVImageMask@ArtDoc@@V?$allocator@PEAVImageMask@ArtDoc@@@std@@@6@AEBV?$vector@PEAVContentObject@ArtDoc@@V?$allocator@PEAVContentObject@ArtDoc@@@std@@@6@V?$shared_ptr@$$CBVFlatPaint@ArtPaint@@@6@V?$shared_ptr@VHalftoneSet@ArtDoc@@@6@AEBV?$PointBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@AEBV?$optional@UMargins@DocumentBarCode@@@6@@Z
                        */
  local_78 = DAT_1800a5440 ^ (ulonglong)auStackY_5a8;
  local_568 = param_5;
  local_538 = param_6;
  local_408 = param_7;
  local_400 = param_8;
  local_548 = param_3;
  local_540 = param_2;
  if ((((*param_2 != param_2[1]) || (*param_4 != param_4[1])) ||
      (*(longlong *)param_5 != *(longlong *)(param_5 + 8))) &&
     (pvVar9 = ArtDoc::Document::GetSeparationInfo(param_1),
     *(longlong *)pvVar9 != *(longlong *)(pvVar9 + 8))) {
    local_560 = 1;
    local_558 = (void *)0x0;
    local_550 = 0;
    local_558 = (void *)FUN_180065574(0x58);
    *(void **)local_558 = local_558;
    *(void **)((longlong)local_558 + 8) = local_558;
    *(void **)((longlong)local_558 + 0x10) = local_558;
    *(undefined2 *)((longlong)local_558 + 0x18) = 0x101;
    local_508 = 0;
    plStack_500 = (longlong *)0x0;
    local_4f8 = 0;
    plStack_4f0 = (longlong *)0x0;
    local_4e8 = 0;
    plStack_4e0 = (longlong *)0x0;
    FUN_180027300((longlong *)&local_558,local_298,&local_508,&DAT_1800b7b08);
    plVar4 = plStack_4e0;
    if (plStack_4e0 != (longlong *)0x0) {
      LOCK();
      plVar1 = plStack_4e0 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plStack_4e0)(plStack_4e0);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plStack_4e0 + 8))();
        }
      }
    }
    plVar4 = plStack_4f0;
    if (plStack_4f0 != (longlong *)0x0) {
      LOCK();
      plVar1 = plStack_4f0 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plStack_4f0)(plStack_4f0);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plStack_4f0 + 8))();
        }
      }
    }
    plVar4 = plStack_500;
    if (plStack_500 != (longlong *)0x0) {
      LOCK();
      plVar1 = plStack_500 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plStack_500)(plStack_500);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plStack_500 + 8))();
        }
      }
    }
    FUN_18002ab70(local_490,local_540,local_548,param_4,(undefined8 *)local_568,&local_560);
    local_518 = &local_528;
    if (param_8[1] != 0) {
      LOCK();
      piVar2 = (int *)(param_8[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_528 = *param_8;
    uStack_520 = param_8[1];
    psVar10 = ArtBlend::Transparency::Factory::GetDefault();
    if (param_7[1] != 0) {
      LOCK();
      piVar2 = (int *)(param_7[1] + 8);
      *piVar2 = *piVar2 + 1;
      UNLOCK();
    }
    local_4a0 = *param_7;
    plVar4 = (longlong *)param_7[1];
    local_498 = plVar4;
    FUN_18002a640(&local_560,&local_4d0,&local_4a0,(ulonglong *)psVar10,&local_528);
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar1 = plVar4 + 1;
      lVar5 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar2 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    plVar4 = local_538;
    FUN_180028160(&local_238,param_1,local_538);
    pMVar11 = ArtDoc::FindModule(0x42617243);
    this = (BarCodeModule *)
           __RTDynamicCast(pMVar11,0,&ArtDoc::Module::RTTI_Type_Descriptor,
                           &BarCodeModule::RTTI_Type_Descriptor);
    local_4a8 = '\0';
    if (*(char *)(param_10 + 4) != '\0') {
      local_4d8 = *param_10 * DAT_180070a88;
      local_548 = (RotatedRectangle *)(param_10[1] * DAT_180070a88);
      local_540 = (longlong *)(param_10[2] * DAT_180070a88);
      local_538 = (longlong *)(param_10[3] * DAT_180070a88);
      BarCodeWrapper::Margins::Margins
                ((Margins *)&local_478,&local_4d8,(double *)&local_548,(double *)&local_540,
                 (double *)&local_538);
      local_4c8 = local_478;
      uStack_4c4 = uStack_474;
      uStack_4c0 = uStack_470;
      uStack_4bc = uStack_46c;
      local_4b8 = local_468;
      uStack_4b0 = uStack_460;
      if (local_4a8 == '\0') {
        local_4a8 = '\x01';
      }
    }
    local_b8 = std::
               _Func_impl_no_alloc<`class_DocumentBarCode::ConvertedBarCode*___ptr64___cdecl_DocumentBarCode::ConvertToBarCode(ArtDoc::Document&___ptr64,std::vector<ArtDoc::Path*___ptr64,std::allocator<ArtDoc::Path*___ptr64>_>_const&___ptr64,std::vector<ArtDoc::Text*___ptr64,std::allocator<ArtDoc::Text*___ptr64>_>_const&___ptr64,std::vector<ArtDoc::Image*___ptr64,std::allocator<ArtDoc::Image*___ptr64>_>_const&___ptr64,std::vector<ArtDoc::ImageMask*___ptr64,std::allocator<ArtDoc::ImageMask*___ptr64>_>_const&___ptr64,std::vector<ArtDoc::ContentObject*___ptr64,std::allocator<ArtDoc::ContentObject*___ptr64>_>_const&___ptr64,std::shared_ptr<ArtPaint::FlatPaint_const_>,std::shared_ptr<ArtDoc::HalftoneSet>,YAGL::PointBase<YAGL::MilliPointCoordinateSystem>_const&___ptr64,std::optional<DocumentBarCode::Margins>_const&___ptr64)'::`5'::<lambda_1>,BarCodeWrapper::Image,double,double>
               ::vftable;
    local_b0 = &local_238;
    local_80 = &local_b8;
    local_530 = local_4d0;
    BarCodeWrapper::Extract(&local_338,local_490,&local_530,&local_b8);
    if (local_80 != (undefined ***)0x0) {
      (*(code *)(*local_80)[4])
                (local_80,CONCAT71((int7)((ulonglong)&local_b8 >> 8),local_80 != &local_b8));
      local_80 = (undefined ***)0x0;
    }
    if ((local_2e0 != '\0') && (this != (BarCodeModule *)0x0)) {
      TVar8 = BarCodeWrapper::Parameters::GetType(local_338);
      bVar7 = BarCodeModule::IsBarCodeTypeSupported(this,TVar8);
      if ((bVar7) &&
         (FUN_1800293f0(&local_568,&local_338,param_1,param_9,(longlong)&local_560),
         local_568 != (ContentObject *)0x0)) {
        uStack_3f0 = 0;
        local_3c0 = local_3f8;
        uStack_3b8 = 0;
        local_3a0 = local_3e8;
        dStack_398 = 0.0;
        uStack_3d0 = 0;
        local_3b0 = local_3d8;
        uStack_3a8 = 0;
        local_390 = local_458;
        dStack_388 = 0.0;
        local_380 = 1;
        puVar14 = (undefined8 *)plVar4[1];
        puVar16 = (undefined8 *)*plVar4;
        uVar17 = (int)local_3f8;
        uVar18 = (int)((ulonglong)local_3f8 >> 0x20);
        uVar19 = 0;
        uVar20 = 0;
        uVar21 = (int)local_3d8;
        uVar22 = (int)((ulonglong)local_3d8 >> 0x20);
        uVar23 = 0;
        uVar24 = 0;
        if (puVar16 != puVar14) {
          do {
            puVar12 = (undefined8 *)
                      ArtDoc::ContentObject::GetBoundingBox
                                ((ContentObject *)*puVar16,(BoxKind)local_108);
            FUN_180020d10(&local_3c8,puVar12);
            puVar16 = puVar16 + 1;
          } while (puVar16 != puVar14);
          uVar17 = (undefined4)local_3c0;
          uVar18 = local_3c0._4_4_;
          uVar19 = (undefined4)uStack_3b8;
          uVar20 = uStack_3b8._4_4_;
          uVar21 = (undefined4)local_3b0;
          uVar22 = local_3b0._4_4_;
          uVar23 = (undefined4)uStack_3a8;
          uVar24 = uStack_3a8._4_4_;
        }
        ArtDoc::ContentObject::GetBoundingBox(local_568,(BoxKind)local_288);
        pCVar6 = local_568;
        pTVar13 = ArtDoc::Transformable::GetTransformation((Transformable *)local_568);
        dStack_430 = (double)CONCAT44(uVar24,uVar23) + dStack_388 * DAT_180072808;
        dStack_440 = (double)CONCAT44(uVar20,uVar19) + dStack_398 * DAT_180072808;
        dStack_410 = dStack_268 + local_248 * DAT_180072808;
        dStack_420 = dStack_278 + local_258 * DAT_180072808;
        local_428 = local_280;
        uStack_424 = uStack_27c;
        local_358 = local_280;
        uStack_354 = uStack_27c;
        local_418 = local_270;
        uStack_414 = uStack_26c;
        local_348 = local_270;
        uStack_344 = uStack_26c;
        local_448 = uVar17;
        uStack_444 = uVar18;
        local_438 = uVar21;
        uStack_434 = uVar22;
        local_378 = uVar17;
        uStack_374 = uVar18;
        dStack_370 = dStack_440;
        local_368 = uVar21;
        uStack_364 = uVar22;
        dStack_360 = dStack_430;
        dStack_350 = dStack_420;
        dStack_340 = dStack_410;
        puVar14 = (undefined8 *)
                  YAGL::Vector(local_168,
                               (PointBase<struct_YAGL::MilliPointCoordinateSystem> *)&local_358);
        local_2d8 = _DAT_180070aa0;
        uStack_2d0 = _UNK_180070aa8;
        local_2c8 = _DAT_180070ac0;
        uStack_2c0 = _UNK_180070ac8;
        local_2b8 = *puVar14;
        uStack_2b0 = puVar14[1];
        local_2a8 = puVar14[2];
        uStack_2a0 = puVar14[3];
        pTVar13 = (TransformationBase<YAGL::MilliPointCoordinateSystem> *)
                  FUN_180007170(local_148,&local_2d8,(double *)pTVar13);
        ArtDoc::Transformable::SetTransformation((Transformable *)pCVar6,pTVar13,0);
        pGVar15 = FUN_180029bb0((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                                param_1,&local_568,plVar4);
        pCVar6 = local_568;
        if (local_568 != (ContentObject *)0x0) {
          BarCode::~BarCode((BarCode *)local_568);
          free(pCVar6);
        }
        if ((local_2e0 != '\0') && (local_330 != (longlong *)0x0)) {
          LOCK();
          plVar4 = local_330 + 1;
          lVar5 = *plVar4;
          *(int *)plVar4 = (int)*plVar4 + -1;
          UNLOCK();
          if ((int)lVar5 == 1) {
            (**(code **)*local_330)(local_330);
            LOCK();
            piVar2 = (int *)((longlong)local_330 + 0xc);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*local_330 + 8))(local_330);
            }
          }
        }
        FUN_180006a10((longlong)local_208);
        thunk_FUN_1800109b0(local_220);
        if (local_230 != (longlong *)0x0) {
          LOCK();
          plVar4 = local_230 + 1;
          lVar5 = *plVar4;
          *(int *)plVar4 = (int)*plVar4 + -1;
          UNLOCK();
          if ((int)lVar5 == 1) {
            (**(code **)*local_230)(local_230);
            LOCK();
            piVar2 = (int *)((longlong)local_230 + 0xc);
            iVar3 = *piVar2;
            *piVar2 = *piVar2 + -1;
            UNLOCK();
            if (iVar3 == 1) {
              (**(code **)(*local_230 + 8))(local_230);
            }
          }
        }
        FUN_1800288a0(local_490);
        FUN_180027d80(&local_558,&local_558,*(longlong **)((longlong)local_558 + 8));
        free(local_558);
        FUN_180006b80((longlong)param_7);
        FUN_180006b80((longlong)param_8);
        return (ConvertedBarCode *)pGVar15;
      }
    }
    if ((local_2e0 != '\0') && (local_330 != (longlong *)0x0)) {
      LOCK();
      plVar4 = local_330 + 1;
      lVar5 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*local_330)(local_330);
        LOCK();
        piVar2 = (int *)((longlong)local_330 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_330 + 8))(local_330);
        }
      }
    }
    FUN_180006a10((longlong)local_208);
    thunk_FUN_1800109b0(local_220);
    if (local_230 != (longlong *)0x0) {
      LOCK();
      plVar4 = local_230 + 1;
      lVar5 = *plVar4;
      *(int *)plVar4 = (int)*plVar4 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*local_230)(local_230);
        LOCK();
        piVar2 = (int *)((longlong)local_230 + 0xc);
        iVar3 = *piVar2;
        *piVar2 = *piVar2 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*local_230 + 8))(local_230);
        }
      }
    }
    FUN_1800288a0(local_490);
    FUN_180027d80(&local_558,&local_558,*(longlong **)((longlong)local_558 + 8));
    free(local_558);
  }
  plVar4 = (longlong *)param_7[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  plVar4 = (longlong *)param_8[1];
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
  return (ConvertedBarCode *)0x0;
}


```
