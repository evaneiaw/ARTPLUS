---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x18013D160
nome: DocumentMarks::PDFPlusCutMark::SetOffset
confianca: alta
xrefs: [0x18017CC1C, 0x18017CCD0, 0x18017CD53, 0x1800ADB66, 0x1800ADB6D]
strings: []
---

# GHIDRA-DocumentMarks-0x18013D160 — escrita do Offset (quantidade ou fórmula)

## Observado

`void SetOffset(variant<YAGL::CoordinateBase<MilliPointCoordinateSystem,1>, std::string> const&)`.

O variant tem seletor em `param_1[0x20]`:
- `0xFF` → valor vazio: destrói o variant atual e grava `this[0x6B8] = 0xFF`;
- `0` → `CoordinateBase` (quantidade em milli-points): grava 8 bytes em `this+0x698` e
  `this[0x6B8] = 0`;
- `1` → `std::string` (fórmula): copia a string via `FUN_180019430` para `this+0x698`,
  `this[0x6B8] = 1`.

Ou seja, **o offset pode ser um valor numérico ou uma fórmula textual**, guardados no
mesmo campo com tag `+0x6B8`. Getter correspondente: `GetOffset` `0x18001C690` (devolve
`variant` por referência).

Chamadores diretos:
- parser PDF+ `FUN_18017C5D0` nos endereços `0x18017CC1C`, `0x18017CCD0`, `0x18017CD53`;
- `SetCutMarkOffset` (versão com undo) `0x1800ADB10` em `0x1800ADB66/0x1800ADB6D`;
- mais 2 stubs de import.

## Interpretação

A UI/inspector escreve o offset por setter transacional (`0x1800ADB10`), que por sua vez
chama este método. Ler `PDFPlusCutMark_Offset`/`DM-CutMarkParams-Offset` no import passa
pelo parser. Não há string literal nesta função.

## Confiança

Alta: o descompilado mostra explicitamente os três ramos do variant e as tags. O significado
físico de `CoordinateBase` é `MilliPointCoordinateSystem` pelo próprio tipo MSVC exportado.
