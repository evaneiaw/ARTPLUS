---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x18000F390
funcao: DocumentPlacedArt::PlaceDocument
nome_ghidra: PlaceDocument
confianca: alta
tamanho_bytes: 0xE6D
id: GHIDRA-DocumentPlacedArt-0x18000F390
xrefs_entrada: []
xrefs_saida: [0x180004E50, 0x18000EBB0, 0x18000EE80, 0x180008100, 0x180014A30, 0x18000EFA0, 0x18000D590, 0x180014914, 0x18000EB20, 0x1800157E0, 0x18000ED40, 0x18000D8C0, 0x180010300, 0x180008CC0]
strings: ["Placed Art", "PLACEDART"]
---

# DocumentPlacedArt::PlaceDocument — `0x18000F390`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Núcleo de criacao: carrega o arquivo externo, monta um PlacedArt e o insere no documento.

## Observacoes

- Unico chamador do construtor PlacedArt@0x180004e50 (callgraph.csv).
- Sem chamadores dentro da propria DLL: e API exportada consumida por outros modulos.
- Aloca 0x388 bytes, chama ArtDoc::ActionGroupCreator(...,0,0) antes de editar -> a insercao inteira e um passo de undo.
- Le PlaceParameters: PageBox (param_5) vai para o construtor; param_6 (YAGL::Anchor) alimenta um switch de posicionamento.
- Chama DocumentEdit::GetHalftoneSets e obtem ArtPaint::FormPaint::GetContent -> o conteudo colocado e um FormPaint (form XObject).
- Helpers internos chamados: FUN_18000eb20, FUN_18000ebb0, FUN_18000ed40, FUN_18000ee80, FUN_18000efa0, FUN_180010300, FUN_180008cc0.

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

Chama:
- `0x180004E50` PlacedArt
- `0x18000EBB0` FUN_18000ebb0
- `0x18000EE80` FUN_18000ee80
- `0x180008100` GetClippingObject
- `0x180014A30` __security_check_cookie
- `0x18000EFA0` FUN_18000efa0
- `0x18000D590` PlacedArtActionError
- `0x180014914` free
- `0x18000EB20` FUN_18000eb20
- `0x1800157E0` memcmp
- `0x18000ED40` FUN_18000ed40
- `0x18000D8C0` ReportPlacedArtActionError
- `0x180010300` FUN_180010300
- `0x180008CC0` FUN_180008cc0

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  PlacedArt * PlaceDocument(Content * param_1, Layer * param_2, path * param_3, __uint64 param_4, PlaceParameters * param_5, Anchor param_6, TransformationBase<YAGL::MilliPointCoordinateSystem> * param_7)
 * SIZE 0xe6d
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* class DocumentPlacedArt::PlacedArt const * __ptr64 __cdecl DocumentPlacedArt::PlaceDocument(class
   ArtDoc::Content & __ptr64,class ArtDoc::Layer * __ptr64,class boost::filesystem::path const &
   __ptr64,unsigned __int64,struct DocumentPlacedArt::PlaceParameters const & __ptr64,enum
   YAGL::Anchor,class YAGL::TransformationBase<struct YAGL::MilliPointCoordinateSystem> const &
   __ptr64) */

PlacedArt * __cdecl
DocumentPlacedArt::PlaceDocument
          (Content *param_1,Layer *param_2,path *param_3,__uint64 param_4,PlaceParameters *param_5,
          Anchor param_6,TransformationBase<YAGL::MilliPointCoordinateSystem> *param_7)

