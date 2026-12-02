---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x180015460
funcao: FUN_180015460
nome: FUN_180015460
assinatura: "longlong * FUN_180015460(longlong * param_1, longlong param_2, double param_3)"
confianca: media
papel_inferido: "construcao do grupo 'Dimensions and text' com ImportProfile/LineTypeFilter (inferencia)"
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [18002ecc0, 180016919]
strings: ["Default", "Dimensions", "Dimensions and text"]
---

# DocumentDimensions.dll :: FUN_180015460 @ 0x180015460

**Rotulo de trabalho:** `FUN_180015460(Dimensions and text group)`  
**Assinatura (Ghidra):** `longlong * FUN_180015460(longlong * param_1, longlong param_2, double param_3)`  
**Confianca:** media

## Xrefs de entrada

- 18002ecc0 DATA from <data>
- 180016919 UNCONDITIONAL_CALL from FUN_180016780@180016780

## Callees

- 1800141c0  FUN_1800141c0
- 180014d00  FUN_180014d00
- 1800150e0  FUN_1800150e0
- 180017dd0  FUN_180017dd0
- 180017eb0  FUN_180017eb0
- 180018428  FUN_180018428
- 180018464  free
- 1800189e0  __security_check_cookie
- EXTERNAL:00000077  ~LayerAttributes
- EXTERNAL:00000078  ~SeparationAttributes
- EXTERNAL:0000007b  ~ImportProfile
- EXTERNAL:0000007c  ImportProfile
- EXTERNAL:0000007d  WriteProfile
- EXTERNAL:0000007e  LineTypeFilter
- EXTERNAL:0000007f  LineTypeFilter
- EXTERNAL:00000080  ~LineTypeFilter
- EXTERNAL:00000081  LineTypeFilter
- EXTERNAL:00000082  LayerAttributes
- EXTERNAL:00000083  LayerAttributes
- EXTERNAL:00000084  LayerAttributes
- EXTERNAL:00000085  SeparationAttributes
- EXTERNAL:00000086  SeparationAttributes
- EXTERNAL:00000087  SeparationAttributes
- EXTERNAL:00000088  StrokeAttributes
- EXTERNAL:00000089  StrokeAttributes
- EXTERNAL:0000008a  ~StrokeAttributes
- EXTERNAL:0000008b  StrokeAttributes
- EXTERNAL:000000ff  ~basic_ostream<char,std::char_traits<char>_>
- EXTERNAL:00000100  basic_ostream<char,std::char_traits<char>_>
- EXTERNAL:0000010b  basic_streambuf<char,std::char_traits<char>_>
- EXTERNAL:0000010c  ~basic_streambuf<char,std::char_traits<char>_>
- EXTERNAL:00000117  ~basic_ios<char,std::char_traits<char>_>
- EXTERNAL:00000118  basic_ios<char,std::char_traits<char>_>
- EXTERNAL:00000141  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `Default`
- `Dimensions`
- `Dimensions and text`

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

longlong * FUN_180015460(longlong *param_1,longlong param_2,double param_3)

