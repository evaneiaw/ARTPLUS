// 18006b1f0  FUN_18006b1f0
// undefined1 * FUN_18006b1f0(undefined1 * param_1, undefined8 * param_2)

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1 * FUN_18006b1f0(undefined1 *param_1,undefined8 *param_2)

{
  undefined8 uVar1;
  bool bVar2;
  path *ppVar3;
  undefined8 *puVar4;
  _Locimp *p_Var5;
  undefined8 *puVar6;
  ulonglong uVar7;
  wchar_t *****pppppwVar8;
  char *pcVar9;
  void *_Memory;
  wchar_t *****pppppwVar10;
  char cVar11;
  undefined1 auStack_138 [32];
  undefined8 local_118;
  undefined8 local_110;
  _Locimp *local_108;
  wchar_t *****local_f0;
  undefined8 uStack_e8;
  longlong local_e0;
  ulonglong uStack_d8;
  char *local_d0;
  ulonglong uStack_c8;
  undefined8 local_c0;
  ulonglong uStack_b8;
  longlong local_b0 [3];
  undefined4 uStack_98;
  undefined4 uStack_94;
  longlong local_90;
  undefined8 *****local_88 [3];
  ulonglong local_70;
  undefined1 local_68;
  undefined8 *****local_60;
  void *local_58 [3];
  ulonglong local_40;
  ulonglong local_38;
  
  local_38 = DAT_1800d04c0 ^ (ulonglong)auStack_138;
  *param_1 = 1;
  *(undefined8 *)(param_1 + 8) = 0x3f50624dd2f1a9fc;
  param_1[0x10] = 1;
  *(undefined8 *)(param_1 + 0x18) = 0x4072c00000000000;
  *(undefined8 *)(param_1 + 0x20) = 2;
  *(undefined8 *)(param_1 + 0x28) = 0x4072c00000000000;
  *(undefined2 *)(param_1 + 0x30) = 0x100;
  param_1[0x33] = 0;
  param_1[0x40] = 0;
  *(undefined8 *)(param_1 + 0x28) = *param_2;
  *(undefined8 *)(param_1 + 0x18) = *param_2;
  *(undefined8 *)(param_1 + 0x20) = param_2[1];
  ppVar3 = (path *)ExtraBoostFilesystem::UserApplicationDataDirectory();
  uStack_e8 = (_Locimp *)0x0;
  local_e0 = _DAT_18009d6e0;
  uStack_d8 = _UNK_18009d6e8;
  local_f0 = (wchar_t *****)0x0;
  local_118 = ppVar3;
  boost::filesystem::detail::path_traits::convert
            ("Warp.cfg","",
             (basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t>_> *)&local_f0,
             (codecvt<wchar_t,char,_Mbstatet> *)0x0);
  pppppwVar8 = (wchar_t *****)&local_f0;
  if (7 < uStack_d8) {
    pppppwVar8 = local_f0;
  }
  pppppwVar10 = (wchar_t *****)&local_f0;
  if (7 < uStack_d8) {
    pppppwVar10 = local_f0;
  }
  boost::filesystem::detail::path_algorithms::append_v3
            (ppVar3,(wchar_t *)pppppwVar10,(wchar_t *)((longlong)pppppwVar8 + local_e0 * 2));
  if (7 < uStack_d8) {
    pppppwVar8 = local_f0;
    if ((0xfff < uStack_d8 * 2 + 2) &&
       (pppppwVar8 = (wchar_t *****)local_f0[-1],
       0x1f < (ulonglong)((longlong)local_f0 + (-8 - (longlong)pppppwVar8)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pppppwVar8);
  }
  local_e0 = _DAT_18009d6e0;
  uStack_d8 = _UNK_18009d6e8;
  local_f0 = (wchar_t *****)((ulonglong)local_f0 & 0xffffffffffff0000);
  local_d0 = *(char **)ppVar3;
  uStack_c8 = *(ulonglong *)(ppVar3 + 8);
  local_c0 = *(undefined8 *)(ppVar3 + 0x10);
  uStack_b8 = *(ulonglong *)(ppVar3 + 0x18);
  *(undefined8 *)(ppVar3 + 0x18) = 7;
  *(undefined8 *)(ppVar3 + 0x10) = 0;
  *(undefined8 *)(ppVar3 + 0x18) = 7;
  *(undefined2 *)ppVar3 = 0;
  ExtraBoostFilesystem::ToUTF8String((path *)local_58);
  if (7 < uStack_b8) {
    pcVar9 = local_d0;
    if ((0xfff < uStack_b8 * 2 + 2) &&
       (pcVar9 = *(char **)(local_d0 + -8), (char *)0x1f < local_d0 + (-8 - (longlong)pcVar9))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pcVar9);
  }
  local_b0[1] = 0;
  local_b0[2] = _DAT_18009cb30;
  uStack_98 = _UNK_18009cb38;
  uStack_94 = _UNK_18009cb3c;
  local_b0[0] = 0;
  local_118 = (path *)FUN_18008dd7c(0x20);
  if (local_118 == (path *)0x0) {
    local_90 = 0;
  }
  else {
    local_90 = FUN_18001d370((longlong)local_118);
  }
  uStack_e8 = std::locale::_Init(true);
  FUN_18001c8d0((char *)local_58,local_b0);
  if (uStack_e8 != (_Locimp *)0x0) {
    puVar4 = (undefined8 *)(**(code **)(*(longlong *)uStack_e8 + 0x10))();
    if (puVar4 != (undefined8 *)0x0) {
      (**(code **)*puVar4)(puVar4,1);
    }
  }
  local_e0 = 0xb;
  uStack_d8 = 0xf;
  local_f0 = (wchar_t *****)s_WarpObjects_1800a2f28._0_8_;
  uStack_e8 = (_Locimp *)
              (ulonglong)CONCAT12(s_WarpObjects_1800a2f28[10],s_WarpObjects_1800a2f28._8_2_);
  FUN_180019680((longlong)local_b0,&local_f0,param_1);
  if (0xf < uStack_d8) {
    pppppwVar8 = local_f0;
    if ((0xfff < uStack_d8 + 1) &&
       (pppppwVar8 = (wchar_t *****)local_f0[-1],
       (char *)0x1f < (char *)((longlong)local_f0 + (-8 - (longlong)pppppwVar8))))
    goto LAB_18006bb83;
    free(pppppwVar8);
  }
  local_f0 = (wchar_t *****)0x0;
  uStack_e8 = (_Locimp *)0x0;
  local_e0 = 0;
  uStack_d8 = 0xf;
  local_f0 = (wchar_t *****)FUN_18008dd7c(0x20);
  uVar1 = s_WarpSampleDistance_1800a2f38._8_8_;
  local_e0 = 0x12;
  uStack_d8 = 0x1f;
  *local_f0 = (wchar_t ****)s_WarpSampleDistance_1800a2f38._0_8_;
  local_f0[1] = (wchar_t ****)uVar1;
  *(undefined2 *)(local_f0 + 2) = s_WarpSampleDistance_1800a2f38._16_2_;
  *(char *)((longlong)local_f0 + 0x12) = '\0';
  bVar2 = FUN_180068b10((longlong)local_b0,&local_f0,&local_118);
  if (0xf < uStack_d8) {
    pppppwVar8 = local_f0;
    if ((0xfff < uStack_d8 + 1) &&
       (pppppwVar8 = (wchar_t *****)local_f0[-1],
       (char *)0x1f < (char *)((longlong)local_f0 + (-8 - (longlong)pppppwVar8))))
    goto LAB_18006bb83;
    free(pppppwVar8);
  }
  uVar7 = (ulonglong)uStack_e8;
  if (bVar2) {
    uStack_e8 = (_Locimp *)CONCAT71(uStack_e8._1_7_,1);
    uStack_e8._4_4_ = SUB84(uVar7,4);
    *(undefined4 *)(param_1 + 0x38) = (undefined4)local_118;
    *(undefined4 *)(param_1 + 0x3c) = local_118._4_4_;
    *(undefined4 *)(param_1 + 0x40) = (undefined4)uStack_e8;
    *(undefined4 *)(param_1 + 0x44) = uStack_e8._4_4_;
  }
  local_f0 = (wchar_t *****)0x0;
  uStack_e8 = (_Locimp *)0x0;
  local_e0 = 0;
  uStack_d8 = 0xf;
  local_f0 = (wchar_t *****)FUN_18008dd7c(0x20);
  uVar1 = s_WarpEpsilonDistance_1800a2f50._8_8_;
  local_e0 = 0x13;
  uStack_d8 = 0x1f;
  *local_f0 = (wchar_t ****)s_WarpEpsilonDistance_1800a2f50._0_8_;
  local_f0[1] = (wchar_t ****)uVar1;
  *(undefined2 *)(local_f0 + 2) = s_WarpEpsilonDistance_1800a2f50._16_2_;
  *(char *)((longlong)local_f0 + 0x12) = s_WarpEpsilonDistance_1800a2f50[0x12];
  *(char *)((longlong)local_f0 + 0x13) = '\0';
  FUN_180068b10((longlong)local_b0,&local_f0,(undefined8 *)(param_1 + 8));
  if (0xf < uStack_d8) {
    pppppwVar8 = local_f0;
    if ((0xfff < uStack_d8 + 1) &&
       (pppppwVar8 = (wchar_t *****)local_f0[-1],
       (char *)0x1f < (char *)((longlong)local_f0 + (-8 - (longlong)pppppwVar8))))
    goto LAB_18006bb83;
    free(pppppwVar8);
  }
  local_e0 = 0xe;
  uStack_d8 = 0xf;
  local_f0 = (wchar_t *****)s_ClipOnBoundary_1800a2f68._0_8_;
  uStack_e8 = (_Locimp *)
              (ulonglong)
              CONCAT24(s_ClipOnBoundary_1800a2f68._12_2_,s_ClipOnBoundary_1800a2f68._8_4_);
  FUN_180019680((longlong)local_b0,&local_f0,param_1 + 0x10);
  if (0xf < uStack_d8) {
    pppppwVar8 = local_f0;
    if ((0xfff < uStack_d8 + 1) &&
       (pppppwVar8 = (wchar_t *****)local_f0[-1],
       (char *)0x1f < (char *)((longlong)local_f0 + (-8 - (longlong)pppppwVar8))))
    goto LAB_18006bb83;
    free(pppppwVar8);
  }
  local_f0 = (wchar_t *****)0x0;
  uStack_e8 = (_Locimp *)0x0;
  local_e0 = 0;
  uStack_d8 = 0xf;
  local_f0 = (wchar_t *****)FUN_18008dd7c(0x20);
  uVar1 = s_RasterizeResolution_1800a2f78._8_8_;
  local_e0 = 0x13;
  uStack_d8 = 0x1f;
  *local_f0 = (wchar_t ****)s_RasterizeResolution_1800a2f78._0_8_;
  local_f0[1] = (wchar_t ****)uVar1;
  *(undefined2 *)(local_f0 + 2) = s_RasterizeResolution_1800a2f78._16_2_;
  *(char *)((longlong)local_f0 + 0x12) = s_RasterizeResolution_1800a2f78[0x12];
  *(char *)((longlong)local_f0 + 0x13) = '\0';
  FUN_180068b10((longlong)local_b0,&local_f0,(undefined8 *)(param_1 + 0x18));
  if (0xf < uStack_d8) {
    pppppwVar8 = local_f0;
    if ((0xfff < uStack_d8 + 1) &&
       (pppppwVar8 = (wchar_t *****)local_f0[-1],
       (char *)0x1f < (char *)((longlong)local_f0 + (-8 - (longlong)pppppwVar8))))
    goto LAB_18006bb83;
    free(pppppwVar8);
  }
  local_d0 = (char *)0x0;
  uStack_c8 = 0;
  local_c0 = 0;
  uStack_b8 = 0xf;
  local_d0 = (char *)FUN_18008dd7c(0x20);
  uVar1 = s_NoiseForShadings_1800a2f90._8_8_;
  local_c0 = 0x10;
  uStack_b8 = 0x1f;
  *(undefined8 *)local_d0 = s_NoiseForShadings_1800a2f90._0_8_;
  *(undefined8 *)(local_d0 + 8) = uVar1;
  local_d0[0x10] = '\0';
  FUN_18001cfb0(local_88,&local_d0);
  local_68 = 0x2e;
  local_60 = local_88;
  if (0xf < local_70) {
    local_60 = local_88[0];
  }
  FUN_180026280((longlong)local_b0,&local_118,(longlong *)local_88);
  puVar4 = (undefined8 *)local_118;
  cVar11 = '\0';
  if (local_118 != (path *)0x0) {
    p_Var5 = std::locale::_Init(true);
    local_108 = p_Var5;
    (**(code **)(*(longlong *)p_Var5 + 8))(p_Var5);
    if (p_Var5 != (_Locimp *)0x0) {
      puVar6 = (undefined8 *)(**(code **)(*(longlong *)p_Var5 + 0x10))(p_Var5);
      if (puVar6 != (undefined8 *)0x0) {
        (**(code **)*puVar6)(puVar6,1);
      }
    }
    local_118 = (path *)&local_110;
    FUN_18006eef0(&local_110,(undefined1 *)&local_f0,puVar4);
    if (local_108 != (_Locimp *)0x0) {
      puVar4 = (undefined8 *)(**(code **)(*(longlong *)local_108 + 0x10))();
      if (puVar4 != (undefined8 *)0x0) {
        (**(code **)*puVar4)(puVar4,1);
      }
    }
    cVar11 = (char)local_f0;
  }
  FUN_18000b670((longlong *)local_88);
  if (cVar11 != '\0') {
    *(_Locimp **)(param_1 + 0x20) = uStack_e8;
  }
  if (0xf < uStack_b8) {
    pcVar9 = local_d0;
    if ((0xfff < uStack_b8 + 1) &&
       (pcVar9 = *(char **)(local_d0 + -8), (char *)0x1f < local_d0 + (-8 - (longlong)pcVar9)))
    goto LAB_18006bb83;
    free(pcVar9);
  }
  local_d0 = (char *)0x0;
  uStack_c8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  FUN_180009500(&local_d0,"MinimumImageResolution",0x16);
  FUN_180068b10((longlong)local_b0,&local_d0,(undefined8 *)(param_1 + 0x28));
  if (0xf < uStack_b8) {
    pcVar9 = local_d0;
    if ((0xfff < uStack_b8 + 1) &&
       (pcVar9 = *(char **)(local_d0 + -8), (char *)0x1f < local_d0 + (-8 - (longlong)pcVar9)))
    goto LAB_18006bb83;
    free(pcVar9);
  }
  local_c0 = 10;
  uStack_b8 = 0xf;
  local_d0 = (char *)s_SleeveMode_1800a2fc0._0_8_;
  uStack_c8 = (ulonglong)(ushort)s_SleeveMode_1800a2fc0._8_2_;
  uVar7 = FUN_180019680((longlong)local_b0,&local_d0,(undefined1 *)&local_118);
  if (0xf < uStack_b8) {
    pcVar9 = local_d0;
    if ((0xfff < uStack_b8 + 1) &&
       (pcVar9 = *(char **)(local_d0 + -8), (char *)0x1f < local_d0 + (-8 - (longlong)pcVar9)))
    goto LAB_18006bb83;
    free(pcVar9);
  }
  if ((char)uVar7 != '\0') {
    local_118._0_2_ = CONCAT11(1,(undefined1)local_118);
    *(undefined2 *)(param_1 + 0x32) = (undefined2)local_118;
  }
  local_d0 = (char *)0x0;
  uStack_c8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  FUN_180009500(&local_d0,"CreateCompoundFromWarpGrid",0x1a);
  FUN_180019680((longlong)local_b0,&local_d0,param_1 + 0x30);
  if (0xf < uStack_b8) {
    pcVar9 = local_d0;
    if ((0xfff < uStack_b8 + 1) &&
       (pcVar9 = *(char **)(local_d0 + -8), (char *)0x1f < local_d0 + (-8 - (longlong)pcVar9)))
    goto LAB_18006bb83;
    free(pcVar9);
  }
  local_d0 = (char *)0x0;
  uStack_c8 = 0;
  local_c0 = 0;
  uStack_b8 = 0;
  FUN_180009500(&local_d0,"ExecuteInMultipleThreads",0x18);
  FUN_180019680((longlong)local_b0,&local_d0,param_1 + 0x31);
  if (0xf < uStack_b8) {
    pcVar9 = local_d0;
    if ((0xfff < uStack_b8 + 1) &&
       (pcVar9 = *(char **)(local_d0 + -8), (char *)0x1f < local_d0 + (-8 - (longlong)pcVar9))) {
LAB_18006bb83:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pcVar9);
  }
  FUN_18001db60(local_b0);
  if (0xf < local_40) {
    _Memory = local_58[0];
    if ((0xfff < local_40 + 1) &&
       (_Memory = *(void **)((longlong)local_58[0] + -8),
       0x1f < (ulonglong)((longlong)local_58[0] + (-8 - (longlong)_Memory)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(_Memory);
  }
  return param_1;
}

