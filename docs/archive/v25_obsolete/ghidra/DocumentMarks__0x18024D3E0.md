---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x18024D3E0
nome: DocumentMarks::TaskMarkSets::ApplyMarksFromSet
confianca: alta
xrefs: [0x18024E9B0, 0x1803B8C54, 0x1804A0A78]
strings: []
---

# GHIDRA-DocumentMarks-0x18024D3E0 — aplicação do mark set na página

## Observado

`bool TaskMarkSets::ApplyMarksFromSet(const vector<unique_ptr<ArtDoc::Document>>& docs, ArtDoc::Page& page, bool flag)`.

Laço principal (descompilado `18024d3e0__ApplyMarksFromSet.c`):
```
for each doc in docs:
    pagina = ArtDoc::Document::GetPagesBegin(doc)   // primeira página do doc de mark set
    CopyMarksToPageWithLog(this, pagina, page, flag)
return docs não vazio
```
Ou seja: cada documento do mark set é uma "folha de marcas"; sua **primeira página** é
copiada para a página alvo.

Relações:
- chamado por `TaskMarkSets::ApplyRelevantMarkSets` `0x18024D460` e por
  `ApplyExtraMarkSet` `0x18024D3C0` (mesma classe);
- chama `CopyMarksToPageWithLog` `0x18024E9B0` (12 chamadores, incluindo
  `PrepareMarksCachePage` `0x180251790`).

`CopyMarksToPageWithLog` recebe `(Page& origem, Page& destino, bool reuso)` e usa
`GetPageIndex`, `GetDocument`, `GetFilePath`/`stem_v3` para logging e cache.

## Interpretação

O "nascimento" das marcas na página do documento do usuário é uma **cópia de conteúdo**
(mark set → página), não uma chamada direta a `PDFPlusCutMark` neste ponto. A instanciação do
objeto já ocorreu ao carregar o mark set (`FUN_180172550`) ou ao aplicar o template
(`PrepareMarksCachePage`). `ApplyRelevantMarkSets` `0x18024D460` complementa com separações
(`GetSeparations`, `MergeSeparationInfo`, `DetectNormalizedInkTypes`) e `MakeFormsFromMarks`.

## Confiança

Alta para o fluxo de cópia e para a assinatura (export + descompilado). Média para a
afirmação de que a primeira página é sempre a folha de marcas — é o que o código faz, mas a
semântica de "mark set de uma página" é convenção do produto.
