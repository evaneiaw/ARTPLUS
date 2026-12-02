---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x180111410
nome: FUN_180111410 (createDynamicObject — dispatch legado)
confianca: alta
xrefs: [0x1801122FE, 0x18011235D]
strings: ["AIDynamicMarks-CutMark", "createDynamicObject", "createDynamicObject params: ", "AIDynamicMarks-CustomMark", "AIDynamicMarks-GridMark", "AIDynamicMarks-GradationStrip", "AIDynamicMarks-CornerMark"]
---

# GHIDRA-DocumentMarks-0x180111410 — fábrica legada que cria `CutMark`

## Observado

Função grande (descompilado de ~52 KB) que se identifica pelas strings de log
`"createDynamicObject"` e `"createDynamicObject params: "`. Percorre os tipos de objeto
dinâmico comparando o nome recebido com literais via `memcmp`:

- `"AIDynamicMarks-CustomMark"` (len 0x19)
- `"AIDynamicMarks-GridMark"` (len 0x17)
- `"AIDynamicMarks-GradationStrip"` (len 0x1D)
- `"AIDynamicMarks-CornerMark"` (len 0x19)
- **`"AIDynamicMarks-CutMark"` — `memcmp` no endereço `0x1801122FE`, comprimento `0x16`**

No ramo do Cut Mark, o descompilado mostra a construção:
`DocumentMarks::CutMark::CutMark((CutMark *)local_1E0, true)` — chamada em `0x18011235D`
(xref de entrada do ctor `0x180052340`), seguida do log `"createDynamicObject params: "` e do
preenchimento dos parâmetros.

A string `"AIDynamicMarks-CutMark"` está em `0x180308DD0`; há um PTR para ela em
`0x180308DC0` (`PTR_s_AIDynamicMarks-CutMark`), sem referência de código direta — o acesso é
por tabela/`memcmp` inline.

## Interpretação

Este é o **ponto de criação do Cut Mark legado** (marcas dinâmicas herdadas do formato
Illustrator/Esko). O fluxo moderno (PDF+) usa `FUN_180172550` → ctor `PDFPlusCutMark`.
Ambos coexistem no módulo; o nome "AIDynamicMarks-*" confirma a compatibilidade com o
formato AI Dynamic Marks.

## Confiança

Alta para o dispatch e para a construção (`memcmp` + chamada de ctor com xref exato).
Média para afirmar qual UI/entrada chama esta fábrica — não há xref de código direto,
apenas ponteiros em tabela (`0x1804976AC`), típico de registro de fábrica.
