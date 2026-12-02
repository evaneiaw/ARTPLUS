---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x18000bb40
nome: GetGridBoxForPartialLabel
assinatura: "void GetGridBoxForPartialLabel(LayoutEngine * this, TBox<double> * param_1)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x18000bb40"
---

# LayoutEngine :: GetGridBoxForPartialLabel @ 0x18000bb40

## Xrefs de entrada

- 1800718ac  DATA  from <data>
- 18007e930  DATA  from <data>
- 180069590  DATA  from <data>
- 1800695a0  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 18000a8c1  UNCONDITIONAL_CALL  from ApplyPartialLabelStaggerOrContinuousPrintingOnGridLayout @ 18000a7f0
- 18000c2c8  UNCONDITIONAL_CALL  from MakeGridLayout @ 18000c1f0

## Callees

- EXTERNAL:00000009  GetCellNumbersX
- EXTERNAL:0000000a  GetCellNumbersY
- EXTERNAL:0000000f  GetGridSizeY
- EXTERNAL:00000010  GetGridSizeX
- EXTERNAL:00000016  GetStaggerRepeat
- EXTERNAL:00000017  GetStaggerOffset
- EXTERNAL:00000018  GetStagger

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* private: void __cdecl LayoutEngine::LayoutEngine::GetGridBoxForPartialLabel(class
   ADT::TBox<double> & __ptr64) __ptr64 */

void __thiscall
LayoutEngine::LayoutEngine::GetGridBoxForPartialLabel(LayoutEngine *this,TBox<double> *param_1)

{
  GridParameters *this_00;
  Stagger SVar1;
  int iVar2;
  int iVar3;
  double dVar4;
  double dVar5;
  
                    /* 0xbb40  158
                       ?GetGridBoxForPartialLabel@LayoutEngine@1@AEAAXAEAV?$TBox@N@ADT@@@Z */
  this_00 = (GridParameters *)(this + 0x18);
  SVar1 = LayoutParameters::GridParameters::GetStagger(this_00);
  *(undefined8 *)param_1 = 0;
  dVar4 = LayoutParameters::GridParameters::GetGridSizeX(this_00);
  *(undefined8 *)(param_1 + 0x10) = 0;
  *(double *)(param_1 + 8) = dVar4;
  dVar4 = LayoutParameters::GridParameters::GetGridSizeY(this_00);
  *(double *)(param_1 + 0x18) = dVar4;
  if (SVar1 != 0) {
    if (SVar1 == 2) {
      if (*(int *)(this + 0xe0) == 1) {
        iVar2 = LayoutParameters::GridParameters::GetStaggerRepeat(this_00);
        iVar3 = LayoutParameters::GridParameters::GetCellNumbersX(this_00);
        dVar4 = LayoutParameters::GridParameters::GetStaggerOffset(this_00);
        if (iVar2 < iVar3) {
          iVar3 = iVar2;
        }
        dVar4 = dVar4 * (double)(iVar3 + -1);
        if (dVar4 <= 0.0) {
          *(double *)(param_1 + 0x10) = dVar4 + *(double *)(param_1 + 0x10);
          return;
        }
      }
      else {
        dVar4 = LayoutParameters::GridParameters::GetStaggerOffset(this_00);
        *(double *)(param_1 + 0x10) =
             *(double *)(param_1 + 0x10) -
             (double)CONCAT44((uint)((ulonglong)dVar4 >> 0x20) & DAT_180063d20._4_4_,
                              SUB84(dVar4,0) & (uint)DAT_180063d20) * DAT_180063df0;
        dVar4 = LayoutParameters::GridParameters::GetStaggerOffset(this_00);
        dVar4 = (double)CONCAT44((uint)((ulonglong)dVar4 >> 0x20) & DAT_180063d20._4_4_,
                                 SUB84(dVar4,0) & (uint)DAT_180063d20) * DAT_180063df0;
      }
      *(double *)(param_1 + 0x18) = dVar4 + *(double *)(param_1 + 0x18);
    }
    else if (SVar1 == 1) {
      if (*(int *)(this + 0xe0) == 1) {
        iVar2 = LayoutParameters::GridParameters::GetStaggerRepeat(this_00);
        iVar3 = LayoutParameters::GridParameters::GetCellNumbersY(this_00);
        dVar4 = LayoutParameters::GridParameters::GetStaggerOffset(this_00);
        if (iVar2 < iVar3) {
          iVar3 = iVar2;
        }
        dVar4 = dVar4 * (double)(iVar3 + -1);
        if (dVar4 <= 0.0) {
          *(double *)param_1 = dVar4 + *(double *)param_1;
          return;
        }
      }
      else {
        dVar4 = *(double *)param_1;
        dVar5 = LayoutParameters::GridParameters::GetStaggerOffset(this_00);
        *(double *)param_1 =
             dVar4 - (double)CONCAT44((uint)((ulonglong)dVar5 >> 0x20) & DAT_180063d20._4_4_,
                                      SUB84(dVar5,0) & (uint)DAT_180063d20) * DAT_180063df0;
        dVar4 = LayoutParameters::GridParameters::GetStaggerOffset(this_00);
        dVar4 = (double)CONCAT44((uint)((ulonglong)dVar4 >> 0x20) & DAT_180063d20._4_4_,
                                 SUB84(dVar4,0) & (uint)DAT_180063d20) * DAT_180063df0;
      }
      *(double *)(param_1 + 8) = dVar4 + *(double *)(param_1 + 8);
    }
  }
  return;
}

```
