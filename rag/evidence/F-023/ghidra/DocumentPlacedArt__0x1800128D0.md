---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x1800128D0
funcao: FUN_1800128d0
nome_ghidra: FUN_1800128d0
confianca: media
tamanho_bytes: 0x81E
id: GHIDRA-DocumentPlacedArt-0x1800128D0
xrefs_entrada: [0x18000D1D0, 0x18000D390]
xrefs_saida: [0x180014914, 0x180008470, 0x180015810, 0x180002210, 0x180014A30]
strings: ["PLACEDART", "IMAGES", "Placed Art", "[path1][name1][ext1]", "Images"]
---

# FUN_1800128d0 — `0x1800128D0`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Registro do modulo: declara o tipo PLACEDART/IMAGES e as variaveis de preflight de placed art.

## Observacoes

- Chamado por PlacedArtModule::PlacedArtModule@0x18000d1d0.
- Referencia os literais "PLACEDART", "IMAGES", "Placed Art", "[path1][name1][ext1]", "Images".
- Nome nao e exportado; papel inferido do conjunto de literais e do chamador (registro de modulo).

## Xrefs

Chamado por:
- `0x18000D1D0` PlacedArtModule
- `0x18000D390` Create

Chama:
- `0x180014914` free
- `0x180008470` FUN_180008470
- `0x180015810` strcmp
- `0x180002210` FUN_180002210
- `0x180014A30` __security_check_cookie

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  undefined FUN_1800128d0(LinksCategory * param_1)
 * SIZE 0x81e
 * ============================================================ */

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */

void FUN_1800128d0(LinksCategory *param_1)

