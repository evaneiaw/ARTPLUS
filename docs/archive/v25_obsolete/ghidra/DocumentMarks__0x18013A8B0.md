---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x18013A8B0
nome: DocumentMarks::PDFPlusCutMark::PDFPlusCutMark(std::shared_ptr<ArtPaint::FormPaint const>)
confianca: alta
xrefs: [0x1801747BA]
strings: []
---

# GHIDRA-DocumentMarks-0x18013A8B0 — construtor de PDFPlusCutMark

## Observado

Assinatura (export PE + Ghidra):
`PDFPlusCutMark * PDFPlusCutMark(PDFPlusCutMark * this, shared_ptr<ArtPaint::FormPaint const> param_1)`

Chamadas internas (de `marks_focus.txt`):
- `0x18006D6F0` `DocumentMarks::DynamicMark::DynamicMark` (ctor base, com `false, 0x1CE`)
- `0x18003A6A0` alocação do vector de LineType
- `0x180073340` `DynamicMark::SetSourceContent`
- `0x180098840` `DynamicObject::setColorType(1,0)`
- `0x18010BD10` `MarkPosition::setReferenceObject(0)`

Escritas de campo no ctor (offsets relativos a `this`, conforme descompilado):

| Offset | Valor | Leitura |
|---|---|---|
| `+0x708` | `PageBox = 3` | referência de posicionamento |
| `+0x780` | `0` | seletor do variant de referência (PageBox) |
| `+0x788` | `0` | flag de referência por objeto/ID |
| `+0x790` | `1` | `Orientation` (getter 0x18013CB40 lê exatamente este campo) |
| `+0x794` | `2` | `Repetition` (getter 0x18013CCE0 lê exatamente este campo) |
| `+0x798..` | vector com **1** elemento `LineType = 0` | `GetLineTypes` 0x18013CB30 retorna `this+0x798` |
| `+0x698` | coordenada 0; seletor `+0x6B8 = 0` | `Offset` como `CoordinateBase`, não fórmula |

Vtables instaladas no ctor: `0x1803231B0` (ListItem) e `0x180323330` (Visitable) — ver
`DocumentMarks__vtables_rtti.md`.

Chamador direto: `FUN_180172550` no endereço `0x1801747BA` (importador PDF+).

## Inferência

- `Orientation = 1` corresponde a `Vertical` no parser (`0x18017C5D0` mapeia
  `"Vertical"→1`, `"Horizontal"→0`). Portanto **o default de fábrica é Vertical**; a
  semântica de UI ("Vertical" = linhas verticais nas laterais) ainda não foi confirmada
  por captura.
- `Repetition = 2` é o terceiro estado do enum (o parser trata 0, 1 e um estado estendido).
  O nome desse estado não aparece em string literal.
- `PageBox = 3` é o default; a correspondência `3 → TrimBox` está tratada em
  `Document__GetPageBox.md` (confiança média).

## Confiança

Alta para construtor, offsets e valores default (descompilado direto, getters cruzam os
offsets). Média apenas para o significado textual de `Orientation=1` e `Repetition=2`.
