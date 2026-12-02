---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x180038f00
nome: DocumentEdit::Expander::InsertClonedObject
confianca: alta
xrefs: [0x1800386b0, 0x1800388c0, 0x180039840]
strings: []
---

# O que a função faz

`Expander::InsertClonedObject` insere um `ArtDoc::ContentObject` clonado no destino de expansão. Se a pilha de grupos alvo está vazia (`this+0x10 == this+0x18`), adiciona no topo do `Content` raiz (`this+0x8`) via `ArtDoc::Content::AddOnTop`. Caso contrário, adiciona no topo do grupo atual no topo da pilha (`*(this+0x18 - 8)`) via `ArtDoc::Group::AddOnTop`.

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_0a763caa2f218d728b0a8c5d9f44962dc47dcd3171a1e2c6340ad1cabde783ae` (parent `ev_9d68cad226cc5e4168218f819a1b313bc384bb226e8c9a9daf6e9d4370735ed5`).
- Assinatura observada: `private: ArtDoc::ContentObject& Expander::InsertClonedObject(ArtDoc::ContentObject*)`.
- Xrefs de entrada (summary): 2 incoming refs, 0 callers diretos reportados pelo summary (chamada interna ao fluxo do Expander).
- Chamadas observadas (2 callees): `ArtDoc::Content::AddOnTop`, `ArtDoc::Group::AddOnTop`.
- Xrefs de saída (summary): 5 outgoing refs, 5 referenced names.
- Strings vizinhas: nenhuma literal direta.

## Inferência

> Inferência: `this+0x10..0x18` é uma pilha/stack de grupos de destino usada durante travessia/expansão; `this+0x8` é o content raiz. Base: teste de pilha vazia e acesso ao topo `*(this+0x18 - 8)`.

## Confiança

`alta` — nome desmangled, função pequena e sem ambiguidade, chamadas AddOnTop em Content/Group correspondem ao contrato de inserção de objeto clonado.