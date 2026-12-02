---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800160F0
nome: RemoveAreaTextCheck
funcao: RemoveAreaTextCheck
confianca: media
xrefs: []
strings: []
---

# RemoveAreaTextCheck @ 0x1800160F0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800160F0`
- nome Ghidra: `RemoveAreaTextCheck`
- assinatura: `void RemoveAreaTextCheck(Content * param_1, function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)> * param_2, variant<DocumentVariableData::ObjectOutsideTrimBoxCheck,DocumentVariableData::ObjectEmptyValueCheck,DocumentVariableData::ObjectEmptyTextLineCheck,DocumentVariableData::TextOversetCheck> * param_3)`
- simbolo original: sim (nome resolvido)
- tamanho: 5 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings associadas

- palavras-chave: `name:RemoveAreaTextCheck`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentVariableData::RemoveAreaTextCheck(class ArtDoc::Content & __ptr64,class
   std::function<bool __cdecl(class DocumentVariableData::AreaText const & __ptr64)> const &
   __ptr64,class std::variant<struct DocumentVariableData::ObjectOutsideTrimBoxCheck,struct
   DocumentVariableData::ObjectEmptyValueCheck,struct
   DocumentVariableData::ObjectEmptyTextLineCheck,struct DocumentVariableData::TextOversetCheck>
   const & __ptr64) */

void __cdecl
DocumentVariableData::RemoveAreaTextCheck
          (Content *param_1,
          function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)> *param_2,
          variant<DocumentVariableData::ObjectOutsideTrimBoxCheck,DocumentVariableData::ObjectEmptyValueCheck,DocumentVariableData::ObjectEmptyTextLineCheck,DocumentVariableData::TextOversetCheck>
          *param_3)

