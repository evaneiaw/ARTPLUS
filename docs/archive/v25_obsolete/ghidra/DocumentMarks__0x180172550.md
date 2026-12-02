---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x180172550
nome: FUN_180172550 (leitor de marca PDF+; cria PDFPlusCutMark)
confianca: alta
xrefs: [0x1801747BA, 0x18017C5D0]
strings: ["DynamicObject_PDFPlusCutMark"]
---

# GHIDRA-DocumentMarks-0x180172550 — criação do `PDFPlusCutMark` no import PDF+

## Observado

Função de leitura de marca PDF+ (descompilado de ~105 KB). Em um dos ramos:

1. prepara um `shared_ptr<const ArtPaint::FormPaint>` (`local_1838/local_1830`);
2. chama o construtor **`DocumentMarks::PDFPlusCutMark::PDFPlusCutMark`** em
   `0x1801747BA`;
3. imediatamente chama `FUN_18017C5D0(dict, marca, ctx, versao)` — o parser de parâmetros
   de Cut Mark;
4. chama `FUN_18017C2B0(dict, marca, flag)`;
5. devolve a marca por `*param_2 = local_1C30`.

O tipo é identificado pelo valor de `getMarkType()` da classe:
`"DynamicObject_PDFPlusCutMark"` (`0x180312B40`, retornado por `0x18013E3B0`).

## Interpretação

Este é o **ponto de criação do objeto moderno** — a marca nasce de um `FormPaint` (a arte
do símbolo da marca) e é preenchida pelo parser de dicionário. É o equivalente PDF+ do
dispatch legado `FUN_180111410`.

## Confiança

Alta para a construção e para a chamada ao parser (ambas visíveis no corpo). O critério
exato de seleção do ramo (qual chave do dicionário) não foi isolado nesta passagem — a
função é grande e o teste pode vir de uma tabela de tipos; não afirmo o mecanismo.
