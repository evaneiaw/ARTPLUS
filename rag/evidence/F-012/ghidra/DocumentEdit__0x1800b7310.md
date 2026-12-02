---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x1800b7310
nome: DocumentEdit::SendBackwardAction::DoRestructureActionSelf
confianca: alta
xrefs: [0x1800b7160, 0x1800b7240, 0x1800b6630]
strings: []
---

# O que a função faz

Implementa a etapa de reestruturação do `SendBackwardAction` para um `ArtDoc::ContentObject`. Se há irmão seguinte (`param_1+0x10`), verifica via callback virtual em `this+0xb8`; se o callback retorna falso, extrai o objeto (`ExtractFromParent`) e insere antes do irmão seguinte (`InsertBefore`). Se o callback é nulo, chama `std::_Xbad_function_call()` (terminal).

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_21203df229164ff9ddd43c1b3c34a70d43385869533d61efb66dee73d94fad73` (parent `ev_0c10dfdfb22955a15b117c8028434a9b263eea54c8631386cfaec4c358229f59`).
- Assinatura observada: `protected: virtual void SendBackwardAction::DoRestructureActionSelf(ArtDoc::ContentObject&)`.
- Xrefs de entrada (summary): 3 incoming refs, 0 callers diretos; dispatch virtual via RestructureAction.
- Chamadas observadas: `std::_Xbad_function_call` (thunk, terminal), `ArtDoc::ContentObject::ExtractFromParent`, `ArtDoc::ContentObject::InsertBefore`; 3 callees, 1 unresolved call.
- Xrefs de saída (summary): 10 outgoing refs, 8 referenced names.
- Strings vizinhas: nenhuma string literal direta.

## Inferência

> Inferência: é o simétrico de `BringForwardAction` (irmão seguinte + InsertBefore em vez de irmão anterior + InsertAfter), com o mesmo padrão de callback de elegibilidade em `this+0xb8`.

## Confiança

`alta` — nome MSVC desmangled, estrutura quase idêntica ao BringForward com direção invertida, chamadas ArtDoc coerentes com z-order backward.