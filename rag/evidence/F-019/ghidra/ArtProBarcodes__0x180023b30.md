---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180023b30
funcao: BarcodeCreatorToObject
nome: Ghidra `BarcodeCreatorToObject` (namespace demangled)
confianca: alta
xrefs: [0x180013aa0, 0x1800170b0, 0x18001c900, 0x18001c950, 0x180025150, 0x18001c940]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# BarcodeCreatorToObject

**Endereço:** `0x180023b30`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `Object * __cdecl BarcodeCreatorToObject(barCreator * param_1, ushort param_2, int param_3, int param_4, CreatorMatrix * param_5)`  
**Confiança:** alta

## Interpretação

Converte um barCreator const& em ArtDB::Object: lê GetBarWidthReduction/GetClearArea/GetClearAreaSize, lê a CreatorMatrix e chama GenerateBarcodeObjects. É a ponte entre o criador (symbology + parâmetros) e a geometria produzida.

## Xrefs

- chamadores: `180013aa0 barCodeCheckOutlines; 1800170b0 ParameterUpdate`
- chamados: `18001c900 GetBarWidthReduction; 18001c950 GetClearAreaSize; EXTERNAL:000000cf muldiv; 180025150 GenerateBarcodeObjects; 18001c940 GetClearArea`

## Símbolo demangled (comentário do decompilador)