{
  int *piVar1;
  longlong *plVar2;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar3;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar4;
  Entry *pEVar5;
  double dVar6;
  double dVar7;
  double dVar8;
  double dVar9;
  undefined1 auVar10 [16];
  undefined1 auVar11 [16];
  longlong lVar12;
  longlong *plVar13;
  int iVar14;
  Document *pDVar15;
  longlong *plVar16;
  PlacedArt *this;
  vector<ArtDoc::Separation::Entry,std::allocator<ArtDoc::Separation::Entry>_> *pvVar17;
  undefined8 uVar18;
  Content *pCVar19;
  undefined8 *puVar20;
  ContentObject *this_00;
  Separations *this_01;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *_Buf2;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *_Buf1;
  ErrorReporter *pEVar21;
  longlong *plVar22;
  void *pvVar23;
  Entry *this_02;
  void *pvVar24;
  Entry *this_03;
  undefined4 uVar25;
  undefined4 uVar26;
  uint uVar27;
  uint uVar28;
  uint uVar29;
  uint uVar30;
  undefined1 auStack_5d8 [32];
  PlaceParameters local_5b8;
  PlaceParameters *local_5a8;
  double dStack_5a0;
  FormPaint *local_598;
  longlong *plStack_590;
  longlong *local_588;
  longlong *plStack_580;
  longlong *local_578;
  Document *local_570;
  double dStack_560;
  undefined8 uStack_550;
  undefined1 local_538 [8];
  undefined4 local_530;
  undefined4 uStack_52c;
  double dStack_528;
  undefined4 local_520;
  undefined4 uStack_51c;
  undefined4 uStack_518;
  undefined4 uStack_514;
  double local_508;
  double local_4f8;
  Layer *local_4e8;
  Content *local_4e0;
  Layer *local_4d8;
  void *local_4d0;
  void *pvStack_4c8;
  longlong local_4c0;
  Content *local_4b8;
  longlong *local_4b0;
  Entry *local_4a8;
  Entry *local_4a0;
  char local_490;
  void *local_488;
  undefined8 local_480;
  longlong lStack_478;
  double local_470;
  double dStack_468;
  double local_460;
  double dStack_458;
  double dStack_448;
  double dStack_438;
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  local_430 [24];
  FormPaint local_418 [24];
  char local_400;
  undefined1 local_3f8 [16];
  undefined4 local_3e8;
  undefined4 uStack_3e4;
  double dStack_3e0;
  undefined1 local_3d8 [16];
  undefined4 local_3c8;
  undefined4 uStack_3c4;
  double dStack_3c0;
  ActionGroupCreator local_388 [16];
  undefined4 local_378;
  undefined4 uStack_374;
  double dStack_370;
  undefined4 local_368;
  undefined4 uStack_364;
  double dStack_360;
  undefined4 local_358;
  undefined4 uStack_354;
  double dStack_350;
  longlong local_348 [3];
  undefined1 local_330 [16];
  undefined1 local_320 [16];
  undefined4 local_310;
  undefined4 uStack_30c;
  double dStack_308;
  undefined4 local_300;
  undefined4 uStack_2fc;
  double dStack_2f8;
  undefined4 local_2f0;
  undefined4 uStack_2ec;
  double dStack_2e8;
  vector<class_ArtDoc::Separation::Entry,class_std::allocator<class_ArtDoc::Separation::Entry>_>
  local_2e0 [24];
  undefined8 local_2c8 [3];
  undefined8 local_2b0 [3];
  Document local_298 [8];
  longlong *local_290;
  undefined4 local_280;
  undefined4 uStack_27c;
  double dStack_278;
  undefined4 local_270;
  undefined4 uStack_26c;
  double dStack_268;
  undefined4 local_260;
  undefined4 uStack_25c;
  double dStack_258;
  undefined4 local_250;
  undefined4 uStack_24c;
  double dStack_248;
  double dStack_238;
  undefined4 local_230;
  undefined4 uStack_22c;
  double dStack_228;
  undefined1 local_210 [16];
  undefined4 local_1f0;
  undefined4 uStack_1ec;
  undefined4 uStack_1e8;
  undefined4 uStack_1e4;
  undefined4 local_1e0;
  undefined4 uStack_1dc;
  double dStack_1d8;
  undefined1 local_1c0 [16];
  undefined1 local_1b0 [16];
  undefined4 local_1a0;
  undefined4 uStack_19c;
  double dStack_198;
  undefined4 local_190;
  undefined4 uStack_18c;
  double dStack_188;
  undefined1 local_180 [16];
  undefined4 local_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  PlacedArtActionError local_158 [64];
  undefined1 local_118 [16];
  longlong *local_108;
  longlong *plStack_100;
  longlong local_f8;
  longlong local_e8 [7];
  longlong *local_b0;
  ulonglong local_a8;
  
                    /* 0xf390  45
                       ?PlaceDocument@DocumentPlacedArt@@YAPEBVPlacedArt@1@AEAVContent@ArtDoc@@PEAVLayer@4@AEBVpath@filesystem@boost@@_KAEBUPlaceParameters@1@W4Anchor@YAGL@@AEBV?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@Z
                        */
  local_a8 = DAT_1800270c0 ^ (ulonglong)auStack_5d8;
  local_5a8 = param_5;
  local_4e8 = param_2;
  local_4e0 = param_1;
  local_4d8 = param_2;
  local_4b8 = param_1;
  pDVar15 = ArtDoc::Content::GetDocument(param_1);
  local_598 = (FormPaint *)0x0;
  plStack_590 = (longlong *)0x0;
  local_5b8 = param_5[4];
  local_570 = pDVar15;
  plVar16 = (longlong *)
            DocumentEdit::MakeReferencePage
                      (local_298,(path *)pDVar15,(__uint64)param_3,SUB81(param_4,0));
  plVar2 = plStack_590;
  local_598 = (FormPaint *)*plVar16;
  plVar22 = (longlong *)plVar16[1];
  *plVar16 = 0;
  plVar16[1] = 0;
  if (plStack_590 != (longlong *)0x0) {
    LOCK();
    plVar16 = plStack_590 + 1;
    lVar12 = *plVar16;
    *(int *)plVar16 = (int)*plVar16 + -1;
    UNLOCK();
    if ((int)lVar12 == 1) {
      puVar20 = (undefined8 *)*plStack_590;
      plStack_590 = plVar22;
      (*(code *)*puVar20)(plVar2);
      LOCK();
      piVar1 = (int *)((longlong)plVar2 + 0xc);
      iVar14 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      plVar22 = plStack_590;
      if (iVar14 == 1) {
        (**(code **)(*plVar2 + 8))(plVar2);
        plVar22 = plStack_590;
      }
    }
  }
  plStack_590 = plVar22;
  if (local_290 != (longlong *)0x0) {
    LOCK();
    plVar22 = local_290 + 1;
    lVar12 = *plVar22;
    *(int *)plVar22 = (int)*plVar22 + -1;
    UNLOCK();
    if ((int)lVar12 == 1) {
      (**(code **)*local_290)(local_290);
      LOCK();
      piVar1 = (int *)((longlong)local_290 + 0xc);
      iVar14 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar14 == 1) {
        (**(code **)(*local_290 + 8))(local_290);
      }
    }
  }
  if (local_598 == (FormPaint *)0x0) {
    PlacedArtActionError::PlacedArtActionError(local_158,1);
    pDVar15 = ArtDoc::Content::GetDocument(param_1);
    pEVar21 = ArtDoc::Document::GetErrorReporter(pDVar15);
    (**(code **)(*(longlong *)pEVar21 + 0x10))(pEVar21,local_158);
    ArtSys::Core::Error::~Error((Error *)local_158);
    plVar22 = plStack_590;
    if (plStack_590 != (longlong *)0x0) {
      LOCK();
      plVar2 = plStack_590 + 1;
      lVar12 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar12 == 1) {
        (**(code **)*plStack_590)(plStack_590);
        LOCK();
        piVar1 = (int *)((longlong)plVar22 + 0xc);
        iVar14 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar14 == 1) {
          (**(code **)(*plVar22 + 8))(plVar22);
        }
      }
    }
    return (PlacedArt *)0x0;
  }
  local_4d8 = (Layer *)FUN_1800148d8(0x388);
  if (local_4d8 == (Layer *)0x0) {
    this = (PlacedArt *)0x0;
  }
  else {
    this = (PlacedArt *)
           PlacedArt::PlacedArt
                     ((PlacedArt *)local_4d8,(shared_ptr<ArtPaint::FormPaint_const_> *)&local_598,
                      (PageBox *)param_5);
  }
  local_570 = (Document *)this;
  ArtDoc::ActionGroupCreator::ActionGroupCreator(local_388,pDVar15,false,false);
  DocumentEdit::GetHalftoneSets((FormPaint *)&local_4d0);
  pvVar23 = pvStack_4c8;
  for (pvVar24 = local_4d0; pvVar24 != pvVar23; pvVar24 = (void *)((longlong)pvVar24 + 0x10)) {
    DocumentEdit::AddHalftoneSet((shared_ptr<class_ArtDoc::HalftoneSet> *)&local_4b8);
    plVar22 = local_4b0;
    if (local_4b0 != (longlong *)0x0) {
      LOCK();
      plVar2 = local_4b0 + 1;
      lVar12 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar12 == 1) {
        (**(code **)*local_4b0)(local_4b0);
        LOCK();
        piVar1 = (int *)((longlong)plVar22 + 0xc);
        iVar14 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar14 == 1) {
          (**(code **)(*plVar22 + 8))(plVar22);
        }
      }
    }
  }
  DocumentEdit::GetSeparationInfo(local_418);
  if (local_400 != '\0') {
    pvVar17 = ArtDoc::Document::GetSeparationInfo(pDVar15);
    FUN_18000efa0((undefined8 *)local_430,(longlong *)pvVar17);
    uVar18 = ArtDoc::Separation::MergeSeparationInfo(local_2e0,local_430);
    ArtDoc::Document::SetSeparationInfo(pDVar15,uVar18);
    pCVar19 = ArtPaint::FormPaint::GetContent(local_598);
    ArtDoc::Content::Cache(pCVar19);
    pvVar17 = ArtDoc::Document::GetSeparationInfo(pDVar15);
    FUN_18000efa0(local_348,(longlong *)pvVar17);
    puVar20 = FUN_18000efa0(local_2c8,(longlong *)local_430);
    ArtDoc::Document::SetSeparationInfo(pDVar15,puVar20);
    puVar20 = FUN_18000efa0(local_2b0,local_348);
    DocumentEdit::SetSeparationInfo(pDVar15,puVar20);
    FUN_180010300(local_348);
    FUN_180010300((longlong *)local_430);
  }
  if (local_400 != '\0') {
    FUN_180010300((longlong *)local_418);
  }
  this_00 = PlacedArt::GetClippingObject(this);
  ArtDoc::ContentObject::GetBoundingBox(this_00,(BoxKind)local_538);
  dStack_560 = 0.0;
  uStack_550 = 0.0;
  switch(param_6) {
  case 0:
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518) + local_4f8;
    dStack_238 = dStack_528;
    local_2f0 = local_520;
    uStack_2ec = uStack_51c;
    local_230 = local_520;
    uStack_22c = uStack_51c;
    dStack_560 = dStack_528;
    dStack_2e8 = uStack_550;
    dStack_228 = uStack_550;
    break;
  case 1:
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518) + local_4f8;
    dStack_560 = local_508 * _DAT_180018e08 + dStack_528;
    local_310 = local_530;
    uStack_30c = uStack_52c;
    local_260 = local_530;
    uStack_25c = uStack_52c;
    local_300 = local_520;
    uStack_2fc = uStack_51c;
    local_250 = local_520;
    uStack_24c = uStack_51c;
    dStack_308 = dStack_560;
    dStack_2f8 = uStack_550;
    dStack_258 = dStack_560;
    dStack_248 = uStack_550;
    break;
  case 2:
    uVar18 = CONCAT44(uStack_51c,local_520);
    auVar10._8_4_ = uStack_518;
    auVar10._0_8_ = uVar18;
    auVar10._12_4_ = uStack_514;
    uStack_550 = auVar10._8_8_ + local_4f8;
    uVar26 = (undefined4)((ulonglong)uStack_550 >> 0x20);
    dStack_528 = dStack_528 + local_508;
    uVar25 = (undefined4)((ulonglong)dStack_528 >> 0x20);
    local_330._8_4_ = SUB84(dStack_528,0);
    local_330._0_8_ = CONCAT44(uStack_52c,local_530);
    local_330._12_4_ = uVar25;
    local_1c0._8_4_ = SUB84(dStack_528,0);
    local_1c0._0_8_ = CONCAT44(uStack_52c,local_530);
    local_1c0._12_4_ = uVar25;
    local_320._8_4_ = SUB84(uStack_550,0);
    local_320._0_8_ = uVar18;
    local_320._12_4_ = uVar26;
    local_1b0._8_4_ = SUB84(uStack_550,0);
    local_1b0._0_8_ = uVar18;
    local_1b0._12_4_ = uVar26;
    goto LAB_18000f825;
  case 3:
    uVar18 = CONCAT44(uStack_51c,local_520);
    auVar11._8_4_ = uStack_518;
    auVar11._0_8_ = uVar18;
    auVar11._12_4_ = uStack_514;
    uStack_550 = local_4f8 * _DAT_180018e08 + auVar11._8_8_;
    uVar25 = (undefined4)((ulonglong)uStack_550 >> 0x20);
    local_3f8._8_4_ = SUB84(uStack_550,0);
    local_3f8._0_8_ = uVar18;
    local_3f8._12_4_ = uVar25;
    local_210._8_4_ = SUB84(uStack_550,0);
    local_210._0_8_ = uVar18;
    local_210._12_4_ = uVar25;
