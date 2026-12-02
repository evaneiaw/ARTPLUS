---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x18000f780
nome: DocumentEdit::BringForwardAction::DoRestructureActionSelf
confianca: alta
xrefs: [0x18000f4c0, 0x18000f5b0, 0x1800b6630]
strings: []
---

# O que a função faz

Implementa a etapa de reestruturação do `BringForwardAction` para um `ArtDoc::ContentObject`. Se o objeto tem irmão anterior (`param_1+8`), verifica via callback virtual armazenado em `this+0xb8` se o irmão é elegível; se o callback retorna falso, extrai o objeto do pai (`ExtractFromParent`) e reinserta imediatamente após o irmão (`InsertAfter`). Se o callback é nulo, chama `std::_Xbad_function_call()` (terminal).

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_5583cd54254840737eda56422f9d20d34da978968cf89effec03e3308181c12e` (parent `ev_4222aaf46295946119bcc6c4e1add9b823002316b18a159543cf90163406a45a`).
- Assinatura observada: `protected: virtual void BringForwardAction::DoRestructureActionSelf(ArtDoc::ContentObject&)`.
- Xrefs de entrada (summary): 3 incoming refs, 0 callers diretos; função virtual chamada via vtable/dispatch de RestructureAction.
- Chamadas observadas: `std::_Xbad_function_call` (thunk, terminal), `ArtDoc::ContentObject::ExtractFromParent`, `ArtDoc::ContentObject::InsertAfter`; 3 callees, 1 unresolved call.
- Xrefs de saída (summary): 10 outgoing refs, 8 referenced names.
- Strings vizinhas: nenhuma string literal direta na função.

## Inferência

> Inferência: o callback em `this+0xb8` é um predicado de parada/eligibilidade para o movimento "bring forward" (p.ex. não atravessar certo tipo de objeto/camada). Base: chamada virtual `(*plVar2+0x10)(plVar2, prevSibling)` e efeito condicional no movimento.

## Confiança

`alta` — nome MSVC desmangled presente, pseudocódigo coerente com operação z-order "forward one step", chamadas ArtDoc claras (ExtractFromParent/InsertAfter), e posição dentro da família BringForwardAction/RestructureAction confirmada por REA search.