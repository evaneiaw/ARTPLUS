---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x1800c2940
nome: DocumentEdit::StrokableAction::DoActionSelf
confianca: alta
xrefs: [0x1800c24f0, 0x1800c5880, 0x180085bd0]
strings: []
---

# O que a função faz

`StrokableAction::DoActionSelf` processa objetos stroke: se há objetos rejeitados em `this+0x78..0x80` e nenhum strokable aceito em `this+0x60..0x68`, lança `StrokableError` (code 1). Para rejeitados, constrói erro e reporta via `Document::GetErrorReporter()->Report`. Depois itera objetos aceitos (`this+0x60..0x68`, stride 0x70), chama hook virtual `vtable+0x30` (`DoStrokableActionSelf`) para obter `ContentChanges::WhatFlags` e invalida o objeto com essas flags.

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_877c4f6c531e040a0d16097be426fa478d7efebfcdc4d3287218e9e4a3e8d8f4` (parent `ev_d7441a72b5ef8777ad1df5efe20639b23c332660e57ec33f2c9363fef190b6b6`).
- Assinatura observada: `protected: virtual void StrokableAction::DoActionSelf(void)`.
- Xrefs de entrada (summary): 12 incoming refs, 2 callers.
- Chamadas observadas (8 callees): `StrokableError::StrokableError`, `_CxxThrowException`, `ArtSys::Core::Error::{ctor,dtor}`, `ArtDoc::ContentObject::GetContent`, `Content::GetDocument`, `Document::GetErrorReporter`, reporter virtual call, hook virtual `vtable+0x30`, `ContentAction::InvalidateObject`; 2 unresolved calls.
- Xrefs de saída (summary): 36 outgoing refs, 22 referenced names.
- Strings vizinhas: nenhuma literal direta; tipo `DocumentEdit::StrokableError` presente em RTTI/exports.

## Inferência

> Inferência: `this+0x78..0x80` são objetos não-strokable/rejeitados; `this+0x60..0x68` são strokables aceitos com registros de 0x70 bytes contendo objeto e estado de stroke. Base: throw/report de `StrokableError` e invalidação por flags retornadas pelo hook.

## Confiança

`alta` — nome desmangled, tratamento de erro tipado (`StrokableError`), hook virtual claro consumido por `StrokePropertiesAction::DoStrokableActionSelf`, e contagens de callers/callees consistentes.