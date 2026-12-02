---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18002ee00
funcao: InitializeBarcodes
nome: Ghidra `InitializeBarcodes` (namespace demangled)
confianca: alta
xrefs: [0x18002f9d0, 0x1800301e0, 0x180019f60, 0x18005fa70, 0x18002fef0, 0x18002bef0, 0x180031560, 0x18002f990, 0x180030cc0, 0x18005f580, 0x180002960, 0x18005f940, 0x18005f904, 0x1800314b0, 0x18002fa00]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# InitializeBarcodes

**Endereço:** `0x18002ee00`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `void __cdecl InitializeBarcodes(void)`  
**Confiança:** alta

## Interpretação

Registro global de symbologies: chama ArtProCore::registerCreator para cada família, Creator(), setGetBarParametersToXMPlBarcodeFunction, AddEventHandler e GetLocalizedUTF8String. É o inicializador que popula a tabela de criadores usada por toda a DLL — evidência de que o conjunto de symbologies é fixo e registrado em runtime.

## Xrefs

- chamadores: ``
- chamados: `18002f9d0 FUN_18002f9d0; 1800301e0 FUN_1800301e0; 180019f60 FUN_180019f60; 18005fa70 __security_check_cookie; 18002fef0 FUN_18002fef0; 18002bef0 FUN_18002bef0; 180031560 FUN_180031560; EXTERNAL:0000003a GetLocalizedUTF8String; 18002f990 FUN_18002f990; 180030cc0 FUN_180030cc0; 18005f580 FUN_18005f580; EXTERNAL:0000004b AddEventHandler; EXTERNAL:000000ae registerCreator; 180002960 FUN_180002960; EXTERNAL:0000003d Creator; EXTERNAL:00000014 setGetBarParametersToXMPlBarcodeFunction; 18005f940 free; 18005f904 FUN_18005f904; 1800314b0 FUN_1800314b0; 18002fa00 FUN_18002fa00; EXTERNAL:0000013a _invalid_parameter_noinfo_noreturn`

## Símbolo demangled (comentário do decompilador)

