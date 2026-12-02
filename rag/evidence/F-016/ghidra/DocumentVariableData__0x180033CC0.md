---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x180033CC0
nome: Database
funcao: Database
confianca: alta
xrefs: [18007bda0]
strings: ["Database", "DatabaseType", "FileType", "Separator", "Encoding", "UseHeaderFile", "EmptyLines", "DataFileName", "VariableName"]
---

# Database @ 0x180033CC0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x180033CC0`
- nome Ghidra: `Database`
- assinatura: `undefined Database(Database * this, path * param_1, optional<DocumentVariableData::CSVSeparator> * param_2, bool param_3)`
- simbolo original: sim (nome resolvido)
- tamanho: 983 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18007bda0` `GetDatabase`


## Xrefs de saida (chamadas)

- `1800be834` `FUN_1800be834`
- `18009f800` `FUN_18009f800`
- `1800bb610` `FUN_1800bb610`
- `1800bc350` `FUN_1800bc350`
- `1800bc030` `FUN_1800bc030`
- `1800bc6d0` `FUN_1800bc6d0`
- `EXTERNAL:0000033a` `_invalid_parameter_noinfo_noreturn`
- `1800be870` `free`
- `1800bc440` `FUN_1800bc440`
- `EXTERNAL:0000028b` `ToUTF8String`
- `1800bc2d0` `FUN_1800bc2d0`
- `1800bbf50` `FUN_1800bbf50`
- `1800bc550` `FUN_1800bc550`
- `1800a5620` `FUN_1800a5620`
- `1800a2ae0` `FUN_1800a2ae0`
- `1800bb630` `FUN_1800bb630`
- `1800bed00` `__security_check_cookie`
- `1800333e0` `FUN_1800333e0`
- `180024cf0` `FUN_180024cf0`
- `1800a2d40` `FUN_1800a2d40`
- `180035070` `FUN_180035070`
- `1800381a0` `DatabaseActionError`
- `1800bf8be` `_CxxThrowException`


## Strings associadas

- palavras-chave: `VariableName`, `name:Database`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: __cdecl DocumentVariableData::Database::Database(class boost::filesystem::path const &
   __ptr64,class std::optional<enum DocumentVariableData::CSVSeparator> const & __ptr64,bool)
   __ptr64 */

Database * __thiscall
DocumentVariableData::Database::Database
          (Database *this,path *param_1,optional<DocumentVariableData::CSVSeparator> *param_2,
          bool param_3)

{
  int iVar1;
  void *pvVar2;
  undefined4 uVar3;
  undefined4 *puVar4;
  int *piVar5;
  ulonglong uVar6;
  basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t>_> *pbVar7;
  longlong lVar8;
  void *pvVar9;
  optional<DocumentVariableData::CSVSeparator> *poVar10;
  path *ppVar11;
  undefined7 in_register_00000089;
  undefined8 uVar12;
  undefined1 auStack_128 [32];
  void **local_108;
  int local_100 [8];
  Database *local_e0;
  void *local_d8;
  undefined8 uStack_d0;
  undefined8 local_c8;
  ulonglong local_c0;
  path local_b8;
  undefined7 uStack_b7;
  undefined8 local_a8;
  ulonglong uStack_a0;
  DatabaseActionError local_98 [96];
  ulonglong local_38;
  
                    /* 0x33cc0  28
                       ??0Database@DocumentVariableData@@QEAA@AEBVpath@filesystem@boost@@AEBV?$optional@W4CSVSeparator@DocumentVariableData@@@std@@_N@Z
                        */
  uVar12 = CONCAT71(in_register_00000089,param_3);
  local_38 = DAT_180120940 ^ (ulonglong)auStack_128;
  poVar10 = param_2;
  local_e0 = this;
  local_108 = (void **)FUN_1800be834(0x1d8);
  puVar4 = (undefined4 *)0x0;
  if (local_108 != (void **)0x0) {
    puVar4 = FUN_18009f800((undefined4 *)local_108);
  }
  *(undefined4 **)this = puVar4;
  FUN_1800bb610(local_100);
  FUN_1800bc350(local_100,1);
  piVar5 = FUN_1800bc030(local_100,"Database",poVar10,uVar12);
  FUN_1800bc350(piVar5,10);
  FUN_1800bc6d0(piVar5,"DatabaseType","file");
  FUN_1800bc6d0(piVar5,"FileType","csv");
  if (param_2[4] != (optional<DocumentVariableData::CSVSeparator>)0x0) {
    iVar1 = *(int *)param_2;
    if (iVar1 == 0) {
      local_c8 = 1;
      local_d8 = (void *)0x20;
      goto LAB_180033e09;
    }
    if (iVar1 == 1) {
      local_c8 = 1;
      local_d8 = (void *)0x9;
      goto LAB_180033e09;
    }
    if (iVar1 == 2) {
      local_c8 = 1;
      local_d8 = (void *)0x2c;
      goto LAB_180033e09;
    }
    if (iVar1 == 3) {
      local_c8 = 1;
      local_d8 = (void *)0x3b;
      goto LAB_180033e09;
    }
  }
  local_c8 = 0;
  local_d8 = (void *)0x0;
LAB_180033e09:
  uStack_d0 = 0;
  local_c0 = 0xf;
  FUN_1800bc6d0(piVar5,"Separator",(char *)&local_d8);
  if (0xf < local_c0) {
    pvVar9 = local_d8;
    if ((0xfff < local_c0 + 1) &&
       (pvVar9 = *(void **)((longlong)local_d8 + -8),
       0x1f < (ulonglong)((longlong)local_d8 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  FUN_1800bc6d0(piVar5,"Encoding","utf-8");
  FUN_1800bc440(piVar5,"UseHeaderFile",0);
  FUN_1800bc440(piVar5,"EmptyLines",!param_3);
  ExtraBoostFilesystem::ToUTF8String(&local_b8);
  ppVar11 = &local_b8;
  if (0xf < uStack_a0) {
    ppVar11 = (path *)CONCAT71(uStack_b7,local_b8);
  }
  FUN_1800bc6d0(piVar5,"DataFileName",(char *)ppVar11);
  piVar5 = FUN_1800bc030(local_100,"Counters",ppVar11,uVar12);
  FUN_1800bc2d0(piVar5,1);
  piVar5 = FUN_1800bbf50(piVar5,0,ppVar11,uVar12);
  FUN_1800bc350(piVar5,10);
  FUN_1800bc6d0(piVar5,"Name","counter");
  FUN_1800bc6d0(piVar5,"Type","databaseCounter");
  FUN_1800bc6d0(piVar5,"VariableName","vdp_index");
  FUN_1800bc6d0(piVar5,"Factor","1");
  FUN_1800bc6d0(piVar5,"Offset","0");
  FUN_1800bc6d0(piVar5,"PaddingChar","0");
  FUN_1800bc550(piVar5,"MinimalLength",1);
  uVar6 = FUN_1800a5620(*(int **)this,local_100,0,uVar12);
  if ((char)uVar6 == '\0') {
    local_108 = &local_d8;
    pbVar7 = FUN_1800333e0((basic_string<wchar_t,std::char_traits<wchar_t>,std::allocator<wchar_t>_>
                            *)&local_d8,(longlong *)&local_b8);
    lVar8 = FUN_180024cf0((undefined8 *)this);
    uVar3 = FUN_1800a2d40(lVar8);
    uVar6 = FUN_180035070(uVar3);
    DatabaseActionError::DatabaseActionError(local_98,uVar6 & 0xffffffff,pbVar7,3);
                    /* WARNING: Subroutine does not return */
    _CxxThrowException(local_98,(ThrowInfo *)&DAT_180101330);
  }
  FUN_1800a2ae0(*(int **)this,'\x01');
  if (0xf < uStack_a0) {
    pvVar2 = (void *)CONCAT71(uStack_b7,local_b8);
    pvVar9 = pvVar2;
    if ((0xfff < uStack_a0 + 1) &&
       (pvVar9 = *(void **)((longlong)pvVar2 + -8),
       0x1f < (ulonglong)((longlong)pvVar2 + (-8 - (longlong)pvVar9)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar9);
  }
  local_a8 = _DAT_1800d1420;
  uStack_a0 = _UNK_1800d1428;
  local_b8 = (path)0x0;
  FUN_1800bb630(local_100);
  return this;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `Database`
- evidencias textuais: `VariableName`, `name:Database`
- leitura sugerida: Variable Data Database

## Justificativa de confianca

construtor Database com strings de serializacao (DatabaseType/DataFileName/VariableName/Separator/Encoding/UseHeaderFile/EmptyLines) e chamador GetDatabase.
