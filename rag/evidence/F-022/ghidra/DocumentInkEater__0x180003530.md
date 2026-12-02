---
modulo: DocumentInkEater.dll
versao: 24.03.10017
endereco: 0x180003530
funcao: DocumentInkEater::GetInkEaterArea
nome: GetInkEaterArea
assinatura: "shared_ptr<YAGL::Compound const> __cdecl DocumentInkEater::GetInkEaterArea(ArtDoc::PageContent const&, shared_ptr<YAGL::Compound const> const&, DocumentInkEater::AreaOptions const&)"
confianca: alta
binario_sha256: f6cd6b7d14ab26195e8b2627e76ad091eec54752b5373755bffcdcb42f2e162f
xrefs: []
strings: []
---

# DocumentInkEater.dll :: GetInkEaterArea @ 0x180003530

**Rotulo de trabalho:** `DocumentInkEater::GetInkEaterArea` — **export nomeado** (nome vem da tabela de
exports e coincide com o simbolo mangled em `.rdata` @ 0x180012b01).
**Assinatura mangled:**
`?GetInkEaterArea@DocumentInkEater@@YA?AV?$shared_ptr@$$CBVCompound@YAGL@@@std@@AEBVPageContent@ArtDoc@@AEBV23@AEBUAreaOptions@1@@Z`
**Confianca:** alta (export + demangle + corpo legivel).

## Xrefs de entrada

- Nenhuma chamada interna no modulo (funcao exportada; consumidores estao em outros DLLs).
- Simbolo duplicado: `GetInkEaterArea` @ 0x180003530 e a string mangled @ 0x180012b01.

## Estrutura observada

O corpo (1146 bytes) faz, nesta ordem:

1. Constroi **cinco** bases de visitor C++ na pilha e instala o vtable
   `_anon_9E634229::StationCompoundGetter::vftable` em todas:
   `ConstVisitorBase`, `ConstVisitor<DocumentLayout::Grid>`,
   `ConstVisitor<DocumentLayout::StaticGrid>`,
   `ConstVisitor<DocumentMarks::DynamicMark>`,
   `ConstVisitor<DocumentStructuralDesign::Station>`.
2. Copia **32 bytes** do 3º argumento (`AreaOptions`) para dentro do collector
   (deslocamento `+0x28` a partir do vtable, ver mapa abaixo).
3. Chama `ArtDoc::PageContent::Accept(visitor)` — percorre o conteudo da pagina com o visitor.
4. Se a lista de compounds coletados estiver vazia → retorna `shared_ptr` **nulo**.
5. Caso contrario monta `vector<shared_ptr<Compound>>` = [compounds coletados..., compound base
   recebido no 2º argumento] e chama `FUN_180001b60` = `YAGL::Private::FrontMinusBack(vector)`.

## Mapa de `DocumentInkEater::AreaOptions` (32 bytes) — inferido dos acessos

| offset | tipo observado | uso |
|---|---|---|
| +0x00 | `int` (0/1/2) | leitura em 0x180002be0 desvia para `Station::GetStationMask` (0), `FUN_180003480(...,3)` (1), `FUN_180003480(...,0)` (2) |
| +0x08 | `YAGL::Join` | passado como 3º parametro de `YAGL::Spread` |
| +0x10 | `double` | distancia de spread (`== 0.0` desliga o spread) |
| +0x18 | `bool` | se setado, aplica `FUN_180003260` (variante da mascara) antes do spread |

`confianca: media` — offsets/types sao inferencia a partir dos acessos, nomes de campo nao existem no binario.

## Pseudocodigo (trecho real, Ghidra 12.2)

```c
ArtDoc::ConstVisitorBase::ConstVisitorBase((ConstVisitorBase *)&local_a8);
ArtDoc::ConstVisitor<DocumentLayout::Grid>::ConstVisitor(...)((ConstVisitor<...> *)&local_a0);
... /* idem StaticGrid, DynamicMark, StructuralDesign::Station */
local_a8 = _anon_9E634229::StationCompoundGetter::vftable;
local_a0 = _anon_9E634229::StationCompoundGetter::vftable;
... /* 5 vftables iguais */
local_80 = uVar6; uStack_78 = uVar7; local_70 = uVar8; uStack_68 = uVar9;  /* AreaOptions 32 B */
ArtDoc::PageContent::Accept((PageContent *)param_2, (ConstVisitorBase *)&local_a8);
if (pvVar15 == local_b8) {                 /* nenhum compound coletado */
    *(undefined8 *)param_1 = 0; *(undefined8 *)(param_1 + 8) = 0;   /* retorno nulo */
} else {
    ... push dos compounds coletados ...
    ... push do shared_ptr base (param_3) ...
    FUN_180001b60((vector<shared_ptr<Compound>> *)param_1, local_d8, puStack_d0); /* FrontMinusBack */
}
```

## Interpretacao (marcada)

- **Alta:** a funcao nao calcula geometria propria; ela delega a coleta ao visitor
  `StationCompoundGetter` e a combinacao a `YAGL::Private::FrontMinusBack`.
- **Alta:** sem compounds coletados o resultado e nulo (nao ha area).
- **Media (inferencia):** `FrontMinusBack` recebe o compound base como **ultimo** elemento; o
  resultado e o primeiro elemento menos os demais, o que corresponde a "area de conteudo menos
  as areas de estacao/grid". A semantica exata de `FrontMinusBack` pertence a `YAGL.dll`
  (fora deste modulo) e nao foi revalidada aqui.

## Callees

`PageContent::Accept`, `ConstVisitorBase`, `ConstVisitor<Grid|StaticGrid|DynamicMark|Station>`
(ctors/dtors), `FUN_180001b60`, `FUN_180002090` (push_back com realocacao),
`FUN_180004a80`, `FUN_180004b30` (vetores: `length_error`/`bad_alloc`), `FUN_18000cb88` (alloc),
`_invalid_parameter_noinfo_noreturn`, `free`.