{
  ContentAction *pCVar1;
  ActionList *pAVar2;
  undefined1 auStack_f8 [32];
  Action *pAStack_d8;
  ContentAction *pCStack_d0;
  Action **ppAStack_c8;
  undefined **ppuStack_c0;
  ContentAction *pCStack_b8;
  function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)> *pfStack_b0;
  variant<DocumentVariableData::ObjectOutsideTrimBoxCheck,DocumentVariableData::ObjectEmptyValueCheck,DocumentVariableData::ObjectEmptyTextLineCheck,DocumentVariableData::TextOversetCheck>
  *pvStack_a8;
  undefined ***pppuStack_88;
  undefined **ppuStack_78;
  undefined **ppuStack_70;
  undefined **appuStack_68 [7];
  undefined ***pppuStack_30;
  ulonglong uStack_28;
  
  uStack_28 = DAT_180120940 ^ (ulonglong)auStack_f8;
  pCVar1 = (ContentAction *)FUN_1800be834(0x78);
                    /* 0x160f0  297
                       ?RemoveAreaTextCheck@DocumentVariableData@@YAXAEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVAreaText@DocumentVariableData@@@Z@std@@AEBV?$variant@UObjectOutsideTrimBoxCheck@DocumentVariableData@@UObjectEmptyValueCheck@2@UObjectEmptyTextLineCheck@2@UTextOversetCheck@2@@5@@Z
                        */
  pCStack_d0 = pCVar1;
  if (pCVar1 == (ContentAction *)0x0) {
    pAStack_d8 = (Action *)0x0;
    goto LAB_180013f46;
  }
  ArtDoc::ContentAction::ContentAction(pCVar1,param_1,0x10);
  *(undefined ***)pCVar1 =
       Private::
       RemoveObjectCheckAction<DocumentVariableData::AreaText,std::variant<DocumentVariableData::ObjectOutsideTrimBoxCheck,DocumentVariableData::ObjectEmptyValueCheck,DocumentVariableData::ObjectEmptyTextLineCheck,DocumentVariableData::TextOversetCheck>_>
       ::vftable;
  *(undefined8 *)(pCVar1 + 0x60) = 0;
  *(undefined8 *)(pCVar1 + 0x68) = 0;
  *(undefined8 *)(pCVar1 + 0x70) = 0;
  ppuStack_c0 = std::
                _Func_impl_no_alloc<`public:___cdecl_DocumentVariableData::Private::RemoveObjectCheckAction<DocumentVariableData::AreaText,std::variant<DocumentVariableData::ObjectOutsideTrimBoxCheck,DocumentVariableData::ObjectEmptyValueCheck,DocumentVariableData::ObjectEmptyTextLineCheck,DocumentVariableData::TextOversetCheck>_>::RemoveObjectCheckAction<DocumentVariableData::AreaText,std::variant<DocumentVariableData::ObjectOutsideTrimBoxCheck,DocumentVariableData::ObjectEmptyValueCheck,DocumentVariableData::ObjectEmptyTextLineCheck,DocumentVariableData::TextOversetCheck>_>(ArtDoc::Content&___ptr64,std::function<bool___cdecl(DocumentVariableData::AreaText_const&___ptr64)>_const&___ptr64,std::variant<DocumentVariableData::ObjectOutsideTrimBoxCheck,DocumentVariableData::ObjectEmptyValueCheck,DocumentVariableData::ObjectEmptyTextLineCheck,DocumentVariableData::TextOversetCheck>_const&___ptr64)___ptr64'::`2'::<lambda_1>,bool,DocumentVariableData::AreaText&___ptr64>
                ::vftable;
  pppuStack_88 = &ppuStack_c0;
  pCStack_b8 = pCVar1;
  pfStack_b0 = param_2;
  pvStack_a8 = param_3;
  ArtDoc::VisitorBase::VisitorBase((VisitorBase *)&ppuStack_78);
  ppuStack_78 = ArtDoc::SimpleVisitor<DocumentVariableData::AreaText>::vftable;
  ppuStack_70 = ArtDoc::SimpleVisitor<DocumentVariableData::AreaText>::vftable;
  pppuStack_30 = (undefined ***)0x0;
  if (pppuStack_88 != (undefined ***)0x0) {
    if (pppuStack_88 == &ppuStack_c0) {
      pppuStack_30 = (undefined ***)(*(code *)(*pppuStack_88)[1])(pppuStack_88,appuStack_68);
      if (pppuStack_88 == (undefined ***)0x0) goto LAB_180013f00;
      (*(code *)(*pppuStack_88)[4])
                (pppuStack_88,
                 CONCAT71((int7)((ulonglong)&ppuStack_c0 >> 8),pppuStack_88 != &ppuStack_c0));
    }
    else {
      pppuStack_30 = pppuStack_88;
    }
    pppuStack_88 = (undefined ***)0x0;
  }
LAB_180013f00:
  (**(code **)(*(longlong *)param_1 + 0x10))(param_1,&ppuStack_78);
  if (pppuStack_30 != (undefined ***)0x0) {
    (*(code *)(*pppuStack_30)[4])
              (pppuStack_30,
               CONCAT71((int7)((ulonglong)appuStack_68 >> 8),pppuStack_30 != appuStack_68));
    pppuStack_30 = (undefined ***)0x0;
  }
  ppuStack_70 = ArtDoc::Visitor<DocumentVariableData::AreaText>::_vftable_;
  ArtDoc::VisitorBase::~VisitorBase((VisitorBase *)&ppuStack_78);
  pAStack_d8 = (Action *)pCVar1;
LAB_180013f46:
  ppAStack_c8 = &pAStack_d8;
  pAVar2 = ArtDoc::Action::GetActionList(pAStack_d8);
  pCStack_d0 = (ContentAction *)pAStack_d8;
  pAStack_d8 = (Action *)0x0;
  ArtDoc::ActionList::DoAction(pAVar2,&pCStack_d0);
  if (pAStack_d8 != (Action *)0x0) {
    (*(code *)**(undefined8 **)pAStack_d8)(pAStack_d8,1);
  }
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `RemoveAreaTextCheck`
- evidencias textuais: `name:RemoveAreaTextCheck`
- leitura sugerida: AreaText binding

