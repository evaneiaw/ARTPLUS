---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x18000b010
nome: ApplyStaggerOnGridLayout
assinatura: "bool ApplyStaggerOnGridLayout(LayoutEngine * this)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x18000b010"
---

# LayoutEngine :: ApplyStaggerOnGridLayout @ 0x18000b010

## Xrefs de entrada

- 180071800  DATA  from <data>
- 18007e900  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 18000c24f  UNCONDITIONAL_CALL  from MakeGridLayout @ 18000c1f0

## Callees

- EXTERNAL:00000016  GetStaggerRepeat
- EXTERNAL:00000017  GetStaggerOffset
- EXTERNAL:00000018  GetStagger

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* private: bool __cdecl LayoutEngine::LayoutEngine::ApplyStaggerOnGridLayout(void) __ptr64 */

bool __thiscall LayoutEngine::LayoutEngine::ApplyStaggerOnGridLayout(LayoutEngine *this)

{
  char cVar1;
  longlong *plVar2;
  longlong *plVar3;
  Stagger SVar4;
  int iVar5;
  longlong *plVar6;
  int iVar7;
  int iVar8;
  double dVar9;
  double dVar10;
  double dVar11;
  
                    /* 0xb010  115  ?ApplyStaggerOnGridLayout@LayoutEngine@1@AEAA_NXZ */
  SVar4 = LayoutParameters::GridParameters::GetStagger((GridParameters *)(this + 0x18));
  dVar9 = LayoutParameters::GridParameters::GetStaggerOffset((GridParameters *)(this + 0x18));
  iVar5 = LayoutParameters::GridParameters::GetStaggerRepeat((GridParameters *)(this + 0x18));
  if ((((SVar4 != 0) && (dVar9 != 0.0)) && (iVar5 != 1)) &&
     (plVar6 = (longlong *)**(longlong **)(this + 0x90), plVar6 != *(longlong **)(this + 0x90))) {
    do {
      iVar8 = (int)plVar6[8];
      iVar7 = *(int *)((longlong)plVar6 + 0x44);
      dVar10 = (double)plVar6[10];
      dVar11 = (double)plVar6[0xb];
      if (SVar4 == 2) {
        if (iVar5 != 0) {
          iVar7 = iVar7 % iVar5;
        }
        dVar11 = dVar11 + (double)iVar7 * dVar9;
      }
      else if (SVar4 == 1) {
        if (iVar5 != 0) {
          iVar8 = iVar8 % iVar5;
        }
        dVar10 = dVar10 + (double)iVar8 * dVar9;
      }
      plVar6[10] = (longlong)dVar10;
      plVar6[0xb] = (longlong)dVar11;
      plVar2 = (longlong *)plVar6[2];
      if (*(char *)((longlong)plVar2 + 0x19) == '\0') {
        cVar1 = *(char *)(*plVar2 + 0x19);
        plVar6 = plVar2;
        plVar2 = (longlong *)*plVar2;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar2 + 0x19);
          plVar6 = plVar2;
          plVar2 = (longlong *)*plVar2;
        }
      }
      else {
        cVar1 = *(char *)(plVar6[1] + 0x19);
        plVar3 = (longlong *)plVar6[1];
        plVar2 = plVar6;
        while ((plVar6 = plVar3, cVar1 == '\0' && (plVar2 == (longlong *)plVar6[2]))) {
          cVar1 = *(char *)(plVar6[1] + 0x19);
          plVar3 = (longlong *)plVar6[1];
          plVar2 = plVar6;
        }
      }
    } while (plVar6 != *(longlong **)(this + 0x90));
  }
  return false;
}

```
