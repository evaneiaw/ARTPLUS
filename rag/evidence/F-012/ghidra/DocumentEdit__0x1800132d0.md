---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x1800132d0
nome: DocumentEdit::ChangeCollectorExtension::RecordObjectChange
confianca: alta
xrefs: [0x180011cf0, 0x180013010, 0x180013160]
strings: []
---

# O que a função faz

`ChangeCollectorExtension::RecordObjectChange` registra mudança em objetos associados a um `ArtPaint::FormPaint const&`. Obtém `ContentTracker` via `Document::GetContentTracker`, resolve o content pelo ID do FormPaint e localiza a entrada no tracker. Se encontrada (`pVVar7+0x28 == 2`), percorre estruturas internas e, para cada objeto, calcula IDs de content e objeto e atualiza/insere flags em mapa interno (`this+0x90`) fazendo OR com `ObjectWhatFlags param_2`.

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_8d47421a19c91ee1f79995992d85a26c0fcb036e85f5b624bbcd04332c889eb9` (parent `ev_9ac8a77c037699a979465354d7dcd57b5545204003404ada80b6a07cbceb8977`).
- Assinatura observada: `private: void ChangeCollectorExtension::RecordObjectChange(std::shared_ptr<ArtPaint::FormPaint const> const&, ObjectWhatFlags)`.
- Xrefs de entrada (summary): 14 incoming refs, 0 callers diretos reportados no summary (usado internamente pela extensão).
- Chamadas observadas (10 callees): `ChangeCollector::Extension::GetDocument`, `Document::GetContentTracker`, `FormPaint::GetContent`, `Content::GetID`, `ContentTracker::GetContent`, `ContentObject::GetContent/GetID`, helpers de mapa interno `FUN_18000ff10`, `FUN_1800102a0`, `FUN_18000cd10` (erro/falha).
- Xrefs de saída (summary): 37 outgoing refs, 25 referenced names.
- Strings vizinhas: nenhuma literal direta; contexto da classe em `DocumentEdit.ChangeCollectorExtension`.

## Inferência

> Inferência: `this+0x90` é um mapa contentID->(objectID->flags) de mudanças pendentes/suspensas; `ObjectWhatFlags` é bitmask acumulada por OR. Base: lookup/insert helpers e `| param_2` no campo de flags.

## Confiança

`alta` — nome desmangled e assinatura completa, integração clara com ContentTracker/FormPaint/ChangeCollectorExtension, padrão de bitmask observado.