---
modulo: VariablesViewLayer.dll
versao: 24.03.10017
funcao: 0x180039f50
nome: GetValue
confianca: alta
xrefs: ["0x1800781e4", "0x18009bddc"]
strings: []
---

# GetValue (0x180039f50)

Função exportada pelo Ghidra 12.2 a partir do binário v24.03.10017 (SHA-256 39EA6C7F5A24992348C3B193EE6DAA80F0EEC2E12B00A11619B588209EEBF061).
Assinatura observada: retorno=GvVariant, params=1.

## Evidência
- Endereço: 0x180039f50
- Nome Ghidra: GetValue
- Tipo de retorno: GvVariant
- Parâmetros: 1
- Xrefs de entrada (quem chama): 0x1800781e4, 0x18009bddc
- Chamadas (xrefs de saída): (nenhum registrado na exportação)

## Inferência
> Inferência: função nomeada `GetValue` no módulo VariablesViewLayer.dll; parte do subsistema de variáveis (classes Gvv*). Confiança alta com base em símbolo MSVC recuperado + xrefs/strings do binário v24.03.10017.

## Confiança
`alta` — nome recuperado pelo Ghidra (símbolo MSVC exportado) e xrefs/strings coerentes do binário v24.03.10017.
