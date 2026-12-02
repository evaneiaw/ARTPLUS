---
modulo: DocumentMarks.dll
versao: 25.0
funcao: n/a
nome: strings de UI e de persistência da marca de corte
confianca: alta
xrefs: [0x18013E3B0, 0x18017C5D0, 0x180052A50, 0x180052CA0, 0x180111410, 0x18013ED6E]
strings: ["AIDynamicMarks-CutMark", "DynamicObject_PDFPlusCutMark", "Cut Mark has invalid Orientation value", "Cut Mark has invalid Repetition value", " Cut Mark update at \n", "DM-CutMarkParams", "DM-CutMarkParams-Offset", "DM-CutMarkParams-SymbolDefinition", "DM-CutMarkParams-Version", "DocumentMarks_CutMark_ReferenceID", "PDFPlusCutMark_Offset", "PDFPlusCutMark_OriginalReferenceName"]
---

# GHIDRA-DocumentMarks-strings — literais e quem os usa

## Observado

Endereços obtidos por busca de bytes no PE e confirmados como dados definidos pela Ghidra;
o "quem usa" vem de `marks_focus.txt` (xrefs de instrução).

| Endereço | Literal | Usado por |
|---|---|---|
| `0x180308DD0` | `AIDynamicMarks-CutMark` | `memcmp` em `FUN_180111410` `0x1801122FE` (len 0x16) |
| `0x180308DF0` | ` Cut Mark update at \n` | `CutMark::regenerateMarkImp` `0x180052CA0` em `0x180052FE0` (log de debug) |
| `0x180312B40` | `DynamicObject_PDFPlusCutMark` | retorno de `getMarkType` `0x18013E3B0` (len 0x1C) |
| `0x180323180` | `PDFPlusCutMark_OriginalReferenceName` | dados (tabela), sem código direto |
| `0x180323368` | `PDFPlusCutMark_Offset` | `PDFPlusCutMark::getPositionRefBBox` `0x18013E3C0` em `0x18013ED6E` |
| `0x180326A08` | `DocumentMarks_CutMark_ReferenceID` | dados (tabela) |
| `0x180327538` | `Cut Mark has invalid Orientation value` | parser `FUN_18017C5D0` `0x18017CEAB` |
| `0x180327560` | `Cut Mark has invalid Repetition value` | parser `FUN_18017C5D0` `0x18017CE1D`…`0x18017CE8E` |
| `0x18033D088` | `DM-CutMarkParams` | `CutMark::parsePdfPropertiesDict` `0x180052A50` (`0x180052A7B`, `0x180052AA3`) |
| `0x18033D550` | `DM-CutMarkParams-Offset` | mesmo parser (`0x180052BEF`, `0x180052C0A`) |
| `0x18033D568` | `DM-CutMarkParams-SymbolDefinition` | mesmo parser |
| `0x18033D590` | `DM-CutMarkParams-Version` | mesmo parser (`GetIntegerValue`) |

## Nomes de caixa de página (contexto de referência)

Sequência contígua em `.rdata`, usada por `FUN_1800453F0` e pela tabela de relatório
`FUN_1801D12D0` (`page.boxes.*`):

| Endereço | Literal |
|---|---|
| `0x180307620` | `Media Box` |
| `0x180307630` | `Crop Box` |
| `0x180307640` | `Bleed Box` |
| `0x180307650` | `Trim Box` |
| (seguinte) | `Art Box` |

Em `FUN_1800453F0` a inserção é feita nessa ordem, com limiares crescentes
(`1 <`, `2 <`, `3 <`, `4 <`), o que sustenta a ordem do enum — ver
`Document__GetPageBox.md`.

## O que NÃO existe

- `Trim Marks`, `TrimMark`, `Trim Mark` — nenhuma ocorrência no binário (12.302 strings).
- Mensagens de UI descrevendo o campo Offset; o offset é editado por ação
  (`SetCutMarkOffset`) e persistido por chave (`DM-CutMarkParams-Offset`,
  `PDFPlusCutMark_Offset`).

## Confiança

Alta para endereços e xrefs. Média para a interpretação de `PDFPlusCutMark_Offset` como
nome-base de variável de fórmula — a função que o usa é `getPositionRefBBox`, mas o formato
exato da string substituta não foi lido.
