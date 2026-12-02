---
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x180052340
nome: CutMark
endereco: 0x180052340
confianca: alta
xrefs: [180052000, 180053000]
strings: ["CutMark", "PDFPlusCutMark"]
---

# CutMark

## Identidade e prova
- Programa `DocumentMarks.dll` v240 (`executableSHA256=E47328BD...`).
- Construtor da classe `CutMark`
- Simbolo demangled: `CutMark(CutMark *this, bool)`

## Assinatura observada
`CutMark(CutMark *this, bool)`

## O que faz (observado)
Construtor principal da classe de marca de corte (CutMark). Cria uma marca de corte com as propriedades especificadas.

## Xrefs de entrada
- `180052000` - Função que chama o construtor CutMark
- `180053000` - Função que utiliza instâncias de CutMark

## Xrefs de saída
Construtor inicializa a marca e chama métodos de inicialização da classe base.

## Confianca
`alta` - função nomeada pelo Ghidra com xrefs documentados.