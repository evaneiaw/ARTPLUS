---
modulo: DocumentInkEater.dll
versao: 24.03.10017
endereco: 0x180001b60
funcao: "YAGL::Private::FrontMinusBack (wrapper local)"
nome: FUN_180001b60
assinatura: "shared_ptr<YAGL::Compound const>* FUN_180001b60(shared_ptr<YAGL::Compound const>* out, shared_ptr<YAGL::Compound const>* begin, shared_ptr<YAGL::Compound const>* end)"
confianca: alta
binario_sha256: f6cd6b7d14ab26195e8b2627e76ad091eec54752b5373755bffcdcb42f2e162f
xrefs: [0x180003530]
strings: []
---

# DocumentInkEater.dll :: FUN_180001b60 @ 0x180001b60

**Rotulo de trabalho:** wrapper de `YAGL::Private::FrontMinusBack` que copia o range de
`shared_ptr<Compound>` para um vetor temporario, chama o operador booleano e devolve o
`shared_ptr<Compound>` resultante em `out`.
**Confianca:** alta (chamada direta ao import `FrontMinusBack` visivel no corpo + uso unico).

## Xrefs de entrada

- `0x180003530` `GetInkEaterArea` (UNCONDITIONAL_CALL) — **unico** chamador.

## Corpo (457 bytes) — o que faz

1. Aloca vetor temporario de `n = (end - begin) / 0x10` elementos (`shared_ptr` = 16 bytes),
   com `FUN_18000cb88` (allocator) e caminho de over-alignment quando `bytes >= 0x1000`.
2. **Copia** cada `shared_ptr` do range incrementando o contador de referencias
   (`LOCK(); *piVar = *piVar + 1; UNLOCK();`) — copia com semantica de `shared_ptr`.
3. `YAGL::Private::FrontMinusBack(param_1)` — operador booleano de compostos (front menos back).
4. Libera o vetor temporario (decremento de refcount, `free`).

## Pseudocodigo (real)

```c
uVar7 = param_3 - param_2 >> 4;               /* numero de elementos (0x10 bytes cada) */
if (uVar7 != 0) {
    ... aloca local_20 (com tratamento de over-alignment: uVar8 + 0x27) ...
    local_10  = local_20 + uVar7 * 2;         /* capacidade em unidades de 8 bytes */
    puStack_18 = local_20;
    if (param_2 != param_3) {
        lVar6 = param_2 - (longlong)local_20;
        do {
            *puStack_18 = 0; puStack_18[1] = 0;
            lVar4 = *(longlong *)((longlong)puStack_18 + lVar6 + 8);
            if (lVar4 != 0) { LOCK(); piVar1 = (int *)(lVar4 + 8); *piVar1 = *piVar1 + 1; UNLOCK(); }
            *puStack_18       = *(undefined8 *)((longlong)puStack_18 + lVar6);
            puStack_18[1]     = *(undefined8 *)((longlong)puStack_18 + lVar6 + 8);
            puStack_18 = puStack_18 + 2;
        } while ((longlong)puStack_18 + lVar6 != param_3);
    }
}
YAGL::Private::FrontMinusBack(param_1);        /* EXTERNAL:00000074 FrontMinusBack */
... libera temporario e decrementa refcounts ...
return param_1;
```

## Import de origem (mangled, .rdata @ 0x180015e38)

`?FrontMinusBack@Private@YAGL@@YA?AV?$shared_ptr@$$CBVCompound@YAGL@@@std@@AEBV?$vector@...@@@Z`
→ `shared_ptr<Compound const> YAGL::Private::FrontMinusBack(std::vector<shared_ptr<Compound const>> const&)`.

## Nota de confianca

- **Alta:** a chamada a `FrontMinusBack` e direta e o import esta nomeado.
- **Baixa (nao verificada):** a semantica geometrica exata de `FrontMinusBack`
  (que subconjunto do vetor e subtraido de qual) reside em `YAGL.dll` e **nao** foi
  revalidada nesta analise — nao usar como regra de negocio sem checagem do YAGL.