```
?BarcodeCreatorToObject@@YAPEAVObject@ArtDB@@AEBVbarCreator@@GHHAEBVCreatorMatrix@2@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* class ArtDB::Object * __ptr64 __cdecl BarcodeCreatorToObject(class barCreator const &
   __ptr64,unsigned short,int,int,class ArtDB::CreatorMatrix const & __ptr64) */

Object * __cdecl
BarcodeCreatorToObject
          (barCreator *param_1,ushort param_2,int param_3,int param_4,CreatorMatrix *param_5)

{
  double dVar1;
  double dVar2;
  double dVar3;
  double dVar4;
  barCreator bVar5;
  int iVar6;
  int iVar7;
  jobstr *pjVar8;
  bool bVar9;
  Object *pOVar10;
  uint uVar11;
  longlong lVar12;
  BarQR *this;
  BarID BVar13;
  double dVar14;
  double dVar15;
  int iVar16;
  int iVar17;
  uint uVar18;
  int iVar19;
  int iVar20;
  int iVar21;
  int iVar22;
  int iVar23;
  int iVar24;
  
                    /* 0x23b30  530
                       ?BarcodeCreatorToObject@@YAPEAVObject@ArtDB@@AEBVbarCreator@@GHHAEBVCreatorMatrix@2@@Z
                        */
  bVar5 = param_1[9];
  pOVar10 = (Object *)0x0;
  pjVar8 = *(jobstr **)(param_1 + 0x30);
  iVar6 = *(int *)(param_5 + 0x20);
  iVar7 = *(int *)(param_5 + 0x24);
  dVar1 = *(double *)param_5;
  dVar2 = *(double *)(param_5 + 8);
  dVar3 = *(double *)(param_5 + 0x10);
  dVar4 = *(double *)(param_5 + 0x18);
  if (0x2d < (byte)bVar5) {
    return (Object *)0x0;
  }
  BVar13 = (BarID)(byte)bVar5;
  dVar15 = _UNK_1800755f8;
  dVar14 = _DAT_1800755f0;
  switch(bVar5) {
  case (barCreator)0x0:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar21 = *(int *)(lVar12 + 0x38);
    iVar20 = *(int *)(lVar12 + 0x34);
    iVar19 = (int)*(char *)(lVar12 + 0x3c);
    uVar18 = -(uint)(*(char *)(lVar12 + 0x3d) != '\0') & 0x1e0;
    iVar17 = ArtSys::muldiv(0x65e,12000,0x9ec);
    this = (BarQR *)(lVar12 + 0x10);
    iVar17 = *(int *)(lVar12 + 0x30) - iVar17;
    iVar16 = *(int *)(lVar12 + 0x2c);
    BVar13 = 0;
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    uVar11 = 0;
    dVar14 = (double)*(int *)(lVar12 + 0x28) / DAT_1800669b8;
    dVar15 = dVar14;
    goto LAB_180025052;
  case (barCreator)0x1:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar21 = *(int *)(lVar12 + 0x38);
    iVar20 = *(int *)(lVar12 + 0x34);
    iVar19 = (int)*(char *)(lVar12 + 0x3c);
    uVar18 = -(uint)(*(char *)(lVar12 + 0x3d) != '\0') & 0x1e0;
    iVar17 = ArtSys::muldiv(0x65e,12000,0x9ec);
    this = (BarQR *)(lVar12 + 0x10);
    BVar13 = 1;
    iVar17 = *(int *)(lVar12 + 0x30) - iVar17;
    iVar16 = *(int *)(lVar12 + 0x2c);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    uVar11 = 0;
    dVar14 = (double)*(int *)(lVar12 + 0x28) / DAT_1800669b8;
    dVar15 = dVar14;
    goto LAB_180025052;
  case (barCreator)0x2:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    dVar14 = (double)*(int *)(lVar12 + 0x40) / DAT_1800659d0;
    uVar11 = (int)*(char *)(lVar12 + 0x4d) +
             ((int)*(char *)(lVar12 + 0x4c) +
             ((int)*(char *)(lVar12 + 0x4e) + (uint)*(byte *)(lVar12 + 0x50) * 4) * 4) * 2;
    iVar19 = (int)*(char *)(lVar12 + 0x4f);
    BVar13 = 2;
    iVar17 = *(int *)(lVar12 + 0x48);
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x44);
    dVar15 = dVar14;
    break;
  case (barCreator)0x3:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    uVar11 = (int)*(char *)(lVar12 + 0x2d) +
             ((int)*(char *)(lVar12 + 0x2c) + *(char *)(lVar12 + 0x2e) * 4) * 2;
    iVar19 = (int)*(char *)(lVar12 + 0x2f);
    BVar13 = 3;
    dVar14 = (double)*(int *)(lVar12 + 0x20) / DAT_1800659d0;
    iVar17 = *(int *)(lVar12 + 0x28);
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x24);
    dVar15 = dVar14;
    break;
  case (barCreator)0x4:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    uVar11 = (int)*(char *)(lVar12 + 0x2d) + *(char *)(lVar12 + 0x2c) * 2;
    iVar19 = (int)*(char *)(lVar12 + 0x2e);
    BVar13 = 4;
    iVar17 = *(int *)(lVar12 + 0x28);
    uVar18 = 0;
    dVar14 = (double)*(int *)(lVar12 + 0x20) / DAT_1800659d0;
    iVar16 = *(int *)(lVar12 + 0x24);
    dVar15 = dVar14;
    break;
  case (barCreator)0x5:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    uVar11 = (int)*(char *)(lVar12 + 0x35) +
             ((int)*(char *)(lVar12 + 0x34) + *(char *)(lVar12 + 0x36) * 4) * 2;
    iVar19 = (int)*(char *)(lVar12 + 0x37);
    BVar13 = 5;
    dVar14 = (double)*(int *)(lVar12 + 0x28) / DAT_1800659d0;
    iVar17 = *(int *)(lVar12 + 0x30);
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x2c);
    dVar15 = dVar14;
    break;
  case (barCreator)0x6:
  case (barCreator)0x2b:
    lVar12 = *(longlong *)(param_1 + 0x40);
    this = (BarQR *)(lVar12 + 0x10);
    dVar14 = (double)*(int *)(lVar12 + 0x30) / DAT_1800659d0;
    uVar11 = (int)*(char *)(lVar12 + 0x3d) +
             ((int)*(char *)(lVar12 + 0x3c) +
             (*(char *)(lVar12 + 0x48) * 0x20 + (int)*(char *)(lVar12 + 0x3e)) * 4) * 2;
    iVar19 = (int)*(char *)(lVar12 + 0x3f);
    iVar24 = *(int *)(lVar12 + 0x44);
    iVar23 = *(int *)(lVar12 + 0x40);
    iVar17 = *(int *)(lVar12 + 0x38);
    iVar22 = 0;
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x34);
    dVar15 = dVar14;
    break;
  case (barCreator)0x7:
    lVar12 = *(longlong *)(param_1 + 0x40);
    this = (BarQR *)(lVar12 + 0x10);
    dVar14 = (double)*(int *)(lVar12 + 0x20) / DAT_1800659d0;
    uVar11 = (int)*(char *)(lVar12 + 0x2d) +
             ((int)*(char *)(lVar12 + 0x2c) +
             (*(char *)(lVar12 + 0x38) * 0x20 + (int)*(char *)(lVar12 + 0x2e)) * 4) * 2;
    iVar19 = (int)*(char *)(lVar12 + 0x2f);
    iVar24 = *(int *)(lVar12 + 0x34);
    iVar23 = *(int *)(lVar12 + 0x30);
    iVar17 = *(int *)(lVar12 + 0x28);
    iVar22 = 0;
    BVar13 = 7;
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x24);
    dVar15 = dVar14;
    break;
  case (barCreator)0x8:
  case (barCreator)0x15:
  case (barCreator)0x16:
    lVar12 = *(longlong *)(param_1 + 0x40);
    if (*(int *)(lVar12 + 0x20) == 0) {
      dVar15 = DAT_1800755a0;
      dVar14 = DAT_1800755a8;
    }
    else {
      dVar15 = DAT_1800755b0;
      dVar14 = DAT_1800755b8;
      if (*(int *)(lVar12 + 0x20) == 2) {
        dVar15 = DAT_1800755c0;
        dVar14 = DAT_1800755c8;
      }
    }
    uVar11 = (int)*(char *)(lVar12 + 0x2d) +
             ((int)*(char *)(lVar12 + 0x2c) + *(char *)(lVar12 + 0x2e) * 4) * 2;
    iVar17 = *(int *)(lVar12 + 0x28);
    iVar16 = *(int *)(lVar12 + 0x24);
    goto LAB_180024a0b;
  case (barCreator)0x9:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x25) +
             ((int)*(char *)(lVar12 + 0x24) + *(char *)(lVar12 + 0x26) * 4 + 2) * 2;
    iVar17 = *(int *)(lVar12 + 0x20);
    BVar13 = 9;
    dVar14 = (double)*(int *)(lVar12 + 0x18) / DAT_1800659d0;
    iVar19 = 0;
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x1c);
    this = *(BarQR **)(lVar12 + 0x10);
    dVar15 = dVar14;
    break;
  case (barCreator)0xa:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x25) +
             ((int)*(char *)(lVar12 + 0x24) + *(char *)(lVar12 + 0x26) * 4) * 2;
    iVar17 = *(int *)(lVar12 + 0x20);
    BVar13 = 10;
    dVar14 = (double)*(int *)(lVar12 + 0x18) / DAT_1800659d0;
    iVar19 = 0;
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x1c);
    this = *(BarQR **)(lVar12 + 0x10);
    dVar15 = dVar14;
    break;
  case (barCreator)0xb:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    iVar19 = (int)*(char *)(lVar12 + 0x4f);
    uVar11 = (int)*(char *)(lVar12 + 0x4d) + *(char *)(lVar12 + 0x4c) * 2;
    iVar17 = *(int *)(lVar12 + 0x48);
    BVar13 = 0xb;
    uVar18 = -(uint)(*(char *)(lVar12 + 0x4e) != '\0') & 0x1e0;
    iVar16 = *(int *)(lVar12 + 0x44);
    dVar14 = (double)*(int *)(lVar12 + 0x40) / DAT_1800669b8;
    dVar15 = dVar14;
    break;
  case (barCreator)0xc:
  case (barCreator)0xd:
  case (barCreator)0x1b:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = (*(int *)(lVar12 + 0x40) * 0x6338) / 12000;
    dVar14 = ((double)*(int *)(lVar12 + 0x3c) * _DAT_1800755d0) / DAT_1800666f0;
    uVar11 = (int)*(char *)(lVar12 + 0x47) +
             (*(char *)(lVar12 + 0x49) * 0x40 + (int)*(char *)(lVar12 + 0x46)) * 2;
    iVar19 = 0;
    iVar16 = 0;
    dVar15 = (double)*(int *)(lVar12 + 0x38) / DAT_1800669b8;
    goto LAB_18002501a;
  case (barCreator)0xe:
  case (barCreator)0x17:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0xa1) +
             ((int)*(char *)(lVar12 + 0xa0) + *(char *)(lVar12 + 0xa3) * 8) * 2;
    iVar19 = 0;
    BVar13 = 0xe;
    if (*(char *)(lVar12 + 0xa2) != '\0') {
      BVar13 = 0x17;
    }
    iVar16 = 0;
    dVar14 = ((double)*(int *)(lVar12 + 0x9c) * _DAT_1800755d0) / DAT_1800666f0;
    dVar15 = (double)*(int *)(lVar12 + 0x98) / DAT_1800669b8;
    goto LAB_18002501a;
  case (barCreator)0xf:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x31) + *(char *)(lVar12 + 0x30) * 2;
    BVar13 = 0xf;
    iVar19 = 0;
    iVar16 = 0;
    dVar15 = (double)*(int *)(lVar12 + 0x28) / DAT_1800669b8;
    dVar14 = ((double)*(int *)(lVar12 + 0x2c) * _DAT_1800755d0) / DAT_1800666f0;
    goto LAB_18002501a;
  case (barCreator)0x10:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x39) +
             (*(char *)(lVar12 + 0x3b) * 0x40 + (int)*(char *)(lVar12 + 0x38)) * 2;
    BVar13 = 0x10;
    iVar19 = 0;
    iVar16 = 0;
    dVar15 = (double)*(int *)(lVar12 + 0x30) / DAT_1800669b8;
    dVar14 = ((double)*(int *)(lVar12 + 0x34) * _DAT_1800755d0) / DAT_1800666f0;
    goto LAB_18002501a;
  case (barCreator)0x11:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x31) + *(char *)(lVar12 + 0x30) * 2;
    BVar13 = 0x11;
    iVar19 = 0;
    iVar16 = 0;
    dVar15 = (double)*(int *)(lVar12 + 0x28) / DAT_1800669b8;
    dVar14 = ((double)*(int *)(lVar12 + 0x2c) * _DAT_1800755d0) / DAT_1800666f0;
    goto LAB_18002501a;
  case (barCreator)0x12:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = (*(int *)(lVar12 + 0x38) * 0x6338) / 12000;
    dVar14 = ((double)*(int *)(lVar12 + 0x34) * _DAT_1800755d0) / DAT_1800666f0;
    BVar13 = 0x12;
    uVar11 = (int)*(char *)(lVar12 + 0x3d) +
             (*(char *)(lVar12 + 0x3f) * 0x40 + (int)*(char *)(lVar12 + 0x3c)) * 2;
    iVar19 = 0;
    iVar16 = 0;
    dVar15 = (double)*(int *)(lVar12 + 0x30) / DAT_1800669b8;
    goto LAB_18002501a;
  case (barCreator)0x13:
    lVar12 = *(longlong *)(param_1 + 0x40);
    uVar11 = (int)*(char *)(lVar12 + 0x41) +
             (*(char *)(lVar12 + 0x43) * 0x40 + (int)*(char *)(lVar12 + 0x40)) * 2;
    BVar13 = 0x13;
    iVar16 = 0;
    dVar14 = _DAT_180075600;
    dVar15 = _UNK_180075608;
    goto LAB_180025015;
  case (barCreator)0x14:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x45) +
             (*(char *)(lVar12 + 0x47) * 0x40 + (int)*(char *)(lVar12 + 0x44)) * 2;
    BVar13 = 0x14;
    iVar19 = 0;
    dVar14 = ((double)*(int *)(lVar12 + 0x40) * _DAT_1800755d0) / DAT_1800666f0;
    iVar16 = 0;
    dVar15 = DAT_1800659d0;
    goto LAB_18002501a;
  case (barCreator)0x18:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x39) + *(char *)(lVar12 + 0x38) * 2;
    BVar13 = 0x18;
    iVar19 = 0;
    iVar16 = 0;
    dVar14 = ((double)*(int *)(lVar12 + 0x34) * _DAT_1800755d0) / DAT_1800666f0;
    dVar15 = (double)*(int *)(lVar12 + 0x30) / DAT_1800669b8;
    goto LAB_18002501a;
  case (barCreator)0x19:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    uVar11 = (int)*(char *)(lVar12 + 0x3d) + *(char *)(lVar12 + 0x3c) * 2;
    iVar17 = *(int *)(lVar12 + 0x38);
    BVar13 = 0x19;
    iVar19 = 0;
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x34);
    dVar14 = (double)*(int *)(lVar12 + 0x30) / DAT_1800659d0;
    dVar15 = dVar14;
    break;
  case (barCreator)0x1a:
    lVar12 = *(longlong *)(param_1 + 0x40);
    this = (BarQR *)(lVar12 + 0x10);
    uVar11 = (int)*(char *)(lVar12 + 0x18d) + (*(char *)(lVar12 + 0x18c) + 2) * 2;
    iVar24 = *(int *)(lVar12 + 0x194);
    dVar14 = (double)*(int *)(lVar12 + 0x180) / DAT_1800659d0;
    iVar23 = *(int *)(lVar12 + 400);
    iVar17 = *(int *)(lVar12 + 0x188);
    iVar22 = 0;
    BVar13 = 0x1a;
    iVar19 = 1;
    uVar18 = 0;
    iVar16 = *(int *)(lVar12 + 0x184);
    dVar15 = dVar14;
    break;
  default:
    lVar12 = *(longlong *)(param_1 + 0x40);
    uVar11 = *(uint *)(lVar12 + 0x48);
    iVar16 = *(int *)(lVar12 + 0x4c);
    BVar13 = (uint)(byte)bVar5;
    dVar14 = 0.0;
    dVar15 = 0.0;
LAB_180025015:
    iVar22 = 0;
    iVar19 = 0;
    goto LAB_18002501a;
  case (barCreator)0x1d:
    lVar12 = *(longlong *)(param_1 + 0x40);
    BVar13 = 0x1d;
    iVar24 = 0;
    iVar23 = 0;
    uVar11 = *(uint *)(lVar12 + 0x28);
    this = (BarQR *)(lVar12 + 0x10);
    iVar22 = 0;
    iVar16 = *(int *)(lVar12 + 0x2c);
    iVar19 = 0;
    uVar18 = 0;
    iVar17 = 0;
    break;
  case (barCreator)0x1e:
    lVar12 = *(longlong *)(param_1 + 0x40);
    BVar13 = 0x1e;
    iVar24 = 0;
    iVar23 = 0;
    uVar11 = *(uint *)(lVar12 + 0x28);
    this = (BarQR *)(lVar12 + 0x10);
    iVar22 = 0;
    iVar16 = *(int *)(lVar12 + 0x2c);
    iVar19 = 0;
    uVar18 = 0;
    iVar17 = 0;
    break;
  case (barCreator)0x1f:
    this = (BarQR *)(*(longlong *)(param_1 + 0x40) + 0x10);
    bVar9 = BarQR::GetClearArea(this);
    iVar17 = BarQR::GetClearAreaSize(this);
    iVar16 = BarQR::GetBarWidthReduction(this);
    iVar24 = 0;
    iVar23 = 0;
    BVar13 = 0x1f;
    iVar22 = 0;
    uVar11 = (uint)bVar9;
    iVar19 = 0;
    uVar18 = 0;
    dVar14 = 0.0;
    dVar15 = 0.0;
    break;
  case (barCreator)0x20:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x39) + *(char *)(lVar12 + 0x38) * 2;
    iVar19 = (int)*(char *)(lVar12 + 0x3a);
    BVar13 = 0x20;
    iVar16 = 0;
    dVar14 = ((double)*(int *)(lVar12 + 0x34) * _DAT_1800755d0) / DAT_1800666f0;
    dVar15 = (double)*(int *)(lVar12 + 0x30) / DAT_1800669b8;
    goto LAB_18002501a;
  case (barCreator)0x21:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x31) + *(char *)(lVar12 + 0x30) * 2;
    BVar13 = 0x21;
    iVar19 = 0;
    iVar16 = 0;
    dVar14 = ((double)*(int *)(lVar12 + 0x2c) * _DAT_1800755d0) / DAT_1800666f0;
    dVar15 = (double)*(int *)(lVar12 + 0x28) / DAT_1800669b8;
    goto LAB_18002501a;
  case (barCreator)0x22:
    lVar12 = *(longlong *)(param_1 + 0x40);
    iVar22 = 0;
    uVar11 = (int)*(char *)(lVar12 + 0x31) + *(char *)(lVar12 + 0x30) * 2;
    BVar13 = 0x22;
    iVar19 = 0;
    iVar16 = 0;
    dVar14 = ((double)*(int *)(lVar12 + 0x2c) * _DAT_1800755d0) / DAT_1800666f0;
    dVar15 = (double)*(int *)(lVar12 + 0x28) / DAT_1800669b8;
LAB_18002501a:
    iVar24 = 0;
    iVar23 = 0;
    uVar18 = 0;
    iVar17 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    break;
  case (barCreator)0x23:
  case (barCreator)0x24:
    goto switchD_180023bd0_caseD_23;
  case (barCreator)0x28:
  case (barCreator)0x29:
  case (barCreator)0x2a:
    lVar12 = *(longlong *)(param_1 + 0x40);
    if (*(int *)(lVar12 + 0x28) == 0) {
      dVar15 = DAT_1800755a0;
      dVar14 = DAT_1800755a8;
    }
    else {
      dVar15 = DAT_1800755b0;
      dVar14 = DAT_1800755b8;
      if (*(int *)(lVar12 + 0x28) == 2) {
        dVar15 = DAT_1800755c0;
        dVar14 = DAT_1800755c8;
      }
    }
    uVar11 = (int)*(char *)(lVar12 + 0x35) +
             ((int)*(char *)(lVar12 + 0x34) + *(char *)(lVar12 + 0x36) * 4) * 2;
    iVar17 = *(int *)(lVar12 + 0x30);
    iVar16 = *(int *)(lVar12 + 0x2c);
LAB_180024a0b:
    iVar24 = 0;
    iVar23 = 0;
    iVar22 = 0;
    iVar19 = 0;
    uVar18 = 0;
    this = (BarQR *)(lVar12 + 0x10);
    break;
  case (barCreator)0x2c:
    lVar12 = *(longlong *)(param_1 + 0x40);
    BVar13 = 0x2c;
    iVar24 = 0;
    iVar23 = 0;
    uVar11 = *(uint *)(lVar12 + 0x68);
    this = (BarQR *)(lVar12 + 0x10);
    iVar22 = 0;
    iVar16 = *(int *)(lVar12 + 0x6c);
    iVar19 = 0;
    uVar18 = 0;
    iVar17 = 0;
    break;
  case (barCreator)0x2d:
    lVar12 = *(longlong *)(param_1 + 0x40);
    BVar13 = 0x2d;
    iVar24 = 0;
    iVar23 = 0;
    uVar11 = *(uint *)(lVar12 + 0x68);
    this = (BarQR *)(lVar12 + 0x10);
    iVar22 = 0;
    iVar16 = *(int *)(lVar12 + 0x6c);
    iVar19 = 0;
    uVar18 = 0;
    iVar17 = 0;
  }
  iVar21 = 0;
  iVar20 = 0;
LAB_180025052:
  pOVar10 = GenerateBarcodeObjects
                      (pjVar8,BVar13,(barCode *)this,iVar6,iVar7,dVar1,dVar2,dVar3,dVar4,param_2,
                       param_3,param_4,dVar14,dVar15,iVar16,iVar17,uVar18,iVar19,uVar11,iVar20,
                       iVar21,iVar22,iVar23,iVar24);
switchD_180023bd0_caseD_23:
  return pOVar10;
}


```
