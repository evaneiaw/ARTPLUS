---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x18000f9f0
nome: DocumentEdit::BringToFrontAction::DoRestructureActionSelf
confianca: alta
xrefs: [0x18000f7e0, 0x18000f8a0, 0x1800b6630]
strings: []
---

# O que a função faz

Implementa a etapa de reestruturação do `BringToFrontAction` para um `ArtDoc::ContentObject`. Obtém o pai (`GetParent`); se não há pai (objeto top-level no content), extrai do pai e adiciona no topo do `Content` da ação (`ContentAction::GetContent` + `Content::AddOnTop`). Se há pai `Group`, extrai e adiciona no topo do grupo (`Group::AddOnTop`).

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_8c53ae6826d9561853fe4abca52b7cb6bf0dd356f58ea1c2c5c6b6ca47d1ac7b` (parent `ev_3667c139490770c4005b33b16d8159137cf06d919ec3298701fa95f5eb11ba38`).
- Assinatura observada: `protected: virtual void BringToFrontAction::DoRestructureActionSelf(ArtDoc::ContentObject&)`.
- Xrefs de entrada (summary): 3 incoming refs, 0 callers diretos; dispatch virtual via RestructureAction.
- Chamadas observadas: `ArtDoc::ContentObject::GetParent`, `ArtDoc::ContentObject::ExtractFromParent`, `ArtDoc::ContentAction::GetContent`, `ArtDoc::Content::AddOnTop`, `ArtDoc::Group::AddOnTop`; 3 callees, 0 unresolved calls.
- Xrefs de saída (summary): 19 outgoing refs, 13 referenced names.
- Strings vizinhas: nenhuma string literal direta.

## Inferência

> Inferência: "to front" move para o topo do container imediato (grupo ou content raiz), não para topo absoluto cross-container. Base: bifurcação por `GetParent()` e uso de `AddOnTop` no container correspondente.

## Confiança

`alta` — nome MSVC desmangled, fluxo curto e coerente com semântica z-order "to front", APIs ArtDoc de container explícitas.