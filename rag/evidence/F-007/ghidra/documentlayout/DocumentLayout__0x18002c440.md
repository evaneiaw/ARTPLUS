---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x18002c440
nome: FUN_18002c440
assinatura: "undefined * FUN_18002c440(void)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Number"
---

# DocumentLayout :: FUN_18002c440 @ 0x18002c440

## Xrefs de entrada

- 18009c418  DATA  from <data>
- 180032ca7  UNCONDITIONAL_CALL  from LayoutModule @ 1800329c0

## Callees

- 180005d60  FUN_180005d60
- 18000a0b0  FUN_18000a0b0
- 18000b620  FUN_18000b620
- 18000b7f0  FUN_18000b7f0
- 180012620  FUN_180012620
- 18001cb60  FUN_18001cb60
- 18002b310  FUN_18002b310
- 18002b330  FUN_18002b330
- 18002b350  FUN_18002b350
- 18002b370  FUN_18002b370
- 18002b390  FUN_18002b390
- 18002b3b0  FUN_18002b3b0
- 18002c060  FUN_18002c060
- 18002c370  FUN_18002c370
- 1800511d4  FUN_1800511d4
- 180051210  free
- 1800512b0  __security_check_cookie
- 180051654  atexit
- 180051798  _Init_thread_footer
- 180051804  FUN_180051804
- EXTERNAL:00000156  Field
- EXTERNAL:00000157  AddVariableInformation
- EXTERNAL:00000158  SetSupportsUnits
- EXTERNAL:00000159  ~Field
- EXTERNAL:0000015a  AddIndexFormats
- EXTERNAL:0000015d  AddBasicField
- EXTERNAL:0000015e  AddListField
- EXTERNAL:0000015f  AddField
- EXTERNAL:00000213  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `Number of Grids`
- `Number of Rows`
- `First grid`
- `Second grid`
- `Third grid`
- `Number of Columns`
- `Width`
- `Height`
- `Right`
- `Bottom`
- `ColumnHeight`
- `RowWidth`
- `ColumnLeftTop`
- `ColumnRightTop`
- `RowTopLeft`
- `RowBottomLeft`
- `Horizontal Step`
- `STEPX`
- `Vertical Step`
- `STEPY`
- `Horizontal Gap`
- `Vertical Gap`
- `Cell Width`
- `Cell Height`
- `Bleed`
- `OverlapBleed`
- `OVLBLD`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined * FUN_18002c440(void)

