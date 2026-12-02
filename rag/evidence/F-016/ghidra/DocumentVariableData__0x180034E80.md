---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x180034E80
nome: ExecuteChecks
funcao: ExecuteChecks
confianca: media
xrefs: [18007bcc0]
strings: []
---

# ExecuteChecks @ 0x180034E80

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x180034E80`
- nome Ghidra: `ExecuteChecks`
- assinatura: `void ExecuteChecks(Database * this, DatabaseChecks * param_1, vector<std::shared_ptr<DocumentVariableData::RecordError>,std::allocator<std::shared_ptr<DocumentVariableData::RecordError>_>_> * param_2)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 175 bytes
- thunk: false

## Xrefs de entrada

- `18007bcc0` `ExecuteChecks`


## Xrefs de saida (chamadas)

- `1800a9500` `FUN_1800a9500`
- `180035190` `FUN_180035190`
- `1800a5bf0` `FUN_1800a5bf0`
- `1800a7940` `FUN_1800a7940`
- `180034850` `FUN_180034850`
- `180034200` `FUN_180034200`
- `1800bb630` `FUN_1800bb630`
- `1800345f0` `FUN_1800345f0`
- `1800bed00` `__security_check_cookie`


## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: void __cdecl DocumentVariableData::Database::ExecuteChecks(struct
   DocumentVariableData::DatabaseChecks const & __ptr64,class std::vector<class
   std::shared_ptr<class DocumentVariableData::RecordError>,class std::allocator<class
   std::shared_ptr<class DocumentVariableData::RecordError> > > & __ptr64) __ptr64 */

void __thiscall
DocumentVariableData::Database::ExecuteChecks
          (Database *this,DatabaseChecks *param_1,
          vector<std::shared_ptr<DocumentVariableData::RecordError>,std::allocator<std::shared_ptr<DocumentVariableData::RecordError>_>_>
          *param_2)

{
  int *piVar1;
  undefined8 in_R9;
  undefined8 *******pppppppuVar2;
  undefined1 auStack_338 [32];
  int local_318 [8];
  undefined8 ******local_2f8 [6];
  longlong local_2c8 [84];
  ulonglong local_28;
  
                    /* 0x34e80  203
                       ?ExecuteChecks@Database@DocumentVariableData@@QEAAXAEBUDatabaseChecks@2@AEAV?$vector@V?$shared_ptr@VRecordError@DocumentVariableData@@@std@@V?$allocator@V?$shared_ptr@VRecordError@DocumentVariableData@@@std@@@2@@std@@@Z
                        */
  local_28 = DAT_180120940 ^ (ulonglong)auStack_338;
  FUN_1800a9500(local_2f8);
  FUN_180035190(local_318,(longlong *)this,(int *)param_1,in_R9);
  pppppppuVar2 = local_2f8;
  piVar1 = local_318;
  FUN_1800a5bf0(local_2c8,*(int **)this,piVar1,pppppppuVar2);
  FUN_1800a7940(local_2c8,0,(char *)piVar1,pppppppuVar2);
  FUN_180034850((longlong *)local_2f8,param_2);
  FUN_180034200(local_2c8);
  FUN_1800bb630(local_318);
  FUN_1800345f0(local_2f8);
  return;
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.