LAB_18000f825:
    dStack_560 = dStack_528;
    break;
  case 4:
    uStack_550 = local_4f8 * _DAT_180018e08 + (double)CONCAT44(uStack_514,uStack_518);
    dStack_560 = local_508 * _DAT_180018e08 + dStack_528;
    local_3c8 = local_530;
    uStack_3c4 = uStack_52c;
    local_1a0 = local_530;
    uStack_19c = uStack_52c;
    local_378 = local_520;
    uStack_374 = uStack_51c;
    local_190 = local_520;
    uStack_18c = uStack_51c;
    dStack_3c0 = dStack_560;
    dStack_370 = uStack_550;
    dStack_198 = dStack_560;
    dStack_188 = uStack_550;
    break;
  case 5:
    uStack_550 = local_4f8 * _DAT_180018e08 + (double)CONCAT44(uStack_514,uStack_518);
    dStack_560 = dStack_528 + local_508;
    local_368 = local_530;
    uStack_364 = uStack_52c;
    local_280 = local_530;
    uStack_27c = uStack_52c;
    local_358 = local_520;
    uStack_354 = uStack_51c;
    local_270 = local_520;
    uStack_26c = uStack_51c;
    dStack_360 = dStack_560;
    dStack_350 = uStack_550;
    dStack_278 = dStack_560;
    dStack_268 = uStack_550;
    break;
  case 6:
    local_1f0 = local_520;
    uStack_1ec = uStack_51c;
    uStack_1e8 = uStack_518;
    uStack_1e4 = uStack_514;
    goto LAB_18000f998;
  case 7:
    dStack_560 = local_508 * _DAT_180018e08 + dStack_528;
    local_3e8 = local_530;
    uStack_3e4 = uStack_52c;
    local_1e0 = local_530;
    uStack_1dc = uStack_52c;
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518);
    dStack_3e0 = dStack_560;
    dStack_1d8 = dStack_560;
    break;
  case 8:
    dStack_528 = dStack_528 + local_508;
    uVar25 = (undefined4)((ulonglong)dStack_528 >> 0x20);
    local_3d8._8_4_ = SUB84(dStack_528,0);
    local_3d8._0_8_ = CONCAT44(uStack_52c,local_530);
    local_3d8._12_4_ = uVar25;
    local_180._8_4_ = SUB84(dStack_528,0);
    local_180._0_8_ = CONCAT44(uStack_52c,local_530);
    local_180._12_4_ = uVar25;
    local_170 = local_520;
    uStack_16c = uStack_51c;
    uStack_168 = uStack_518;
    uStack_164 = uStack_514;