{
  int iVar1;
  undefined8 uVar2;
  undefined4 *puVar3;
  LineTypeFilter *pLVar4;
  char *_Memory;
  void *pvVar5;
  undefined4 *puVar6;
  undefined4 *_Memory_00;
  undefined1 auStack_408 [32];
  undefined4 local_3e8;
  LineTypeFilter local_3e0 [80];
  LayerAttributes local_390 [120];
  SeparationAttributes local_318 [48];
  StrokeAttributes local_2e8 [56];
  char local_2b0;
  StrokeAttributes aSStack_2ac [4];
  undefined *local_2a8;
  undefined **local_2a0;
  basic_ostream<char,std::char_traits<char>_> local_298 [96];
  undefined8 local_238;
  undefined4 local_230;
  basic_ios<char,std::char_traits<char>_> local_220 [104];
  undefined8 local_1b8;
  ulonglong uStack_1b0;
  longlong local_1a8;
  ulonglong local_1a0;
  LayerAttributes *local_198;
  undefined4 local_190;
  ImportProfile local_188 [32];
  longlong local_168;
  LineTypeFilter *local_160;
  LineTypeFilter *local_158;
  char *local_150;
  undefined8 uStack_148;
  undefined8 local_140;
  ulonglong local_138;
  LayerAttributes local_128 [120];
  SeparationAttributes local_b0 [48];
  float local_80 [4];
  undefined4 *local_70;
  undefined4 *local_68;
  longlong local_60;
  undefined4 local_58;
  char local_50;
  ulonglong local_48;
  
  local_48 = DAT_18002c100 ^ (ulonglong)auStack_408;
  local_3e8 = 0;
  uStack_1b0 = 0;
  local_1a8 = 7;
  local_1a0 = 0xf;
  local_1b8 = (undefined4 *)
              (ulonglong)
              CONCAT16(s_Default_18001f260[6],
                       CONCAT24(s_Default_18001f260._4_2_,s_Default_18001f260._0_4_));
  local_198 = (LayerAttributes *)param_1;
  StructuralDesignImportProfile::ImportProfile::ImportProfile
            (local_188,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_1b8
            );
  if (0xf < local_1a0) {
    pvVar5 = local_1b8;
    if ((0xfff < local_1a0 + 1) &&
       (pvVar5 = *(void **)((longlong)local_1b8 + -8),
       0x1f < (ulonglong)((longlong)local_1b8 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar5);
  }
  local_1a8 = 10;
  local_1a0 = 0xf;
  local_1b8 = (undefined4 *)s_Dimensions_18001ec78._0_8_;
  uStack_1b0 = (ulonglong)(ushort)s_Dimensions_18001ec78._8_2_;
  local_150 = (char *)0x0;
  uStack_148 = 0;
  local_140 = 0;
  local_138 = 0xf;
  local_150 = (char *)FUN_180018428(0x20);
  uVar2 = s_Dimensions_and_text_18001f268._8_8_;
  local_140 = 0x13;
  local_138 = 0x1f;
  *(undefined8 *)local_150 = s_Dimensions_and_text_18001f268._0_8_;
  *(undefined8 *)(local_150 + 8) = uVar2;
  *(undefined2 *)(local_150 + 0x10) = s_Dimensions_and_text_18001f268._16_2_;
  local_150[0x12] = s_Dimensions_and_text_18001f268[0x12];
  local_150[0x13] = '\0';
  StructuralDesignImportProfile::LayerAttributes::LayerAttributes
            (local_128,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_150
             ,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_1b8);
  if (0xf < local_138) {
    _Memory = local_150;
    if ((0xfff < local_138 + 1) &&
       (_Memory = *(char **)(local_150 + -8), (char *)0x1f < local_150 + (-8 - (longlong)_Memory)))
    {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  local_140 = 0;
  local_138 = 0xf;
  local_150 = (char *)((ulonglong)local_150 & 0xffffffffffffff00);
  if (0xf < local_1a0) {
    pvVar5 = local_1b8;
    if ((0xfff < local_1a0 + 1) &&
       (pvVar5 = *(void **)((longlong)local_1b8 + -8),
       0x1f < (ulonglong)((longlong)local_1b8 + (-8 - (longlong)pvVar5)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar5);
  }
  local_1a8 = 0;
  local_1a0 = 0xf;
  local_1b8 = (undefined4 *)((ulonglong)local_1b8 & 0xffffffffffffff00);
  local_198 = (LayerAttributes *)0x0;
  local_190 = 0x3f800000;
  StructuralDesignImportProfile::SeparationAttributes::SeparationAttributes
            (local_b0,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                      (param_2 + 0x78),(Color *)&local_198);
  StructuralDesignImportProfile::StrokeAttributes::StrokeAttributes
            ((StrokeAttributes *)local_80,
             (float)((*(double *)(param_2 + 0xd0) / DAT_18001e050) / param_3));
  local_1a8 = 10;
  local_1a0 = 0xf;
  local_1b8 = (undefined4 *)s_Dimensions_18001ec78._0_8_;
  uStack_1b0 = (ulonglong)(ushort)s_Dimensions_18001ec78._8_2_;
  StructuralDesignImportProfile::LineTypeFilter::LineTypeFilter
            (local_3e0,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_1b8
            );
  local_198 = local_390;
  StructuralDesignImportProfile::LayerAttributes::LayerAttributes(local_390,local_128);
  StructuralDesignImportProfile::SeparationAttributes::SeparationAttributes(local_318,local_b0);
  StructuralDesignImportProfile::StrokeAttributes::StrokeAttributes
            (local_2e8,(StrokeAttributes *)local_80);
  pLVar4 = local_160;
  local_2b0 = '\x01';
  if (local_160 == local_158) {
    FUN_180014d00(&local_168,local_160,local_3e0);
  }
  else {
    StructuralDesignImportProfile::LineTypeFilter::LineTypeFilter(local_160,local_3e0);
    pLVar4[0x130] = (LineTypeFilter)0x0;
    if (local_2b0 != '\0') {
      StructuralDesignImportProfile::LayerAttributes::LayerAttributes
                ((LayerAttributes *)(pLVar4 + 0x50),local_390);
      StructuralDesignImportProfile::SeparationAttributes::SeparationAttributes
                ((SeparationAttributes *)(pLVar4 + 200),local_318);
      StructuralDesignImportProfile::StrokeAttributes::StrokeAttributes
                ((StrokeAttributes *)(pLVar4 + 0xf8),local_2e8);
      pLVar4[0x130] = (LineTypeFilter)0x1;
    }
    local_160 = local_160 + 0x138;
  }
  if (local_2b0 != '\0') {
    StructuralDesignImportProfile::StrokeAttributes::~StrokeAttributes(local_2e8);
    StructuralDesignImportProfile::SeparationAttributes::~SeparationAttributes(local_318);
    StructuralDesignImportProfile::LayerAttributes::~LayerAttributes(local_390);
  }
  StructuralDesignImportProfile::LineTypeFilter::~LineTypeFilter(local_3e0);
  if (0xf < local_1a0) {
    puVar6 = local_1b8;
    if ((0xfff < local_1a0 + 1) &&
       (puVar6 = *(undefined4 **)(local_1b8 + -2),
       0x1f < (ulonglong)((longlong)local_1b8 + (-8 - (longlong)puVar6)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(puVar6);
  }
  iVar1 = *(int *)(param_2 + 0xc4);
  if (iVar1 == 0) {
    StructuralDesignImportProfile::LineTypeFilter::LineTypeFilter(local_3e0);
    local_2b0 = '\0';
    if (local_160 == local_158) {
      FUN_180014d00(&local_168,local_160,local_3e0);
    }
    else {
      FUN_1800150e0(local_160,local_3e0);
      local_160 = local_160 + 0x138;
    }
  }
  else if (iVar1 == 1) {
    local_198 = (LayerAttributes *)
                CONCAT44(local_198._4_4_,(float)((double)local_80[0] * _DAT_18001e048));
    local_1b8 = (undefined4 *)0x0;
    uStack_1b0 = 0;
    local_1a8 = 0;
    FUN_180017dd0(&local_1b8,1);
    puVar3 = local_1b8;
    *local_1b8 = local_198._0_4_;
    puVar6 = local_1b8 + 1;
    if (local_50 == '\0') {
      local_50 = '\x01';
    }
    else if (local_70 != (undefined4 *)0x0) {
      _Memory_00 = local_70;
      if ((0xfff < (ulonglong)((local_60 - (longlong)local_70 >> 2) * 4)) &&
         (_Memory_00 = *(undefined4 **)(local_70 + -2),
         0x1f < (ulonglong)((longlong)local_70 + (-8 - (longlong)_Memory_00)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(_Memory_00);
    }
    local_58 = 0;
    local_60 = local_1a8;
    local_70 = puVar3;
    local_68 = puVar6;
    StructuralDesignImportProfile::LineTypeFilter::LineTypeFilter(local_3e0);
    local_198 = local_390;
    StructuralDesignImportProfile::LayerAttributes::LayerAttributes(local_390,local_128);
    StructuralDesignImportProfile::SeparationAttributes::SeparationAttributes(local_318,local_b0);
    StructuralDesignImportProfile::StrokeAttributes::StrokeAttributes
              (local_2e8,(StrokeAttributes *)local_80);
    local_2b0 = '\x01';
    if (local_160 == local_158) {
      FUN_180014d00(&local_168,local_160,local_3e0);
    }
    else {
      FUN_1800150e0(local_160,local_3e0);
      local_160 = local_160 + 0x138;
    }
  }
  else {
    if (iVar1 != 2) goto LAB_180015b65;
    StructuralDesignImportProfile::LineTypeFilter::LineTypeFilter(local_3e0);
    local_198 = local_390;
    StructuralDesignImportProfile::LayerAttributes::LayerAttributes(local_390,local_128);
    StructuralDesignImportProfile::SeparationAttributes::SeparationAttributes(local_318,local_b0);
    StructuralDesignImportProfile::StrokeAttributes::StrokeAttributes
              (local_2e8,(StrokeAttributes *)local_80);
    local_2b0 = '\x01';
    if (local_160 == local_158) {
      FUN_180014d00(&local_168,local_160,local_3e0);
    }
    else {
      FUN_1800150e0(local_160,local_3e0);
      local_160 = local_160 + 0x138;
    }
  }
  if (local_2b0 != '\0') {
    StructuralDesignImportProfile::StrokeAttributes::~StrokeAttributes(local_2e8);
    StructuralDesignImportProfile::SeparationAttributes::~SeparationAttributes(local_318);
    StructuralDesignImportProfile::LayerAttributes::~LayerAttributes(local_390);
  }
  StructuralDesignImportProfile::LineTypeFilter::~LineTypeFilter(local_3e0);
LAB_180015b65:
  local_2a8 = &DAT_18001f1b0;
  std::basic_ios<char,std::char_traits<char>_>::basic_ios<char,std::char_traits<char>_>(local_220);
  local_3e8 = 4;
  std::basic_ostream<char,std::char_traits<char>_>::basic_ostream<char,std::char_traits<char>_>
            ((basic_ostream<char,std::char_traits<char>_> *)&local_2a8,
             (basic_streambuf<char,std::char_traits<char>_> *)&local_2a0,false);
  *(undefined ***)(local_298 + (longlong)*(int *)(local_2a8 + 4) + -0x10) =
       std::basic_ostringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(int *)(local_2e8 + (longlong)*(int *)(local_2a8 + 4) + 0x3c) = *(int *)(local_2a8 + 4) + -0x88;
  std::basic_streambuf<char,std::char_traits<char>_>::basic_streambuf<char,std::char_traits<char>_>
            ((basic_streambuf<char,std::char_traits<char>_> *)&local_2a0);
  local_2a0 = std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  local_238 = 0;
  local_230 = 4;
  StructuralDesignImportProfile::WriteProfile
            (local_188,(basic_ostream<char,std::char_traits<char>_> *)&local_2a8);
  FUN_180017eb0((basic_streambuf<char,std::char_traits<char>_> *)&local_2a0,param_1);
  *(undefined ***)(local_298 + (longlong)*(int *)(local_2a8 + 4) + -0x10) =
       std::basic_ostringstream<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  *(int *)(local_2e8 + (longlong)*(int *)(local_2a8 + 4) + 0x3c) = *(int *)(local_2a8 + 4) + -0x88;
  local_2a0 = std::basic_stringbuf<char,std::char_traits<char>,std::allocator<char>_>::vftable;
  FUN_1800141c0((basic_streambuf<char,std::char_traits<char>_> *)&local_2a0);
  std::basic_streambuf<char,std::char_traits<char>_>::~basic_streambuf<char,std::char_traits<char>_>
            ((basic_streambuf<char,std::char_traits<char>_> *)&local_2a0);
  std::basic_ostream<char,std::char_traits<char>_>::~basic_ostream<char,std::char_traits<char>_>
            (local_298);
  std::basic_ios<char,std::char_traits<char>_>::~basic_ios<char,std::char_traits<char>_>(local_220);
  StructuralDesignImportProfile::StrokeAttributes::~StrokeAttributes((StrokeAttributes *)local_80);
  StructuralDesignImportProfile::SeparationAttributes::~SeparationAttributes(local_b0);
  StructuralDesignImportProfile::LayerAttributes::~LayerAttributes(local_128);
  StructuralDesignImportProfile::ImportProfile::~ImportProfile(local_188);
  return param_1;
}

```
