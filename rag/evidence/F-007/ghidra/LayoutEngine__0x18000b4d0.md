---
modulo: LayoutEngine
versao: 24.03.10017
funcao: 0x18000b4d0
nome: FetchGridStationLayoutList
assinatura: "bool FetchGridStationLayoutList(LayoutEngine * this, vector<LayoutEngine::GridStationLayout,std::allocator<LayoutEngine::GridStationLayout>_> * param_1)"
confianca: media
programa: LayoutEngine.dll
executavel: /C:/Esko/bg_prog_artpro+_v240/ArtPro+.app/Contents/Windows/LayoutEngine.dll
token_busca: "0x18000b4d0"
---

# LayoutEngine :: FetchGridStationLayoutList @ 0x18000b4d0

## Xrefs de entrada

- 18007181c  DATA  from <data>
- 18007e918  DATA  from <data>
- Entry Point  EXTERNAL  from <data>
- 18000c296  UNCONDITIONAL_CALL  from MakeGridLayout @ 18000c1f0

## Callees

- 1800014e0  FUN_1800014e0
- 1800020e0  VectorPath
- 1800043f0  FUN_1800043f0
- 180004800  FUN_180004800
- 1800075d0  FUN_1800075d0
- 180008bb0  FUN_180008bb0
- 18002e0f0  VectorPath
- 18002e120  ~VectorPath
- 18002eb20  IsEmpty
- 18003e740  FUN_18003e740

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* private: bool __cdecl LayoutEngine::LayoutEngine::FetchGridStationLayoutList(class
   std::vector<class LayoutEngine::GridStationLayout,class std::allocator<class
   LayoutEngine::GridStationLayout> > & __ptr64) __ptr64 */

bool __thiscall
LayoutEngine::LayoutEngine::FetchGridStationLayoutList
          (LayoutEngine *this,
          vector<LayoutEngine::GridStationLayout,std::allocator<LayoutEngine::GridStationLayout>_>
          *param_1)