```
/* 0x2ee00  697  ?InitializeBarcodes@@YAXXZ */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl InitializeBarcodes(void) */

void __cdecl InitializeBarcodes(void)

{
  int *piVar1;
  undefined ***pppuVar2;
  code *pcVar3;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar4;
  void *pvVar5;
  code *pcVar6;
  uint *puVar7;
  undefined8 uVar8;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> **ppbVar9;
  Creator *pCVar10;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *_Memory;
  void *pvVar11;
  uint *puVar12;
  int iVar13;
  uint uVar14;
  ulonglong uVar15;
  undefined **ppuVar16;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> **ppbVar17;
  BarID **ppBVar18;
  undefined1 auStack_408 [32];
  byte local_3e8;
  Creator *local_3e0;
  Creator *local_3d8;
  longlong *local_3d0;
  undefined **local_3c8;
  code *local_3c0;
  undefined ***local_390;
  void *local_388;
  undefined8 uStack_380;
  undefined8 local_378;
  ulonglong local_370;
  undefined **local_368;
  code *local_360;
  undefined ***local_330;
  undefined **local_328;
  code *local_320;
  undefined ***local_2f0;
  basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> local_2e8;
  undefined7 uStack_2e7;
  undefined8 local_2d8;
  ulonglong local_2d0;
  void *local_2c8;
  undefined8 uStack_2c0;
  undefined8 local_2b8;
  ulonglong local_2b0;
  void *local_2a8;
  undefined8 uStack_2a0;
  undefined8 local_298;
  ulonglong local_290;
  undefined **local_288 [7];
  undefined ***local_250;
  ulonglong local_248;
  code *local_240 [5];
  uint *local_218;
  uint *puStack_210;
  longlong local_208;
  ulonglong local_1f8;
  undefined1 local_1f0 [40];
  basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> local_1c8;
  undefined7 uStack_1c7;
  undefined8 local_1b8;
  ulonglong local_1b0;
  ulonglong local_1a8;
  undefined1 local_1a0 [40];
  longlong local_178 [7];
  longlong *local_140;
  longlong local_138 [7];
  longlong *local_100;
  longlong local_f8 [7];
  longlong *local_c0;
  undefined **local_b8 [7];
  undefined ***local_80;
  longlong local_78 [7];
  longlong *local_40;
  ulonglong local_38;
  
                    /* 0x2ee00  697  ?InitializeBarcodes@@YAXXZ */
  pcVar6 = gGetBarcodeCodeFunction_exref;
  local_38 = DAT_18009a740 ^ (ulonglong)auStack_408;
  local_b8[0] = std::
                _Func_impl_no_alloc<`void___cdecl_InitializeBarcodes(void)'::`2'::<lambda_1>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,ArtProCore::Creator_const&___ptr64,std::map<int,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::less<int>,std::allocator<std::pair<int_const_,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_>_>_>*___ptr64>
                ::vftable;
  local_80 = local_b8;
  local_40 = (longlong *)0x0;
  FUN_18002fef0((longlong)local_78,(longlong *)local_b8);
  FUN_18002fef0((longlong)local_b8,(longlong *)pcVar6);
  FUN_18002fef0((longlong)pcVar6,local_78);
  if (local_40 != (longlong *)0x0) {
    (**(code **)(*local_40 + 0x20))
              (local_40,CONCAT71((int7)((ulonglong)local_78 >> 8),local_40 != local_78));
  }
  if (local_80 != (undefined ***)0x0) {
    (*(code *)(*local_80)[4])
              (local_80,CONCAT71((int7)((ulonglong)local_b8 >> 8),local_80 != local_b8));
  }
  pcVar6 = gGetGS1DataBarExpandedStackedRowWidthFunction_exref;
  local_368 = std::
              _Func_impl_no_alloc<int_(__cdecl*)(std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const&___ptr64),int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
              ::vftable;
  local_360 = GetGS1DataBarExpandedStackedRowWidth;
  local_330 = &local_368;
  local_140 = (longlong *)0x0;
  local_140 = FUN_18002f990((longlong)&local_368,local_178);
  if (local_330 != (undefined ***)0x0) {
    (*(code *)(*local_330)[4])
              (local_330,CONCAT71((int7)((ulonglong)&local_368 >> 8),local_330 != &local_368));
    local_330 = (undefined ***)0x0;
  }
  pppuVar2 = *(undefined ****)(pcVar6 + 0x38);
  if (pppuVar2 != (undefined ***)0x0) {
    if (pppuVar2 == (undefined ***)pcVar6) {
      local_330 = (undefined ***)(*(code *)(*pppuVar2)[1])(pppuVar2,&local_368);
      pcVar3 = *(code **)(pcVar6 + 0x38);
      if (pcVar3 == (code *)0x0) goto LAB_18002ef98;
      (**(code **)(*(longlong *)pcVar3 + 0x20))(pcVar3,pcVar3 != pcVar6);
    }
    else {
      local_330 = pppuVar2;
    }
    *(undefined8 *)(pcVar6 + 0x38) = 0;
  }
