---
modulo: VariablesViewLayer.dll
versao: 24.03.10017
funcao: 0x1800065a0
nome: GetExpressionFromVariableName
confianca: alta
xrefs: ["0x1800781b8", "0x18009a360"]
strings: []
---

# GetExpressionFromVariableName (0x1800065a0)

Função exportada pelo Ghidra 12.2 a partir do binário v24.03.10017 (SHA-256 39EA6C7F5A24992348C3B193EE6DAA80F0EEC2E12B00A11619B588209EEBF061).
Assinatura observada: retorno=void, params=2.

## Evidência
- Endereço: 0x1800065a0
- Nome Ghidra: GetExpressionFromVariableName
- Tipo de retorno: void
- Parâmetros: 2
- Xrefs de entrada (quem chama): 0x1800781b8, 0x18009a360
- Chamadas (xrefs de saída): (nenhum registrado na exportação)

## Inferência
> Inferência: função nomeada `GetExpressionFromVariableName` no módulo VariablesViewLayer.dll; parte do subsistema de variáveis (classes Gvv*). Confiança alta com base em símbolo MSVC recuperado + xrefs/strings do binário v24.03.10017.

## Confiança
`alta` — nome recuperado pelo Ghidra (símbolo MSVC exportado) e xrefs/strings coerentes do binário v24.03.10017.
