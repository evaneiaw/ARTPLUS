---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180025150
funcao: GenerateBarcodeObjects
nome: Ghidra `GenerateBarcodeObjects` (namespace demangled)
confianca: alta
xrefs: [0x180023b30, 0x18001e880, 0x18001c4c0, 0x18001e8c0, 0x180025e70, 0x180010470, 0x18001e8d0, 0x180010930, 0x1800298f0, 0x180025fd0, 0x180060ac6, 0x180051190]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# GenerateBarcodeObjects

**Endereço:** `0x180025150`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `Object * __cdecl GenerateBarcodeObjects(jobstr * param_1, BarID param_2, barCode * param_3, int param_4, int param_5, double param_6, double param_7, double param_8, double param_9, ushort param_10, int param_11, int param_12, double param_13, double param_14, int param_15, int param_16, int param_17, int param_18, int param_19, int param_20, int param_21, int param_22, int param_23, int param_24)`  
**Confiança:** alta

## Interpretação

Gera o objeto gráfico do barcode no job (ArtDB): despacha por BarID para DataMatrix::BarECC200::GenerateBarcodePaths ou BarQR::GenerateBarcodePaths, aplica SetBarWidthReduction, SetClearArea/SetClearAreaSize, GenerateCodeString, getFormat (HRI) e monta a seqüência com gronew/patbox/patlin. 24 parâmetros — o pipeline de render real.

## Xrefs

- chamadores: `180023b30 BarcodeCreatorToObject`
- chamados: `18001e880 SetBarWidthReduction; EXTERNAL:000000a4 lispus; 18001c4c0 GenerateBarcodePaths; 18001e8c0 SetClearArea; 180025e70 FUN_180025e70; EXTERNAL:000000ad addontop; EXTERNAL:000000c8 iround; EXTERNAL:0000008e setCreatorTransformation; 180010470 GenerateBarcodePaths; EXTERNAL:0000009a setPaint; 18001e8d0 SetClearAreaSize; 180010930 GenerateCodeString; EXTERNAL:00000098 addontop; 1800298f0 FUN_1800298f0; 180025fd0 FUN_180025fd0; EXTERNAL:000000a6 objext; EXTERNAL:00000099 gronew; 180060ac6 __RTDynamicCast; EXTERNAL:000000aa patbeg; EXTERNAL:000000a7 liscur; EXTERNAL:000000cf muldiv; EXTERNAL:00000096 quebeg; EXTERNAL:0000001c grolintra; EXTERNAL:000000ab patendclo; 180051190 getFormat; EXTERNAL:00000095 ~queryseq; EXTERNAL:0000009b objrem; EXTERNAL:00000085 patlin; EXTERNAL:000000a9 spadel; EXTERNAL:000000ac comnew; EXTERNAL:000000a5 lispop`

## Símbolo demangled (comentário do decompilador)

