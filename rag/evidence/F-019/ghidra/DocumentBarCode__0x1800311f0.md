---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x1800311f0
funcao: DocumentBarCode::SetNarrowBarWidthAndRatio(BarCode&, optional<optional<double>> const&, optional<optional<double>> const&)
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: alta
xrefs: [0x18002b300, 0x180065a40, 0x180065574, 0x1800313e0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::SetNarrowBarWidthAndRatio(BarCode&, optional<optional<double>> const&, optional<optional<double>> const&)

**Endereço:** `0x1800311f0`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `void __cdecl SetNarrowBarWidthAndRatio(BarCode * param_1, optional<std::optional<double>_> * param_2, optional<std::optional<double>_> * param_3)`  
**Confiança:** alta

## Interpretação

Setter conjunto (largura e razão) com o mesmo padrão de ação: lambda captura dois optional<optional<double>>, ParametersAction é alocado e executado via ActionList::DoAction. Usado quando o diálogo altera os dois campos juntos para evitar dois estados de undo.

## Xrefs

- chamadores: ``
- chamados: `18002b300 FUN_18002b300; 180065a40 __security_check_cookie; 180065574 FUN_180065574; 1800313e0 FUN_1800313e0; EXTERNAL:00000019 GetActionList; EXTERNAL:00000018 DoAction`

## Símbolo demangled (comentário do decompilador)

```
?SetNarrowBarWidthAndRatio@DocumentBarCode@@YAXAEAVBarCode@1@AEBV?$optional@V?$optional@N@std@@@std@@1@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentBarCode::SetNarrowBarWidthAndRatio(class DocumentBarCode::BarCode &
   __ptr64,class std::optional<class std::optional<double> > const & __ptr64,class
   std::optional<class std::optional<double> > const & __ptr64) */

void __cdecl
DocumentBarCode::SetNarrowBarWidthAndRatio
          (BarCode *param_1,optional<std::optional<double>_> *param_2,
          optional<std::optional<double>_> *param_3)

{
  ActionList *pAVar1;
  undefined1 auStack_c8 [32];
  ParametersAction *local_a8;
  Action *local_a0;
  undefined8 uStack_98;
  ParametersAction *local_90;
  undefined8 local_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined **local_58;
  Action *local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  undefined8 uStack_38;
  undefined8 local_30;
  undefined8 uStack_28;
  undefined ***local_20;
  ulonglong local_18;
  
                    /* 0x311f0  265
                       ?SetNarrowBarWidthAndRatio@DocumentBarCode@@YAXAEAVBarCode@1@AEBV?$optional@V?$optional@N@std@@@std@@1@Z
                        */
  local_18 = DAT_1800a5440 ^ (ulonglong)auStack_c8;
  local_a0 = *(Action **)param_2;
  uStack_98 = *(undefined8 *)(param_2 + 8);
  local_78 = *(undefined8 *)(param_2 + 0x10);
  uStack_70 = *(undefined8 *)param_3;
  uStack_68 = *(undefined8 *)(param_3 + 8);
  uStack_60 = *(undefined8 *)(param_3 + 0x10);
  local_a8 = (ParametersAction *)FUN_180065574(0xe0);
  if (local_a8 != (ParametersAction *)0x0) {
    local_58 = std::
               _Func_impl_no_alloc<`void___cdecl_DocumentBarCode::SetNarrowBarWidthAndRatio(DocumentBarCode::BarCode&___ptr64,std::optional<std::optional<double>_>_const&___ptr64,std::optional<std::optional<double>_>_const&___ptr64)'::`2'::<lambda_1>,std::shared_ptr<BarCodeWrapper::Parameters>,DocumentBarCode::BarCode_const&___ptr64,BarCodeWrapper::Parameters_const&___ptr64>
               ::vftable;
    local_50 = local_a0;
    uStack_48 = uStack_98;
    local_40 = local_78;
    uStack_38 = uStack_70;
    local_30 = uStack_68;
    uStack_28 = uStack_60;
    local_20 = &local_58;
    local_a0 = (Action *)CONCAT44(local_a0._4_4_,1);
    local_90 = local_a8;
    local_a8 = FUN_18002b300(local_a8,param_1,(longlong)&local_58);
    if (local_20 != (undefined ***)0x0) {
      (*(code *)(*local_20)[4])
                (local_20,CONCAT71((int7)((ulonglong)&local_58 >> 8),local_20 != &local_58));
    }
  }
  local_90 = (ParametersAction *)&local_a8;
  pAVar1 = ArtDoc::Action::GetActionList((Action *)local_a8);
  local_a0 = (Action *)local_a8;
  local_a8 = (ParametersAction *)0x0;
  ArtDoc::ActionList::DoAction(pAVar1,&local_a0);
  if (local_a8 != (ParametersAction *)0x0) {
    (*(code *)**(undefined8 **)local_a8)(local_a8,1);
  }
  return;
}


```