LAB_18002ef98:
  if (local_140 != (longlong *)0x0) {
    if (local_140 == local_178) {
      uVar8 = (**(code **)(*local_140 + 8))(local_140,pcVar6);
      *(undefined8 *)(pcVar6 + 0x38) = uVar8;
      if (local_140 != (longlong *)0x0) {
        (**(code **)(*local_140 + 0x20))
                  (local_140,CONCAT71((int7)((ulonglong)local_178 >> 8),local_140 != local_178));
      }
    }
    else {
      *(longlong **)(pcVar6 + 0x38) = local_140;
    }
  }
  if (local_330 != (undefined ***)0x0) {
    (*(code *)(*local_330)[4])
              (local_330,CONCAT71((int7)((ulonglong)&local_368 >> 8),local_330 != &local_368));
  }
  pcVar6 = gSetBarcodeParametersFunction_exref;
  local_328 = std::_Func_impl_no_alloc<void_(__cdecl*)(jobstr&___ptr64),void,jobstr&___ptr64>::
              vftable;
  local_320 = FUN_18002f940;
  local_2f0 = &local_328;
  local_100 = (longlong *)0x0;
  local_100 = FUN_18002f9d0((longlong)&local_328,local_138);
  if (local_2f0 != (undefined ***)0x0) {
    (*(code *)(*local_2f0)[4])
              (local_2f0,CONCAT71((int7)((ulonglong)&local_328 >> 8),local_2f0 != &local_328));
    local_2f0 = (undefined ***)0x0;
  }
  pppuVar2 = *(undefined ****)(pcVar6 + 0x38);
  if (pppuVar2 != (undefined ***)0x0) {
    if (pppuVar2 == (undefined ***)pcVar6) {
      local_2f0 = (undefined ***)(*(code *)(*pppuVar2)[1])(pppuVar2,&local_328);
      pcVar3 = *(code **)(pcVar6 + 0x38);
      if (pcVar3 == (code *)0x0) goto LAB_18002f0bc;
      (**(code **)(*(longlong *)pcVar3 + 0x20))(pcVar3,pcVar3 != pcVar6);
    }
    else {
      local_2f0 = pppuVar2;
    }
    *(undefined8 *)(pcVar6 + 0x38) = 0;
  }
LAB_18002f0bc:
  if (local_100 != (longlong *)0x0) {
    if (local_100 == local_138) {
      uVar8 = (**(code **)(*local_100 + 8))(local_100,pcVar6);
      *(undefined8 *)(pcVar6 + 0x38) = uVar8;
      if (local_100 != (longlong *)0x0) {
        (**(code **)(*local_100 + 0x20))
                  (local_100,CONCAT71((int7)((ulonglong)local_138 >> 8),local_100 != local_138));
      }
    }
    else {
      *(longlong **)(pcVar6 + 0x38) = local_100;
    }
  }
  if (local_2f0 != (undefined ***)0x0) {
    (*(code *)(*local_2f0)[4])
              (local_2f0,CONCAT71((int7)((ulonglong)&local_328 >> 8),local_2f0 != &local_328));
  }
  pcVar6 = gGetBarcodeTypeNameFunction_exref;
  local_288[0] = std::
                 _Func_impl_no_alloc<`void___cdecl_InitializeBarcodes(void)'::`2'::<lambda_2>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,ArtProCore::Creator_const&___ptr64>
                 ::vftable;
  local_250 = local_288;
  local_c0 = (longlong *)0x0;
  local_c0 = FUN_18002fa00(local_288,local_f8);
  if (local_250 != (undefined ***)0x0) {
    (*(code *)(*local_250)[4])
              (local_250,CONCAT71((int7)((ulonglong)local_288 >> 8),local_250 != local_288));
    local_250 = (undefined ***)0x0;
  }
  pppuVar2 = *(undefined ****)(pcVar6 + 0x38);
  if (pppuVar2 != (undefined ***)0x0) {
    if (pppuVar2 == (undefined ***)pcVar6) {
      local_250 = (undefined ***)(*(code *)(*pppuVar2)[1])(pppuVar2,local_288);
      pcVar3 = *(code **)(pcVar6 + 0x38);
      if (pcVar3 == (code *)0x0) goto LAB_18002f1f6;
      (**(code **)(*(longlong *)pcVar3 + 0x20))(pcVar3,pcVar3 != pcVar6);
    }
    else {
      local_250 = pppuVar2;
    }
    *(undefined8 *)(pcVar6 + 0x38) = 0;
  }