{
  undefined8 uVar1;
  undefined8 uVar2;
  undefined8 uVar3;
  ulonglong uVar4;
  char *_Memory;
  void *pvVar5;
  undefined1 auStack_5c8 [40];
  undefined8 local_5a0;
  undefined8 uStack_598;
  undefined8 local_590;
  ulonglong uStack_588;
  void *local_578;
  undefined8 uStack_570;
  undefined8 local_568;
  ulonglong uStack_560;
  Field local_538 [128];
  undefined **local_4b8 [7];
  undefined ***local_480;
  undefined **local_478 [7];
  undefined ***local_440;
  undefined **local_438 [7];
  undefined ***local_400;
  undefined **local_3f8 [7];
  undefined ***local_3c0;
  undefined **local_3b8 [7];
  undefined ***local_380;
  undefined **local_378 [7];
  undefined ***local_340;
  undefined **local_338 [7];
  undefined ***local_300;
  undefined **local_2f8 [7];
  undefined ***local_2c0;
  undefined **local_2b8 [7];
  undefined ***local_280;
  undefined **local_278 [7];
  undefined ***local_240;
  undefined **local_238 [7];
  undefined ***local_200;
  undefined **local_1f8 [7];
  undefined ***local_1c0;
  undefined **local_1b8 [7];
  undefined ***local_180;
  undefined **local_178 [7];
  undefined ***local_140;
  undefined **local_138 [7];
  undefined ***local_100;
  undefined **local_f8 [7];
  undefined ***local_c0;
  undefined **local_b8 [7];
  undefined ***local_80;
  function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
  local_78 [56];
  function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
  *local_40;
  ulonglong local_38;
  
  local_38 = DAT_180083180 ^ (ulonglong)auStack_5c8;
  if (*(int *)(*(longlong *)((longlong)ThreadLocalStoragePointer + (ulonglong)_tls_index * 8) + 4) <
      DAT_180098a60) {
    FUN_180051804(&DAT_180098a60);
    if (DAT_180098a60 == -1) {
      FUN_18002c060((Category *)&DAT_1800989e0);
      atexit(FUN_180056320);
      _Init_thread_footer(&DAT_180098a60);
    }
  }
  if (DAT_180098a64 == '\0') {
    DAT_180098a64 = '\x01';
    local_590 = _DAT_18005d160;
    uStack_588 = _UNK_18005d168;
    local_5a0 = (char *)s_Number_of_Grids_18005c548._0_8_;
    uStack_598._0_6_ =
         CONCAT24(s_Number_of_Grids_18005c548._12_2_,s_Number_of_Grids_18005c548._8_4_);
    uStack_598 = (ulonglong)CONCAT16(s_Number_of_Grids_18005c548[0xe],(uint6)uStack_598);
    uStack_570 = 0;
    local_568 = _DAT_18005d0f0;
    uStack_560 = _UNK_18005d0f8;
    local_578 = (void *)0x474e;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      pvVar5 = local_578;
      if ((0xfff < uStack_560 + 1) &&
         (pvVar5 = *(void **)((longlong)local_578 + -8),
         0x1f < (ulonglong)((longlong)local_578 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    uVar2 = _UNK_18005a978;
    uVar1 = _DAT_18005a970;
    local_568 = _DAT_18005a970;
    uStack_560 = _UNK_18005a978;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      pvVar5 = local_5a0;
      if ((0xfff < uStack_588 + 1) &&
         (pvVar5 = *(void **)((longlong)local_5a0 + -8),
         0x1f < (ulonglong)((longlong)local_5a0 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_4b8[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`6'::<lambda_1>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int>
                   ::vftable;
    local_480 = local_4b8;
    ArtDoc::Category::AddBasicField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int)>
                *)local_4b8);
    if (local_480 != (undefined ***)0x0) {
      (*(code *)(*local_480)[4])
                (local_480,CONCAT71((int7)((ulonglong)local_4b8 >> 8),local_480 != local_4b8));
    }
    ArtDoc::Field::~Field(local_538);
    local_590 = _DAT_18005d150;
    uStack_588 = _UNK_18005d158;
    local_5a0 = (char *)s_Number_of_Rows_18005c558._0_8_;
    uStack_598._0_6_ = CONCAT24(s_Number_of_Rows_18005c558._12_2_,s_Number_of_Rows_18005c558._8_4_);
    uStack_598 = (ulonglong)(uint6)uStack_598;
    uStack_570 = 0;
    local_568 = _DAT_18005d0f0;
    uStack_560 = _UNK_18005d0f8;
    local_578 = (void *)0x524e;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      pvVar5 = local_578;
      if ((0xfff < uStack_560 + 1) &&
         (pvVar5 = *(void **)((longlong)local_578 + -8),
         0x1f < (ulonglong)((longlong)local_578 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      pvVar5 = local_5a0;
      if ((0xfff < uStack_588 + 1) &&
         (pvVar5 = *(void **)((longlong)local_5a0 + -8),
         0x1f < (ulonglong)((longlong)local_5a0 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    ArtDoc::Field::AddVariableInformation(local_538,"1","First grid");
    ArtDoc::Field::AddVariableInformation(local_538,"2","Second grid");
    ArtDoc::Field::AddVariableInformation(local_538,"3","Third grid");
    local_478[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`7'::<lambda_2>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
                   ::vftable;
    local_440 = local_478;
    ArtDoc::Category::AddListField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
                *)local_478);
    if (local_440 != (undefined ***)0x0) {
      (*(code *)(*local_440)[4])
                (local_440,CONCAT71((int7)((ulonglong)local_478 >> 8),local_440 != local_478));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (char *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    local_5a0 = (char *)FUN_1800511d4(0x20);
    uVar3 = s_Number_of_Columns_18005c568._8_8_;
    local_590 = _DAT_18005d170;
    uStack_588 = _UNK_18005d178;
    *(undefined8 *)local_5a0 = s_Number_of_Columns_18005c568._0_8_;
    *(undefined8 *)(local_5a0 + 8) = uVar3;
    local_5a0[0x10] = s_Number_of_Columns_18005c568[0x10];
    local_5a0[0x11] = '\0';
    uStack_570 = 0;
    local_568 = _DAT_18005d0f0;
    uStack_560 = _UNK_18005d0f8;
    local_578 = (void *)0x434e;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      pvVar5 = local_578;
      if ((0xfff < uStack_560 + 1) &&
         (pvVar5 = *(void **)((longlong)local_578 + -8),
         0x1f < (ulonglong)((longlong)local_578 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      _Memory = local_5a0;
      if ((0xfff < uStack_588 + 1) &&
         (_Memory = *(char **)(local_5a0 + -8), (char *)0x1f < local_5a0 + (-8 - (longlong)_Memory))
         ) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(_Memory);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    ArtDoc::Field::AddVariableInformation(local_538,"1","First grid");
    ArtDoc::Field::AddVariableInformation(local_538,"2","Second grid");
    ArtDoc::Field::AddVariableInformation(local_538,"3","Third grid");
    local_438[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`8'::<lambda_3>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
                   ::vftable;
    local_400 = local_438;
    ArtDoc::Category::AddListField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
                *)local_438);
    if (local_400 != (undefined ***)0x0) {
      (*(code *)(*local_400)[4])
                (local_400,CONCAT71((int7)((ulonglong)local_438 >> 8),local_400 != local_438));
    }
    ArtDoc::Field::~Field(local_538);
    uVar4 = _UNK_18005d0e8;
    uVar3 = _DAT_18005d0e0;
    uStack_598 = 0;
    local_590 = _DAT_18005d120;
    uStack_588 = _UNK_18005d128;
    local_5a0._0_5_ = CONCAT14(s_Width_18005c57c[4],s_Width_18005c57c._0_4_);
    local_5a0 = (char *)(ulonglong)(uint5)local_5a0;
    uStack_570 = 0;
    local_568 = _DAT_18005d0e0;
    uStack_560 = _UNK_18005d0e8;
    local_578 = (void *)0x57;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      pvVar5 = local_578;
      if ((0xfff < uStack_560 + 1) &&
         (pvVar5 = *(void **)((longlong)local_578 + -8),
         0x1f < (ulonglong)((longlong)local_578 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      pvVar5 = local_5a0;
      if ((0xfff < uStack_588 + 1) &&
         (pvVar5 = *(void **)((longlong)local_5a0 + -8),
         0x1f < (ulonglong)((longlong)local_5a0 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    ArtDoc::Field::AddVariableInformation(local_538,"1","First grid");
    ArtDoc::Field::AddVariableInformation(local_538,"2","Second grid");
    ArtDoc::Field::AddVariableInformation(local_538,"3","Third grid");
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_3f8[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`9'::<lambda_4>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_3c0 = local_3f8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_3f8);
    if (local_3c0 != (undefined ***)0x0) {
      (*(code *)(*local_3c0)[4])
                (local_3c0,CONCAT71((int7)((ulonglong)local_3f8 >> 8),local_3c0 != local_3f8));
    }
    ArtDoc::Field::~Field(local_538);
    uStack_598 = 0;
    local_590 = _DAT_18005d130;
    uStack_588 = _UNK_18005d138;
    local_5a0._0_6_ = CONCAT24(s_Height_18005c584._4_2_,s_Height_18005c584._0_4_);
    local_5a0 = (char *)(ulonglong)(uint6)local_5a0;
    uStack_570 = 0;
    local_568 = uVar3;
    uStack_560 = uVar4;
    local_578 = (void *)0x48;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      pvVar5 = local_578;
      if ((0xfff < uStack_560 + 1) &&
         (pvVar5 = *(void **)((longlong)local_578 + -8),
         0x1f < (ulonglong)((longlong)local_578 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      pvVar5 = local_5a0;
      if ((0xfff < uStack_588 + 1) &&
         (pvVar5 = *(void **)((longlong)local_5a0 + -8),
         0x1f < (ulonglong)((longlong)local_5a0 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar5);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    ArtDoc::Field::AddVariableInformation(local_538,"1","First grid");
    ArtDoc::Field::AddVariableInformation(local_538,"2","Second grid");
    ArtDoc::Field::AddVariableInformation(local_538,"3","Third grid");
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_3b8[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`10'::<lambda_5>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_380 = local_3b8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_3b8);
    if (local_380 != (undefined ***)0x0) {
      (*(code *)(*local_380)[4])
                (local_380,CONCAT71((int7)((ulonglong)local_3b8 >> 8),local_380 != local_3b8));
    }
    ArtDoc::Field::~Field(local_538);
    uStack_570 = 0;
    local_568 = _DAT_18005d110;
    uStack_560 = _UNK_18005d118;
    local_578 = (void *)0x7466654c;
    uStack_598 = 0;
    local_590 = uVar3;
    uStack_588 = uVar4;
    local_5a0 = (void *)0x4c;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    ArtDoc::Field::AddVariableInformation(local_538,"1","First grid");
    ArtDoc::Field::AddVariableInformation(local_538,"2","Second grid");
    ArtDoc::Field::AddVariableInformation(local_538,"3","Third grid");
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_378[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`11'::<lambda_6>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_340 = local_378;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_378);
    if (local_340 != (undefined ***)0x0) {
      (*(code *)(*local_340)[4])
                (local_340,CONCAT71((int7)((ulonglong)local_378 >> 8),local_340 != local_378));
    }
    ArtDoc::Field::~Field(local_538);
    uStack_598 = 0;
    local_590 = _DAT_18005d120;
    uStack_588 = _UNK_18005d128;
    local_5a0._0_5_ = CONCAT14(s_Right_18005c58c[4],s_Right_18005c58c._0_4_);
    local_5a0 = (char *)(ulonglong)(uint5)local_5a0;
    uStack_570 = 0;
    local_568 = uVar3;
    uStack_560 = uVar4;
    local_578 = (void *)0x52;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    ArtDoc::Field::AddVariableInformation(local_538,"1","First grid");
    ArtDoc::Field::AddVariableInformation(local_538,"2","Second grid");
    ArtDoc::Field::AddVariableInformation(local_538,"3","Third grid");
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_338[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`12'::<lambda_7>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_300 = local_338;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_338);
    if (local_300 != (undefined ***)0x0) {
      (*(code *)(*local_300)[4])
                (local_300,CONCAT71((int7)((ulonglong)local_338 >> 8),local_300 != local_338));
    }
    ArtDoc::Field::~Field(local_538);
    uStack_598 = 0;
    local_590 = _DAT_18005d100;
    uStack_588 = _UNK_18005d108;
    local_5a0 = (char *)(ulonglong)(uint3)DAT_18005c594;
    uStack_570 = 0;
    local_568 = uVar3;
    uStack_560 = uVar4;
    local_578 = (void *)0x54;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    ArtDoc::Field::AddVariableInformation(local_538,"1","First grid");
    ArtDoc::Field::AddVariableInformation(local_538,"2","Second grid");
    ArtDoc::Field::AddVariableInformation(local_538,"3","Third grid");
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_2f8[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`13'::<lambda_8>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_2c0 = local_2f8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_2f8);
    if (local_2c0 != (undefined ***)0x0) {
      (*(code *)(*local_2c0)[4])
                (local_2c0,CONCAT71((int7)((ulonglong)local_2f8 >> 8),local_2c0 != local_2f8));
    }
    ArtDoc::Field::~Field(local_538);
    uStack_598 = 0;
    local_590 = _DAT_18005d130;
    uStack_588 = _UNK_18005d138;
    local_5a0._0_6_ = CONCAT24(s_Bottom_18005c598._4_2_,s_Bottom_18005c598._0_4_);
    local_5a0 = (char *)(ulonglong)(uint6)local_5a0;
    uStack_570 = 0;
    local_568 = uVar3;
    uStack_560 = uVar4;
    local_578 = (void *)0x42;
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_2b8[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`14'::<lambda_9>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_280 = local_2b8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_2b8);
    if (local_280 != (undefined ***)0x0) {
      (*(code *)(*local_280)[4])
                (local_280,CONCAT71((int7)((ulonglong)local_2b8 >> 8),local_280 != local_2b8));
    }
    ArtDoc::Field::~Field(local_538);
    local_590 = _DAT_18005d140;
    uStack_588 = _UNK_18005d148;
    local_5a0 = (char *)s_ColumnHeight_18005c5a0._0_8_;
    uStack_598 = (ulonglong)(uint)s_ColumnHeight_18005c5a0._8_4_;
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,&DAT_18005c5b0,4);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_278[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`15'::<lambda_10>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_240 = local_278;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_278);
    if (local_240 != (undefined ***)0x0) {
      (*(code *)(*local_240)[4])
                (local_240,CONCAT71((int7)((ulonglong)local_278 >> 8),local_240 != local_278));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"RowWidth",8);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,&DAT_18005c5c4,4);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_238[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`16'::<lambda_11>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_200 = local_238;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_238);
    if (local_200 != (undefined ***)0x0) {
      (*(code *)(*local_200)[4])
                (local_200,CONCAT71((int7)((ulonglong)local_238 >> 8),local_200 != local_238));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"ColumnLeftTop",0xd);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,&DAT_18005c5e0,3);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_1f8[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`17'::<lambda_12>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_1c0 = local_1f8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_1f8);
    if (local_1c0 != (undefined ***)0x0) {
      (*(code *)(*local_1c0)[4])
                (local_1c0,CONCAT71((int7)((ulonglong)local_1f8 >> 8),local_1c0 != local_1f8));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"ColumnRightTop",0xe);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,&DAT_18005c5f8,3);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_1b8[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`18'::<lambda_13>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_180 = local_1b8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_1b8);
    if (local_180 != (undefined ***)0x0) {
      (*(code *)(*local_180)[4])
                (local_180,CONCAT71((int7)((ulonglong)local_1b8 >> 8),local_180 != local_1b8));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"RowTopLeft",10);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,&DAT_18005c60c,3);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_178[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`19'::<lambda_14>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_140 = local_178;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_178);
    if (local_140 != (undefined ***)0x0) {
      (*(code *)(*local_140)[4])
                (local_140,CONCAT71((int7)((ulonglong)local_178 >> 8),local_140 != local_178));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"RowBottomLeft",0xd);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,&DAT_18005c620,3);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_138[0] = std::
                   _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`20'::<lambda_15>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                   ::vftable;
    local_100 = local_138;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_138);
    if (local_100 != (undefined ***)0x0) {
      (*(code *)(*local_100)[4])
                (local_100,CONCAT71((int7)((ulonglong)local_138 >> 8),local_100 != local_138));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"Horizontal Step",0xf);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,"STEPX",5);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_f8[0] = std::
                  _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`21'::<lambda_16>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                  ::vftable;
    local_c0 = local_f8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_f8);
    if (local_c0 != (undefined ***)0x0) {
      (*(code *)(*local_c0)[4])
                (local_c0,CONCAT71((int7)((ulonglong)local_f8 >> 8),local_c0 != local_f8));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"Vertical Step",0xd);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,"STEPY",5);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    local_b8[0] = std::
                  _Func_impl_no_alloc<`class_VariableEngine::CDataCategory&___ptr64___cdecl_DocumentLayout::GetGridCategory(void)'::`22'::<lambda_17>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units>
                  ::vftable;
    local_80 = local_b8;
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)local_b8);
    if (local_80 != (undefined ***)0x0) {
      (*(code *)(*local_80)[4])
                (local_80,CONCAT71((int7)((ulonglong)local_b8 >> 8),local_80 != local_b8));
    }
    ArtDoc::Field::~Field(local_538);
    local_5a0 = (void *)0x0;
    uStack_598 = 0;
    local_590 = 0;
    uStack_588 = 0;
    FUN_180005d60(&local_5a0,"Horizontal Gap",0xe);
    local_578 = (void *)0x0;
    uStack_570 = 0;
    local_568 = 0;
    uStack_560 = 0;
    FUN_180005d60(&local_578,&DAT_18005c668,4);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    if (0xf < uStack_560) {
      FUN_180012620(&local_578,local_578,uStack_560);
    }
    local_568 = uVar1;
    uStack_560 = uVar2;
    local_578 = (void *)((ulonglong)local_578 & 0xffffffffffffff00);
    if (0xf < uStack_588) {
      FUN_180012620(&local_5a0,local_5a0,uStack_588);
    }
    local_590 = uVar1;
    uStack_588 = uVar2;
    local_5a0 = (char *)((ulonglong)local_5a0 & 0xffffffffffffff00);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    FUN_18002b310(&local_578);
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)&local_578);
    FUN_18000b620((longlong *)&local_578);
    ArtDoc::Field::~Field(local_538);
    FUN_18000a0b0(&local_5a0,"Vertical Gap");
    FUN_18000a0b0(&local_578,&DAT_18005c680);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    FUN_18000b7f0((longlong *)&local_578);
    FUN_18000b7f0(&local_5a0);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    FUN_18002b330(&local_578);
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)&local_578);
    FUN_18000b620((longlong *)&local_578);
    ArtDoc::Field::~Field(local_538);
    FUN_18000a0b0(&local_5a0,"Cell Width");
    FUN_18000a0b0(&local_578,&DAT_18005c694);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    FUN_18000b7f0((longlong *)&local_578);
    FUN_18000b7f0(&local_5a0);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    FUN_18002b350(&local_578);
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)&local_578);
    FUN_18000b620((longlong *)&local_578);
    ArtDoc::Field::~Field(local_538);
    FUN_18000a0b0(&local_5a0,"Cell Height");
    FUN_18000a0b0(&local_578,&DAT_18005c6a4);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    FUN_18000b7f0((longlong *)&local_578);
    FUN_18000b7f0(&local_5a0);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    FUN_18002b370(&local_578);
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)&local_578);
    FUN_18000b620((longlong *)&local_578);
    ArtDoc::Field::~Field(local_538);
    FUN_18000a0b0(&local_5a0,"Bleed");
    FUN_18000a0b0(&local_578,&DAT_18005c6b0);
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    FUN_18000b7f0((longlong *)&local_578);
    FUN_18000b7f0(&local_5a0);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    FUN_18002b390(&local_578);
    ArtDoc::Category::AddField
              ((Category *)&DAT_1800989e0,0,local_538,
               (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
                *)&local_578);
    FUN_18000b620((longlong *)&local_578);
    ArtDoc::Field::~Field(local_538);
    FUN_18000a0b0(&local_5a0,"OverlapBleed");
    FUN_18000a0b0(&local_578,"OVLBLD");
    ArtDoc::Field::Field
              (local_538,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_578,
               (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_5a0);
    FUN_18000b7f0((longlong *)&local_578);
    FUN_18000b7f0(&local_5a0);
    ArtDoc::AddIndexFormats(local_538,3);
    FUN_18002c370(local_538);
    ArtDoc::Field::SetSupportsUnits(local_538,true);
    FUN_18002b3b0((undefined8 *)local_78);
    ArtDoc::Category::AddField((Category *)&DAT_1800989e0,0,local_538,local_78);
    if (local_40 !=
        (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,VariableEngine::Units)>
         *)0x0) {
      (**(code **)(*(longlong *)local_40 + 0x20))
                (local_40,CONCAT71((int7)((ulonglong)local_78 >> 8),local_40 != local_78));
    }
    ArtDoc::Field::~Field(local_538);
  }
  return &DAT_1800989e0;
}

```
