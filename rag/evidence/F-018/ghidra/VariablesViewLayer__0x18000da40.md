---
modulo: VariablesViewLayer.dll
versao: 24.03.10017
funcao: 0x18000da40
nome: SetVariableName
confianca: alta
xrefs: ["0x18007824c", "0x18009a7e0"]
strings: []
---

# SetVariableName (0x18000da40)

Função exportada pelo Ghidra 12.2 a partir do binário v24.03.10017 (SHA-256 39EA6C7F5A24992348C3B193EE6DAA80F0EEC2E12B00A11619B588209EEBF061).
Assinatura observada: retorno=void, params=2.

## Evidência
- Endereço: 0x18000da40
- Nome Ghidra: SetVariableName
- Tipo de retorno: void
- Parâmetros: 2
- Xrefs de entrada (quem chama): 0x18007824c, 0x18009a7e0
- Chamadas (xrefs de saída): (nenhum registrado na exportação)

## Inferência
> Inferência: função nomeada `SetVariableName` no módulo VariablesViewLayer.dll; parte do subsistema de variáveis (classes Gvv*). Confiança alta com base em símbolo MSVC recuperado + xrefs/strings do binário v24.03.10017.

## Confiança
`alta` — nome recuperado pelo Ghidra (símbolo MSVC exportado) e xrefs/strings coerentes do binário v24.03.10017.
