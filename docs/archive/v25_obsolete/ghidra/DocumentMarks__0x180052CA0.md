---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x180052CA0
nome: DocumentMarks::CutMark::regenerateMarkImp
confianca: alta
xrefs: [0x180052820, 0x1800964D0, 0x180119370, 0x180308CC0]
strings: [" Cut Mark update at \n"]
---

# GHIDRA-DocumentMarks-0x180052CA0 — geração da geometria do CutMark legado

## Observado

`protected: virtual void regenerateMarkImp(void)` — slot `[29]` da vtable `0x180308BD8`
(ListItem) do `CutMark`.

Callees (27) incluem:
- `0x180119370` `DocumentMarks::GetMarksDebugLevel`
- `0x1800964D0` `DynamicObject::getPositionRefBBox`
- `EXTERNAL CloneStrategy` (ctor/dtor) + chamada virtual `Clone` da marca
- `DocumentEdit::InsertNewObjectAfter`
- **`0x180052820` `CutMark::PlaceCutMarkSymbol`**
- operadores `<<` de `std::ostream` para log

Fluxo (trecho do descompilado em `0x180052...`):
1. obtém o bounding box de referência (`getPositionRefBBox`);
2. para cada ponto/canto, clona o objeto símbolo (`CloneStrategy`), insere depois da marca
   (`InsertNewObjectAfter`) e chama `PlaceCutMarkSymbol(this, clone, ponto, ponto+0x10)`;
3. ao final, se o nível de debug > 2, imprime **`" Cut Mark update at \n"`**
   (string `0x180308DF0`, usada em `0x180052FE0`) e mede tempo.

`PlaceCutMarkSymbol` `0x180052820` recebe `ContentObject&` + dois `dm::CPoint` e posiciona o
símbolo no canto.

## Interpretação

No caminho legado, a marca é composta por **cópias posicionadas do símbolo** (um por canto),
diferente do PDF+ que gera linhas/geometria diretamente em `0x18013EE90`.

## Confiança

Alta para o fluxo e para a string de log. O número exato de cópias/cantos depende do
`vector<CPoint>` produzido pelo gerador de posições (`dm::CutMarkPositionGenerator`, presente
como RTTI) e não foi contado nesta passagem.
