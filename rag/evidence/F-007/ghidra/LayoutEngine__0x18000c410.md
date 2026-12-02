---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x18000c410
nome: MakeSimpleGridLayout
assinatura: "bool MakeSimpleGridLayout(LayoutEngine * this)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x18000c410"
---

# LayoutEngine :: MakeSimpleGridLayout @ 0x18000c410

## Xrefs de entrada

- 1800719e4  DATA  from <data>
- 18007e984  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 18000c22f  UNCONDITIONAL_CALL  from MakeGridLayout @ 18000c1f0

## Callees

- 1800020e0  VectorPath
- 180007470  FUN_180007470
- 18001c4f0  GridStation
- 18001c550  ~GridStation
- 18001c580  SetRotation
- EXTERNAL:00000009  GetCellNumbersX
- EXTERNAL:0000000a  GetCellNumbersY
- EXTERNAL:0000000b  GetCellGapX
- EXTERNAL:0000000c  GetCellGapY
- EXTERNAL:0000000d  GetCellRotation
- EXTERNAL:00000011  GetActualCellSizeY
- EXTERNAL:00000012  GetActualCellSizeX
- EXTERNAL:00000013  GetSecondFillingSequence
- EXTERNAL:00000014  GetFirstFillingSequence

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* private: bool __cdecl LayoutEngine::LayoutEngine::MakeSimpleGridLayout(void) __ptr64 */

bool __thiscall LayoutEngine::LayoutEngine::MakeSimpleGridLayout(LayoutEngine *this)

{
  GridParameters *this_00;
  Rotation RVar1;
  int iVar2;
  int iVar3;
  FillingSequence FVar4;
  FillingSequence FVar5;
  int iVar6;
  int iVar7;
  __int64 *p_Var8;
  int iVar9;
  int iVar10;
  double dVar11;
  double dVar12;
  double dVar13;
  double dVar14;
  int local_res8;
  int local_res10;
  int local_res18;
  GridStation local_268 [8];
  undefined8 local_260;
  int local_258;
  undefined4 local_254;
  int local_250;
  int local_24c;
  undefined1 local_248;
  double local_240;
  double dStack_238;
  undefined8 local_230;
  VectorPath local_228 [72];
  VectorPath local_1e0 [72];
  int local_198;
  int local_194;
  GridStation local_190 [8];
  undefined8 local_188;
  int local_180;
  undefined4 local_17c;
  int local_178;
  int local_174;
  undefined1 local_170;
  double local_168;
  double dStack_160;
  undefined8 local_158;
  VectorPath local_150 [72];
  VectorPath local_108 [72];
  undefined8 local_c0 [16];
  
                    /* 0xc410  236  ?MakeSimpleGridLayout@LayoutEngine@1@AEAA_NXZ */
  this_00 = (GridParameters *)(this + 0x18);
  dVar11 = LayoutParameters::GridParameters::GetActualCellSizeX(this_00);
  dVar12 = LayoutParameters::GridParameters::GetActualCellSizeY(this_00);
  dVar13 = LayoutParameters::GridParameters::GetCellGapX(this_00);
  dVar14 = LayoutParameters::GridParameters::GetCellGapY(this_00);
  RVar1 = LayoutParameters::GridParameters::GetCellRotation(this_00);
  iVar2 = LayoutParameters::GridParameters::GetCellNumbersY(this_00);
  iVar3 = LayoutParameters::GridParameters::GetCellNumbersX(this_00);
  p_Var8 = *(__int64 **)this;
  if (0 < iVar3 * iVar2) {
    local_res18 = 0;
    local_res10 = 0;
    iVar9 = 0;
    local_res8 = (int)this;
    iVar10 = local_res8;
    do {
      while (((int)p_Var8[1] < 1 || (local_res10 < (int)p_Var8[1]))) {
        FVar4 = LayoutParameters::GridParameters::GetFirstFillingSequence(this_00);
        FVar5 = LayoutParameters::GridParameters::GetSecondFillingSequence(this_00);
        iVar6 = LayoutParameters::GridParameters::GetCellNumbersX(this_00);
        iVar7 = LayoutParameters::GridParameters::GetCellNumbersY(this_00);
        if (FVar4 == 0) {
          iVar10 = iVar9 % iVar6;
LAB_18000c5e6:
          local_res8 = iVar9 / iVar6;
          if (FVar5 == 3) {
            local_res8 = (iVar7 - local_res8) + -1;
          }
        }
        else {
          if (FVar4 == 1) {
            iVar10 = (iVar6 - iVar9 % iVar6) + -1;
            goto LAB_18000c5e6;
          }
          if (FVar4 == 2) {
            local_res8 = iVar9 % iVar7;
LAB_18000c5bd:
            iVar10 = iVar9 / iVar7;
            if (FVar5 == 1) {
              iVar10 = (iVar6 - iVar10) + -1;
            }
          }
          else if (FVar4 == 3) {
            local_res8 = (iVar7 - iVar9 % iVar7) + -1;
            goto LAB_18000c5bd;
          }
        }
        GridStation::GridStation(local_268,*p_Var8);
        local_258 = local_res18;
        local_250 = local_res8;
        local_24c = iVar10;
        local_240 = (dVar13 + dVar11) * (double)iVar10;
        dStack_238 = (dVar14 + dVar12) * (double)local_res8;
        GridStation::SetRotation(local_268,(double)(int)RVar1);
        local_190[0] = local_268[0];
        local_188 = local_260;
        local_180 = local_258;
        local_17c = local_254;
        local_178 = local_250;
        local_174 = local_24c;
        local_170 = local_248;
        local_168 = local_240;
        dStack_160 = dStack_238;
        local_158 = local_230;
        local_198 = iVar10;
        local_194 = local_res8;
        VectorPath::VectorPath(local_150,local_228);
        VectorPath::VectorPath(local_108,local_1e0);
        FUN_180007470((longlong *)(this + 0x90),local_c0,(longlong *)&local_198);
        GridStation::~GridStation(local_190);
        local_res10 = local_res10 + 1;
        local_res18 = local_res18 + 1;
        GridStation::~GridStation(local_268);
        iVar9 = iVar9 + 1;
        if (iVar3 * iVar2 <= iVar9) {
          return false;
        }
      }
      local_res10 = 0;
      p_Var8 = p_Var8 + 2;
    } while (p_Var8 != *(__int64 **)(this + 8));
  }
  return false;
}

```