LAB_18000f998:
    uStack_550 = (double)CONCAT44(uStack_514,uStack_518);
    dStack_560 = dStack_528;
  }
  uVar27 = SUB84(uStack_550,0) ^ _DAT_180018e10;
  uVar28 = (uint)((ulonglong)uStack_550 >> 0x20) ^ _UNK_180018e14;
  uVar29 = SUB84(dStack_560,0) ^ _DAT_180018e10;
  uVar30 = (uint)((ulonglong)dStack_560 >> 0x20) ^ _UNK_180018e14;
  dVar6 = *(double *)param_7;
  dVar7 = *(double *)(param_7 + 8);
  dVar8 = *(double *)(param_7 + 0x10);
  dVar9 = *(double *)(param_7 + 0x18);
  local_470 = dVar8 * 0.0 + dVar6;
  dStack_468 = dVar9 * 0.0 + dVar7;
  local_460 = dVar6 * 0.0 + dVar8;
  dStack_458 = dVar7 * 0.0 + dVar9;
  dStack_448 = *(double *)(param_7 + 0x28) +
               (double)CONCAT44(uVar28,uVar27) * dVar8 + (double)CONCAT44(uVar30,uVar29) * dVar6;
  dStack_5a0 = (double)CONCAT44(uVar28,uVar27) * dVar9 + (double)CONCAT44(uVar30,uVar29) * dVar7;
  dStack_438 = dStack_5a0 + *(double *)(param_7 + 0x38);
  ArtDoc::Transformable::SetTransformation
            ((Transformable *)this,
             (TransformationBase<YAGL::MilliPointCoordinateSystem> *)&local_470,7);
  local_570 = (Document *)0x0;
  if (local_4e8 == (Layer *)0x0) {
    DocumentEdit::InsertNewObjectOnTop((ContentObject *)this,local_4e0,true);
  }
  else {
    DocumentEdit::InsertNewObjectOnTop((ContentObject *)this,(Group *)local_4e8,true);
  }
  pCVar19 = ArtPaint::FormPaint::GetContent(local_598);
  this_01 = ArtDoc::Content::GetSeparations(pCVar19);
  ArtDoc::Separations::GetList(this_01,SUB81(local_118,0));
  local_588 = (longlong *)0x0;
  plStack_580 = (longlong *)0x0;
  local_578 = (longlong *)0x0;
  local_5a8 = (PlaceParameters *)(((longlong)plStack_100 - (longlong)local_108) / 0x30);
  plVar22 = plStack_580;
  plVar2 = local_108;
  plVar16 = plStack_100;
  if (local_5a8 != (PlaceParameters *)0x0) {
    if ((PlaceParameters *)0x7ffffffffffffff < local_5a8) {
                    /* WARNING: Subroutine does not return */
      FUN_180008cc0();
    }
    FUN_18000ed40((longlong *)&local_588,(ulonglong *)&local_5a8);
    plVar22 = plStack_580;
    plVar2 = local_108;
    plVar16 = plStack_100;
  }
  for (; plVar13 = plStack_100, plVar2 != plStack_100; plVar2 = plVar2 + 6) {
    plStack_100 = plVar16;
    if (((*(uint *)(plVar2 + 5) | *(uint *)((longlong)plVar2 + 0x24) | *(uint *)(plVar2 + 4)) &
        0xfffffffd) == 0) {
      if (plVar22 == local_578) {
        FUN_18000ebb0((longlong *)&local_588,plVar22,plVar2);
        plVar22 = plStack_580;
      }
      else {
        FUN_18000ee80(plVar22,plVar2);
        plStack_580 = plStack_580 + 4;
        plVar22 = plStack_580;
      }
    }
    plVar16 = plStack_100;
    plStack_100 = plVar13;
  }
  plStack_100 = plVar16;
  if (local_588 != plVar22) {
    local_b0 = (longlong *)0x0;
    pCVar19 = ArtPaint::FormPaint::GetContent(local_598);
    DocumentEditSeparations::RemoveSeparations
              ((Content *)&local_488,
               (vector<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::allocator<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_>
                *)pCVar19,(function<bool___cdecl(ArtDoc::ContentObject_const&___ptr64)> *)&local_588
              );
    if (local_488 != (void *)0x0) {
      pvVar24 = local_488;
      if ((0xfff < (lStack_478 - (longlong)local_488 & 0xfffffffffffffff0U)) &&
         (pvVar24 = *(void **)((longlong)local_488 + -8),
         0x1f < (ulonglong)((longlong)local_488 + (-8 - (longlong)pvVar24)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar24);
      local_488 = (void *)0x0;
      local_480 = 0;
      lStack_478 = 0;
    }
    if (local_b0 != (longlong *)0x0) {
      (**(code **)(*local_b0 + 0x20))
                (local_b0,CONCAT71((int7)((ulonglong)local_e8 >> 8),local_b0 != local_e8));
    }
  }
  DocumentEdit::GetSeparationInfo((FormPaint *)&local_4a8);
  if (local_490 != '\0') {
    pvVar17 = ArtDoc::Document::GetSeparationInfo(pDVar15);
    pEVar5 = *(Entry **)(pvVar17 + 8);
    this_02 = local_4a8;
    for (this_03 = *(Entry **)pvVar17; this_03 != pEVar5; this_03 = this_03 + 0xf0) {
      if (this_02 == local_4a0) goto LAB_18000ff10;
      _Buf2 = ArtDoc::Separation::Entry::GetName(this_02);
      _Buf1 = ArtDoc::Separation::Entry::GetName(this_03);
      pbVar3 = _Buf2 + 0x10;
      if (0xf < *(ulonglong *)(_Buf2 + 0x18)) {
        _Buf2 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)_Buf2;
      }
      pbVar4 = _Buf1 + 0x10;
      if (0xf < *(ulonglong *)(_Buf1 + 0x18)) {
        _Buf1 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)_Buf1;
      }
      if ((*(size_t *)pbVar4 == *(size_t *)pbVar3) &&
         (iVar14 = memcmp(_Buf1,_Buf2,*(size_t *)pbVar4), iVar14 == 0)) {
        this_02 = this_02 + 0xf0;
      }
    }
    if (this_02 != local_4a0) {
      ReportPlacedArtActionError((ContentObject *)this,0);
    }
  }
