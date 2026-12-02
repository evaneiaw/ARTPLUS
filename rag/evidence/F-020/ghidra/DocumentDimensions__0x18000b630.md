---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000b630
funcao: DocumentDimensions::Box::Factory::GetResult
nome: GetResult
assinatura: "unique_ptr<DocumentDimensions::Box,std::default_delete<DocumentDimensions::Box>_> GetResult(Factory * this)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240b8, 18002e798, Entry, 180011255]
strings: []
---

# DocumentDimensions.dll :: GetResult @ 0x18000b630

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::GetResult`  
**Assinatura (Ghidra):** `unique_ptr<DocumentDimensions::Box,std::default_delete<DocumentDimensions::Box>_> GetResult(Factory * this)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240b8 DATA from <data>
- 18002e798 DATA from <data>
- Entry Point EXTERNAL from <data>
- 180011255 UNCONDITIONAL_CALL from FUN_1800103d0@1800103d0

## Callees

- 180002960  FUN_180002960
- 180004220  FUN_180004220
- 1800047a0  FUN_1800047a0
- 180004980  FUN_180004980
- 1800051d0  FUN_1800051d0
- 1800055f0  FUN_1800055f0
- 1800059c0  FUN_1800059c0
- 180005ca0  FUN_180005ca0
- 180007130  FUN_180007130
- 180008e40  FUN_180008e40
- 180008e80  FUN_180008e80
- 18000a110  FUN_18000a110
- 18000a8d0  FUN_18000a8d0
- 18000af10  AddDimensionArrow
- 18000b0d0  AddGridLine
- 18000b3c0  GetDistanceString
- 18000d7c0  FUN_18000d7c0
- 180018000  RowsAndColumnsCorrectedError
- 180018030  ~RowsAndColumnsCorrectedError
- 180018358  `eh_vector_destructor_iterator'
- 180018428  FUN_180018428
- 180018464  free
- 1800189e0  __security_check_cookie
- 180018a50  __chkstk
- EXTERNAL:0000002e  Factory
- EXTERNAL:0000002f  ~Factory
- EXTERNAL:00000030  Get
- EXTERNAL:0000004f  AddOnTop
- EXTERNAL:00000052  Group
- EXTERNAL:00000065  GetErrorReporter
- EXTERNAL:00000141  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Function: __chkstk replaced with injection: alloca_probe */
/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: class std::unique_ptr<class DocumentDimensions::Box,struct std::default_delete<class
   DocumentDimensions::Box> > __cdecl DocumentDimensions::Box::Factory::GetResult(void) __ptr64 */

void __thiscall DocumentDimensions::Box::Factory::GetResult(Factory *this)

{
  Factory *pFVar1;
  size_t *psVar2;
  undefined1 auVar3 [16];
  Factory FVar4;
  undefined8 uVar5;
  longlong *plVar6;
  Group *pGVar7;
  ContentObject *pCVar8;
  code *pcVar9;
  longlong lVar10;
  bool bVar11;
  double dVar12;
  double dVar13;
  Group *pGVar14;
  double dVar15;
  double dVar16;
  double dVar17;
  undefined8 *puVar18;
  Factory *this_00;
  Group *pGVar19;
  longlong *plVar20;
  longlong *plVar21;
  Path *pPVar22;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar23;
  undefined1 (*pauVar24) [16];
  ErrorReporter *pEVar25;
  undefined8 uVar26;
  Group *pGVar27;
  double *pdVar28;
  undefined8 *in_RDX;
  Group **ppGVar29;
  uint uVar30;
  undefined4 uVar31;
  undefined4 uVar32;
  uint uVar33;
  uint uVar34;
  undefined4 uVar35;
  undefined4 uVar36;
  undefined4 uVar37;
  undefined4 uVar38;
  undefined4 uVar39;
  undefined4 uVar40;
  undefined1 auStackY_12a8 [32];
  undefined8 local_1258;
  Group *pGStack_1250;
  Group *local_1248;
  Group *pGStack_1240;
  undefined8 local_1238;
  Group *pGStack_1230;
  undefined8 local_1228;
  Group *pGStack_1220;
  undefined8 local_1218;
  Group *pGStack_1210;
  uint local_1208;
  undefined8 local_11f8;
  Group *pGStack_11f0;
  undefined4 local_11e8;
  undefined4 uStack_11e4;
  Group *pGStack_11e0;
  undefined1 local_11d0 [8];
  Group *local_11c8;
  Group *local_11c0;
  Group *local_11b8;
  undefined1 local_1120;
  undefined2 local_1118;
  undefined8 local_1108 [70];
  longlong local_ed8 [26];
  Group *local_e08;
  double dStack_e00;
  char local_de8;
  undefined8 local_dd8 [70];
  longlong local_ba8 [26];
  Group *local_ad8;
  Group *pGStack_ad0;
  char local_ab8;
  undefined8 local_aa8 [70];
  longlong local_878 [26];
  Group *local_7a8;
  double dStack_7a0;
  bool local_788;
  undefined8 local_778 [70];
  longlong local_548 [26];
  Group *local_478;
  Group *pGStack_470;
  bool local_458;
  Factory local_448 [224];
  Group *local_368;
  Group *pGStack_360;
  Group *local_358;
  ulonglong local_350;
  Group *local_348;
  Group *pGStack_340;
  Group *pGStack_338;
  Group *pGStack_330;
  undefined8 uStack_328;
  Group *local_318;
  longlong *plStack_310;
  longlong local_308;
  Group *pGStack_300;
  Group *local_2f8;
  Group *pGStack_2f0;
  Group *local_2e8;
  undefined8 uStack_2e0;
  undefined8 local_2b8;
  Group *pGStack_2b0;
  ulonglong local_2a0;
  undefined8 local_298 [47];
  longlong *local_120;
  longlong *local_118;
  longlong *local_110;
  longlong *local_108;
  longlong *local_100;
  longlong *local_f8;
  ulonglong local_e8;
  
                    /* 0xb630  41
                       ?GetResult@Factory@Box@DocumentDimensions@@QEAA?AV?$unique_ptr@VBox@DocumentDimensions@@U?$default_delete@VBox@DocumentDimensions@@@std@@@std@@XZ
                        */
  local_e8 = DAT_18002c100 ^ (ulonglong)auStackY_12a8;
  local_1208 = 0;
  pGStack_11e0 = (Group *)0x0;
  local_1218 = (Group *)0x0;
  pGStack_1210 = (Group *)0x0;
  uVar26 = *(undefined8 *)this;
  puVar18 = FUN_180004220(&local_2f8,(undefined8 *)(this + 0x80));
  local_348 = (Group *)CONCAT44(local_348._4_4_,0x3f800000);
  pGStack_340 = (Group *)*puVar18;
  pGStack_338 = (Group *)puVar18[1];
  pGStack_330 = (Group *)puVar18[2];
  uStack_328 = puVar18[3];
  puVar18[3] = 0xf;
  *(undefined1 *)puVar18 = 0;
  puVar18[2] = 0;
  puVar18[3] = 0xf;
  *(undefined1 *)puVar18 = 0;
  local_368 = (Group *)0x0;
  pGStack_360 = (Group *)0x0;
  local_358 = (Group *)0x0;
  local_1258 = (Group *)FUN_180002960(0x28);
  pGVar19 = local_1258 + 0x28;
  local_1228 = (Group *)&local_368;
  local_1248 = (Group *)&local_368;
  *(undefined4 *)local_1258 = local_348._0_4_;
  pGStack_1250 = local_1258;
  local_368 = local_1258;
  pGStack_360 = local_1258;
  local_358 = pGVar19;
  FUN_180004220((undefined8 *)(local_1258 + 8),&pGStack_340);
  local_11b8 = local_358;
  local_11c8 = local_368;
  local_358 = (Group *)0x0;
  pGStack_360 = (Group *)0x0;
  local_368 = (Group *)0x0;
  local_1120 = 0;
  local_1118 = 0x201;
  local_11c0 = pGVar19;
  this_00 = (Factory *)
            ArtPaint::FlatPaint::Factory::Factory(local_448,local_11d0,uVar26,&local_1218);
  puVar18 = (undefined8 *)ArtPaint::FlatPaint::Factory::Get(this_00);
  uVar26 = *puVar18;
  uVar5 = puVar18[1];
  *puVar18 = 0;
  puVar18[1] = 0;
  *(undefined8 *)(this + 0x1b8) = uVar26;
  plVar21 = *(longlong **)(this + 0x1c0);
  *(undefined8 *)(this + 0x1c0) = uVar5;
  if (plVar21 != (longlong *)0x0) {
    FUN_180008e80(plVar21);
  }
  if (plStack_310 != (longlong *)0x0) {
    FUN_180008e80(plStack_310);
  }
  ArtPaint::FlatPaint::Factory::~Factory(local_448);
  _eh_vector_destructor_iterator_(&local_348,0x28,1,FUN_18000a860);
  if (pGStack_1210 != (Group *)0x0) {
    FUN_180008e80((longlong *)pGStack_1210);
  }
  pGVar19 = (Group *)FUN_180018428(0x370);
  local_1228 = pGVar19;
  if (pGVar19 == (Group *)0x0) {
    pGVar19 = (Group *)0x0;
  }
  else {
    ArtDoc::Group::Group(pGVar19,0x400001ff);
    *(undefined ***)pGVar19 = ArtDoc::Group::vftable;
    *(undefined ***)(pGVar19 + 0x20) = ArtDoc::Group::vftable;
  }
  uVar30 = 4;
  local_1208 = 4;
  puVar18 = *(undefined8 **)(this + 0x1c8);
  *(Group **)(this + 0x1c8) = pGVar19;
  if (puVar18 != (undefined8 *)0x0) {
    (**(code **)*puVar18)(puVar18,1);
  }
  if (*(int *)(this + 0xcc) != 0) {
    pGVar19 = (Group *)FUN_180018428(0x370);
    local_1228 = pGVar19;
    if (pGVar19 == (Group *)0x0) {
      pGVar19 = (Group *)0x0;
    }
    else {
      ArtDoc::Group::Group(pGVar19,0x400001ff);
      *(undefined ***)pGVar19 = ArtDoc::Group::vftable;
      *(undefined ***)(pGVar19 + 0x20) = ArtDoc::Group::vftable;
    }
    uVar30 = 0xc;
    local_1208 = 0xc;
    puVar18 = *(undefined8 **)(this + 0x1d0);
    *(Group **)(this + 0x1d0) = pGVar19;
    if (puVar18 != (undefined8 *)0x0) {
      (**(code **)*puVar18)(puVar18,1);
    }
  }
  FUN_1800047a0(local_298,(undefined8 *)(this + 8));
  pGVar7 = pGStack_11e0;
  dVar16 = DAT_18001e538;
  pGVar19 = *(Group **)(this + 0x60);
  pGVar27 = *(Group **)(this + 0x68);
  bVar11 = (double)pGVar27 == 0.0;
  uVar31 = SUB84(DAT_18001e538,0);
  uVar32 = (undefined4)((ulonglong)DAT_18001e538 >> 0x20);
  local_368 = pGVar19;
  pGStack_360 = pGVar27;
  if (!bVar11) {
    local_1238 = *(Group **)(this + 0x140);
    dVar15 = *(double *)(this + 0x148) + *(double *)(this + 0xf0);
    local_1228 = *(Group **)(this + 0x150);
    pGVar14 = (Group *)(*(double *)(this + 0x158) + *(double *)(this + 0x100));
    local_11f8._0_4_ = SUB84(local_1238,0);
    uVar37 = (undefined4)local_11f8;
    local_11f8._4_4_ = (undefined4)((ulonglong)local_1238 >> 0x20);
    uVar38 = local_11f8._4_4_;
    FVar4 = this[0xe0];
    pGStack_1220 = pGVar14;
    local_11f8 = local_1238;
    pGStack_11f0 = (Group *)dVar15;
    local_de8 = bVar11;
    if (FVar4 != (Factory)0x0) {
      pGStack_1230 = (Group *)(dVar15 + DAT_18001e538);
      local_318 = *(Group **)(this + 0x38);
      plStack_310 = *(longlong **)(this + 0x40);
      pGStack_300 = pGStack_11e0;
      local_1248 = *(Group **)(this + 0x28);
      pGStack_1240 = (Group *)(*(double *)(this + 0x30) + *(double *)(this + 0x50));
      local_1258 = *(Group **)(this + 0x18);
      pGStack_1250 = *(Group **)(this + 0x20);
      local_11f8 = local_1248;
      pGStack_11f0 = pGStack_1240;
      local_788 = bVar11;
      FUN_180004980(local_aa8,*(undefined8 *)this,(undefined8 *)(this + 8),
                    (undefined8 *)(this + 0x1b8),&local_1258,&local_318,&local_1238,
                    (undefined8 *)(this + 0x140),1);
    }
    local_788 = FVar4 != (Factory)0x0 || bVar11;
    uVar39 = (undefined4)local_1228;
    uVar40 = local_1228._4_4_;
    if (this[0xe1] != (Factory)0x0) {
      local_1238 = local_1228;
      pGStack_1230 = (Group *)((double)pGVar14 + dVar16);
      local_318 = *(Group **)(this + 0x38);
      plStack_310 = *(longlong **)(this + 0x40);
      pGStack_300 = pGVar7;
      local_1258 = *(Group **)(this + 0x18);
      pGStack_1250 = *(Group **)(this + 0x20);
      local_1248 = *(Group **)(this + 0x28);
      pGStack_1240 = *(Group **)(this + 0x30);
      uVar26 = *(undefined8 *)this;
      if (local_de8 != '\0') {
        FUN_18000a8d0((longlong)local_1108);
        local_de8 = '\0';
      }
      FUN_180004980(local_1108,uVar26,(undefined8 *)(this + 8),(undefined8 *)(this + 0x1b8),
                    &local_1258,&local_318,&local_1238,(undefined8 *)(this + 0x150),0);
      local_de8 = '\x01';
    }
    local_1258 = *(Group **)(this + 0x18);
    pGStack_1250 = *(Group **)(this + 0x20);
    pFVar1 = this + 0x28;
    local_1248 = *(Group **)pFVar1;
    local_1238 = *(Group **)pFVar1;
    local_308 = *(longlong *)pFVar1;
    pGStack_300 = *(Group **)(this + 0x30);
    pGStack_1240 = (Group *)((double)pGStack_300 + *(double *)(this + 0x50));
    pGStack_1230 = pGStack_1240;
    local_318 = local_1258;
    plStack_310 = (longlong *)pGStack_1250;
    AddGridLine(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_1258,
                (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_318);
    if (local_108 != local_100) {
      local_100 = local_108;
    }
    bVar11 = false;
    pGStack_1210 = (Group *)0x0;
    dVar17 = 0.0;
    pGStack_11f0 = (Group *)0x0;
    dVar16 = 0.0;
    plVar21 = *(longlong **)(this + 0x198);
    plVar6 = *(longlong **)(this + 0x1a0);
    if (plVar21 == plVar6) {
LAB_18000c169:
      uVar31 = SUB84(DAT_18001e538,0);
      uVar32 = (undefined4)((ulonglong)DAT_18001e538 >> 0x20);
    }
    else {
      uVar31 = (undefined4)local_1218;
      uVar32 = local_1218._4_4_;
      do {
        pGStack_1230 = (Group *)plVar21[1];
        local_1238 = (Group *)*plVar21;
        if ((double)pGStack_1230 <= 0.0) {
          pGStack_1250 = (Group *)0x0;
          if (local_100 == local_f8) {
            FUN_18000a110((longlong *)&local_108,local_100,&local_1258);
          }
          else {
            *local_100 = (longlong)local_1258;
            local_100[1] = 0;
            local_100 = local_100 + 2;
          }
          uVar31 = (undefined4)local_1218;
          uVar32 = local_1218._4_4_;
        }
        else {
          local_1228 = (Group *)CONCAT44(uVar32,uVar31);
          pGStack_1220 = (Group *)(((double)plVar21[1] * *(double *)(this + 0x40)) /
                                   *(double *)(this + 0x68) + (double)pGStack_1210);
          dVar12 = (double)pGStack_1230 + dVar17;
          if ((double)pGVar27 <= dVar12) {
            local_2b8 = pGVar19;
            pGStack_2b0 = (Group *)((double)pGVar27 - dVar17);
            plStack_310 = (longlong *)0x0;
            ppGVar29 = (Group **)&local_2b8;
            if ((double)pGVar27 - dVar17 <= 0.0) {
              ppGVar29 = &local_318;
            }
            if (local_100 != local_f8) {
              pGVar7 = ppGVar29[1];
              *local_100 = (longlong)*ppGVar29;
              local_100[1] = (longlong)pGVar7;
              local_100 = local_100 + 2;
              local_1218 = (Group *)CONCAT44(uVar32,uVar31);
              pGStack_1210 = pGStack_1220;
              dVar17 = dVar12;
              goto LAB_18000bec4;
            }
            FUN_18000a110((longlong *)&local_108,local_100,ppGVar29);
          }
          else {
            if (local_100 == local_f8) {
              FUN_18000a110((longlong *)&local_108,local_100,&local_1238);
            }
            else {
              *local_100 = *plVar21;
              local_100[1] = (longlong)pGStack_1230;
              local_100 = local_100 + 2;
            }
            if (local_788 != false) {
              plVar20 = (longlong *)
                        GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                               &local_2f8,SUB81(&local_1238,0));
              if (local_878 != plVar20) {
                psVar2 = (size_t *)(plVar20 + 2);
                if (0xf < (ulonglong)plVar20[3]) {
                  plVar20 = (longlong *)*plVar20;
                }
                FUN_18000d7c0(local_878,plVar20,*psVar2);
              }
              FUN_180005ca0(local_aa8,(Path *)&local_1218,(Path *)&local_1228);
              FUN_1800051d0((longlong *)&local_2f8);
            }
            if (local_de8 != '\0') {
              plVar20 = (longlong *)
                        GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                               &local_2f8,SUB81(&local_1238,0));
              if (local_ed8 != plVar20) {
                psVar2 = (size_t *)(plVar20 + 2);
                if (0xf < (ulonglong)plVar20[3]) {
                  plVar20 = (longlong *)*plVar20;
                }
                FUN_18000d7c0(local_ed8,plVar20,*psVar2);
              }
              FUN_180005ca0(local_1108,(Path *)&local_1218,(Path *)&local_1228);
              FUN_1800051d0((longlong *)&local_2f8);
            }
            local_348 = *(Group **)(this + 0x18);
            pGStack_340 = (Group *)(*(double *)(this + 0x20) + (double)pGStack_1220);
            pGStack_338 = *(Group **)(this + 0x28);
            pGStack_330 = *(Group **)(this + 0x30);
            uStack_2e0 = (Group *)((double)pGStack_330 + *(double *)(this + 0x50));
            local_1238 = *(Group **)(this + 0x18);
            pGStack_1230 = (Group *)(*(double *)(this + 0x20) + (double)pGStack_1220);
            local_2f8 = local_1238;
            pGStack_2f0 = pGStack_1230;
            local_2e8 = pGStack_338;
            local_2b8 = pGStack_338;
            pGStack_2b0 = uStack_2e0;
            AddGridLine(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8,
                        (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348);
            bVar11 = true;
            local_11f8 = local_1228;
            pGStack_11f0 = pGStack_1220;
            dVar16 = dVar12;
          }
          local_1218 = local_1228;
          pGStack_1210 = pGStack_1220;
          uVar31 = (undefined4)local_1228;
          uVar32 = local_1228._4_4_;
          dVar17 = dVar12;
        }
LAB_18000bec4:
        plVar21 = plVar21 + 2;
      } while (plVar21 != plVar6);
      if (!bVar11) goto LAB_18000c169;
      if (local_788 == false) {
        uVar35 = SUB84(DAT_18001e030,0);
        uVar36 = (undefined4)((ulonglong)DAT_18001e030 >> 0x20);
      }
      else {
        pGStack_1250 = (Group *)((double)pGVar27 - dVar16);
        local_1258 = pGVar19;
        plVar21 = (longlong *)
                  GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                         &local_2f8,SUB81(&local_1258,0));
        if (local_878 != plVar21) {
          psVar2 = (size_t *)(plVar21 + 2);
          if (0xf < (ulonglong)plVar21[3]) {
            plVar21 = (longlong *)*plVar21;
          }
          FUN_18000d7c0(local_878,plVar21,*psVar2);
        }
        FUN_1800051d0((longlong *)&local_2f8);
        FUN_180005ca0(local_aa8,(Path *)&local_11f8,(Path *)(this + 0x38));
        pGVar7 = *(Group **)(this + 0x1c8);
        pPVar22 = FUN_180007130(local_aa8,(Path *)&local_1228);
        pCVar8 = *(ContentObject **)pPVar22;
        *(undefined8 *)pPVar22 = 0;
        ArtDoc::Group::AddOnTop(pGVar7,pCVar8);
        if (local_1228 != (Group *)0x0) {
          (*(code *)**(undefined8 **)local_1228)(local_1228,1);
        }
        uVar35 = SUB84(DAT_18001e030,0);
        uVar36 = (undefined4)((ulonglong)DAT_18001e030 >> 0x20);
        local_1258 = (Group *)*(undefined8 *)(this + 0x140);
        pGStack_1250 = (Group *)(*(double *)(this + 0x148) +
                                 *(double *)(this + 0xf0) * DAT_18001e030 + DAT_18001e538);
        local_318 = local_7a8;
        plStack_310 = (longlong *)dStack_7a0;
        pauVar24 = (undefined1 (*) [16])&local_318;
        if (dStack_7a0 < (double)pGStack_1250) {
          pauVar24 = (undefined1 (*) [16])&local_1258;
        }
        auVar3 = *pauVar24;
        uVar37 = auVar3._0_4_;
        uVar38 = auVar3._4_4_;
        dVar15 = auVar3._8_8_;
      }
      if (local_de8 == '\0') goto LAB_18000c169;
      pGStack_1250 = (Group *)((double)pGVar27 - dVar16);
      local_1258 = pGVar19;
      plVar21 = (longlong *)
                GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                       &local_2f8,SUB81(&local_1258,0));
      if (local_ed8 != plVar21) {
        psVar2 = (size_t *)(plVar21 + 2);
        if (0xf < (ulonglong)plVar21[3]) {
          plVar21 = (longlong *)*plVar21;
        }
        FUN_18000d7c0(local_ed8,plVar21,*psVar2);
      }
      FUN_1800051d0((longlong *)&local_2f8);
      FUN_180005ca0(local_1108,(Path *)&local_11f8,(Path *)(this + 0x38));
      pGVar19 = *(Group **)(this + 0x1c8);
      pPVar22 = FUN_180007130(local_1108,(Path *)&local_1228);
      pCVar8 = *(ContentObject **)pPVar22;
      *(undefined8 *)pPVar22 = 0;
      ArtDoc::Group::AddOnTop(pGVar19,pCVar8);
      if (local_1228 != (Group *)0x0) {
        (*(code *)**(undefined8 **)local_1228)(local_1228,1);
      }
      local_1258 = (Group *)*(undefined8 *)(this + 0x150);
      uVar31 = SUB84(DAT_18001e538,0);
      uVar32 = (undefined4)((ulonglong)DAT_18001e538 >> 0x20);
      pGStack_1250 = (Group *)(*(double *)(this + 0x158) +
                               *(double *)(this + 0x100) * (double)CONCAT44(uVar36,uVar35) +
                              DAT_18001e538);
      local_318 = local_e08;
      plStack_310 = (longlong *)dStack_e00;
      pauVar24 = (undefined1 (*) [16])&local_318;
      if (dStack_e00 < (double)pGStack_1250) {
        pauVar24 = (undefined1 (*) [16])&local_1258;
      }
      auVar3 = *pauVar24;
      uVar39 = auVar3._0_4_;
      uVar40 = auVar3._4_4_;
      pGVar14 = auVar3._8_8_;
    }
    local_2f8 = *(Group **)(this + 0x18);
    pGStack_2f0 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
    pGStack_338 = *(Group **)(this + 0x28);
    uStack_2e0 = *(Group **)(this + 0x30);
    pGStack_330 = (Group *)((double)uStack_2e0 + *(double *)(this + 0x50));
    local_1258 = *(Group **)(this + 0x18);
    pGStack_1250 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
    local_348 = local_1258;
    pGStack_340 = pGStack_1250;
    local_2e8 = pGStack_338;
    local_2b8 = pGStack_338;
    pGStack_2b0 = pGStack_330;
    AddGridLine(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8);
    if (this[0xe0] != (Factory)0x0) {
      pbVar23 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                       &local_318,SUB81(&local_368,0));
      local_1238 = (Group *)CONCAT44(uVar38,uVar37);
      pGStack_1230 = (Group *)(dVar15 + (double)CONCAT44(uVar32,uVar31));
      local_2e8 = *(Group **)(this + 0x28);
      uStack_2e0 = (Group *)(*(double *)(this + 0x30) + *(double *)(this + 0x50));
      local_2f8 = *(Group **)(this + 0x18);
      pGStack_2f0 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
      local_1258 = *(Group **)(this + 0x28);
      pGStack_1250 = (Group *)(*(double *)(this + 0x30) + *(double *)(this + 0x50));
      local_348 = *(Group **)(this + 0x18);
      pGStack_340 = *(Group **)(this + 0x20);
      pGStack_338 = local_1258;
      pGStack_330 = pGStack_1250;
      local_2b8 = local_2e8;
      pGStack_2b0 = uStack_2e0;
      AddDimensionArrow(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                        (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)&local_1238,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)(this + 0x140),true,
                        pbVar23);
      if (0xf < pGStack_300) {
        pGVar19 = local_318;
        if ((0xfff < (longlong)pGStack_300 + 1U) &&
           (pGVar19 = *(Group **)(local_318 + -8),
           (Group *)0x1f < local_318 + (-8 - (longlong)pGVar19))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pGVar19);
      }
    }
    if (this[0xe1] != (Factory)0x0) {
      pbVar23 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                       &local_318,SUB81(&local_368,0));
      local_1258 = (Group *)CONCAT44(uVar40,uVar39);
      pGStack_1250 = (Group *)((double)pGVar14 + (double)CONCAT44(uVar32,uVar31));
      local_368 = *(Group **)(this + 0x18);
      pGStack_360 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
      pGStack_338 = *(Group **)(this + 0x28);
      pGStack_330 = *(Group **)(this + 0x30);
      local_348 = *(Group **)(this + 0x18);
      pGStack_340 = *(Group **)(this + 0x20);
      local_2f8 = local_368;
      pGStack_2f0 = pGStack_360;
      local_2e8 = pGStack_338;
      uStack_2e0 = pGStack_330;
      AddDimensionArrow(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                        (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)&local_1258,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)(this + 0x150),false,
                        pbVar23);
      if (0xf < pGStack_300) {
        pGVar19 = local_318;
        if ((0xfff < (longlong)pGStack_300 + 1U) &&
           (pGVar19 = *(Group **)(local_318 + -8),
           (Group *)0x1f < local_318 + (-8 - (longlong)pGVar19))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pGVar19);
      }
    }
    if (local_de8 != '\0') {
      FUN_18000a8d0((longlong)local_1108);
    }
    if (local_788 != false) {
      FUN_18000a8d0((longlong)local_aa8);
    }
  }
  pGVar27 = pGStack_11e0;
  pGVar19 = *(Group **)(this + 0x70);
  dVar16 = *(double *)(this + 0x78);
  bVar11 = dVar16 == 0.0;
  local_318 = pGVar19;
  plStack_310 = (longlong *)dVar16;
  if (!bVar11) {
    local_1258 = *(Group **)(this + 0x160);
    dVar15 = *(double *)(this + 0x168) + *(double *)(this + 0x110);
    local_2b8 = *(Group **)(this + 0x170);
    pGVar7 = (Group *)(*(double *)(this + 0x178) + *(double *)(this + 0x120));
    uVar33 = (uint)DAT_18001e0d0;
    uVar34 = (uint)((ulonglong)DAT_18001e0d0 >> 0x20);
    local_368._0_4_ = SUB84(local_1258,0);
    uVar37 = local_368._0_4_;
    local_368._4_4_ = SUB84(local_1258,4);
    uVar38 = local_368._4_4_;
    FVar4 = this[0xe2];
    local_ab8 = bVar11;
    pGStack_2b0 = pGVar7;
    if (FVar4 != (Factory)0x0) {
      pGStack_1250 = (Group *)(dVar15 + (double)CONCAT44(uVar32,uVar31));
      pGStack_2f0 = pGStack_11e0;
      uStack_2e0 = (Group *)CONCAT44((uint)((ulonglong)*(undefined8 *)(this + 0x50) >> 0x20) ^
                                     uVar34,(uint)*(undefined8 *)(this + 0x50) ^ uVar33);
      pGStack_338 = *(Group **)(this + 0x28);
      pGStack_360 = (Group *)(*(double *)(this + 0x30) + *(double *)(this + 0x50));
      local_348 = *(Group **)(this + 0x18);
      pGStack_340 = *(Group **)(this + 0x20);
      local_368._4_4_ = (undefined4)((ulonglong)pGStack_338 >> 0x20);
      local_368._0_4_ = SUB84(pGStack_338,0);
      local_458 = bVar11;
      pGStack_330 = pGStack_360;
      local_2e8 = local_1258;
      FUN_180004980(local_778,*(undefined8 *)this,(undefined8 *)(this + 8),
                    (undefined8 *)(this + 0x1b8),&local_348,&local_2f8,&local_1258,
                    (undefined8 *)(this + 0x160),bVar11);
    }
    local_458 = FVar4 != (Factory)0x0 || bVar11;
    uVar39 = (undefined4)local_2b8;
    uVar40 = local_2b8._4_4_;
    if (this[0xe3] != (Factory)0x0) {
      pGStack_2b0 = (Group *)((double)pGVar7 + (double)CONCAT44(uVar32,uVar31));
      pGStack_2f0 = pGVar27;
      local_2e8 = (Group *)CONCAT44(local_368._4_4_,local_368._0_4_);
      uStack_2e0 = (Group *)CONCAT44((uint)((ulonglong)*(undefined8 *)(this + 0x50) >> 0x20) ^
                                     uVar34,(uint)*(undefined8 *)(this + 0x50) ^ uVar33);
      local_1258 = *(Group **)(this + 0x28);
      pGStack_1250 = (Group *)(*(double *)(this + 0x30) + *(double *)(this + 0x50));
      local_368 = *(Group **)(this + 0x18);
      pGStack_360 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
      uVar26 = *(undefined8 *)this;
      local_348 = local_368;
      pGStack_340 = pGStack_360;
      pGStack_338 = local_1258;
      pGStack_330 = pGStack_1250;
      if (local_ab8 != '\0') {
        FUN_18000a8d0((longlong)local_dd8);
        local_ab8 = '\0';
      }
      FUN_180004980(local_dd8,uVar26,(undefined8 *)(this + 8),(undefined8 *)(this + 0x1b8),
                    &local_348,&local_2f8,&local_2b8,(undefined8 *)(this + 0x170),1);
      local_ab8 = '\x01';
    }
    local_1258 = *(Group **)(this + 0x28);
    pGStack_1250 = (Group *)(*(double *)(this + 0x30) + *(double *)(this + 0x50));
    local_2f8 = *(Group **)(this + 0x18);
    pGStack_2f0 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
    local_368 = *(Group **)(this + 0x28);
    pGStack_360 = (Group *)(*(double *)(this + 0x30) + *(double *)(this + 0x50));
    local_348 = *(Group **)(this + 0x18);
    pGStack_340 = *(Group **)(this + 0x20);
    pGStack_338 = local_368;
    pGStack_330 = pGStack_360;
    local_2e8 = local_1258;
    uStack_2e0 = pGStack_1250;
    AddGridLine(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8);
    if (local_120 != local_118) {
      local_118 = local_120;
    }
    bVar11 = false;
    pGStack_11e0 = (Group *)0x0;
    dVar12 = 0.0;
    pGStack_1230 = (Group *)0x0;
    dVar17 = 0.0;
    plVar21 = *(longlong **)(this + 0x180);
    plVar6 = *(longlong **)(this + 0x188);
    if (plVar21 == plVar6) {
LAB_18000ce3d:
      uVar31 = SUB84(DAT_18001e538,0);
      uVar32 = (undefined4)((ulonglong)DAT_18001e538 >> 0x20);
    }
    else {
      do {
        pGStack_11f0 = (Group *)plVar21[1];
        local_11f8 = (Group *)*plVar21;
        if ((double)pGStack_11f0 <= 0.0) {
          pGStack_1250 = (Group *)0x0;
          if (local_118 == local_110) {
            FUN_18000a110((longlong *)&local_120,local_118,&local_1258);
          }
          else {
            *local_118 = (longlong)local_1258;
            local_118[1] = 0;
            local_118 = local_118 + 2;
          }
        }
        else {
          local_1218 = (Group *)CONCAT44(uStack_11e4,local_11e8);
          pGStack_1210 = (Group *)(((double)plVar21[1] * *(double *)(this + 0x50)) /
                                   *(double *)(this + 0x78) + (double)pGStack_11e0);
          dVar13 = (double)pGStack_11f0 + dVar12;
          if (dVar16 <= dVar13) {
            pGStack_2b0 = (Group *)0x0;
            local_368 = pGVar19;
            pGStack_360 = (Group *)(dVar16 - dVar12);
            ppGVar29 = (Group **)&local_2b8;
            if (0.0 <= dVar16 - dVar12) {
              ppGVar29 = &local_368;
            }
            if (local_118 != local_110) {
              pGVar27 = ppGVar29[1];
              *local_118 = (longlong)*ppGVar29;
              local_118[1] = (longlong)pGVar27;
              local_118 = local_118 + 2;
              pGStack_11e0 = pGStack_1210;
              dVar12 = dVar13;
              goto LAB_18000cb0c;
            }
            FUN_18000a110((longlong *)&local_120,local_118,ppGVar29);
          }
          else {
            if (local_118 == local_110) {
              FUN_18000a110((longlong *)&local_120,local_118,&local_11f8);
            }
            else {
              *local_118 = *plVar21;
              local_118[1] = (longlong)pGStack_11f0;
              local_118 = local_118 + 2;
            }
            if (local_458 != false) {
              plVar20 = (longlong *)
                        GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                               &local_368,SUB81(&local_11f8,0));
              if (local_548 != plVar20) {
                psVar2 = (size_t *)(plVar20 + 2);
                if (0xf < (ulonglong)plVar20[3]) {
                  plVar20 = (longlong *)*plVar20;
                }
                FUN_18000d7c0(local_548,plVar20,*psVar2);
              }
              FUN_180005ca0(local_778,(Path *)&local_11e8,(Path *)&local_1218);
              if (0xf < local_350) {
                FUN_180008e40(&local_368,local_368,local_350);
              }
            }
            if (local_ab8 != '\0') {
              plVar20 = (longlong *)
                        GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                               &local_368,SUB81(&local_11f8,0));
              if (local_ba8 != plVar20) {
                psVar2 = (size_t *)(plVar20 + 2);
                if (0xf < (ulonglong)plVar20[3]) {
                  plVar20 = (longlong *)*plVar20;
                }
                FUN_18000d7c0(local_ba8,plVar20,*psVar2);
              }
              FUN_180005ca0(local_dd8,(Path *)&local_11e8,(Path *)&local_1218);
              if (0xf < local_350) {
                FUN_180008e40(&local_368,local_368,local_350);
              }
            }
            local_2e8 = *(Group **)(this + 0x28);
            uStack_2e0 = (Group *)((*(double *)(this + 0x30) + *(double *)(this + 0x50)) -
                                  (double)pGStack_1210);
            local_2f8 = *(Group **)(this + 0x18);
            pGStack_2f0 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
            local_368 = *(Group **)(this + 0x28);
            pGStack_360 = (Group *)((*(double *)(this + 0x30) + *(double *)(this + 0x50)) -
                                   (double)pGStack_1210);
            local_348 = *(Group **)(this + 0x18);
            pGStack_340 = *(Group **)(this + 0x20);
            pGStack_338 = local_368;
            pGStack_330 = pGStack_360;
            AddGridLine(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                        (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8);
            local_1238 = local_1218;
            pGStack_1230 = pGStack_1210;
            bVar11 = true;
            dVar17 = dVar13;
          }
          local_11e8 = (undefined4)local_1218;
          uStack_11e4 = local_1218._4_4_;
          pGStack_11e0 = pGStack_1210;
          dVar12 = dVar13;
        }
LAB_18000cb0c:
        plVar21 = plVar21 + 2;
      } while (plVar21 != plVar6);
      if (!bVar11) goto LAB_18000ce3d;
      if (local_458 == false) {
        uVar31 = SUB84(DAT_18001e538,0);
        uVar32 = (undefined4)((ulonglong)DAT_18001e538 >> 0x20);
        uVar35 = SUB84(DAT_18001e030,0);
        uVar36 = (undefined4)((ulonglong)DAT_18001e030 >> 0x20);
      }
      else {
        pGStack_360 = (Group *)(dVar16 - dVar17);
        local_368 = pGVar19;
        plVar21 = (longlong *)
                  GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                         &local_2f8,SUB81(&local_368,0));
        if (local_548 != plVar21) {
          psVar2 = (size_t *)(plVar21 + 2);
          if (0xf < (ulonglong)plVar21[3]) {
            plVar21 = (longlong *)*plVar21;
          }
          FUN_18000d7c0(local_548,plVar21,*psVar2);
        }
        if ((Group *)0xf < uStack_2e0) {
          pGVar27 = local_2f8;
          if (((Group *)0xfff < uStack_2e0 + 1) &&
             (pGVar27 = *(Group **)(local_2f8 + -8),
             (Group *)0x1f < local_2f8 + (-8 - (longlong)pGVar27))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(pGVar27);
        }
        FUN_180005ca0(local_778,(Path *)&local_1238,(Path *)(this + 0x48));
        pGVar27 = *(Group **)(this + 0x1c8);
        pPVar22 = FUN_180007130(local_778,(Path *)&local_1228);
        pCVar8 = *(ContentObject **)pPVar22;
        *(undefined8 *)pPVar22 = 0;
        ArtDoc::Group::AddOnTop(pGVar27,pCVar8);
        if (local_1228 != (Group *)0x0) {
          (*(code *)**(undefined8 **)local_1228)(local_1228,1);
        }
        uVar35 = SUB84(DAT_18001e030,0);
        uVar36 = (undefined4)((ulonglong)DAT_18001e030 >> 0x20);
        local_368 = *(Group **)(this + 0x160);
        uVar31 = SUB84(DAT_18001e538,0);
        uVar32 = (undefined4)((ulonglong)DAT_18001e538 >> 0x20);
        pGStack_360 = (Group *)(*(double *)(this + 0x168) +
                                *(double *)(this + 0x110) * DAT_18001e030 + DAT_18001e538);
        local_1258 = local_478;
        pGStack_1250 = pGStack_470;
        pauVar24 = (undefined1 (*) [16])&local_1258;
        if ((double)pGStack_470 < (double)pGStack_360) {
          pauVar24 = (undefined1 (*) [16])&local_368;
        }
        auVar3 = *pauVar24;
        uVar37 = auVar3._0_4_;
        uVar38 = auVar3._4_4_;
        dVar15 = auVar3._8_8_;
      }
      if (local_ab8 != '\0') {
        pGStack_360 = (Group *)(dVar16 - dVar17);
        local_368 = pGVar19;
        plVar21 = (longlong *)
                  GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                         &local_2f8,SUB81(&local_368,0));
        if (local_ba8 != plVar21) {
          psVar2 = (size_t *)(plVar21 + 2);
          if (0xf < (ulonglong)plVar21[3]) {
            plVar21 = (longlong *)*plVar21;
          }
          FUN_18000d7c0(local_ba8,plVar21,*psVar2);
        }
        if ((Group *)0xf < uStack_2e0) {
          pGVar19 = local_2f8;
          if (((Group *)0xfff < uStack_2e0 + 1) &&
             (pGVar19 = *(Group **)(local_2f8 + -8),
             (Group *)0x1f < local_2f8 + (-8 - (longlong)pGVar19))) {
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(pGVar19);
        }
        FUN_180005ca0(local_dd8,(Path *)&local_1238,(Path *)(this + 0x48));
        pGVar19 = *(Group **)(this + 0x1c8);
        pPVar22 = FUN_180007130(local_dd8,(Path *)&local_1228);
        pCVar8 = *(ContentObject **)pPVar22;
        *(undefined8 *)pPVar22 = 0;
        ArtDoc::Group::AddOnTop(pGVar19,pCVar8);
        if (local_1228 != (Group *)0x0) {
          (*(code *)**(undefined8 **)local_1228)(local_1228,1);
        }
        local_368 = *(Group **)(this + 0x170);
        pGStack_360 = (Group *)(*(double *)(this + 0x178) +
                                *(double *)(this + 0x120) * (double)CONCAT44(uVar36,uVar35) +
                               (double)CONCAT44(uVar32,uVar31));
        local_1258 = local_ad8;
        pGStack_1250 = pGStack_ad0;
        pauVar24 = (undefined1 (*) [16])&local_1258;
        if ((double)pGStack_ad0 < (double)pGStack_360) {
          pauVar24 = (undefined1 (*) [16])&local_368;
        }
        auVar3 = *pauVar24;
        uVar39 = auVar3._0_4_;
        uVar40 = auVar3._4_4_;
        pGVar7 = auVar3._8_8_;
      }
    }
    local_368 = *(Group **)(this + 0x18);
    pGStack_360 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
    pGStack_338 = *(Group **)(this + 0x28);
    pGStack_330 = *(Group **)(this + 0x30);
    local_348 = *(Group **)(this + 0x18);
    pGStack_340 = *(Group **)(this + 0x20);
    local_2f8 = local_368;
    pGStack_2f0 = pGStack_360;
    local_2e8 = pGStack_338;
    uStack_2e0 = pGStack_330;
    AddGridLine(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8);
    if (this[0xe2] != (Factory)0x0) {
      pbVar23 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                       &local_2b8,SUB81(&local_318,0));
      local_1258 = (Group *)CONCAT44(uVar38,uVar37);
      pGStack_1250 = (Group *)(dVar15 + (double)CONCAT44(uVar32,uVar31));
      local_348 = *(Group **)(this + 0x18);
      pGStack_340 = *(Group **)(this + 0x20);
      pFVar1 = this + 0x28;
      pGStack_338 = *(Group **)pFVar1;
      local_368 = *(Group **)pFVar1;
      local_2e8 = *(Group **)pFVar1;
      uStack_2e0 = *(Group **)(this + 0x30);
      pGStack_360 = (Group *)((double)uStack_2e0 + *(double *)(this + 0x50));
      pGStack_330 = pGStack_360;
      local_2f8 = local_348;
      pGStack_2f0 = pGStack_340;
      AddDimensionArrow(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                        (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)&local_1258,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)(this + 0x160),false,
                        pbVar23);
      if (0xf < local_2a0) {
        pGVar19 = local_2b8;
        if ((0xfff < local_2a0 + 1) &&
           (pGVar19 = *(Group **)(local_2b8 + -8),
           (Group *)0x1f < local_2b8 + (-8 - (longlong)pGVar19))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pGVar19);
      }
    }
    if (this[0xe3] != (Factory)0x0) {
      pbVar23 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                GetDistanceString(this,(CoordinateBase<YAGL::MilliPointCoordinateSystem> *)
                                       &local_2b8,SUB81(&local_318,0));
      local_1258 = (Group *)CONCAT44(uVar40,uVar39);
      pGStack_1250 = (Group *)((double)pGVar7 + (double)CONCAT44(uVar32,uVar31));
      local_2f8 = *(Group **)(this + 0x18);
      pGStack_2f0 = (Group *)(*(double *)(this + 0x20) + *(double *)(this + 0x40));
      local_368 = *(Group **)(this + 0x28);
      pGStack_360 = *(Group **)(this + 0x30);
      pGStack_330 = (Group *)((double)pGStack_360 + *(double *)(this + 0x50));
      local_348 = *(Group **)(this + 0x18);
      plStack_310 = *(longlong **)(this + 0x20);
      pGStack_340 = (Group *)((double)plStack_310 + *(double *)(this + 0x40));
      pGStack_338 = local_368;
      local_318 = local_348;
      local_2e8 = local_368;
      uStack_2e0 = pGStack_360;
      AddDimensionArrow(this,(PointBase<YAGL::MilliPointCoordinateSystem> *)&local_348,
                        (PointBase<YAGL::MilliPointCoordinateSystem> *)&local_2f8,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)&local_1258,
                        (CoordinateBase<YAGL::MilliPointCoordinateSystem> *)(this + 0x170),true,
                        pbVar23);
      if (0xf < local_2a0) {
        pGVar19 = local_2b8;
        if ((0xfff < local_2a0 + 1) &&
           (pGVar19 = *(Group **)(local_2b8 + -8),
           (Group *)0x1f < local_2b8 + (-8 - (longlong)pGVar19))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pGVar19);
      }
    }
    if (local_ab8 != '\0') {
      FUN_18000a8d0((longlong)local_dd8);
    }
    if (local_458 != false) {
      FUN_18000a8d0((longlong)local_778);
    }
  }
  if (local_120 != local_118) {
    pdVar28 = (double *)(*(longlong *)(this + 0x180) + 8);
    do {
      if ((DAT_18001e528 <= (double)local_120[1] - *pdVar28) ||
         ((double)local_120[1] - *pdVar28 <= DAT_18001e548)) goto LAB_18000d1b1;
      local_120 = local_120 + 2;
      pdVar28 = pdVar28 + 2;
    } while (local_120 != local_118);
  }
  if (local_108 != local_100) {
    pdVar28 = (double *)(*(longlong *)(this + 0x198) + 8);
    do {
      if ((DAT_18001e528 <= (double)local_108[1] - *pdVar28) ||
         ((double)local_108[1] - *pdVar28 <= DAT_18001e548)) goto LAB_18000d1b1;
      local_108 = local_108 + 2;
      pdVar28 = pdVar28 + 2;
    } while (local_108 != local_100);
  }
LAB_18000d1e6:
  pGVar19 = (Group *)FUN_180018428(0x520);
  local_1228 = pGVar19;
  if (pGVar19 == (Group *)0x0) {
    pGVar19 = (Group *)0x0;
  }
  else {
    ArtDoc::Group::Group(pGVar19,0x4000018d);
    *(undefined ***)pGVar19 = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
    *(undefined ***)(pGVar19 + 0x20) = _vftable__for__ArtDoc__Visitable__;
    FUN_1800047a0((undefined8 *)(pGVar19 + 0x370),local_298);
  }
  *in_RDX = pGVar19;
  local_1208 = uVar30 | 3;
  pCVar8 = *(ContentObject **)(this + 0x1c8);
  if (pCVar8 != (ContentObject *)0x0) {
    lVar10 = *(longlong *)(pCVar8 + 0x360);
    *(undefined8 *)(this + 0x1c8) = 0;
    if (lVar10 == 0) {
      (*(code *)**(undefined8 **)pCVar8)(pCVar8,1);
    }
    else {
      ArtDoc::Group::AddOnTop(pGVar19,pCVar8);
    }
  }
  pCVar8 = *(ContentObject **)(this + 0x1d0);
  if (pCVar8 != (ContentObject *)0x0) {
    if (*(longlong *)(pCVar8 + 0x360) == 0) {
      *(undefined8 *)(this + 0x1d0) = 0;
      (*(code *)**(undefined8 **)pCVar8)(pCVar8,1);
    }
    else {
      pGVar19 = (Group *)*in_RDX;
      *(undefined8 *)(this + 0x1d0) = 0;
      ArtDoc::Group::AddOnTop(pGVar19,pCVar8);
    }
  }
  FUN_1800055f0((longlong)local_298);
  return;
LAB_18000d1b1:
  pEVar25 = ArtDoc::Document::GetErrorReporter(*(Document **)this);
  pcVar9 = *(code **)(*(longlong *)pEVar25 + 0x10);
  uVar26 = RowsAndColumnsCorrectedError::RowsAndColumnsCorrectedError
                     ((RowsAndColumnsCorrectedError *)&local_2f8);
  (*pcVar9)(pEVar25,uVar26);
  RowsAndColumnsCorrectedError::~RowsAndColumnsCorrectedError
            ((RowsAndColumnsCorrectedError *)&local_2f8);
  goto LAB_18000d1e6;
}

```
