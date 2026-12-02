---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x18013CB50
nome: DocumentMarks::PDFPlusCutMark::GetReferenceBox
confianca: alta
xrefs: [0x18013FFE4, 0x1803917C4, 0x1803917D4, 0x1803917E8]
strings: []
---

# GHIDRA-DocumentMarks-0x18013CB50 — caixa usada como referência da marca

## Observado

`private: RectangleBase<MilliPointCoordinateSystem> GetReferenceBox(void) const`.

Fluxo (descompilado `18013cb50__GetReferenceBox.c`):
1. `ContentObject::GetContent` — sem conteúdo devolve retângulo vazio.
2. Se o variant de referência é `PageBox` (`this+0x780 == 0`):
   - `__RTDynamicCast` para `ArtDoc::PageContent`;
   - `PageContent::GetPage`;
   - **`ArtDoc::Page::GetPageBox(page, *(PageBox*)(this+0x708))`** (`0x18013CBF6`,
     import `DOCUMENT.DLL::ArtDoc::Page::GetPageBox`).
3. Se a referência é por objeto (`this+0x780 == 1`): `Content::GetObjectWithID` +
   `GetPDFPlusBoundingBox`; objeto inexistente → retângulo vazio.
4. Qualquer outro valor → `FUN_180025A80` (não retorna; estado inválido).

Chamadores: `regenerateMarkImp` 0x18013EE90 no endereço `0x18013FFE4`, e três stubs de
import (`0x1803917C4/7D4/7E8`, tabela de função virtual de outra DLL).

## Encadeamento com o default

O ctor `0x18013A8B0` grava `PageBox = 3` em `+0x708`. `GetPageBox` em `Document.dll`
(`0x1800FAE70`) indexa o array de caixas **diretamente** por esse inteiro (`kind * 0x58`) e,
se a caixa não existir, segue a tabela de fallback `DAT_1802EF6D8`. Ou seja: o valor é um
`ArtDoc::PageBox` cru, não um deslocamento.

A correspondência `3 → TrimBox` está analisada em `Document__GetPageBox.md`: **observado**
que a ordem canônica usada no módulo é Media, Crop, Bleed, Trim, Art; **inferido** (média)
que o enum segue essa ordem e, portanto, `3 = TrimBox`.

## Confiança

Alta para o fluxo e para o uso de `PageBox` da página como referência. Média para o nome
textual da caixa de valor 3.
