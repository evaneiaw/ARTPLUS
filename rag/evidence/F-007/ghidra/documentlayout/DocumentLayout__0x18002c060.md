---
modulo: DocumentLayout
versao: 24.03.10017
funcao: 0x18002c060
nome: FUN_18002c060
assinatura: "Category * FUN_18002c060(Category * param_1)"
confianca: media
programa: DocumentLayout.dll
executavel: /C:/Esko/bg_prog_artpro+_v250/ArtPro+.app/Contents/Windows/DocumentLayout.dll
token_busca: "Grids"
---

# DocumentLayout :: FUN_18002c060 @ 0x18002c060

## Xrefs de entrada

- 18009c3c4  DATA  from <data>
- 18002e0ef  UNCONDITIONAL_CALL  from FUN_18002c440 @ 18002c440

## Callees

- 180051210  free
- 1800512b0  __security_check_cookie
- EXTERNAL:0000015b  Category
- EXTERNAL:00000213  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `Grids`
- `GRIDS`

## Pseudocódigo (Ghidra 12.2, análise padrão)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

Category * FUN_18002c060(Category *param_1)

{
  void *pvVar1;
  undefined1 auStack_78 [32];
  Category *local_58;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  ulonglong uStack_38;
  undefined8 local_30;
  undefined8 uStack_28;
  undefined8 local_20;
  ulonglong uStack_18;
  ulonglong local_10;
  
  local_10 = DAT_180083180 ^ (ulonglong)auStack_78;
  uStack_28 = 0;
  local_20 = _DAT_18005d120;
  uStack_18 = _UNK_18005d128;
  local_30 = (void *)(ulonglong)CONCAT14(s_Grids_18005c508[4],s_Grids_18005c508._0_4_);
  uStack_48 = 0;
  local_40 = _DAT_18005d120;
  uStack_38 = _UNK_18005d128;
  local_50 = (void *)(ulonglong)CONCAT14(s_GRIDS_18005c510[4],s_GRIDS_18005c510._0_4_);
  local_58 = param_1;
  ArtDoc::Category::Category
            (param_1,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_50,
             (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)&local_30,0);
  if (0xf < uStack_38) {
    pvVar1 = local_50;
    if ((0xfff < uStack_38 + 1) &&
       (pvVar1 = *(void **)((longlong)local_50 + -8),
       0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar1)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar1);
  }
  local_40 = _DAT_18005a970;
  uStack_38 = _UNK_18005a978;
  local_50 = (void *)((ulonglong)local_50 & 0xffffffffffffff00);
  if (0xf < uStack_18) {
    pvVar1 = local_30;
    if ((0xfff < uStack_18 + 1) &&
       (pvVar1 = *(void **)((longlong)local_30 + -8),
       0x1f < (ulonglong)((longlong)local_30 + (-8 - (longlong)pvVar1)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar1);
  }
  *(undefined ***)param_1 = _anon_E82A4BB0::GridCategory::vftable;
  return param_1;
}

```
