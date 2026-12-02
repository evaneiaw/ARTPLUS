---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180030940
funcao: DocumentBarCode::SetNarrowBarRatio(BarCode&, optional<double> const&)
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: alta
xrefs: [0x18002b300, 0x180065a40, 0x180065574, 0x180016680]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::SetNarrowBarRatio(BarCode&, optional<double> const&)

**Endereço:** `0x180030940`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `void __cdecl SetNarrowBarRatio(BarCode * param_1, optional<double> * param_2)`  
**Confiança:** alta

## Interpretação

Não muta o campo direto: aloca ParametersAction (0xe0) com lambda que aplica a razão, executa GetActionList/DoAction. Ou seja, alterar narrow bar ratio é sempre uma ação desfazível.

## Xrefs

- chamadores: ``
- chamados: `18002b300 FUN_18002b300; 180065a40 __security_check_cookie; 180065574 FUN_180065574; 180016680 FUN_180016680; EXTERNAL:00000019 GetActionList; EXTERNAL:00000018 DoAction`

## Símbolo demangled (comentário do decompilador)

```
?SetNarrowBarRatio@DocumentBarCode@@YAXAEAVBarCode@1@AEBV?$optional@N@std@@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentBarCode::SetNarrowBarRatio(class DocumentBarCode::BarCode & __ptr64,class
   std::optional<double> const & __ptr64) */

void __cdecl DocumentBarCode::SetNarrowBarRatio(BarCode *param_1,optional<double> *param_2)

{
  ActionList *pAVar1;
  undefined1 auStack_98 [32];
  ParametersAction *local_78;
  Action *local_70;
  undefined8 uStack_68;
  ParametersAction *local_60;
  undefined **local_58;
  Action *local_50;
  undefined8 uStack_48;
  undefined ***local_20;
  ulonglong local_18;
  
                    /* 0x30940  261
                       ?SetNarrowBarRatio@DocumentBarCode@@YAXAEAVBarCode@1@AEBV?$optional@N@std@@@Z
                        */
  local_18 = DAT_1800a5440 ^ (ulonglong)auStack_98;
  local_70 = *(Action **)param_2;
  uStack_68 = *(undefined8 *)(param_2 + 8);
  local_78 = (ParametersAction *)FUN_180065574(0xe0);
  if (local_78 != (ParametersAction *)0x0) {
    local_58 = std::
               _Func_impl_no_alloc<`void___cdecl_DocumentBarCode::SetNarrowBarRatio(DocumentBarCode::BarCode&___ptr64,std::optional<double>_const&___ptr64)'::`2'::<lambda_1>,std::shared_ptr<BarCodeWrapper::Parameters>,DocumentBarCode::BarCode_const&___ptr64,BarCodeWrapper::Parameters_const&___ptr64>
               ::vftable;
    local_50 = local_70;
    uStack_48 = uStack_68;
    local_20 = &local_58;
    local_70 = (Action *)CONCAT44(local_70._4_4_,1);
    local_60 = local_78;
    local_78 = FUN_18002b300(local_78,param_1,(longlong)&local_58);
    if (local_20 != (undefined ***)0x0) {
      (*(code *)(*local_20)[4])
                (local_20,CONCAT71((int7)((ulonglong)&local_58 >> 8),local_20 != &local_58));
    }
  }
  local_60 = (ParametersAction *)&local_78;
  pAVar1 = ArtDoc::Action::GetActionList((Action *)local_78);
  local_70 = (Action *)local_78;
  local_78 = (ParametersAction *)0x0;
  ArtDoc::ActionList::DoAction(pAVar1,&local_70);
  if (local_78 != (ParametersAction *)0x0) {
    (*(code *)**(undefined8 **)local_78)(local_78,1);
  }
  return;
}


```
