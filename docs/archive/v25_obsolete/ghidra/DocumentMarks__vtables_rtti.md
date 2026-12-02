---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x1803231B0; 0x180323330; 0x180308BD8; 0x180308D58
nome: vtables de PDFPlusCutMark e CutMark + RTTI (COL)
confianca: alta
xrefs: [0x18035F0F8, 0x18035F1C0, 0x1803463C8, 0x180346490]
strings: [".?AVPDFPlusCutMark@DocumentMarks@@", ".?AVCutMark@DocumentMarks@@"]
---

# GHIDRA-DocumentMarks-vtables — vtables, COL e limites de RTTI

## Observado (vtables)

| Classe | Vtable | Endereço | COL | TypeDescriptor (RVA) |
|---|---|---|---|---|
| PDFPlusCutMark (ListItem) | `??_7PDFPlusCutMark@DocumentMarks@@6B?$ListItem@...` | `0x1803231B0` | `0x18035F0F8` | `0x42C6C8` |
| PDFPlusCutMark (Visitable) | `??_7PDFPlusCutMark@DocumentMarks@@6BVisitable@ArtDoc@@@` | `0x180323330` | `0x18035F1C0` | `0x42C6C8` |
| CutMark (ListItem) | `??_7CutMark@DocumentMarks@@6B?$ListItem@...` | `0x180308BD8` | `0x1803463C8` | `0x44EDA0` |
| CutMark (Visitable) | `??_7CutMark@DocumentMarks@@6BVisitable@ArtDoc@@@` | `0x180308D58` | `0x180346490` | `0x44EDA0` |
| Visitor<CutMark> | `??_7?$Visitor@VCutMark@...` | `0x180308D88` | `0x1803464B8` | — |
| ConstVisitor<CutMark> | `??_7?$ConstVisitor@VCutMark@...` | `0x180308DA8` | `0x180346530` | — |
| Visitor<PDFPlusCutMark> | `0x18030FA68` | `0x18034E428` | — |
| ConstVisitor<PDFPlusCutMark> | `0x18030FA88` | `0x18034E4A0` | — |

Assinatura do COL lida: `signature=1`, `offset=0` (ListItem) ou `32` (Visitable),
`cdOffset=0`.

## Slots relevantes (PDFPlusCutMark, ListItem 0x1803231B0)

| Slot | Endereço | Função |
|---|---|---|
| [1] | 0x18013B430 | `Clone` |
| [6] | 0x180127BF0 | `GetBoundingBoxSelf` (export diz PDFPlusCutMark; vtable mostra alias — ver abaixo) |
| [12] | 0x18013E3B0 | `getMarkType` → `"DynamicObject_PDFPlusCutMark"` |
| [16] | 0x18013E970 | `postProcessClonedMark` |
| [19] | 0x180076080 | `DynamicMark::parsePdfPropertiesDict` (base) |
| [22] | 0x18013D750 | `UpdateMarkErrors` |
| [24] | 0x18013E2A0 | `getFormulas` |
| [25] | 0x18013E5C0 | `getRefBoxes` |
| [26] | 0x18013E640 | `getRefObjects` |
| [29] | **0x18013EE90** | `regenerateMarkImp` |
| [30] | 0x18013E840 | `hasPositionRef` |
| [31] | 0x18013E570 | `getPositionRefObject` |
| [32] | 0x18013E3C0 | `getPositionRefBBox` |
| [33] | 0x18012CE60 | `setColorTypeImp` |
| [34] | 0x18013D2C0 | `SetTargetSeparationsImp` |
| [43] | 0x18013CCF0 | `GetStayAwayAreas` |
| [45] | 0x180074B20 | `createDefaultDMParameters` |
| [46] | 0x18013CDF0 | `PostProcessFormulasImp` |

CutMark (ListItem 0x180308BD8): `[1] Clone` `0x180052790`, `[12] getMarkType` `0x180052A40`,
`[19] parsePdfPropertiesDict` `0x180052A50`, **`[29] regenerateMarkImp` `0x180052CA0`**,
`[25]/[26] getRefBoxes/getRefObjects` `0x18001C700`/`0x18001C720`.

## Limitações observadas

1. **Ghidra não criou símbolos `??_R*`** neste programa (`TypeDescriptorModel` registrou
   "Unprocessed TypeDescriptor"). RTTI só é visível pelas strings `.?AVCutMark@DocumentMarks@@`
   / `.?AVPDFPlusCutMark@DocumentMarks@@` em `.data` e pelos COL acima.
2. **ICF (identical code folding)**: um endereço tem vários nomes de export. Exemplo:
   `0x18001C700` é `CutMark::getRefBoxes` nos exports, mas a vtable resolve como
   `BarcodeMark::getRefBoxes`; `0x180127BF0` aparece como `PDFPlusBarcodeMark::GetBoundingBoxSelf`
   na vtable e como `PDFPlusCutMark::GetBoundingBoxSelf` nos exports. **Vale o nome do export
   PE**, não o rótulo que a vtable resolveu.

## Confiança

Alta para endereços de vtable/COL e para os slots (lidos da memória do programa importado).
Média para qualquer nome de função obtido só pela vtable, devido ao ICF.