```
?GenerateBarcodeObjects@@YAPEAVObject@ArtDB@@PEAUjobstr@@W4BarID@@PEBVbarCode@@HHNNNNGHHNNHHHHHHHHHH@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* class ArtDB::Object * __ptr64 __cdecl GenerateBarcodeObjects(struct jobstr * __ptr64,enum
   BarID,class barCode const * __ptr64,int,int,double,double,double,double,unsigned
   short,int,int,double,double,int,int,int,int,int,int,int,int,int,int) */

Object * __cdecl
GenerateBarcodeObjects
          (jobstr *param_1,BarID param_2,barCode *param_3,int param_4,int param_5,double param_6,
          double param_7,double param_8,double param_9,ushort param_10,int param_11,int param_12,
          double param_13,double param_14,int param_15,int param_16,int param_17,int param_18,
          int param_19,int param_20,int param_21,int param_22,int param_23,int param_24)

{
  bool bVar1;
  int iVar2;
  ushort uVar3;
  double dVar4;
  double dVar5;
  int iVar6;
  int iVar7;
  Sequence *pSVar8;
  Path *pPVar9;
  Sequence *pSVar10;
  BarQR *this;
  BarECC200 *pBVar11;
  char *pcVar12;
  int iVar13;
  ulonglong uVar14;
  int iVar15;
  ulonglong in_stack_ffffffffffffff38;
  longlong lVar16;
  undefined8 uVar17;
  uint uVar18;
  
                    /* 0x25150  589
                       ?GenerateBarcodeObjects@@YAPEAVObject@ArtDB@@PEAUjobstr@@W4BarID@@PEBVbarCode@@HHNNNNGHHNNHHHHHHHHHH@Z
                        */
  uVar14 = (ulonglong)(int)param_2;
  _DAT_18009dce0 = 0;
  DAT_18009dce8 = 0;
  pSVar8 = ArtDB::gronew();
  ArtDB::lispus((List *)pSVar8);
  dVar4 = param_13;
  DAT_18009dd94 = param_17;
  DAT_18009dd8c = param_20;
  DAT_18009dd90 = param_21;
  DAT_18009dd00 = param_18;
  DAT_18009dd88 = param_10;
  switch(param_2) {
  case 0:
  case 1:
  case 0x1c:
  case 0x1d:
  case 0x1e:
  case 0x1f:
  case 0x25:
  case 0x26:
  case 0x27:
  case 0x2c:
  case 0x2d:
    bVar1 = false;
    break;
  default:
    bVar1 = true;
  }
  DAT_18009dd74 = param_19 & 2;
  if (!bVar1) {
    DAT_18009dd74 = 0;
  }
  if ((param_2 == 0) || (param_2 == 1)) {
    bVar1 = false;
  }
  else {
    bVar1 = true;
  }
  DAT_18009dd78 = param_19 & 1;
  if (!bVar1) {
    DAT_18009dd78 = 0;
  }
  if ((param_2 == 9) || (param_2 == 0x1a)) {
    bVar1 = true;
  }
  else {
    bVar1 = false;
  }
  DAT_18009dd7c = param_19 & 4;
  if (!bVar1) {
    DAT_18009dd7c = 0;
  }
  if (((param_2 == 0xe) || (param_2 == 0x17)) && ((param_19 & 0x10U) != 0)) {
    DAT_18009dcdf = '\x01';
  }
  else {
    DAT_18009dcdf = '\0';
  }
  switch(param_2) {
  case 0xc:
  case 0xd:
  case 0x10:
  case 0x12:
  case 0x13:
  case 0x14:
  case 0x1b:
    bVar1 = true;
    break;
  default:
    bVar1 = false;
  }
  DAT_18009dd84 = param_19 & 0x80;
  if (!bVar1) {
    DAT_18009dd84 = 0;
  }
  if ((param_2 == 2) && ((param_19 & 0x20U) != 0)) {
    DAT_18009dcec = 1;
    bVar1 = false;
  }
  else {
    DAT_18009dcec = 0;
    if (((param_2 == 6) || (param_2 == 7)) || (param_2 == 0x2b)) {
      bVar1 = true;
    }
    else {
      bVar1 = false;
    }
  }
  DAT_18009dd68 = param_19 & 0x100;
  if (!bVar1) {
    DAT_18009dd68 = 0;
  }
  DAT_18009dd54 = param_22;
  DAT_18009dd98 = param_24;
  DAT_18009dd9c = param_23;
  switch(param_2) {
  case 2:
  case 3:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0x15:
  case 0x16:
  case 0x28:
  case 0x29:
  case 0x2a:
  case 0x2b:
    bVar1 = true;
    break;
  default:
    bVar1 = false;
  }
  DAT_18009dd80 = param_19 & 8;
  if (!bVar1) {
    DAT_18009dd80 = 0;
  }
  DAT_18009a2e0 = ArtSys::iround(param_13 * DAT_1800669b8);
  dVar5 = param_14;
  DAT_18009a2e4 = ArtSys::iround(param_14 * DAT_1800669b8);
  DAT_18009dd14 = 0;
  DAT_18009dd18 = 0;
  DAT_18009dd04 = ArtSys::iround(dVar4 * DAT_1800666f0);
  DAT_18009dd08 = ArtSys::iround(dVar5 * DAT_1800666f0);
  iVar15 = param_16;
  uVar18 = (uint)(in_stack_ffffffffffffff38 >> 0x20);
  DAT_18009dd0c = param_15 / 2;
  _DAT_18009dd10 = param_15 - DAT_18009dd0c;
  DAT_18009dd34 = 0;
  if ((param_2 == 0x1c) || (param_2 - 0x25 < 3)) {
    in_stack_ffffffffffffff38 = in_stack_ffffffffffffff38 & 0xffffffff00000000;
    pBVar11 = (BarECC200 *)
              __RTDynamicCast(param_3,0,&barCode::RTTI_Type_Descriptor,
                              &DataMatrix::BarECC200::RTTI_Type_Descriptor,in_stack_ffffffffffffff38
                             );
    uVar18 = (uint)(in_stack_ffffffffffffff38 >> 0x20);
    if (pBVar11 == (BarECC200 *)0x0) goto LAB_180025d71;
    DataMatrix::BarECC200::GenerateCodeString(pBVar11);
LAB_180025492:
    if ((1 < param_2 - 6) && (param_2 != 0x2b)) goto LAB_1800254a1;
LAB_1800254da:
    iVar13 = DAT_18009dd2c - DAT_18009dd24;
    if ((iVar15 <= iVar13) || (iVar13 < 1)) goto LAB_1800254bf;
    DAT_18009dd34 = iVar13 - iVar15;
    DAT_18009dd2c = DAT_18009dd2c - DAT_18009dd34;
  }
  else {
    if (param_2 != 0x1f) {
      (*(code *)(&PTR_FUN_18006ab40)[uVar14])(param_1,FUN_180028de0,param_3,param_11);
      goto LAB_180025492;
    }
LAB_1800254a1:
    if ((param_2 < 0x1a) && ((0x2000e33U >> (param_2 & 0x1f) & 1) != 0)) goto LAB_1800254da;
LAB_1800254bf:
    if ((iVar15 < 1) || (DAT_18009dd2c - DAT_18009dd24 <= iVar15)) {
      DAT_18009dd34 = 0;
    }
    else {
      DAT_18009dd34 = (DAT_18009dd2c - DAT_18009dd24) - iVar15;
      DAT_18009dd2c = DAT_18009dd2c - DAT_18009dd34;
    }
  }
  DAT_18009dd14 = param_4 - (DAT_18009dd24 + DAT_18009dd2c) / 2;
  DAT_18009dd18 = param_5 - (DAT_18009dd30 + DAT_18009dd28) / 2;
  if (((DAT_18009dd78 != 0) && (param_17 == 0)) &&
     ((0x27 < param_2 || ((0xe090000000U >> (uVar14 & 0x3f) & 1) == 0)))) {
    pPVar9 = ArtDB::patbeg();
    ArtDB::Object::setPaint((Object *)pPVar9,6,false);
    ArtDB::patlin(pPVar9,DAT_18009dd14 + DAT_18009dd24,
                  (DAT_18009dd28 - _DAT_18009dd10) + DAT_18009dd18);
    ArtDB::patlin(pPVar9,DAT_18009dd24 + DAT_18009dd14,DAT_18009dd30 + DAT_18009dd0c + DAT_18009dd18
                 );
    ArtDB::patlin(pPVar9,DAT_18009dd2c + DAT_18009dd14,DAT_18009dd30 + DAT_18009dd0c + DAT_18009dd18
                 );
    ArtDB::patlin(pPVar9,DAT_18009dd2c + DAT_18009dd14,
                  (DAT_18009dd28 - _DAT_18009dd10) + DAT_18009dd18);
    ArtDB::patendclo(pPVar9);
    ArtDB::addontop((List *)pSVar8,(Object *)pPVar9);
  }
  pSVar10 = pSVar8;
  if (0x22 < param_2 - 8) goto switchD_180025697_caseD_b;
  switch(param_2) {
  case 8:
  case 0x15:
  case 0x16:
  case 0x28:
  case 0x29:
  case 0x2a:
    iVar15 = 1;
    goto LAB_1800256b0;
  case 9:
  case 10:
    iVar13 = (DAT_18009dd30 + DAT_18009dd28 >> 1) + DAT_18009dd18;
    iVar15 = DAT_18009dd2c + DAT_18009dd14;
    pcVar12 = (char *)(**(code **)(*(longlong *)param_3 + 0x10))(param_3);
    uVar17 = CONCAT44(uVar18,param_12);
    FUN_180025e70(param_1,(List *)pSVar8,(uint)param_10,param_11,uVar17,pcVar12,iVar15,iVar13,0);
    uVar18 = (uint)((ulonglong)uVar17 >> 0x20);
    break;
  case 0xe:
  case 0x17:
    if (DAT_18009dcdf != '\0') goto switchD_180025697_caseD_f;
    break;
  case 0xf:
  case 0x11:
  case 0x18:
  case 0x19:
  case 0x21:
  case 0x22:
switchD_180025697_caseD_f:
    iVar15 = 0;
LAB_1800256b0:
    FUN_180025fd0(param_1,(List *)pSVar8,(uint)param_10,param_11,param_12,(longlong *)param_3,
                  DAT_18009dd2c + DAT_18009dd14,(DAT_18009dd30 + DAT_18009dd28 >> 1) + DAT_18009dd18
                  ,iVar15);
    break;
  case 0x1a:
    iVar13 = DAT_18009dd2c + DAT_18009dd14;
    iVar15 = (DAT_18009dce0 + DAT_18009dd30 + DAT_18009dd28 >> 1) + DAT_18009dd18;
    goto LAB_1800256fe;
  }
switchD_180025697_caseD_b:
  iVar15 = param_20;
  iVar13 = param_20;
  if ((((param_2 != 0x1c) && (param_2 != 0x26)) && (param_2 != 0x25)) && (param_2 != 0x27)) {
LAB_1800256fe:
    if (param_2 != 0x1f) {
      pSVar10 = ArtDB::comnew();
      ArtDB::Object::setPaint((Object *)pSVar10,(uint)param_10,false);
      ArtDB::lispus((List *)pSVar10);
    }
  }
  DAT_18009dd60 = (SpatialTree *)0x0;
  if (param_17 != 0) {
    iVar6 = ArtSys::muldiv(param_17,12000,0x9ec);
    pPVar9 = ArtDB::patbeg();
    ArtDB::Object::setPaint((Object *)pPVar9,(uint)param_10,false);
    ArtDB::patlin(pPVar9,DAT_18009dd14 + DAT_18009dd24,
                  (DAT_18009dd28 - _DAT_18009dd10) + DAT_18009dd18);
    ArtDB::patlin(pPVar9,DAT_18009dd24 + DAT_18009dd14,DAT_18009dd30 + DAT_18009dd0c + DAT_18009dd18
                 );
    ArtDB::patlin(pPVar9,DAT_18009dd2c + DAT_18009dd14,DAT_18009dd30 + DAT_18009dd0c + DAT_18009dd18
                 );
    ArtDB::patlin(pPVar9,DAT_18009dd2c + DAT_18009dd14,
                  (DAT_18009dd28 - _DAT_18009dd10) + DAT_18009dd18);
    ArtDB::patendclo(pPVar9);
    ArtDB::addontop((List *)pSVar10,(Object *)pPVar9);
    pPVar9 = ArtDB::patbeg();
    ArtDB::Object::setPaint((Object *)pPVar9,(uint)param_10,false);
    ArtDB::patlin(pPVar9,(DAT_18009dd24 - iVar6) + DAT_18009dd14,
                  (DAT_18009dd28 - iVar6) + DAT_18009dd18);
    ArtDB::patlin(pPVar9,(DAT_18009dd24 - iVar6) + DAT_18009dd14,
                  DAT_18009dd30 + DAT_18009dd18 + iVar6);
    ArtDB::patlin(pPVar9,DAT_18009dd2c + DAT_18009dd14 + iVar6,DAT_18009dd30 + DAT_18009dd18 + iVar6
                 );
    ArtDB::patlin(pPVar9,DAT_18009dd2c + DAT_18009dd14 + iVar6,
                  (DAT_18009dd28 - iVar6) + DAT_18009dd18);
    ArtDB::patendclo(pPVar9);
    ArtDB::addontop((List *)pSVar10,(Object *)pPVar9);
    DAT_18009dd74 = 0;
  }
  if ((param_2 == 0x1c) || (param_2 - 0x25 < 3)) {
    lVar16 = (ulonglong)uVar18 << 0x20;
    pBVar11 = (BarECC200 *)
              __RTDynamicCast(param_3,0,&barCode::RTTI_Type_Descriptor,
                              &DataMatrix::BarECC200::RTTI_Type_Descriptor,lVar16);
    if (pBVar11 == (BarECC200 *)0x0) {
LAB_180025d71:
      ArtDB::objrem((Object *)pSVar8);
      return (Object *)0x0;
    }
    *(uint *)(pBVar11 + 0x38) = DAT_18009dd78;
    *(int *)(pBVar11 + 0x3c) = param_15;
    uVar18 = (uint)((ulonglong)lVar16 >> 0x20);
    DataMatrix::BarECC200::GenerateBarcodePaths
              (pBVar11,param_1,(List *)pSVar10,param_4,param_5,(uint)param_10);
  }
  else if (param_2 == 0x1f) {
    lVar16 = (ulonglong)uVar18 << 0x20;
    this = (BarQR *)__RTDynamicCast(param_3,0,&barCode::RTTI_Type_Descriptor,
                                    &BarQR::RTTI_Type_Descriptor,lVar16);
    uVar18 = (uint)((ulonglong)lVar16 >> 0x20);
    if (this == (BarQR *)0x0) goto LAB_180025d71;
    BarQR::SetClearArea(this,DAT_18009dd78 != 0);
    BarQR::SetBarWidthReduction(this,param_15);
    BarQR::SetClearAreaSize(this,param_16);
    BarQR::GenerateBarcodePaths(this,param_1,(List *)pSVar10,param_4,param_5,(uint)param_10);
  }
  else {
    (*(code *)(&PTR_FUN_18006ab40)[uVar14])(param_1,FUN_1800298f0,param_3,param_11);
    ArtDB::lispop();
    ArtDB::addontop((Object *)pSVar10);
    pSVar10 = (Sequence *)ArtDB::liscur();
  }
  uVar3 = DAT_18009dd88;
  iVar2 = DAT_18009dd14;
  iVar7 = DAT_18009a2e4;
  iVar6 = DAT_18009a2e0;
  if (((DAT_18009dd84 != 0) && (param_2 < 0x1c)) && ((0x81d3000U >> (param_2 & 0x1f) & 1) != 0)) {
    DAT_18009dd88 = 2;
    DAT_18009dd14 = (DAT_18009dd14 - DAT_18009dd34) + DAT_18009dd2c + -500;
    DAT_18009a2e4 = DAT_18009a2e4 * 4;
    DAT_18009a2e0 = DAT_18009a2e0 * 2;
    FUN_1800298f0(param_1,(byte *)"0 615 m 900 615 l 0 -160 l -665 -455 l 665 -455 l 0 -160 l t ",
                  param_11);
  }
  DAT_18009a2e0 = iVar6;
  DAT_18009a2e4 = iVar7;
  DAT_18009dd14 = iVar2;
  DAT_18009dd88 = uVar3;
  if (param_2 == 0x1a) {
    iVar7 = barcoupTyp::getFormat((barcoupTyp *)param_3);
    iVar6 = DAT_18009dce8;
    if (iVar7 == 6) {
      iVar13 = DAT_18009dd14 - (*(int *)(param_3 + 0x160) * 12000) / 0x9ec;
    }
    pcVar12 = (char *)(**(code **)(*(longlong *)param_3 + 0x10))(param_3);
    FUN_180025e70(param_1,(List *)pSVar10,(uint)param_10,param_11,CONCAT44(uVar18,param_12),pcVar12,
                  iVar13,iVar15,iVar6);
  }
  if (DAT_18009dd60 != (SpatialTree *)0x0) {
    param_13 = 0.0;
    ArtDB::queryseq::quebeg((queryseq *)&param_13,(List *)DAT_18009dd60,(Object *)0x0);
    while (dVar4 = param_13, param_13 != 0.0) {
      param_13 = *(double *)((longlong)param_13 + 0x28);
      ArtDB::objext((Object *)dVar4);
      ArtDB::addontop((Object *)dVar4);
    }
    ArtDB::spadel(DAT_18009dd60);
    DAT_18009dd60 = (SpatialTree *)0x0;
    ArtDB::queryseq::~queryseq((queryseq *)&param_13);
  }
  ArtDB::lispop();
  pSVar10 = grolintra(param_1,(Object *)pSVar8,param_4,param_5,0,0,param_6,param_7,param_8,param_9,
                      true,false);
  ArtDB::Object::setCreatorTransformation
            ((Object *)pSVar10,param_4,param_5,param_6,param_7,param_8,param_9);
  ArtDB::objrem((Object *)pSVar8);
  return (Object *)pSVar10;
}


```