LAB_18002f1f6:
  if (local_c0 != (longlong *)0x0) {
    if (local_c0 == local_f8) {
      uVar8 = (**(code **)(*local_c0 + 8))(local_c0,pcVar6);
      *(undefined8 *)(pcVar6 + 0x38) = uVar8;
      if (local_c0 != (longlong *)0x0) {
        (**(code **)(*local_c0 + 0x20))
                  (local_c0,CONCAT71((int7)((ulonglong)local_f8 >> 8),local_c0 != local_f8));
      }
    }
    else {
      *(longlong **)(pcVar6 + 0x38) = local_c0;
    }
  }
  if (local_250 != (undefined ***)0x0) {
    (*(code *)(*local_250)[4])
              (local_250,CONCAT71((int7)((ulonglong)local_288 >> 8),local_250 != local_288));
  }
  local_3c8 = std::
              _Func_impl_no_alloc<struct_XMPlBarcode_(__cdecl*)(ArtProCore::Creator_const&___ptr64),XMPlBarcode,ArtProCore::Creator_const&___ptr64>
              ::vftable;
  local_3c0 = FUN_18002d0f0;
  local_390 = &local_3c8;
  ArtProLib::XMPComposer::setGetBarParametersToXMPlBarcodeFunction(&local_3c8);
  if (DAT_18009ddb8 == '\0') {
    DAT_18009ddb8 = '\x01';
    *(undefined1 **)gJobTicketCreateBarcodeInfo_exref = &LAB_180015120;
    ppBVar18 = &baridtab;
    ppbVar17 = &gBarcodeNames;
    ppuVar16 = &PTR_DAT_180075610;
    uVar15 = 0;
    do {
      uStack_2a0 = 0;
      local_298 = 0;
      local_290 = 0xf;
      local_2a8 = (void *)0x0;
      local_2c8 = (void *)0x0;
      uStack_2c0 = 0;
      local_2b8 = 0;
      local_2b0 = 0;
      FUN_180002960(&local_2c8,*ppuVar16,(size_t)ppuVar16[1]);
      local_378 = 8;
      local_370 = 0xf;
      local_388 = (void *)0x2f45444f43524142;
      uStack_380 = 0;
      FUN_18002bef0((undefined8 *)&local_2e8,(ulonglong)local_3e8,&local_388,&local_2c8);
      ppbVar9 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> **)
                ArtProCore::GetLocalizedUTF8String(&local_1c8,&local_2e8);
      if (ppbVar17 != ppbVar9) {
        if ((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0xf < ppbVar17[3]) {
          pbVar4 = *ppbVar17;
          _Memory = pbVar4;
          if (((basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0xfff <
               ppbVar17[3] + 1) &&
             (_Memory = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)
                         (pbVar4 + -8),
             (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x1f <
             pbVar4 + (-8 - (longlong)_Memory))) goto LAB_18002f5fb;
          free(_Memory);
        }
        ppbVar17[2] = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0;
        ppbVar17[3] = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0xf;
        *(undefined1 *)ppbVar17 = 0;
        pbVar4 = ppbVar9[1];
        *ppbVar17 = *ppbVar9;
        ppbVar17[1] = pbVar4;
        pbVar4 = ppbVar9[3];
        ppbVar17[2] = ppbVar9[2];
        ppbVar17[3] = pbVar4;
        ppbVar9[2] = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0;
        ppbVar9[3] = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0xf;
        *(undefined1 *)ppbVar9 = 0;
      }
      if (0xf < local_1b0) {
        pvVar5 = (void *)CONCAT71(uStack_1c7,local_1c8);
        pvVar11 = pvVar5;
        if ((0xfff < local_1b0 + 1) &&
           (pvVar11 = *(void **)((longlong)pvVar5 + -8),
           0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar11)))) {
LAB_18002f5fb:
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar11);
      }
      local_1b8 = 0;
      local_1b0 = 0xf;
      local_1c8 = (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>)0x0;
      if (0xf < local_2d0) {
        pvVar5 = (void *)CONCAT71(uStack_2e7,local_2e8);
        pvVar11 = pvVar5;
        if ((0xfff < local_2d0 + 1) &&
           (pvVar11 = *(void **)((longlong)pvVar5 + -8),
           0x1f < (ulonglong)((longlong)pvVar5 + (-8 - (longlong)pvVar11)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar11);
      }
      local_2d8 = 0;
      local_2d0 = 0xf;
      local_2e8 = (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>)0x0;
      if (0xf < local_370) {
        pvVar11 = local_388;
        if ((0xfff < local_370 + 1) &&
           (pvVar11 = *(void **)((longlong)local_388 + -8),
           0x1f < (ulonglong)((longlong)local_388 + (-8 - (longlong)pvVar11)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar11);
      }
      if (0xf < local_2b0) {
        pvVar11 = local_2c8;
        if ((0xfff < local_2b0 + 1) &&
           (pvVar11 = *(void **)((longlong)local_2c8 + -8),
           0x1f < (ulonglong)((longlong)local_2c8 + (-8 - (longlong)pvVar11)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar11);
      }
      if (0xf < local_290) {
        pvVar11 = local_2a8;
        if ((0xfff < local_290 + 1) &&
           (pvVar11 = *(void **)((longlong)local_2a8 + -8),
           0x1f < (ulonglong)((longlong)local_2a8 + (-8 - (longlong)pvVar11)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar11);
      }
      pCVar10 = (Creator *)FUN_18005f904(0x48);
      local_3e0 = pCVar10;
      if (pCVar10 == (Creator *)0x0) {
        pCVar10 = (Creator *)0x0;
      }
      else {
        uVar14 = *(uint *)ppBVar18;
        ArtProCore::Creator::Creator(pCVar10,(jobstr *)0x0);
        *(undefined ***)pCVar10 = barCreator::_vftable_;
        *(undefined8 *)(pCVar10 + 0x40) = 0;
        *(uint *)(pCVar10 + 8) = (uVar14 & 0xff) * 0x100 + 0x1030000;
      }
      ArtDB::registerCreator((uint)*(byte *)ppBVar18 * 0x100 + 0x1030000,(ObjectCreator *)pCVar10);
      pCVar10 = (Creator *)FUN_18005f904(0x48);
      local_3d8 = pCVar10;
      if (pCVar10 == (Creator *)0x0) {
        pCVar10 = (Creator *)0x0;
      }
      else {
        uVar14 = *(uint *)ppBVar18;
        ArtProCore::Creator::Creator(pCVar10,(jobstr *)0x0);
        *(undefined ***)pCVar10 = barCreator::_vftable_;
        *(undefined8 *)(pCVar10 + 0x40) = 0;
        *(uint *)(pCVar10 + 8) = (uVar14 & 0xff) * 0x100 + 0x10e0000;
      }
      ArtDB::registerCreator((uint)*(byte *)ppBVar18 * 0x100 + 0x10e0000,(ObjectCreator *)pCVar10);
      uVar15 = uVar15 + 0x10;
      ppuVar16 = ppuVar16 + 2;
      ppbVar17 = ppbVar17 + 4;
      ppBVar18 = (BarID **)((longlong)ppBVar18 + 4);
    } while (uVar15 < 0x220);
    ppuVar16 = (undefined **)&DAT_180075ca0;
    do {
      uVar14 = *(uint *)ppuVar16;
      pCVar10 = (Creator *)FUN_18005f904(0x48);
      local_3d8 = pCVar10;
      if (pCVar10 == (Creator *)0x0) {
        pCVar10 = (Creator *)0x0;
      }
      else {
        ArtProCore::Creator::Creator(pCVar10,(jobstr *)0x0);
        *(undefined ***)pCVar10 = barCreator::_vftable_;
        *(undefined8 *)(pCVar10 + 0x40) = 0;
        *(uint *)(pCVar10 + 8) = (uVar14 & 0xff) * 0x100 + 0x1030000;
      }
      iVar13 = (uVar14 & 0xff) * 0x100;
      ArtDB::registerCreator(iVar13 + 0x1030000,(ObjectCreator *)pCVar10);
      pCVar10 = (Creator *)FUN_18005f904(0x48);
      uVar14 = iVar13 + 0x10e0000;
      local_3e0 = pCVar10;
      if (pCVar10 == (Creator *)0x0) {
        pCVar10 = (Creator *)0x0;
      }
      else {
        ArtProCore::Creator::Creator(pCVar10,(jobstr *)0x0);
        *(undefined ***)pCVar10 = barCreator::_vftable_;
        *(undefined8 *)(pCVar10 + 0x40) = 0;
        *(uint *)(pCVar10 + 8) = uVar14;
      }
      ArtDB::registerCreator(uVar14,(ObjectCreator *)pCVar10);
      ppuVar16 = (undefined **)((longlong)ppuVar16 + 4);
    } while (ppuVar16 !=
             &boost::signals2::detail::
              connection_body<std::pair<boost::signals2::detail::slot_meta_group,boost::optional<int>_>,boost::signals2::slot<void___cdecl(int),boost::function<void___cdecl(int)>_>,boost::signals2::mutex>
              ::vftable_meta_ptr);
    local_218 = (uint *)0x0;
    puStack_210 = (uint *)0x0;
    local_208 = 0;
    local_1f8 = 0;
    local_240[0] = FUN_18002daa0;
    local_248 = 0x180075f49;
    local_1a8 = 0;
    FUN_180031560(&local_1a8,&local_248);
    FUN_180031560(&local_248,&local_1f8);
    FUN_180031560(&local_1f8,&local_1a8);
    if (local_1a8 != 0) {
      if (((local_1a8 & 1) == 0) && (*(code **)(local_1a8 & 0xfffffffffffffffe) != (code *)0x0)) {
        (**(code **)(local_1a8 & 0xfffffffffffffffe))(local_1a0,local_1a0,2);
      }
      local_1a8 = 0;
    }
    if (local_248 != 0) {
      if (((local_248 & 1) == 0) && (*(code **)(local_248 & 0xfffffffffffffffe) != (code *)0x0)) {
        (**(code **)(local_248 & 0xfffffffffffffffe))(local_240,local_240,2);
      }
      local_248 = 0;
    }
    FUN_1800301e0(*(longlong **)(gOnUnitChanged_exref + 0x10),(longlong *)&local_3d8,
                  (longlong *)&local_218,0);
    if (local_3d0 != (longlong *)0x0) {
      LOCK();
      piVar1 = (int *)((longlong)local_3d0 + 0xc);
      iVar13 = *piVar1;
      *piVar1 = *piVar1 + -1;
      UNLOCK();
      if (iVar13 == 1) {
        (**(code **)(*local_3d0 + 0x10))();
      }
    }
    if (local_1f8 != 0) {
      if (((local_1f8 & 1) == 0) && (*(code **)(local_1f8 & 0xfffffffffffffffe) != (code *)0x0)) {
        (**(code **)(local_1f8 & 0xfffffffffffffffe))(local_1f0,local_1f0,2);
      }
      local_1f8 = 0;
    }
    puVar7 = puStack_210;
    puVar12 = local_218;
    if (local_218 != (uint *)0x0) {
      for (; puVar12 != puVar7; puVar12 = puVar12 + 6) {
        FUN_180030cc0(puVar12);
      }
      puVar12 = local_218;
      if ((0xfff < (ulonglong)(((local_208 - (longlong)local_218) / 0x18) * 0x18)) &&
         (puVar12 = *(uint **)(local_218 + -2),
         0x1f < (ulonglong)((longlong)local_218 + (-8 - (longlong)puVar12)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(puVar12);
    }
    local_3c8 = std::
                _Func_impl_no_alloc<int_(__cdecl*)(ArtProCore::Event_const&___ptr64),int,ArtProCore::Event_const&___ptr64>
                ::vftable;
    local_3c0 = FUN_18002d570;
    local_390 = &local_3c8;
    ArtProCore::AddEventHandler(&local_3c8);
    FUN_18005f580();
  }
  return;
}


```