{
  bool bVar1;
  undefined8 uVar2;
  bool bVar3;
  int iVar4;
  char **ppcVar5;
  char *pcVar6;
  longlong lVar7;
  longlong lVar8;
  void *pvVar9;
  undefined1 auStack_1b8 [32];
  undefined8 local_198;
  undefined8 uStack_190;
  undefined8 local_188;
  ulonglong uStack_180;
  undefined8 local_178;
  ulonglong uStack_170;
  undefined8 local_168;
  ulonglong local_160;
  undefined8 local_158;
  ulonglong uStack_150;
  undefined8 local_148;
  ulonglong local_140;
  Field local_138 [128];
  undefined **local_b8 [7];
  function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
  *local_80;
  undefined **local_78 [7];
  undefined ***local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800270c0 ^ (ulonglong)auStack_1b8;
  bVar1 = false;
  ppcVar5 = ArtDoc::LinksCategory::GetFieldIDs(param_1,0);
  if ((ppcVar5 != (char **)0x0) && (pcVar6 = *ppcVar5, pcVar6 != (char *)0x0)) {
    do {
      bVar3 = VariableEngine::CDataCategory::IsPDFPlusCompatible((CDataCategory *)param_1,pcVar6);
      if (bVar3) {
        pcVar6 = *ppcVar5;
        iVar4 = strcmp(pcVar6,"PLACEDART");
        if (iVar4 != 0) {
          lVar7 = 0;
          do {
            lVar8 = lVar7 + 1;
            if (pcVar6[lVar7] != "IMAGES"[lVar7]) goto LAB_180012977;
            lVar7 = lVar8;
          } while (lVar8 != 7);
        }
        bVar1 = true;
      }
LAB_180012977:
      ppcVar5 = ppcVar5 + 1;
      pcVar6 = *ppcVar5;
    } while (pcVar6 != (char *)0x0);
    if (bVar1) {
      return;
    }
  }
  local_148 = 10;
  local_140 = 0xf;
  local_158 = (void *)s_Placed_Art_180019478._0_8_;
  uStack_150 = (ulonglong)(ushort)s_Placed_Art_180019478._8_2_;
  local_168 = 9;
  local_160 = 0xf;
  local_178 = (void *)s_PLACEDART_180019460._0_8_;
  uStack_170 = (ulonglong)(byte)s_PLACEDART_180019460[8];
  ArtDoc::Field::Field
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_178
             ,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_158);
  if (0xf < local_160) {
    pvVar9 = local_178;
    if ((0xfff < local_160 + 1) &&
       (pvVar9 = *(void **)((longlong)local_178 + -8),
       0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_168 = 0;
  local_160 = 0xf;
  local_178 = (void *)((ulonglong)local_178 & 0xffffffffffffff00);
  if (0xf < local_140) {
    pvVar9 = local_158;
    if ((0xfff < local_140 + 1) &&
       (pvVar9 = *(void **)((longlong)local_158 + -8),
       0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_148 = 0;
  local_140 = 0xf;
  local_158 = (void *)((ulonglong)local_158 & 0xffffffffffffff00);
  uStack_190 = 0;
  local_188 = 7;
  uStack_180 = 0xf;
  local_198._0_6_ = CONCAT24(DAT_180019488._4_2_,(undefined4)DAT_180019488);
  local_198._0_7_ = CONCAT16(DAT_180019488._6_1_,(undefined6)local_198);
  local_198 = (char *)(ulonglong)(uint7)local_198;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_188 = 0xd;
  uStack_180 = 0xf;
  local_198 = DAT_180019490;
  uStack_190._0_5_ = CONCAT14(DAT_18001949c,DAT_180019498);
  uStack_190 = (ulonglong)(uint5)uStack_190;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_198 = (char *)0x0;
  uStack_190 = 0;
  local_188 = 0;
  uStack_180 = 0xf;
  local_198 = (char *)FUN_1800148d8(0x20);
  uVar2 = s__path1__name1__ext1__1800194a0._8_8_;
  local_188 = 0x14;
  uStack_180 = 0x1f;
  *(undefined8 *)local_198 = s__path1__name1__ext1__1800194a0._0_8_;
  *(undefined8 *)(local_198 + 8) = uVar2;
  *(undefined4 *)(local_198 + 0x10) = s__path1__name1__ext1__1800194a0._16_4_;
  local_198[0x14] = '\0';
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pcVar6 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pcVar6 = *(char **)(local_198 + -8), (char *)0x1f < local_198 + (-8 - (longlong)pcVar6))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pcVar6);
  }
  ArtDoc::Field::AddVariableInformation(local_138,"path1","File path to the first placed art");
  ArtDoc::Field::AddVariableInformation(local_138,"name1","File name of the first placed art");
  ArtDoc::Field::AddVariableInformation(local_138,"ext1","File extension of the first placed art");
  ArtDoc::Field::SetSupportsCustomFormats(local_138,true);
  ArtDoc::Field::SetSupportsCustomFormatsInRepeat(local_138,true);
  ArtDoc::Field::SetSupportsRepeat(local_138,true);
  ArtDoc::Field::SetSupportsUnits(local_138,false);
  local_b8[0] = std::
                _Func_impl_no_alloc<`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::`14'::<lambda_1>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
                ::vftable;
  local_80 = (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
              *)local_b8;
  ArtDoc::Category::AddListField
            ((Category *)param_1,0,local_138,
             (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
              *)local_b8);
  if (local_80 !=
      (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
       *)0x0) {
    (**(code **)(*(longlong *)local_80 + 0x20))
              (local_80,CONCAT71((int7)((ulonglong)local_b8 >> 8),
                                 local_80 !=
                                 (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
                                  *)local_b8));
  }
  ArtDoc::Field::~Field(local_138);
  uStack_170 = 0;
  local_168 = 6;
  local_160 = 0xf;
  local_178 = (void *)(ulonglong)CONCAT24(s_Images_180019548._4_2_,s_Images_180019548._0_4_);
  uStack_150 = 0;
  local_148 = 6;
  local_140 = 0xf;
  local_158 = (void *)(ulonglong)CONCAT24(s_IMAGES_18001946c._4_2_,s_IMAGES_18001946c._0_4_);
  ArtDoc::Field::Field
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_158
             ,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_178);
  if (0xf < local_140) {
    pvVar9 = local_158;
    if ((0xfff < local_140 + 1) &&
       (pvVar9 = *(void **)((longlong)local_158 + -8),
       0x1f < (ulonglong)((longlong)local_158 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_148 = 0;
  local_140 = 0xf;
  local_158 = (void *)((ulonglong)local_158 & 0xffffffffffffff00);
  if (0xf < local_160) {
    pvVar9 = local_178;
    if ((0xfff < local_160 + 1) &&
       (pvVar9 = *(void **)((longlong)local_178 + -8),
       0x1f < (ulonglong)((longlong)local_178 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_168 = 0;
  local_160 = 0xf;
  local_178 = (void *)((ulonglong)local_178 & 0xffffffffffffff00);
  uStack_190 = 0;
  local_188 = 7;
  uStack_180 = 0xf;
  local_198._0_6_ = CONCAT24(DAT_180019488._4_2_,(undefined4)DAT_180019488);
  local_198._0_7_ = CONCAT16(DAT_180019488._6_1_,(undefined6)local_198);
  local_198 = (char *)(ulonglong)(uint7)local_198;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_188 = 0xd;
  uStack_180 = 0xf;
  local_198 = DAT_180019490;
  uStack_190._0_5_ = CONCAT14(DAT_18001949c,DAT_180019498);
  uStack_190 = (ulonglong)(uint5)uStack_190;
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_198 = (void *)0x0;
  uStack_190 = 0;
  local_188 = 0;
  uStack_180 = 0;
  FUN_180002210(&local_198,"[path1][name1][ext1]",0x14);
  ArtDoc::Field::AddFormat
            (local_138,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_198
            );
  if (0xf < uStack_180) {
    pvVar9 = local_198;
    if ((0xfff < uStack_180 + 1) &&
       (pvVar9 = *(void **)((longlong)local_198 + -8),
       0x1f < (ulonglong)((longlong)local_198 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  ArtDoc::Field::AddVariableInformation(local_138,"path1","File path to the first linked image");
  ArtDoc::Field::AddVariableInformation(local_138,"name1","File name of the first linked image");
  ArtDoc::Field::AddVariableInformation(local_138,"ext1","File extension of the first linked image")
  ;
  ArtDoc::Field::SetSupportsCustomFormats(local_138,true);
  ArtDoc::Field::SetSupportsCustomFormatsInRepeat(local_138,true);
  ArtDoc::Field::SetSupportsRepeat(local_138,true);
  ArtDoc::Field::SetSupportsUnits(local_138,false);
  local_78[0] = std::
                _Func_impl_no_alloc<`void___cdecl_DocumentPlacedArt::RefineLinksCategory(ArtDoc::LinksCategory&___ptr64)'::`15'::<lambda_2>,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
                ::vftable;
  local_40 = local_78;
  ArtDoc::Category::AddListField
            ((Category *)param_1,0,local_138,
             (function<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>___cdecl(int,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64)>
              *)local_78);
  if (local_40 != (undefined ***)0x0) {
    (*(code *)(*local_40)[4])
              (local_40,CONCAT71((int7)((ulonglong)local_78 >> 8),local_40 != local_78));
  }
  ArtDoc::Field::~Field(local_138);
  ArtDoc::LinksCategory::AddCanChangeVariablesFunc(param_1,FUN_180010410);
  return;
}


/* ============================================================
```
