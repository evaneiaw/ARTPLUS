---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BFC0
nome: ValidateBarcode
funcao: ValidateBarcode
confianca: media
xrefs: [18001b7c0, 18001e490]
strings: []
---

# ValidateBarcode @ 0x18001BFC0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BFC0`
- nome Ghidra: `ValidateBarcode`
- assinatura: `bool ValidateBarcode(Barcode * this, __uint64 param_1, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_2, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_3, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_4, bool param_5)`
- simbolo original: sim (nome resolvido)
- tamanho: 2776 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18001b7c0` `ContentChangedSelf`
- `18001e490` `regenerateMarkImp`


## Xrefs de saida (chamadas)

- `18001b490` `CheckEmptyCode`
- `1800bf8d0` `memchr`
- `1800be834` `FUN_1800be834`
- `180079b80` `RecordError`
- `180050710` `AddRecordError`
- `1800111d0` `FUN_1800111d0`
- `180011190` `FUN_180011190`
- `1800bed00` `__security_check_cookie`
- `18000a0d0` `FUN_18000a0d0`
- `18000d880` `FUN_18000d880`
- `EXTERNAL:0000033a` `_invalid_parameter_noinfo_noreturn`
- `1800be870` `free`
- `18000fc20` `GetSourceBarcode`
- `18001caa0` `FUN_18001caa0`
- `18000d720` `FUN_18000d720`
- `18001dce0` `FUN_18001dce0`
- `180019370` `FUN_180019370`
- `1800192c0` `FUN_1800192c0`
- `18000d3f0` `FUN_18000d3f0`
- `18000bbc0` `FUN_18000bbc0`
- `1800be764` ``eh_vector_destructor_iterator'`
- `18001d840` `FUN_18001d840`
- `18000c380` `FUN_18000c380`
- `18000a3f0` `FUN_18000a3f0`
- `1800115f0` `FUN_1800115f0`


## Strings associadas

- palavras-chave: `name:ValidateBarcode`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: bool __cdecl DocumentVariableData::Barcode::ValidateBarcode(unsigned __int64,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > & __ptr64,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > & __ptr64,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > & __ptr64,bool)
   __ptr64 */

bool __thiscall
DocumentVariableData::Barcode::ValidateBarcode
          (Barcode *this,__uint64 param_1,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_2,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_3,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_4,bool param_5)

