---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000b3c0
funcao: DocumentDimensions::Box::Factory::GetDistanceString
nome: GetDistanceString
assinatura: "basic_string<char,std::char_traits<char>,std::allocator<char>_> GetDistanceString(Factory * this, CoordinateBase<YAGL::MilliPointCoordinateSystem> * param_1, bool param_2)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240b0, 18002e78c, Entry, 18000bc89, 18000bcf4, 18000bf17, 18000c05f, 18000c231, 18000c36c, 18000c885, 18000c903, 18000cb65, 18000ccfd, 18000cec6, 18000cfba]
strings: ["English"]
---

# DocumentDimensions.dll :: GetDistanceString @ 0x18000b3c0

**Rotulo de trabalho:** `DocumentDimensions::Box::Factory::GetDistanceString`  
**Assinatura (Ghidra):** `basic_string<char,std::char_traits<char>,std::allocator<char>_> GetDistanceString(Factory * this, CoordinateBase<YAGL::MilliPointCoordinateSystem> * param_1, bool param_2)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240b0 DATA from <data>
- 18002e78c DATA from <data>
- Entry Point EXTERNAL from <data>
- 18000bc89 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000bcf4 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000bf17 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c05f UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c231 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c36c UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c885 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000c903 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000cb65 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000ccfd UNCONDITIONAL_CALL from GetResult@18000b630
- 18000cec6 UNCONDITIONAL_CALL from GetResult@18000b630
- 18000cfba UNCONDITIONAL_CALL from GetResult@18000b630

## Callees

- 180018464  free
- 1800189e0  __security_check_cookie
- EXTERNAL:00000066  ~Unit
- EXTERNAL:0000006a  MillimeterUnit
- EXTERNAL:0000006b  GetString
- EXTERNAL:0000006c  GetString
- EXTERNAL:0000006d  Quantity
- EXTERNAL:0000006e  GetValueForUnit
- EXTERNAL:0000006f  ~Quantity
- EXTERNAL:00000141  _invalid_parameter_noinfo_noreturn

## Strings referenciadas no corpo

- `English`

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* private: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   __cdecl DocumentDimensions::Box::Factory::GetDistanceString(class YAGL::CoordinateBase<struct
   YAGL::MilliPointCoordinateSystem> const & __ptr64,bool)const __ptr64 */

CoordinateBase<YAGL::MilliPointCoordinateSystem> * __thiscall
DocumentDimensions::Box::Factory::GetDistanceString
          (Factory *this,CoordinateBase<YAGL::MilliPointCoordinateSystem> *param_1,bool param_2)

{
  double dVar1;
  Unit *pUVar2;
  void *pvVar3;
  undefined7 in_register_00000081;
  char in_R9B;
  undefined1 auStackY_e8 [32];
  uint7 in_stack_ffffffffffffff39;
  Quantity local_98 [40];
  void *local_70;
  undefined8 uStack_68;
  undefined8 local_60;
  ulonglong local_58;
  undefined8 local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  ulonglong local_38;
  ulonglong local_30;
  
                    /* 0xb3c0  39
                       ?GetDistanceString@Factory@Box@DocumentDimensions@@AEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@AEBV?$CoordinateBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@_N@Z
                        */
  local_30 = DAT_18002c100 ^ (ulonglong)auStackY_e8;
  pUVar2 = (Unit *)Localization::MillimeterUnit();
  Localization::Quantity::Quantity
            (local_98,(*(double *)(CONCAT71(in_register_00000081,param_2) + 8) * _DAT_18001e530) /
                      _DAT_18001e540,pUVar2);
  Localization::Unit::~Unit((Unit *)&local_70);
  if (in_R9B == '\0') {
    pUVar2 = (Unit *)(this + 0xa0);
    dVar1 = Localization::Quantity::GetValueForUnit(local_98,pUVar2);
    uStack_68 = 0;
    local_60 = 1;
    local_58 = 0xf;
    local_70 = (void *)0x2e;
    Localization::GetString
              (dVar1,(__uint64)pUVar2,
               *(basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> **)
                (this + 0xc0));
    if (local_58 < 0x10) goto LAB_18000b5e5;
    pvVar3 = local_70;
    if ((0xfff < local_58 + 1) &&
       (pvVar3 = *(void **)((longlong)local_70 + -8),
       0x1f < (ulonglong)((longlong)local_70 + (-8 - (longlong)pvVar3)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
  }
  else {
    uStack_68 = 0;
    local_60 = 1;
    local_58 = 0xf;
    local_70 = (void *)0x2e;
    uStack_48 = 0;
    local_40 = 7;
    local_38 = 0xf;
    local_50 = (void *)(ulonglong)
                       CONCAT16(s_English_18001e520[6],
                                CONCAT24(s_English_18001e520._4_2_,s_English_18001e520._0_4_));
    Localization::GetString
              ((Quantity *)param_1,(Unit *)local_98,(__uint64)(this + 0xa0),
               SUB81(*(undefined8 *)(this + 0xc0),0),
               (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *)
               ((ulonglong)in_stack_ffffffffffffff39 << 8),
               (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *)
               &local_50,SUB81(&local_70,0));
    if (0xf < local_38) {
      pvVar3 = local_50;
      if ((0xfff < local_38 + 1) &&
         (pvVar3 = *(void **)((longlong)local_50 + -8),
         0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar3)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar3);
    }
    local_40 = 0;
    local_38 = 0xf;
    local_50 = (void *)((ulonglong)local_50 & 0xffffffffffffff00);
    if (local_58 < 0x10) goto LAB_18000b5e5;
    pvVar3 = local_70;
    if ((0xfff < local_58 + 1) &&
       (pvVar3 = *(void **)((longlong)local_70 + -8),
       0x1f < (ulonglong)((longlong)local_70 + (-8 - (longlong)*(void **)((longlong)local_70 + -8)))
       )) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
  }
  free(pvVar3);
LAB_18000b5e5:
  local_70 = (void *)((ulonglong)local_70 & 0xffffffffffffff00);
  local_58 = 0xf;
  local_60 = 0;
  Localization::Quantity::~Quantity(local_98);
  return param_1;
}

```
