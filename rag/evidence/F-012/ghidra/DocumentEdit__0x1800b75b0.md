---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x1800b75b0
nome: DocumentEdit::SendToBackAction::DoRestructureActionSelf
confianca: alta
xrefs: [0x1800b7440, 0x1800b7500, 0x1800b6630]
strings: []
---

# O que a função faz

Implementa a etapa de reestruturação do `SendToBackAction` para um `ArtDoc::ContentObject`. Se o objeto não tem pai (`GetParent==0`), extrai, obtém children do `Content`; se content vazio, `AddOnTop`; senão insere antes do primeiro child (`InsertBefore`). Se tem pai `Group`, extrai; se grupo sem primeiro child, `Group::AddOnTop`; senão `InsertBefore` no primeiro child do grupo.

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_48bc336d4e9c2d1cdd022f6fcd854d8f0db79578f122fce6a86eae214b034964` (parent `ev_9f4a68aa66d2a745917f8b7baf7b15fae6eb7ceb526ba65978b69158dbbcecfd`).
- Assinatura observada: `protected: virtual void SendToBackAction::DoRestructureActionSelf(ArtDoc::ContentObject&)`.
- Xrefs de entrada (summary): 3 incoming refs, 0 callers diretos; dispatch virtual via RestructureAction.
- Chamadas observadas: `ArtDoc::ContentObject::GetParent`, `ExtractFromParent`, `ContentAction::GetContent`, `Content::GetChildren`, `Content::AddOnTop`, `Group::AddOnTop`, `ContentObject::InsertBefore`; 4 callees, 0 unresolved calls.
- Xrefs de saída (summary): 33 outgoing refs, 25 referenced names.
- Strings vizinhas: nenhuma string literal direta.

## Inferência

> Inferência: "to back" significa antes do primeiro objeto do container imediato; o caso de container vazio cai para AddOnTop como fallback seguro. Base: uso de `GetChildren` e primeiro elemento da lista.

## Confiança

`alta` — nome MSVC desmangled, fluxo claro cobrindo grupo/content e container vazio, simétrico ao BringToFront com direção invertida.