---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180010470
funcao: DataMatrix::BarECC200::GenerateBarcodePaths
nome: Ghidra `BarECC200` (namespace demangled)
confianca: alta
xrefs: [0x180025150, 0x180060b02, 0x1800109d0, 0x180010250, 0x180060afc]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# DataMatrix::BarECC200::GenerateBarcodePaths

**Endereço:** `0x180010470`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `int __thiscall GenerateBarcodePaths(jobstr * param_1, List * param_2, int param_3, int param_4, int param_5)`  
**Confiança:** alta

## Interpretação

Gera os caminhos vetoriais do DataMatrix ECC200: usa GenerateMappingMatrix, FillBitmap, patbox/setPaint/SpreadChokeWrapper e iround, com ceil/floor para o grid de módulos. Recebe jobstr, ArtDB::List e três ints (provavelmente largura/altura/redução).

## Xrefs

- chamadores: `180025150 GenerateBarcodeObjects`
- chamados: `EXTERNAL:00000099 gronew; 180060b02 floor; 1800109d0 GenerateMappingMatrix; EXTERNAL:0000002c patbox; 180010250 FillBitmap; EXTERNAL:0000009a setPaint; EXTERNAL:0000002b SpreadChokeWrapper; EXTERNAL:00000098 addontop; EXTERNAL:000000cd debug; 180060afc ceil; EXTERNAL:000000c8 iround; EXTERNAL:0000009b objrem`

## Símbolo demangled (comentário do decompilador)

```
?GenerateBarcodePaths@BarECC200@DataMatrix@@QEBAHPEAUjobstr@@PEAVList@ArtDB@@HHH@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: int __cdecl DataMatrix::BarECC200::GenerateBarcodePaths(struct jobstr * __ptr64,class
   ArtDB::List * __ptr64,int,int,int)const __ptr64 */

int __thiscall
DataMatrix::BarECC200::GenerateBarcodePaths
          (BarECC200 *this,jobstr *param_1,List *param_2,int param_3,int param_4,int param_5)

{
  double dVar1;
  double dVar2;
  double dVar3;
  int iVar4;
  int iVar5;
  Path *pPVar6;
  Sequence *this_00;
  int iVar7;
  int iVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  double dVar13;
  double dVar14;
  double dVar15;
  double dVar16;
  Sequence *local_res8;
  jobstr *local_res10;
  List *local_res18;
  int local_res20;
  Object *local_c8 [17];
  
                    /* 0x10470  590
                       ?GenerateBarcodePaths@BarECC200@DataMatrix@@QEBAHPEAUjobstr@@PEAVList@ArtDB@@HHH@Z
                        */
  local_res10 = param_1;
  local_res18 = param_2;
  local_res20 = param_3;
  if (*(int *)(this + 0x2c) == 0) {
    ArtSys::debug("Unknown symbol size");
  }
  if (*(int *)(this + 0x88) != 1) {
    ArtSys::debug("Datamatrix::GenerateBarcodePaths: No codestring");
    return 3;
  }
  iVar11 = 0x1274;
  if (*(int *)(this + 0x2c) != 0) {
    iVar11 = *(int *)(this + 0x2c);
  }
  GenerateMappingMatrix(this);
  FillBitmap(this);
  *(undefined4 *)(this + 0x88) = 2;
  if (*(int *)(this + 0x38) != 0) {
    iVar4 = *(int *)(this + 0x3c) / 2;
    dVar3 = (double)iVar11;
    dVar1 = (double)iVar4;
    dVar14 = (double)*(int *)(this + 0x5c) * dVar3 * _DAT_180066240;
    dVar16 = (double)*(int *)(this + 0x60) * dVar3 * _DAT_180066240;
    dVar2 = (double)(*(int *)(this + 0x3c) - iVar4);
    dVar13 = ceil(dVar14);
    dVar14 = floor(dVar14);
    dVar15 = ceil(dVar16);
    dVar16 = floor(dVar16);
    pPVar6 = patbox(param_1,(int)((((double)param_3 - dVar16) - dVar3) + dVar2),
                    (int)((dVar15 + (double)param_3 + dVar3) - dVar1),
                    (int)((((double)param_4 - dVar14) - dVar3) + dVar2),
                    (int)((dVar13 + (double)param_4 + dVar3) - dVar1));
    ArtDB::Object::setPaint((Object *)pPVar6,6,false);
    ArtDB::addontop(param_2,(Object *)pPVar6);
    param_3 = local_res20;
  }
  iVar4 = ArtSys::iround((double)((iVar11 * *(int *)(this + 0x60)) / 2));
  iVar4 = param_3 - iVar4;
  local_res20 = iVar4;
  iVar5 = ArtSys::iround((double)((iVar11 * *(int *)(this + 0x5c)) / 2));
  local_res8 = ArtDB::gronew();
  iVar12 = 0;
  if (0 < *(int *)(this + 0x60)) {
    do {
      iVar10 = *(int *)(this + 0x5c);
      iVar8 = 0;
      if (0 < iVar10) {
        do {
          iVar9 = 0;
          if (iVar8 < iVar10) {
            iVar7 = iVar8;
            do {
              if (*(char *)((longlong)(iVar7 + iVar10 * iVar12) + *(longlong *)(this + 0x80)) ==
                  '\0') break;
              iVar9 = iVar9 + 1;
              iVar7 = iVar7 + 1;
            } while (iVar7 < iVar10);
            if (iVar9 != 0) {
              pPVar6 = patbox(local_res10,iVar12 * iVar11 + iVar4,(iVar12 + 1) * iVar11 + iVar4,
                              iVar8 * iVar11 + (param_4 - iVar5),
                              (iVar9 + iVar8) * iVar11 + (param_4 - iVar5));
              ArtDB::Object::setPaint((Object *)pPVar6,param_5 & 0xffff,false);
              ArtDB::addontop((List *)local_res8,(Object *)pPVar6);
              iVar4 = local_res20;
              if (1 < iVar9) {
                iVar8 = iVar9 + iVar8 + -1;
              }
            }
          }
          iVar10 = *(int *)(this + 0x5c);
          iVar8 = iVar8 + 1;
        } while (iVar8 < iVar10);
      }
      iVar12 = iVar12 + 1;
    } while (iVar12 < *(int *)(this + 0x60));
    param_2 = local_res18;
  }
  dVar14 = DAT_180066250;
  local_c8[0] = (Object *)
                ArtProLib::SpreadChokeWrapper
                          ((Object **)&local_res8,1,10,0,3,0,DAT_180066250,-1,false,false,0,0);
  if (local_c8[0] != (Object *)0x0) {
    this_00 = ArtProLib::SpreadChokeWrapper
                        (local_c8,0,*(int *)(this + 0x3c) / 2 + 10,0,3,0,dVar14,-1,false,false,0,0);
    ArtDB::objrem(local_c8[0]);
    if (this_00 != (Sequence *)0x0) {
      ArtDB::objrem((Object *)local_res8);
      local_res8 = this_00;
      ArtDB::Object::setPaint((Object *)this_00,param_5 & 0xffff,false);
    }
  }
  ArtDB::addontop(param_2,(Object *)local_res8);
  return 0;
}


```
