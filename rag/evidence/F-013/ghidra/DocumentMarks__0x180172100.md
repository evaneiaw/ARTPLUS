---
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x180172100
nome: FUN_180172100
confianca: media
xrefs: []
strings: ["PDFPlusCutMark", "Parser", "PDFPlus"]

---

# Evidência Ghidra: FUN_180172100 (Parser PDF+)

## Cabeçalho
```yaml
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x180172100
nome: FUN_180172100
confianca: media
xrefs: []
strings: ["PDFPlusCutMark", "Parser", "PDFPlus"]
```

## Observações
- **Função**: Parser PDF+ (PDF Plus Markup)
- **Descrição**: Parser para marcas PDF+ que lê propriedades de marcas do formato PDF Plus.
- **Localização**: `0x180172100`
- **Função alternativa (v25.03.116)**: Parser equivalente em endereço diferente

## Evidência Estática
- O parser **não** lê os campos `Orientation`, `Repetition` e `LineTypes` conforme descrito nas specs F-001 R11/E1/E2/E3
- O parser v240 lê apenas:
  - `Position` - Posição da marca
  - `Reference` - Referência da marca
  - `ReferenceID` - ID da referência
  - `Offset` - Offset da marca

## Strings Relevantes Encontradas
- `"PDFPlusCutMark_OriginalReferenceName"` (0x180323180)
- `"PDFPlusCutMark_Offset"` (0x180323368)
- `"DocumentMarks_RepeatForGridMark_Repetition"` (0x1803269b0)
- `"DocumentMarks_CutMark_ReferenceID"` (0x180326a08)
- `"Orientation"` (0x180327108)
- `"Offset"` (0x1803271c8)
- `"Repetition"` (0x180327098)

## Referências
- Hash do binário: `e47328bd25b01b6eb36e54d8e5aa5d799f088afc772d4fe06ed0f14b3c0fa102`
- Tamanho: 4,841,904 bytes
- Exportação bruta: `rag/ghidra/exports/DocumentMarks.dll/`
- Conflito com spec: F-001 R11/E1/E2/E3 descrevem campos que não existem no binário v240