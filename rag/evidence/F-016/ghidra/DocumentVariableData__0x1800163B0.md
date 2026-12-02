---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800163B0
nome: SetVariableText
funcao: SetVariableText
confianca: alta
xrefs: []
strings: []
---

# SetVariableText @ 0x1800163B0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800163B0`
- nome Ghidra: `SetVariableText`
- assinatura: `void SetVariableText(Content * param_1, function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)> * param_2, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_3)`
- simbolo original: sim (nome resolvido)
- tamanho: 325 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

- `EXTERNAL:000000be` `GetDocument`
- `EXTERNAL:000000da` `VisitorBase`
- `1800170b0` `FUN_1800170b0`
- `180017110` `FUN_180017110`
- `EXTERNAL:000000e1` `ActionGroupCreator`
- `EXTERNAL:000000e2` `~ActionGroupCreator`
- `EXTERNAL:000000d9` `~VisitorBase`
- `1800bed00` `__security_check_cookie`


## Strings associadas

- palavras-chave: `name:SetVariableText`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentVariableData::SetVariableText(class ArtDoc::Content & __ptr64,class
   std::function<bool __cdecl(class DocumentVariableData::AreaText const & __ptr64)> const &
   __ptr64,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   const & __ptr64) */

void __cdecl
DocumentVariableData::SetVariableText
          (Content *param_1,
          function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)> *param_2,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_3)

{
  Document *pDVar1;
  undefined1 auStack_f8 [32];
  undefined **local_d8;
  Document *local_d0;
  function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)> *local_c8;
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *local_c0;
  undefined ***local_a0;
  ActionGroupCreator local_90 [24];
  undefined **local_78;
  undefined **local_70;
  undefined **local_68 [7];
  undefined ***local_30;
  ulonglong local_28;
  
                    /* 0x163b0  364
                       ?SetVariableText@DocumentVariableData@@YAXAEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVAreaText@DocumentVariableData@@@Z@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@5@@Z
                        */
  local_28 = DAT_180120940 ^ (ulonglong)auStack_f8;
  pDVar1 = ArtDoc::Content::GetDocument(param_1);
  local_d8 = std::
             _Func_impl_no_alloc<`void___cdecl_DocumentVariableData::SetVariableText(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)>_const&___ptr64,std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const&___ptr64)'::`2'::<lambda_1>,bool,DocumentVariableData::AreaText&___ptr64>
             ::vftable;
  local_a0 = &local_d8;
  local_d0 = pDVar1;
  local_c8 = param_2;
  local_c0 = param_3;
  ArtDoc::VisitorBase::VisitorBase((VisitorBase *)&local_78);
  local_78 = ArtDoc::SimpleVisitor<DocumentVariableData::AreaText>::vftable;
  local_70 = ArtDoc::SimpleVisitor<DocumentVariableData::AreaText>::vftable;
  local_30 = (undefined ***)0x0;
  if (local_a0 != (undefined ***)0x0) {
    if (local_a0 == &local_d8) {
      local_30 = (undefined ***)(*(code *)(*local_a0)[1])(local_a0,local_68);
      if (local_a0 == (undefined ***)0x0) goto LAB_180016472;
      (*(code *)(*local_a0)[4])
                (local_a0,CONCAT71((int7)((ulonglong)&local_d8 >> 8),local_a0 != &local_d8));
    }
    else {
      local_30 = local_a0;
    }
    local_a0 = (undefined ***)0x0;
  }
LAB_180016472:
  ArtDoc::ActionGroupCreator::ActionGroupCreator(local_90,pDVar1,false,false);
  (**(code **)(*(longlong *)param_1 + 0x10))(param_1,&local_78);
  ArtDoc::ActionGroupCreator::~ActionGroupCreator(local_90);
  if (local_30 != (undefined ***)0x0) {
    (*(code *)(*local_30)[4])
              (local_30,CONCAT71((int7)((ulonglong)local_68 >> 8),local_30 != local_68));
    local_30 = (undefined ***)0x0;
  }
  local_70 = ArtDoc::Visitor<DocumentVariableData::AreaText>::_vftable_;
  ArtDoc::VisitorBase::~VisitorBase((VisitorBase *)&local_78);
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `SetVariableText`
- evidencias textuais: `name:SetVariableText`
- leitura sugerida: nucleo Variable

## Justificativa de confianca

export SetVariableText com predicado std::function sobre AreaText; aplica texto ao Content.