{
  char cVar1;
  longlong lVar2;
  GridStationLayout *pGVar3;
  longlong *plVar4;
  ulonglong uVar5;
  undefined8 uVar6;
  ulonglong uVar7;
  ulonglong uVar8;
  ulonglong uVar9;
  undefined8 uVar10;
  undefined4 uVar11;
  undefined4 uVar12;
  undefined4 uVar13;
  undefined4 uVar14;
  undefined4 uVar15;
  undefined4 uVar16;
  undefined4 uVar17;
  longlong *plVar18;
  bool bVar19;
  undefined8 *puVar20;
  longlong lVar21;
  longlong *plVar22;
  undefined4 uVar23;
  undefined4 uVar24;
  undefined8 local_2f8;
  undefined8 uStack_2f0;
  undefined8 local_2e8;
  undefined8 local_2e0;
  undefined8 uStack_2d8;
  undefined8 local_2d0;
  VectorPath local_2c8 [8];
  undefined8 *local_2c0;
  undefined8 *local_2b8;
  longlong local_2a8;
  longlong lStack_2a0;
  longlong local_298;
  longlong lStack_290;
  undefined1 local_288;
  VectorPath local_278 [8];
  undefined8 *local_270;
  undefined8 *local_268;
  double local_258;
  longlong lStack_250;
  longlong local_248;
  longlong lStack_240;
  undefined1 local_238;
  VectorPath local_228 [8];
  undefined8 *local_220;
  undefined8 *puStack_218;
  undefined8 local_210;
  longlong local_208;
  longlong lStack_200;
  longlong local_1f8;
  longlong lStack_1f0;
  undefined1 local_1e8;
  VectorPath local_1e0 [8];
  undefined8 *local_1d8;
  undefined8 *puStack_1d0;
  undefined8 local_1c8;
  double local_1c0;
  longlong lStack_1b8;
  longlong local_1b0;
  longlong lStack_1a8;
  undefined1 local_1a0;
  longlong local_198;
  undefined4 local_190;
  undefined4 local_18c;
  undefined4 local_188;
  GridStationLayout local_184;
  undefined4 local_180;
  undefined4 uStack_17c;
  undefined4 uStack_178;
  undefined4 uStack_174;
  undefined4 local_170;
  undefined4 uStack_16c;
  undefined4 uStack_168;
  undefined4 uStack_164;
  undefined4 local_160;
  undefined4 uStack_15c;
  undefined4 uStack_158;
  undefined4 uStack_154;
  VectorPath local_150 [72];
  VectorPath local_108 [208];
  
                    /* 0xb4d0  122
                       ?FetchGridStationLayoutList@LayoutEngine@1@AEAA_NAEAV?$vector@VGridStationLayout@LayoutEngine@@V?$allocator@VGridStationLayout@LayoutEngine@@@std@@@std@@@Z
                        */
  lVar21 = *(longlong *)param_1;
  lVar2 = *(longlong *)(param_1 + 8);
  if (lVar21 != lVar2) {
    do {
      VectorPath::~VectorPath((VectorPath *)(lVar21 + 0x90));
      VectorPath::~VectorPath((VectorPath *)(lVar21 + 0x48));
      lVar21 = lVar21 + 0xd8;
    } while (lVar21 != lVar2);
    *(undefined8 *)(param_1 + 8) = *(undefined8 *)param_1;
  }
  uVar10 = DAT_180063cf8;
  plVar22 = (longlong *)**(longlong **)(this + 0x90);
  if (plVar22 != *(longlong **)(this + 0x90)) {
    do {
      if ((char)plVar22[5] != '\0') {
        VectorPath::VectorPath(local_2c8);
        local_2c8[0] = *(VectorPath *)(plVar22 + 0x16);
        if (&local_2c0 != (undefined8 **)(plVar22 + 0x17)) {
          puVar20 = (undefined8 *)plVar22[0x17];
          FUN_1800014e0((ulonglong *)&local_2c0,puVar20,(plVar22[0x18] - (longlong)puVar20) / 0x18);
        }
        local_2a8 = plVar22[0x1a];
        lStack_2a0 = plVar22[0x1b];
        local_298 = plVar22[0x1c];
        lStack_290 = plVar22[0x1d];
        local_288 = (undefined1)plVar22[0x1e];
        bVar19 = VectorPath::IsEmpty(local_2c8);
        if (!bVar19) {
          VectorPath::VectorPath(local_278);
          local_278[0] = *(VectorPath *)(plVar22 + 0xd);
          if (&local_270 != (undefined8 **)(plVar22 + 0xe)) {
            puVar20 = (undefined8 *)plVar22[0xe];
            FUN_1800014e0((ulonglong *)&local_270,puVar20,(plVar22[0xf] - (longlong)puVar20) / 0x18)
            ;
          }
          local_258 = (double)plVar22[0x11];
          lStack_250 = plVar22[0x12];
          local_248 = plVar22[0x13];
          lStack_240 = plVar22[0x14];
          local_238 = (undefined1)plVar22[0x15];
          local_2e0 = 0;
          uStack_2d8 = 0;
          local_2f8 = 0;
          uStack_2f0 = 0;
          local_2d0 = uVar10;
          local_2e8 = uVar10;
          FUN_18003e740(local_258,(GridParameters *)(this + 0x18),(TTrafo *)&local_2f8);
          uVar14 = (undefined4)local_2e8;
          uVar15 = local_2e8._4_4_;
          uVar23 = (undefined4)uStack_2d8;
          uVar7 = (ulonglong)uStack_2d8 >> 0x20;
          uVar16 = (undefined4)local_2e0;
          uVar17 = local_2e0._4_4_;
          uVar24 = (undefined4)local_2d0;
          uVar8 = (ulonglong)local_2d0 >> 0x20;
          uVar11 = (undefined4)local_2f8;
          uVar12 = local_2f8._4_4_;
          uVar13 = (undefined4)uStack_2f0;
          uVar9 = (ulonglong)uStack_2f0 >> 0x20;
          local_1e0[0] = local_278[0];
          local_1d8 = (undefined8 *)0x0;
          puStack_1d0 = (undefined8 *)0x0;
          local_1c8 = 0;
          uVar5 = ((longlong)local_268 - (longlong)local_270) / 0x18;
          if (uVar5 != 0) {
            if (0xaaaaaaaaaaaaaaa < uVar5) {
                    /* WARNING: Subroutine does not return */
              FUN_180004800();
            }
            FUN_1800043f0((ulonglong *)&local_1d8,uVar5);
            puStack_1d0 = local_1d8;
            for (puVar20 = local_270; puVar20 != local_268; puVar20 = puVar20 + 3) {
              uVar6 = puVar20[1];
              *puStack_1d0 = *puVar20;
              puStack_1d0[1] = uVar6;
              puStack_1d0[2] = puVar20[2];
              puStack_1d0 = puStack_1d0 + 3;
            }
          }
          local_1c0 = local_258;
          lStack_1b8 = lStack_250;
          local_1b0 = local_248;
          lStack_1a8 = lStack_240;
          local_1a0 = local_238;
          local_228[0] = local_2c8[0];
          local_220 = (undefined8 *)0x0;
          puStack_218 = (undefined8 *)0x0;
          local_210 = 0;
          uVar5 = ((longlong)local_2b8 - (longlong)local_2c0) / 0x18;
          if (uVar5 != 0) {
            if (0xaaaaaaaaaaaaaaa < uVar5) {
                    /* WARNING: Subroutine does not return */
              FUN_180004800();
            }
            FUN_1800043f0((ulonglong *)&local_220,uVar5);
            puStack_218 = local_220;
            for (puVar20 = local_2c0; puVar20 != local_2b8; puVar20 = puVar20 + 3) {
              uVar6 = puVar20[1];
              *puStack_218 = *puVar20;
              puStack_218[1] = uVar6;
              puStack_218[2] = puVar20[2];
              puStack_218 = puStack_218 + 3;
            }
          }
          local_208 = local_2a8;
          lStack_200 = lStack_2a0;
          local_1f8 = local_298;
          lStack_1f0 = lStack_290;
          local_1e8 = local_288;
          local_188 = *(undefined4 *)((longlong)plVar22 + 0x44);
          local_18c = (undefined4)plVar22[8];
          local_190 = (undefined4)plVar22[7];
          local_198 = plVar22[6];
          local_184 = (GridStationLayout)0x0;
          local_180 = uVar14;
          uStack_17c = uVar15;
          local_170 = uVar16;
          uStack_16c = uVar17;
          local_160 = uVar11;
          uStack_15c = uVar12;
          uStack_158 = uVar13;
          uStack_178 = uVar23;
          uStack_174 = (int)uVar7;
          uStack_168 = uVar24;
          uStack_164 = (int)uVar8;
          uStack_154 = (int)uVar9;
          VectorPath::VectorPath(local_150,local_228);
          VectorPath::VectorPath(local_108,local_1e0);
          VectorPath::~VectorPath(local_228);
          VectorPath::~VectorPath(local_1e0);
          local_184 = *(GridStationLayout *)(plVar22 + 9);
          pGVar3 = *(GridStationLayout **)(param_1 + 8);
          if (pGVar3 == *(GridStationLayout **)(param_1 + 0x10)) {
            FUN_1800075d0((longlong *)param_1,pGVar3,(GridStationLayout *)&local_198);
          }
          else {
            *(longlong *)pGVar3 = local_198;
            *(undefined4 *)(pGVar3 + 8) = local_190;
            *(undefined4 *)(pGVar3 + 0xc) = local_18c;
            *(undefined4 *)(pGVar3 + 0x10) = local_188;
            pGVar3[0x14] = local_184;
            *(ulonglong *)(pGVar3 + 0x18) = CONCAT44(uStack_17c,local_180);
            *(ulonglong *)(pGVar3 + 0x20) = CONCAT44(uStack_174,uStack_178);
            *(ulonglong *)(pGVar3 + 0x28) = CONCAT44(uStack_16c,local_170);
            *(ulonglong *)(pGVar3 + 0x30) = CONCAT44(uStack_164,uStack_168);
            *(ulonglong *)(pGVar3 + 0x38) = CONCAT44(uStack_15c,local_160);
            *(ulonglong *)(pGVar3 + 0x40) = CONCAT44(uStack_154,uStack_158);
            VectorPath::VectorPath((VectorPath *)(pGVar3 + 0x48),local_150);
            VectorPath::VectorPath((VectorPath *)(pGVar3 + 0x90),local_108);
            *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 0xd8;
          }
          VectorPath::~VectorPath(local_108);
          VectorPath::~VectorPath(local_150);
          VectorPath::~VectorPath(local_278);
        }
        VectorPath::~VectorPath(local_2c8);
      }
      plVar4 = (longlong *)plVar22[2];
      if (*(char *)((longlong)plVar4 + 0x19) == '\0') {
        cVar1 = *(char *)(*plVar4 + 0x19);
        plVar22 = plVar4;
        plVar4 = (longlong *)*plVar4;
        while (cVar1 == '\0') {
          cVar1 = *(char *)(*plVar4 + 0x19);
          plVar22 = plVar4;
          plVar4 = (longlong *)*plVar4;
        }
      }
      else {
        cVar1 = *(char *)(plVar22[1] + 0x19);
        plVar18 = (longlong *)plVar22[1];
        plVar4 = plVar22;
        while ((plVar22 = plVar18, cVar1 == '\0' && (plVar4 == (longlong *)plVar22[2]))) {
          cVar1 = *(char *)(plVar22[1] + 0x19);
          plVar18 = (longlong *)plVar22[1];
          plVar4 = plVar22;
        }
      }
    } while (plVar22 != *(longlong **)(this + 0x90));
  }
  FUN_180008bb0(*(SC **)param_1,*(SC **)(param_1 + 8),
                (*(longlong *)(param_1 + 8) - (longlong)*(SC **)param_1) / 0xd8,
                (_func_bool_SC_ptr_SC_ptr *)&LAB_18000c1b0);
  return false;
}

```