{
  longlong *plVar1;
  int iVar2;
  ulonglong _MaxCount;
  ulonglong uVar3;
  longlong lVar4;
  longlong *plVar5;
  bool bVar6;
  void *pvVar7;
  ulonglong uVar8;
  BarCode *pBVar9;
  int *piVar10;
  shared_ptr<DocumentVariableData::RecordError> *psVar11;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar12;
  ulonglong *puVar13;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar14;
  void *pvVar15;
  longlong *plVar16;
  size_t sVar17;
  undefined1 auStackY_2f8 [32];
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *local_2c0;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *local_2b8;
  longlong *local_2b0;
  longlong *plStack_2a8;
  longlong *local_2a0;
  longlong *local_298;
  __uint64 local_290;
  longlong *local_288;
  longlong *plStack_280;
  longlong *local_278;
  int local_270 [2];
  longlong **local_268 [2];
  longlong *local_258;
  longlong *local_250;
  longlong lStack_248;
  longlong *local_240;
  longlong *plStack_238;
  longlong **local_230;
  longlong *local_228;
  longlong *local_220;
  longlong *local_218;
  longlong *local_210;
  longlong *local_208;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *local_200;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *local_1f8;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *local_1f0;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *local_1e8;
  longlong *local_1e0;
  longlong *local_1d8;
  longlong *local_1d0;
  longlong *plStack_1c8;
  longlong local_1c0;
  ulonglong local_1b8;
  ulonglong local_1b0;
  ulonglong local_1a8;
  shared_ptr<DocumentVariableData::RecordError> local_1a0 [8];
  longlong *local_198;
  undefined8 *local_188;
  undefined8 *local_180;
  int local_178 [2];
  undefined8 local_170 [4];
  int local_150;
  char local_148;
  undefined8 local_140;
  undefined8 uStack_138;
  undefined8 local_130;
  int local_128 [2];
  undefined8 local_120 [4];
  undefined4 local_100;
  char local_f8;
  Parameters local_f0 [40];
  int local_c8;
  char local_c0;
  void *local_b8;
  undefined8 uStack_b0;
  undefined8 local_a8;
  ulonglong uStack_a0;
  undefined8 local_98 [4];
  undefined8 local_78 [4];
  ulonglong local_58;
  
                    /* 0x1bfc0  376
                       ?ValidateBarcode@Barcode@DocumentVariableData@@AEAA_N_KAEAV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@11_N@Z
                        */
  local_58 = DAT_180120940 ^ (ulonglong)auStackY_2f8;
  local_2b8 = param_4;
  local_2c0 = param_3;
  local_290 = param_1;
  bVar6 = CheckEmptyCode(this,param_2,param_1);
  if (bVar6) {
    return false;
  }
  _MaxCount = *(ulonglong *)(param_2 + 0x10);
  uVar3 = *(ulonglong *)(param_2 + 0x18);
  pbVar14 = param_2;
  if (0xf < uVar3) {
    pbVar14 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)param_2;
  }
  if (_MaxCount != 0) {
    pvVar7 = memchr(pbVar14,0x7c,_MaxCount);
    pbVar12 = local_2b8;
    if ((pvVar7 != (void *)0x0) && ((longlong)pvVar7 - (longlong)pbVar14 != -1)) {
      if (*(longlong *)(local_2b8 + 0x10) != 0) {
        local_218 = (longlong *)FUN_1800be834(0x78);
        local_2b8 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)local_218;
        if (local_218 == (longlong *)0x0) {
          local_218 = (longlong *)0x0;
        }
        else {
          *local_218 = 0;
          local_218[1] = 0;
          *(undefined4 *)(local_218 + 1) = 1;
          *(undefined4 *)((longlong)local_218 + 0xc) = 1;
          *local_218 = (longlong)std::_Ref_count_obj2<DocumentVariableData::RecordError>::vftable;
          local_288 = (longlong *)0x0;
          plStack_280 = (longlong *)0x0;
          local_278 = (longlong *)0x0;
          RecordError::RecordError((RecordError *)(local_218 + 2),0x3a,param_1,&local_288);
        }
        local_220 = local_218 + 2;
        Object::AddRecordError
                  ((Object *)this,(shared_ptr<DocumentVariableData::RecordError> *)&local_220);
        plVar16 = local_218;
        if (local_218 == (longlong *)0x0) {
          return false;
        }
        LOCK();
        plVar1 = local_218 + 1;
        lVar4 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar4 != 1) {
          return false;
        }
        (**(code **)*local_218)(local_218);
        LOCK();
        piVar10 = (int *)((longlong)plVar16 + 0xc);
        iVar2 = *piVar10;
        *piVar10 = *piVar10 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar16 + 8))(plVar16);
          return false;
        }
        return false;
      }
      uVar8 = ((longlong)pvVar7 - (longlong)pbVar14) + 1;
      local_b8 = (void *)0x0;
      uStack_b0 = 0;
      local_a8 = 0;
      uStack_a0 = 0;
      if (_MaxCount < uVar8) {
                    /* WARNING: Subroutine does not return */
        FUN_1800115f0();
      }
      sVar17 = 0xffffffffffffffff;
      if (_MaxCount - uVar8 != 0xffffffffffffffff) {
        sVar17 = _MaxCount - uVar8;
      }
      pbVar14 = param_2;
      if (0xf < uVar3) {
        pbVar14 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)param_2;
      }
      FUN_18000a0d0(&local_b8,pbVar14 + uVar8,sVar17);
      FUN_18000d880((longlong *)pbVar12,(longlong *)&local_b8);
      if (0xf < uStack_a0) {
        pvVar7 = local_b8;
        if ((0xfff < uStack_a0 + 1) &&
           (pvVar7 = *(void **)((longlong)local_b8 + -8),
           0x1f < (ulonglong)((longlong)local_b8 + (-8 - (longlong)pvVar7)))) {
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(pvVar7);
      }
    }
  }
  pBVar9 = GetSourceBarcode(this);
  pbVar14 = local_2c0;
  FUN_18001caa0((SupplementalDigits *)local_178,pBVar9,(CompositeComponent *)param_2,param_5,
                (longlong *)local_2c0);
  if (local_148 != '\0') {
    for (piVar10 = *(int **)(this + 0x908); piVar10 != *(int **)(this + 0x910);
        piVar10 = piVar10 + 0x10) {
      if ((piVar10 != (int *)0x0) && ((char)piVar10[0xe] == '\x02')) goto LAB_18001c256;
    }
    piVar10 = (int *)0x0;
LAB_18001c256:
    local_270[0] = local_150;
    if ((local_150 != 0x25) || (piVar10 == (int *)0x0)) {
      FUN_18000bbc0(local_78,local_170);
      local_2b0 = (longlong *)0x0;
      plStack_2a8 = (longlong *)0x0;
      local_2a0 = (longlong *)0x0;
      local_2b0 = (longlong *)FUN_1800be834(0x20);
      plVar16 = local_2b0 + 4;
      local_268[0] = &local_2b0;
      local_230 = &local_2b0;
      plStack_2a8 = local_2b0;
      local_2a0 = plVar16;
      local_240 = local_2b0;
      plStack_238 = local_2b0;
      FUN_18000bbc0(local_2b0,local_78);
      plStack_2a8 = plVar16;
      plStack_238 = plVar16;
      local_1f8 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
                  FUN_1800be834(0x78);
      plVar5 = local_2a0;
      plVar1 = plStack_2a8;
      plVar16 = local_2b0;
      local_2b8 = local_1f8;
      if (local_1f8 == (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0) {
        local_1f8 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0;
      }
      else {
        *(longlong *)local_1f8 = 0;
        *(longlong *)(local_1f8 + 8) = 0;
        *(undefined4 *)(local_1f8 + 8) = 1;
        *(undefined4 *)(local_1f8 + 0xc) = 1;
        *(undefined ***)local_1f8 = std::_Ref_count_obj2<DocumentVariableData::RecordError>::vftable
        ;
        local_2a0 = (longlong *)0x0;
        plStack_2a8 = (longlong *)0x0;
        local_2b0 = (longlong *)0x0;
        local_288 = plVar16;
        plStack_280 = plVar1;
        local_278 = plVar5;
        RecordError::RecordError((RecordError *)(local_1f8 + 0x10),local_150,param_1,&local_288);
      }
      local_200 = local_1f8 + 0x10;
      Object::AddRecordError
                ((Object *)this,(shared_ptr<DocumentVariableData::RecordError> *)&local_200);
      pbVar14 = local_1f8;
      if (local_1f8 != (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0) {
        LOCK();
        pbVar12 = local_1f8 + 8;
        iVar2 = *(int *)pbVar12;
        *(int *)pbVar12 = *(int *)pbVar12 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (*(code *)**(undefined8 **)local_1f8)(local_1f8);
          LOCK();
          pbVar12 = pbVar14 + 0xc;
          iVar2 = *(int *)pbVar12;
          *(int *)pbVar12 = *(int *)pbVar12 + -1;
          UNLOCK();
          if (iVar2 == 1) {
            (**(code **)(*(longlong *)pbVar14 + 8))(pbVar14);
          }
        }
      }
      plVar1 = plStack_2a8;
      plVar16 = local_2b0;
      if (local_2b0 != (longlong *)0x0) {
        for (; plVar16 != plVar1; plVar16 = plVar16 + 4) {
          if (0xf < (ulonglong)plVar16[3]) {
            pvVar7 = (void *)*plVar16;
            pvVar15 = pvVar7;
            if ((0xfff < plVar16[3] + 1U) &&
               (pvVar15 = *(void **)((longlong)pvVar7 + -8),
               0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar15)))) goto LAB_18001c6f6;
            free(pvVar15);
          }
          plVar16[2] = 0;
          plVar16[3] = 0xf;
          *(undefined1 *)plVar16 = 0;
        }
        plVar16 = local_2b0;
        if ((0xfff < ((longlong)local_2a0 - (longlong)local_2b0 & 0xffffffffffffffe0U)) &&
           (plVar16 = (longlong *)local_2b0[-1],
           (undefined1 *)0x1f < (undefined1 *)((longlong)local_2b0 + (-8 - (longlong)plVar16)))) {
LAB_18001c6f6:
                    /* WARNING: Subroutine does not return */
          _invalid_parameter_noinfo_noreturn();
        }
        free(plVar16);
        local_2b0 = (longlong *)0x0;
        plStack_2a8 = (longlong *)0x0;
        local_2a0 = (longlong *)0x0;
      }
      _eh_vector_destructor_iterator_(local_78,0x20,1,FUN_18000d310);
      bVar6 = local_178[0] == 1;
LAB_18001c739:
      if (local_148 == '\0') {
        return bVar6;
      }
      FUN_18000d720((longlong)local_178);
      return bVar6;
    }
    if ((char)piVar10[1] != '\0') {
      if (*piVar10 == 1) {
        local_288 = (longlong *)0x0;
        plStack_280 = (longlong *)0x0;
        local_278 = (longlong *)0x0;
        local_208 = (longlong *)FUN_1800be834(0x78);
        local_298 = local_208;
        if (local_208 == (longlong *)0x0) {
          local_208 = (longlong *)0x0;
        }
        else {
          *local_208 = 0;
          local_208[1] = 0;
          *(undefined4 *)(local_208 + 1) = 1;
          *(undefined4 *)((longlong)local_208 + 0xc) = 1;
          *local_208 = (longlong)std::_Ref_count_obj2<DocumentVariableData::RecordError>::vftable;
          local_278 = (longlong *)0x0;
          plStack_280 = (longlong *)0x0;
          local_288 = (longlong *)0x0;
          local_240 = (longlong *)0x0;
          plStack_238 = (longlong *)0x0;
          local_230 = (longlong **)0x0;
          RecordError::RecordError((RecordError *)(local_208 + 2),0x25,param_1,&local_240);
        }
        local_210 = local_208 + 2;
        Object::AddRecordError
                  ((Object *)this,(shared_ptr<DocumentVariableData::RecordError> *)&local_210);
        plVar16 = local_208;
        if (local_208 != (longlong *)0x0) {
          LOCK();
          plVar1 = local_208 + 1;
          lVar4 = *plVar1;
          *(int *)plVar1 = (int)*plVar1 + -1;
          UNLOCK();
          if ((int)lVar4 == 1) {
            (**(code **)*local_208)(local_208);
            LOCK();
            piVar10 = (int *)((longlong)plVar16 + 0xc);
            iVar2 = *piVar10;
            *piVar10 = *piVar10 + -1;
            UNLOCK();
            if (iVar2 == 1) {
              (**(code **)(*plVar16 + 8))(plVar16);
            }
          }
          param_1 = local_290;
        }
        pbVar14 = local_2c0;
      }
      else if (*piVar10 == 2) {
        psVar11 = (shared_ptr<DocumentVariableData::RecordError> *)
                  FUN_1800192c0(local_268,local_270,&local_290);
        Object::AddRecordError((Object *)this,psVar11);
        FUN_18000d3f0((longlong)local_268);
        bVar6 = false;
        goto LAB_18001c739;
      }
    }
  }
  if (local_148 != '\0') {
    FUN_18000d720((longlong)local_178);
  }
  FUN_18001dce0(local_f0,pBVar9,param_2,pbVar14);
  if (local_c0 == '\0') {
    FUN_18001d840((Parameters *)local_128,pBVar9,param_2,local_2b8);
    if (local_f8 == '\0') {
      return true;
    }
    FUN_18000bbc0(local_98,local_120);
    local_188 = local_98;
    local_180 = local_78;
    puVar13 = FUN_18000c380((ulonglong *)&local_258,(longlong *)&local_188);
    local_1d8 = (longlong *)FUN_1800be834(0x78);
    local_228 = local_1d8;
    if (local_1d8 == (longlong *)0x0) {
      local_1d8 = (longlong *)0x0;
    }
    else {
      *local_1d8 = 0;
      local_1d8[1] = 0;
      *(undefined4 *)(local_1d8 + 1) = 1;
      *(undefined4 *)((longlong)local_1d8 + 0xc) = 1;
      *local_1d8 = (longlong)std::_Ref_count_obj2<DocumentVariableData::RecordError>::vftable;
      local_1a8 = puVar13[2];
      puVar13[2] = 0;
      local_1b0 = puVar13[1];
      puVar13[1] = 0;
      local_1b8 = *puVar13;
      *puVar13 = 0;
      RecordError::RecordError((RecordError *)(local_1d8 + 2),local_100,param_1,&local_1b8);
    }
    local_1e0 = local_1d8 + 2;
    Object::AddRecordError
              ((Object *)this,(shared_ptr<DocumentVariableData::RecordError> *)&local_1e0);
    plVar16 = local_1d8;
    if (local_1d8 != (longlong *)0x0) {
      LOCK();
      plVar1 = local_1d8 + 1;
      lVar4 = *plVar1;
      *(int *)plVar1 = (int)*plVar1 + -1;
      UNLOCK();
      if ((int)lVar4 == 1) {
        (**(code **)*local_1d8)(local_1d8);
        LOCK();
        piVar10 = (int *)((longlong)plVar16 + 0xc);
        iVar2 = *piVar10;
        *piVar10 = *piVar10 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*plVar16 + 8))(plVar16);
        }
      }
    }
    if (local_258 != (longlong *)0x0) {
      FUN_18000a3f0(local_258,local_250);
      plVar16 = local_258;
      if ((0xfff < (lStack_248 - (longlong)local_258 & 0xffffffffffffffe0U)) &&
         (plVar16 = (longlong *)local_258[-1],
         0x1f < (ulonglong)((longlong)local_258 + (-8 - (longlong)plVar16)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(plVar16);
      local_258 = (longlong *)0x0;
      local_250 = (longlong *)0x0;
      lStack_248 = 0;
    }
    _eh_vector_destructor_iterator_(local_98,0x20,1,FUN_18000d310);
    if (local_f8 == '\0') {
      return local_128[0] == 1;
    }
    FUN_18000d720((longlong)local_128);
    return local_128[0] == 1;
  }
  for (piVar10 = *(int **)(this + 0x908); piVar10 != *(int **)(this + 0x910);
      piVar10 = piVar10 + 0x10) {
    if ((piVar10 != (int *)0x0) && ((char)piVar10[0xe] == '\x02')) goto LAB_18001c3d1;
  }
  piVar10 = (int *)0x0;
LAB_18001c3d1:
  pbVar14 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0;
  local_2c0 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)
              CONCAT44(local_2c0._4_4_,local_c8);
  if ((local_c8 == 0x25) && (piVar10 != (int *)0x0)) {
    if ((char)piVar10[1] != '\0') {
      if (*piVar10 == 1) {
        local_298 = (longlong *)CONCAT44(local_298._4_4_,1);
        local_1d0 = (longlong *)0x0;
        plStack_1c8 = (longlong *)0x0;
        local_1c0 = 0;
        FUN_180019370((undefined8 *)local_1a0,(undefined4 *)&local_2c0,&local_290,&local_1d0,
                      (undefined4 *)&local_298);
        plVar5 = plStack_1c8;
        plVar1 = local_1d0;
        plVar16 = local_1d0;
        if (local_1d0 != (longlong *)0x0) {
          for (; plVar16 != plVar5; plVar16 = plVar16 + 4) {
            if (0xf < (ulonglong)plVar16[3]) {
              pvVar7 = (void *)*plVar16;
              pvVar15 = pvVar7;
              if ((0xfff < plVar16[3] + 1U) &&
                 (pvVar15 = *(void **)((longlong)pvVar7 + -8),
                 0x1f < (ulonglong)((longlong)pvVar7 + (-8 - (longlong)pvVar15))))
              goto LAB_18001c4d2;
              free(pvVar15);
            }
            plVar16[2] = 0;
            plVar16[3] = 0xf;
            *(undefined1 *)plVar16 = 0;
          }
          plVar16 = plVar1;
          if ((0xfff < (local_1c0 - (longlong)plVar1 & 0xffffffffffffffe0U)) &&
             (plVar16 = (longlong *)plVar1[-1],
             (undefined1 *)0x1f < (undefined1 *)((longlong)plVar1 + (-8 - (longlong)plVar16)))) {
LAB_18001c4d2:
                    /* WARNING: Subroutine does not return */
            _invalid_parameter_noinfo_noreturn();
          }
          free(plVar16);
        }
        Object::AddRecordError((Object *)this,local_1a0);
        if (local_198 != (longlong *)0x0) {
          LOCK();
          plVar16 = local_198 + 1;
          lVar4 = *plVar16;
          *(int *)plVar16 = (int)*plVar16 + -1;
          UNLOCK();
          if ((int)lVar4 == 1) {
            (**(code **)*local_198)(local_198);
            LOCK();
            piVar10 = (int *)((longlong)local_198 + 0xc);
            iVar2 = *piVar10;
            *piVar10 = *piVar10 + -1;
            UNLOCK();
            if (iVar2 == 1) {
              (**(code **)(*local_198 + 8))(local_198);
            }
          }
        }
        bVar6 = true;
        goto LAB_18001c88b;
      }
      if (*piVar10 == 2) {
        psVar11 = (shared_ptr<DocumentVariableData::RecordError> *)
                  FUN_1800192c0(local_268,(undefined4 *)&local_2c0,&local_290);
        Object::AddRecordError((Object *)this,psVar11);
        FUN_18000d3f0((longlong)local_268);
      }
    }
  }
  else {
    pbVar12 = (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)FUN_1800be834(0x78)
    ;
    local_2b8 = pbVar12;
    if (pbVar12 != (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0) {
      *(longlong *)pbVar12 = 0;
      *(longlong *)(pbVar12 + 8) = 0;
      *(undefined4 *)(pbVar12 + 8) = 1;
      *(undefined4 *)(pbVar12 + 0xc) = 1;
      *(undefined ***)pbVar12 = std::_Ref_count_obj2<DocumentVariableData::RecordError>::vftable;
      local_140 = 0;
      uStack_138 = 0;
      local_130 = 0;
      RecordError::RecordError((RecordError *)(pbVar12 + 0x10),local_c8,param_1,&local_140);
      pbVar14 = pbVar12;
    }
    local_1f0 = pbVar14 + 0x10;
    local_1e8 = pbVar14;
    Object::AddRecordError
              ((Object *)this,(shared_ptr<DocumentVariableData::RecordError> *)&local_1f0);
    pbVar14 = local_1e8;
    if (local_1e8 != (basic_string<char,std::char_traits<char>,std::allocator<char>_> *)0x0) {
      LOCK();
      pbVar12 = local_1e8 + 8;
      iVar2 = *(int *)pbVar12;
      *(int *)pbVar12 = *(int *)pbVar12 + -1;
      UNLOCK();
      if (iVar2 == 1) {
        (*(code *)**(undefined8 **)local_1e8)(local_1e8);
        LOCK();
        pbVar12 = pbVar14 + 0xc;
        iVar2 = *(int *)pbVar12;
        *(int *)pbVar12 = *(int *)pbVar12 + -1;
        UNLOCK();
        if (iVar2 == 1) {
          (**(code **)(*(longlong *)pbVar14 + 8))(pbVar14);
        }
      }
    }
  }
  bVar6 = false;
LAB_18001c88b:
  if (local_c0 == '\0') {
    return bVar6;
  }
  FUN_18000d720((longlong)local_f0);
  return bVar6;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `ValidateBarcode`
- evidencias textuais: `name:ValidateBarcode`
- leitura sugerida: Barcode binding

