---
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x18001ccc0
nome: regenerateMarkImp
endereco: 0x18001ccc0
confianca: alta
xrefs: [1803f2f4d]
strings: ["regenerateMarkImp", "CutMark"]
---

# regenerateMarkImp

## Identidade e prova
- Programa `DocumentMarks.dll` v240 (`executableSHA256=E47328BD...`).
- Função nomeada pelo Ghidra: `regenerateMarkImp`

## Assinatura observada
`void regenerateMarkImp(void *this)`

## O que faz (observado)
Implementação de regeneração de marca (mark regeneration). Chamado para reconstruir o estado visual de uma marca após alterações de propriedades.

## Xrefs de entrada
- `1803f2f4d` - `regenerateMarkImp@CutMark@DocumentMarks@@MEAAXXZ` (exportação de função de CutMark)

## Xrefs de saída
- `1803f3e7b` - `setColorTypeImp@PDFPlusCutMark@DocumentMarks@@MEAAXXZ`

## Confianca
`alta` - função nomeada pelo Ghidra com xrefs documentados.