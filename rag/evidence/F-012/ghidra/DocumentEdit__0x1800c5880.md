---
modulo: DocumentEdit.dll
binario: C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentEdit.dll
sha256: BDA1C88A79C903561018E4351CCFD7FB0DDA47AE7FF821BDBFED2A02AB346C54
versao_ref: 24.03.10017
versao: 24.03.10017
funcao: 0x1800c5880
nome: DocumentEdit::StrokePropertiesAction::DoStrokableActionSelf
confianca: alta
xrefs: [0x1800c4d30, 0x1800c5530, 0x1800c2940]
strings: []
---

# O que a função faz

`StrokePropertiesAction::DoStrokableActionSelf` aplica propriedades de stroke a um `ArtDoc::Strokable`. Modo normal (`this+0x120==0`): usa fator de escala médio (`GetMeanScaleFactor`) para ajustar width/dash phase por escala; aplica width (`SetStrokeWidth`), e se objeto não ficou stroked aplica `ApplyStrokePaint` e retorna flags 3; aplica opcionalmente join/cap/miter/dash array/dash phase conforme flags em `this+0xb8,0xc4,0xcc,0xd8,0xf8,0x110`. Modo escala (`this+0x120!=0`): se já stroked, escala width e dash por `this+0x118`.

## Evidência

- Decompilado: REA `procedure_pseudo_code` evidence `ev_63ba84c2cf55908905264a6284de0a19ef68dff35b4a4559bca744ce378e2ab4` (parent `ev_be4e8decbf3e8e35386f23e5c09d3e6b234208fe5cc6184b7fd0fdbc5ecf2784`).
- Assinatura observada: `protected: virtual ArtDoc::ContentChanges::WhatFlags StrokePropertiesAction::DoStrokableActionSelf(ArtDoc::Strokable&)`.
- Xrefs de entrada (summary): 3 incoming refs, 0 callers diretos (hook virtual).
- Chamadas observadas (14 callees): `GetMeanScaleFactor`, `ArtDoc::Strokable::{IsStroked,SetStrokeWidth,SetStrokeJoin,SetStrokeCap,SetStrokeMiter,GetStrokeDash,SetStrokeDash,GetStrokeWidth}`, `ApplyStrokePaint`, helpers internos de dash (`FUN_1800c5540`, `FUN_180008320`), free/_invalid_parameter_noinfo_noreturn.
- Xrefs de saída (summary): 124 outgoing refs, 58 referenced names.
- Strings vizinhas: nenhuma literal direta.

## Inferência

> Inferência: `this+0x120` indica modo "scale stroke" (transformação proporcional) versus edição explícita de propriedades; flags em offsets `0xb8/0xc4/0xcc/0xd8/0xf8/0x110` controlam quais propriedades foram alteradas. Base: ramificação principal e checagens de flags por propriedade.

## Confiança

`alta` — nome desmangled, assinatura com retorno `WhatFlags`, manipulação explícita de width/join/cap/miter/dash via API ArtDoc Strokable, e chamada a `ApplyStrokePaint` quando passa a ser stroked.