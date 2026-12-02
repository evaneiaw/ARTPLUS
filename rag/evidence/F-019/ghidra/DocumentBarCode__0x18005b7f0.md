---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18005b7f0
funcao: DocumentBarCode::Regenerate(BarCode&)
nome: Ghidra `DocumentBarCode` (namespace demangled)
confianca: alta
xrefs: [0x1800120e0, 0x18000fdf0, 0x18005bd10, 0x180046590, 0x180046a20, 0x180065574, 0x1800655b0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::Regenerate(BarCode&)

**Endereço:** `0x18005b7f0`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `void __cdecl Regenerate(BarCode * param_1)`  
**Confiança:** alta

## Interpretação

Só age se GetContent() != null; cria ParametersAction (0xa0) com vtable RegenerateAction e despacha por ActionList::DoAction. Regenerar é portanto uma ação com undo, e o barcode é recalculado dentro do Content.

## Xrefs

- chamadores: `1800120e0 FUN_1800120e0; 18000fdf0 Regenerate; 18005bd10 FUN_18005bd10`
- chamados: `180046590 ParametersAction; EXTERNAL:0000001a GetContent; 180046a20 ~ParametersAction; EXTERNAL:00000019 GetActionList; 180065574 FUN_180065574; 1800655b0 free; EXTERNAL:00000018 DoAction`

## Símbolo demangled (comentário do decompilador)

```
/* 0x5b7f0  205  ?Regenerate@DocumentBarCode@@YAXAEAVBarCode@1@@Z */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* void __cdecl DocumentBarCode::Regenerate(class DocumentBarCode::BarCode & __ptr64) */

void __cdecl DocumentBarCode::Regenerate(BarCode *param_1)

{
  ParametersAction *_Memory;
  Content *pCVar1;
  ActionList *pAVar2;
  ParametersAction *local_res10;
  ParametersAction *local_res18;
  ParametersAction **local_res20;
  
                    /* 0x5b7f0  205  ?Regenerate@DocumentBarCode@@YAXAEAVBarCode@1@@Z */
  pCVar1 = ArtDoc::ContentObject::GetContent((ContentObject *)param_1);
  if (pCVar1 != (Content *)0x0) {
    local_res10 = (ParametersAction *)FUN_180065574(0xa0);
    local_res18 = local_res10;
    if (local_res10 == (ParametersAction *)0x0) {
      local_res10 = (ParametersAction *)0x0;
    }
    else {
      ParametersAction::ParametersAction(local_res10,param_1);
      *(undefined ***)local_res10 = _anon_BB4F0505::RegenerateAction::vftable;
    }
    local_res20 = &local_res10;
    pAVar2 = ArtDoc::Action::GetActionList((Action *)local_res10);
    local_res18 = local_res10;
    local_res10 = (ParametersAction *)0x0;
    ArtDoc::ActionList::DoAction(pAVar2,&local_res18);
    _Memory = local_res10;
    if (local_res10 != (ParametersAction *)0x0) {
      ParametersAction::~ParametersAction(local_res10);
      free(_Memory);
    }
  }
  return;
}


```
