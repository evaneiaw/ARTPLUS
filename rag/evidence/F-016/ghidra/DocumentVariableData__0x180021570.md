---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x180021570
nome: SetFillColor
funcao: SetFillColor
confianca: media
xrefs: []
strings: []
---

# SetFillColor @ 0x180021570

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x180021570`
- nome Ghidra: `SetFillColor`
- assinatura: `void SetFillColor(Barcode * param_1, variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_> * param_2)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 449 bytes
- thunk: false

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

- `180015310` `FUN_180015310`
- `1800be834` `FUN_1800be834`
- `1800204a0` `FUN_1800204a0`
- `EXTERNAL:000000dc` `GetActionList`
- `EXTERNAL:000000db` `DoAction`
- `18000d270` `FUN_18000d270`
- `180017120` `FUN_180017120`
- `1800bed00` `__security_check_cookie`


## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentVariableData::SetFillColor(class DocumentVariableData::Barcode &
   __ptr64,class std::variant<struct std::monostate,struct
   DocumentVariableData::VariableSeparationName,class ArtColor::ColorList<struct
   DocumentVariableData::VariableColorPolicy> > const & __ptr64) */

void __cdecl
DocumentVariableData::SetFillColor
          (Barcode *param_1,
          variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
          *param_2)

{
  longlong *plVar1;
  ContentAction *pCVar2;
  longlong *plVar3;
  ActionList *pAVar4;
  undefined1 auStackY_298 [32];
  Action *local_268;
  ContentAction *local_260;
  Action **local_258;
  undefined4 uStack_250;
  uint uStack_24c;
  longlong *local_248;
  undefined8 local_240 [25];
  undefined8 local_178 [26];
  undefined **local_a8;
  code *local_a0;
  longlong lStack_98;
  undefined ***local_70;
  undefined **local_68;
  code *local_60;
  longlong lStack_58;
  undefined ***local_30;
  ulonglong local_28;
  
                    /* 0x21570  331
                       ?SetFillColor@DocumentVariableData@@YAXAEAVBarcode@1@AEBV?$variant@Umonostate@std@@UVariableSeparationName@DocumentVariableData@@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@@Z
                        */
  local_28 = DAT_180120940 ^ (ulonglong)auStackY_298;
  local_68 = std::
             _Func_impl_no_alloc<class_std::variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>_const&___ptr64_(__cdecl_DocumentVariableData::Barcode::*)(void)const___ptr64,std::variant<struct_std::monostate,struct_DocumentVariableData::VariableSeparationName,class_ArtColor::ColorList<struct_DocumentVariableData::VariableColorPolicy>_>,DocumentVariableData::Barcode_const&___ptr64>
             ::vftable;
  lStack_58 = (ulonglong)uStack_24c << 0x20;
  local_60 = Barcode::GetFillColor;
  local_30 = &local_68;
  local_258 = (Action **)Barcode::SetFillColor;
  uStack_250 = 0;
  local_a8 = std::
             _Func_impl_no_alloc<void_(__cdecl_DocumentVariableData::Barcode::*)(std::variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>_const&___ptr64)___ptr64,void,DocumentVariableData::Barcode&___ptr64,std::variant<struct_std::monostate,struct_DocumentVariableData::VariableSeparationName,class_ArtColor::ColorList<struct_DocumentVariableData::VariableColorPolicy>_>_const&___ptr64>
             ::vftable;
  lStack_98 = (ulonglong)uStack_24c << 0x20;
  local_a0 = Barcode::SetFillColor;
  local_70 = &local_a8;
  plVar1 = FUN_180015310(local_240,(undefined8 *)param_2);
  local_248 = plVar1;
  pCVar2 = (ContentAction *)FUN_1800be834(0x1c0);
  local_260 = pCVar2;
  if (pCVar2 == (ContentAction *)0x0) {
    local_268 = (Action *)0x0;
  }
  else {
    plVar3 = FUN_180015310(local_178,plVar1);
    local_268 = (Action *)
                FUN_1800204a0(pCVar2,(ContentObject *)param_1,plVar3,(longlong)&local_a8,
                              (longlong)&local_68);
  }
  local_258 = &local_268;
  pAVar4 = ArtDoc::Action::GetActionList(local_268);
  local_260 = (ContentAction *)local_268;
  local_268 = (Action *)0x0;
  ArtDoc::ActionList::DoAction(pAVar4,&local_260);
  if (local_268 != (Action *)0x0) {
    (*(code *)**(undefined8 **)local_268)(local_268,1);
  }
  FUN_18000d270(plVar1);
  if (local_70 != (undefined ***)0x0) {
    (*(code *)(*local_70)[4])
              (local_70,CONCAT71((int7)((ulonglong)&local_a8 >> 8),local_70 != &local_a8));
    local_70 = (undefined ***)0x0;
  }
  if (local_30 != (undefined ***)0x0) {
    (*(code *)(*local_30)[4])
              (local_30,CONCAT71((int7)((ulonglong)&local_68 >> 8),local_30 != &local_68));
  }
  return;
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.
