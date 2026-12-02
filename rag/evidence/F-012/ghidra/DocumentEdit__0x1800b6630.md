---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x1800b6630
nome: DocumentEdit::RestructureAction::DoActionSelf
confianca: alta
xrefs: [0x18000f780, 0x18000f9f0, 0x1800b7310, 0x1800b75b0, 0x1800b5e60]
strings: []
---

# O que a função faz

Implementação base de `RestructureAction::DoActionSelf`. Itera objetos coletados em `this+0x60..0x68` (stride 0x18) em ordem direta (`this+0x78==0`) ou reversa (`==1`): para cada objeto invalida (`ContentAction::InvalidateObject`, flag 8), salva/restaura transformação (`ArtDocUtils::TransformationRestorer`), chama o hook virtual `this->vtable+0x30` (`DoRestructureActionSelf` por objeto), e invalida novamente. Depois notifica `DynamicObjectController`: `ObjectExtracted` se objeto saiu do content, ou `ObjectParentChanged` se mudou de pai.

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_d4ec9ad7bb687bc5e4caa95e076e07e9aff59c59aa6dbef8cd308b1c28441350` (parent `ev_c73c7aa9ecdc89012774fb3259472f5b49ba04d353541da4303f68db42df4d18`).
- Assinatura observada: `protected: virtual void RestructureAction::DoActionSelf(void)`.
- Xrefs de entrada (summary): 23 incoming refs, 12 callers.
- Chamadas observadas (9 callees): `ContentAction::InvalidateObject`, `ArtDocUtils::TransformationRestorer::{ctor,dtor}`, hook virtual `(*vtable+0x30)`, `ContentAction::GetDocument/GetContent`, `Document::GetDynamicObjects`, `ContentObject::GetContent`, `DynamicObjectController::ObjectExtracted/ObjectParentChanged`; 2 unresolved calls.
- Xrefs de saída (summary): 59 outgoing refs, 41 referenced names.
- Strings vizinhas: nenhuma string literal direta.

## Inferência

> Inferência: `this+0x78` seleciona direção de iteração para suportar undo/redo simétrico ou ordem estável de reestruturação; `TransformationRestorer` preserva transformação visual durante mudanças de hierarquia. Base: dois loops (forward/reverse) e RAII restorer em torno do hook virtual.

## Confiança

`alta` — nome desmangled, função central com múltiplos callers, uso explícito de invalidate/restorer/dynamic-object notifications, e as 4 ações z-order implementam o hook virtual `vtable+0x30`.