LAB_18000ff10:
  if (local_490 != '\0') {
    FUN_180010300((longlong *)&local_4a8);
  }
  if (local_588 != (longlong *)0x0) {
    FUN_18000eb20(local_588,plStack_580);
    plVar22 = local_588;
    if ((0xfff < ((longlong)local_578 - (longlong)local_588 & 0xffffffffffffffe0U)) &&
       (plVar22 = (longlong *)local_588[-1],
       0x1f < (ulonglong)((longlong)local_588 + (-8 - (longlong)plVar22)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar22);
    local_588 = (longlong *)0x0;
    plStack_580 = (longlong *)0x0;
    local_578 = (longlong *)0x0;
  }
  if (local_108 != (longlong *)0x0) {
    plVar22 = local_108;
    if (local_108 != plStack_100) {
      do {
        if (0xf < (ulonglong)plVar22[3]) {
          pvVar24 = (void *)*plVar22;
          pvVar23 = pvVar24;
          if ((0xfff < plVar22[3] + 1U) &&
             (pvVar23 = *(void **)((longlong)pvVar24 + -8),
             0x1f < (ulonglong)((longlong)pvVar24 + (-8 - (longlong)pvVar23)))) goto LAB_18001004e;
          free(pvVar23);
        }
        plVar22[2] = 0;
        plVar22[3] = 0xf;
        *(undefined1 *)plVar22 = 0;
        plVar22 = plVar22 + 6;
      } while (plVar22 != plStack_100);
    }
    plVar22 = local_108;
    if ((0xfff < (ulonglong)(((local_f8 - (longlong)local_108) / 0x30) * 0x30)) &&
       (plVar22 = (longlong *)local_108[-1],
       (undefined1 *)0x1f < (undefined1 *)((longlong)local_108 + (-8 - (longlong)plVar22)))) {
LAB_18001004e:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(plVar22);
    local_108 = (longlong *)0x0;
    plStack_100 = (longlong *)0x0;
    local_f8 = 0;
  }
  if (local_4d0 != (void *)0x0) {
    pvVar24 = local_4d0;
    if (local_4d0 != pvStack_4c8) {
      do {
        plVar22 = *(longlong **)((longlong)pvVar24 + 8);
        if (plVar22 != (longlong *)0x0) {
          LOCK();
          plVar2 = plVar22 + 1;
          lVar12 = *plVar2;
          *(int *)plVar2 = (int)*plVar2 + -1;
          UNLOCK();
          if ((int)lVar12 == 1) {
            (**(code **)*plVar22)(plVar22);
            LOCK();
            piVar1 = (int *)((longlong)plVar22 + 0xc);
            iVar14 = *piVar1;
            *piVar1 = *piVar1 + -1;
            UNLOCK();
            if (iVar14 == 1) {
              (**(code **)(*plVar22 + 8))(plVar22);
            }
          }
        }
        pvVar24 = (void *)((longlong)pvVar24 + 0x10);
      } while (pvVar24 != pvStack_4c8);
    }
    pvVar24 = local_4d0;
    if ((0xfff < (local_4c0 - (longlong)local_4d0 & 0xfffffffffffffff0U)) &&
       (pvVar24 = *(void **)((longlong)local_4d0 + -8),
       0x1f < (ulonglong)((longlong)local_4d0 + (-8 - (longlong)pvVar24)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar24);
    local_4d0 = (void *)0x0;
    pvStack_4c8 = (void *)0x0;
    local_4c0 = 0;
  }
  ArtDoc::ActionGroupCreator::~ActionGroupCreator(local_388);
  plVar22 = plStack_590;
  if (plStack_590 != (longlong *)0x0) {
    LOCK();
    plVar2 = plStack_590 + 1;
    lVar12 = *plVar2;
    *(int *)plVar2 = (int)*plVar2 + -1;
    UNLOCK();
    if ((int)lVar12 == 1) {
      (**(code **)*plStack_590)(plStack_590);
      LOCK();
      piVar1 = (int *)((longlong)plVar22 + 0xc);
      iVar14 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar14 == 1) {
        (**(code **)(*plVar22 + 8))(plVar22);
      }
    }
  }
  return this;
}


/* ============================================================
```
