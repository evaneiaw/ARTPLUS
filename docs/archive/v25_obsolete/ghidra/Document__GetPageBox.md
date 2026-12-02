---
modulo: Document.dll
versao: 25.0
funcao: 0x1800FAE70
nome: ArtDoc::Page::GetPageBox
confianca: media
xrefs: [0x18013CBF6, 0x1800FAEE0, 0x1800FB670]
strings: ["Media Box", "Crop Box", "Bleed Box", "Trim Box", "Art Box"]
---

# GHIDRA-Document-0x1800FAE70 — o que é `PageBox = 3`?

## Objetivo

O ctor de `PDFPlusCutMark` (`0x18013A8B0`) grava `PageBox = 3` como referência default.
Este arquivo tenta resolver se `3` é **TrimBox**.

## Observado em `Document.dll`

`ArtDoc::Page::GetPageBox(Page *this, PageBox kind)` — descompilado em
`rag/ghidra/exports/Document.dll/decompiled_addr/1800fae70__GetPageBox.c`:

```c
lVar2 = (longlong)(int)param_1;      // kind usado como índice
Cache(this);
PVar1 = this[lVar2 * 0x58 + 0x78];   // existência da caixa
while (PVar1 == 0) {
    param_1 = *(PageBox *)(&DAT_1802EF6D8 + lVar2 * 4);  // tabela de fallback
    lVar2 = (longlong)(int)param_1;
    PVar1 = this[lVar2 * 0x58 + 0x78];
}
return this + param_1 * 0x58 + 0x28;
```

Conclusões observadas:
- `PageBox` é **índice direto** de um array de 5 caixas, stride `0x58`, base `this+0x28`;
- existe uma **tabela de fallback** `DAT_1802EF6D8` (page box ausente → outra caixa);
- **não há nomes de enum** nesta função nem símbolos `??_R`/enum no programa.

`HasPageBox` `0x1800FAEE0` confirma o mesmo índice (`kind * 0x58 + 0x78 != 0`).

## Observado em `DocumentMarks.dll` (ordem canônica)

`FUN_1800453F0` (descompilado em
`rag/ghidra/exports/DocumentMarks.dll/decompiled_addr/1800453f0__FUN_1800453f0.c`) insere as
cinco caixas **nesta ordem**, com limiares crescentes no nó da árvore:

| Ordem | Nome inserido | Comparação observada |
|---|---|---|
| 1ª | `"Media Box"` | `1 < *(int*)(node+4)` |
| 2ª | `"Crop Box"` | `2 < ...` |
| 3ª | `"Bleed Box"` | `3 < ...` |
| 4ª | `"Trim Box"` | `4 < ...` |
| 5ª | `"Art Box"` | (fim) |

A tabela de relatório `FUN_1801D12D0` repete a mesma ordem com as chaves
`page.boxes.media|crop|bleed|trim|art` e os rótulos correspondentes
(`"Media Box"`, `"Crop Box"`, `"Bleed Box"`, `"Trim Box"`, `"Art Box"`).

## Resposta

- **Observado:** o campo de referência do Cut/Trim mark é um `ArtDoc::PageBox` cru, e o
  default gravado é **3**. A ordem canônica do produto é Media → Crop → Bleed → **Trim** →
  Art, tanto na tabela de nomes quanto nas chaves `page.boxes.*`.
- **Inferido (confiança média):** com enum 0-based nessa ordem,
  `Media=0, Crop=1, Bleed=2, Trim=3, Art=4`, portanto **`3 = TrimBox`** e o default do Cut
  Mark é referenciar a **Trim Box**.

### Por que não é alta

Não foi encontrada uma atribuição explícita `TrimBox = 3` (enum não tem RTTI/símbolo no
binário; os limiares `1<..4<` são ordem de inserção em árvore, não constants do enum). A
confirmação definitiva é barata e deve ser feita por **captura comportamental**: abrir o
inspetor de Cut Mark no ArtPro+ v250 e verificar que "Reference" vem como "Trim Box" por
default. Enquanto isso, a spec não deve tratar `3 = TrimBox` como fato.

### Caminho alternativo tentado e descartado

- `Document.dll` não tem strings `TrimBox`/`MediaBox` (só `Core.NormPDFMediaBox`), logo não
  há função de nomeação de enum nesse módulo.
- `PDFObjectActions.dll` tem `"TrimBox"` em `0x18043F920`, mas sem xref em `xrefs.csv`
  (acesso por tabela de offsets), então não foi possível extrair a atribuição sem
  descompilação adicional.

## Confiança

Média. `GetPageBox` e o default `3` são fato; o nome "TrimBox" para 3 é inferência
consistente, pendente de uma captura de UI.
