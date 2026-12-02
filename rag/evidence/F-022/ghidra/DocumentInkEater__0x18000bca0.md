---
modulo: DocumentInkEater.dll
versao: 24.03.10017
endereco: 0x18000bca0
funcao: DocumentInkEater::GetInkEaterPaint
nome: GetInkEaterPaint
assinatura: "shared_ptr<ArtPaint::AxialShadingPaint const> __cdecl DocumentInkEater::GetInkEaterPaint(ArtDoc::Content const&, std::function<bool(shared_ptr<ArtDoc::LayerProperties> const&)> const&, bool, std::function<bool(ArtDoc::ContentObject const&)> const&, std::vector<ArtDoc::Path*> const&, DocumentInkEater::PaintOptions const&)"
confianca: alta
binario_sha256: f6cd6b7d14ab26195e8b2627e76ad091eec54752b5373755bffcdcb42f2e162f
xrefs: []
strings: []
---

# DocumentInkEater.dll :: GetInkEaterPaint @ 0x18000bca0

**Rotulo de trabalho:** `DocumentInkEater::GetInkEaterPaint` — **export nomeado** (mangled @ 0x180012b84).
**Confianca:** alta (export + demangle + corpo legivel, 999 bytes).

## Assinatura (demangled)

```
shared_ptr<AxialShadingPaint const> GetInkEaterPaint(
    Content const& content,
    std::function<bool(shared_ptr<LayerProperties const>&)> const& layerFilter,
    bool /* flag booleana, passada como char */,
    std::function<bool(ContentObject const&)> const& objectFilter,
    std::vector<Path*> const& paths,
    PaintOptions const& options)
```

## Fluxo observado

1. **Guarda de entrada:** se a lista de `Path*` estiver vazia **ou** `PaintOptions` indicar
   menos de 2 elementos (`*(qword*)(opts+0x10) < 2`) → retorna `shared_ptr` **nulo**.
2. `FUN_18000a6f0(...)` coleta, por camada/objeto (respeitando os dois `std::function` de filtro
   e o `vector<Path*>`), duas listas paralelas de tamanho de passo `0x38`.
3. Se as duas listas tiverem o **mesmo tamanho** e todos os pares forem "iguais"
   (`FUN_180006da0` retorna true) → retorna nulo (nada a pintar).
4. Caso contrario `FUN_180009d10(...)` = `BuildInkEaterShading(...)` produz o
   **gradiente** (AxialShadingPaint) a partir das duas listas + `PaintOptions`.
5. `FUN_18000aca0` valida/normaliza o gradiente; se nulo → retorna nulo.
6. `FUN_18000ba90(...)` obtem o retangulo; `YAGL::RotatedRectangle(rect, 0.0)`;
   se `opts.orientation == 1` gira 90° (cos/sin de 1.5707963267948966), transforma e
   desfaz com -1.5707963267948966 — **pintura no eixo vertical**.
7. `DocumentEdit::ApplyPaintToRotatedBoundingBox(rotatedRect, paint)` — encaixa a shading no
   bounding box rotacionado e devolve o `shared_ptr<Paint>` final.

## Mapa de `DocumentInkEater::PaintOptions` (acessos observados)

| offset | tipo observado | uso |
|---|---|---|
| +0x28 | `int` (0/1/2) | nº de passadas de suavizacao: 0→1, 1→2, 2→5 (ver 0x180009d10) |
| +0x2c | `int` (0/1/2) | fator do passo: 0→`valor*0.05`, 1→`*0.15`, 2→`*0.4` (ver 0x180009d10) |
| +0x30 | `float` | limite maximo de posicao dos stops (clamp) |
| +0x34 | `float`/`bool` | se ativo, normaliza a soma das posicoes dos stops |

`confianca: media` — offsets e tipos sao inferencia; nomes de campo nao existem no binario.

## Pseudocodigo (trecho real)

```c
if (((*(longlong *)param_6 == *(longlong *)(param_6 + 8)) ||        /* vector<Path*> vazio */
     (*(undefined8 *)(in_stack_00000038 + 4) == *(undefined8 *)(in_stack_00000038 + 6))) ||
    ((ulonglong)*(undefined8 *)(in_stack_00000038 + 2) < 2)) {
    *(undefined8 *)param_1 = 0; *(undefined8 *)(param_1 + 8) = 0;   /* retorno nulo */
} else {
    FUN_18000a6f0(&local_2b8, param_2, ..., param_6, in_stack_00000038);  /* coleta por camada */
    if (contagem_A == contagem_B) {
        for (...) if (!FUN_180006da0(local_2b8, local_2a0)) goto LAB_18000bdd2;
        *(undefined8 *)param_1 = 0;                                 /* identico: nada a pintar */
    } else {
LAB_18000bdd2:
        FUN_180009d10(local_258, &local_2b8, &local_2a0, in_stack_00000038); /* shading */
        FUN_18000aca0(&local_2c8, local_258);
        if (local_2c8 == 0) { ... retorno nulo ... }
        else {
            pRVar7 = FUN_18000ba90(local_140, param_2, in_stack_00000038);
            YAGL::RotatedRectangle::RotatedRectangle(&local_238, pRVar7, 0.0);
            if (in_stack_00000038[1] == 1) {              /* eixo vertical: gira 90 e desfaz */
                lVar8 = YAGL::RotatedRectangle::GetBoundingBox(&local_238);
                dVar5 = cos(1.5707963267948966); local_1d0 = sin(1.5707963267948966);
                ...
                YAGL::RotatedRectangle::RotatedRectangle(local_198, pRVar7, -1.5707963267948966);
            }
            DocumentEdit::ApplyPaintToRotatedBoundingBox(&local_268, &local_238);
            ... copia local_268/local_260 para o retorno ...
        }
    }
}
```

## Observacoes

- **Nao ha** string de UI, nome de dialogo ou serializacao neste modulo (nenhuma mensagem
  fora do CRT/`asio`/RTTI). `confianca: alta` por ausencia verificada na tabela de strings.
- **Media (inferencia):** o 7º argumento de pilha (`in_stack_00000038`, ausente na assinatura
  mangled) carrega `PaintOptions`; Ghidra atribuiu `param_6` ao `vector<Path*>`.
- **Media (inferencia):** o retorno ser `AxialShadingPaint` e coerente com o uso de
  `ApplyPaintToRotatedBoundingBox`; a classe concreta e confirmada pelo tipo mangled.

## Callees

`FUN_18000a6f0`, `FUN_180006da0`, `FUN_180009d10`, `FUN_18000aca0`, `FUN_18000ba90`,
`FUN_180001650` (transformacao), `YAGL::RotatedRectangle` (ctor/`GetBoundingBox`/dtor),
`DocumentEdit::ApplyPaintToRotatedBoundingBox`, `FUN_180008090` (dtor de vetor), `cos`, `sin`.
