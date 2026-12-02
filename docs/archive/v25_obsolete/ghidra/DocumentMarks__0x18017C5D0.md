---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x18017C5D0
nome: FUN_18017C5D0 (parser de parâmetros PDF+ do Cut Mark)
confianca: alta
xrefs: [0x180172550, 0x18017CC1C, 0x18017CCD0, 0x18017CD53]
strings: ["Cut Mark has invalid Orientation value", "Cut Mark has invalid Repetition value", "Position", "Reference", "AllStructuralDesignStations", "Orientation", "Repetition", "LineTypes", "Horizontal", "Vertical"]
---

# GHIDRA-DocumentMarks-0x18017C5D0 — leitura do dicionário PDF+ da marca de corte

## Observado

Assinatura reconstruída: `void FUN_18017C5D0(GADict *dict, PDFPlusCutMark *mark, undefined8 ctx, double versao)`.
Nome não recuperado (função interna, sem export); chamada por `FUN_180172550` (importador PDF+)
logo após construir a marca.

Chaves literais lidas do `GADict`:
- sub-dicionário `"Position"` → `GADict::GetDict`, repassado a `FUN_1801861F0`;
- `"Reference"` → `GADict::GetName`; se `"AllStructuralDesignStations"`, exige que o dicionário
  tenha `Orientation`, `Repetition` e `LineTypes`, senão lança exceção C++
  (`_CxxThrowException`) — sem mensagem textual nesse caso;
- `"Orientation"` → nome comparado com `"Horizontal"` (grava 0) e `"Vertical"` (grava 1);
  qualquer outro valor lança **"Cut Mark has invalid Orientation value"**;
- `"Repetition"` → três estados validados (0, 1 e um estado estendido); valores fora do
  contrato lançam **"Cut Mark has invalid Repetition value"**.

Setters chamados:
- `PDFPlusCutMark::SetReferenceObject` (com variante `AllStructuralDesignStations`),
- `SetOrientation`, `SetRepetition`, `SetOffset` (0x18013D160, em três pontos do corpo).

Strings e endereços:
- `"Cut Mark has invalid Orientation value"` @ `0x180327538`, usada em `0x18017CEAB/0x18017CEB2`;
- `"Cut Mark has invalid Repetition value"` @ `0x180327560`, usada em `0x18017CE1D/…/0x18017CE8E`.

## Interpretação

É o **parser de importação/validação** dos parâmetros da marca de corte no formato PDF+
(JSON/dicionário Esko), não o caminho de criação da geometria. A validação é por exceção, e
as duas mensagens são as únicas strings de erro específicas de Cut Mark no módulo.

## Confiança

Alta: strings e chamadas visíveis no descompilado (12 KB). O nome da função permanece
`sintético`; nenhuma evidência sugere nome oficial.
