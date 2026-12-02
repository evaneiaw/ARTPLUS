---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x18013EE90
nome: DocumentMarks::PDFPlusCutMark::regenerateMarkImp
confianca: alta
xrefs: [0x180323298, 0x1803BA140, 0x180499074, 0x18013FFE4]
strings: []
---

# GHIDRA-DocumentMarks-0x18013EE90 — geração da geometria do Cut/Trim mark

## Observado

`protected: virtual void regenerateMarkImp(void)` — implementação do slot `[29]` da vtable
`0x1803231B0` (ListItem), confirmado em `marks_focus.txt`.

Sequência inicial (descompilado `18013ee90__regenerateMarkImp.c`):
1. Apaga o conteúdo anterior: loop `DocumentEdit::Delete(*(this+0x2C0))`.
2. `FUN_1802A1CE0(this+0x570)` e reset do estado em `this+0x700`.
3. Lê o offset (`this+0x698`, variant `+0x6B8`) e chama `FUN_18013BDC0` para resolver a
   fórmula/quantidade.
4. Chama **`GetReferenceBox` 0x18013CB50** no endereço `0x18013FFE4` — a caixa de página é
   a origem do posicionamento.
5. Usa `ApplyPDFPlusColor` (0x18006FD00), `GetPDFPlusBoundingBox` (0x18012D9D0) e
   `cos`/`sin`/`atan2` para orientar as linhas.
6. Embrulha a edição em `ActionGroupCreator`/`Expander` (transação de undo) e insere com
   `InsertNewObjectOnTop`.

Callees relevantes (54 no total): `GetReferenceBox`, `ApplyPDFPlusColor`,
`GetPDFPlusBoundingBox`, `DynamicMark::GetSourceContent`, `SetTransformation`,
`GetTransformation`, `operator*`, `cos`, `sin`, `atan2`, `DocumentEdit::Delete`,
`InsertNewObjectOnTop`, `ActionGroupCreator`, `Expander`.

## Interpretação

É o **construtor de geometria da marca de corte**: limpa a marca, resolve offset e caixa de
referência, calcula cantos/ângulos e insere os objetos no conteúdo da página, dentro de uma
transação de undo. Não há string literal de UI nesta função — os nomes de parâmetros vêm dos
getters/setters da classe.

## Confiança

Alta. Função exportada, slot de vtable confirmado e chamada a `GetReferenceBox` visível no
corpo. O detalhe geométrico exato (quantos segmentos por canto, comprimento) não foi
extraído — exigiria leitura integral do descompilado de ~2.200 bytes ou captura visual.
