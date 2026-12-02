---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x180030280
funcao: DocumentBarCode::SetMulticolorAll(Content&, function<bool(BarCode const&)>, bool)
nome: Ghidra `MulticolorAllAction` (namespace demangled)
confianca: alta
xrefs: [0x180046a20, 0x180065574, 0x1800655b0, 0x180046630]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::SetMulticolorAll(Content&, function<bool(BarCode const&)>, bool)

**Endereço:** `0x180030280`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `void __cdecl SetMulticolorAll(Content * param_1, function<bool___cdecl(DocumentBarCode::BarCode_const&___ptr64)> * param_2, bool param_3)`  
**Confiança:** alta

## Interpretação

Cria ParametersAction com vtable MulticolorAllAction, guarda o predicado std::function e o bool em +0xa0 e executa via ArtDoc::ActionList::DoAction. A ação percorre o conteúdo aplicando o filtro — é a forma de habilitar/desabilitar multicolor em lote com undo.

## Xrefs

- chamadores: ``
- chamados: `180046a20 ~ParametersAction; 180065574 FUN_180065574; 1800655b0 free; EXTERNAL:00000019 GetActionList; 180046630 ParametersAction; EXTERNAL:00000018 DoAction`

## Símbolo demangled (comentário do decompilador)

```
?SetMulticolorAll@DocumentBarCode@@YAXAEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVBarCode@DocumentBarCode@@@Z@std@@_N@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* void __cdecl DocumentBarCode::SetMulticolorAll(class ArtDoc::Content & __ptr64,class
   std::function<bool __cdecl(class DocumentBarCode::BarCode const & __ptr64)> const & __ptr64,bool)
    */

void __cdecl
DocumentBarCode::SetMulticolorAll
          (Content *param_1,function<bool___cdecl(DocumentBarCode::BarCode_const&___ptr64)> *param_2
          ,bool param_3)

{
  undefined8 *puVar1;
  ParametersAction *pPVar2;
  ActionList *pAVar3;
  ParametersAction *local_res20;
  ParametersAction *local_58;
  ParametersAction **local_50;
  undefined1 local_48 [56];
  undefined8 local_10;
  
                    /* 0x30280  255
                       ?SetMulticolorAll@DocumentBarCode@@YAXAEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVBarCode@DocumentBarCode@@@Z@std@@_N@Z
                        */
  pPVar2 = (ParametersAction *)FUN_180065574(0xa8);
  local_58 = pPVar2;
  if (pPVar2 == (ParametersAction *)0x0) {
    local_res20 = (ParametersAction *)0x0;
  }
  else {
    local_50 = (ParametersAction **)local_48;
    local_10 = 0;
    puVar1 = *(undefined8 **)(param_2 + 0x38);
    if (puVar1 != (undefined8 *)0x0) {
      local_10 = (**(code **)*puVar1)(puVar1,local_48);
    }
    ParametersAction::ParametersAction(pPVar2,param_1,local_48);
    *(undefined ***)pPVar2 = _anon_51BF89FB::MulticolorAllAction::vftable;
    pPVar2[0xa0] = (ParametersAction)param_3;
    local_res20 = pPVar2;
  }
  local_50 = &local_res20;
  pAVar3 = ArtDoc::Action::GetActionList((Action *)local_res20);
  local_58 = local_res20;
  local_res20 = (ParametersAction *)0x0;
  ArtDoc::ActionList::DoAction(pAVar3,&local_58);
  pPVar2 = local_res20;
  if (local_res20 != (ParametersAction *)0x0) {
    ParametersAction::~ParametersAction(local_res20);
    free(pPVar2);
  }
  return;
}


```
