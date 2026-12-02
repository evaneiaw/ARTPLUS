---
modulo: DocumentInkEater.dll
versao: 24.03.10017
endereco: 0x180009d10
funcao: "BuildInkEaterShading (construtor do gradiente com suavizacao dos stops)"
nome: FUN_180009d10
assinatura: "shared_ptr<AxialShadingPaint>* FUN_180009d10(shared_ptr<AxialShadingPaint>* out, longlong* listA, longlong* listB, PaintOptions const& opts)"
confianca: media
binario_sha256: f6cd6b7d14ab26195e8b2627e76ad091eec54752b5373755bffcdcb42f2e162f
xrefs: [0x18000bca0]
strings: []
---

# DocumentInkEater.dll :: FUN_180009d10 @ 0x180009d10

**Rotulo de trabalho:** monta o gradiente axial usado por `GetInkEaterPaint`, calculando as
posicoes dos stops a partir de duas listas paralelas e aplicando N passadas de suavizacao.
**Confianca:** media (logica aritmetica clara; o produtor final da `AxialShadingPaint` esta em
`FUN_18000c3c0`, nao decompilado ate o fim nesta sessao).

## Xrefs

- Entrada: `0x18000bca0` `GetInkEaterPaint` (unico chamador).
- Saidas: `FUN_18000c3c0` (construcao/entrega do gradiente), `FUN_180008310`
  (copia da lista de entrada), `FUN_180005a00`, `FUN_18000c090`, `FUN_180007eb0`, `round`, `memset`, `free`.

## Derivacao do passo e do numero de passadas

```c
uVar19 = (*(longlong *)(*param_2 + 0x28) - *(longlong *)(*param_2 + 0x20)) >> 3;  /* n de stops */
iVar2  = *(int *)(param_4 + 0x2c);              /* PaintOptions.stepMode */
if      (iVar2 == 0) uVar21 = (double)*(ulonglong *)(param_4 + 8) * 0.05;   /* passo = 5%  */
else if (iVar2 == 1) uVar21 = (double)*(ulonglong *)(param_4 + 8) * 0.15;   /* passo = 15% */
else if (iVar2 == 2) uVar21 = (double)*(ulonglong *)(param_4 + 8) * 0.4;    /* passo = 40% */
dVar22 = (double)round(uVar21);                 /* passo inteiro */

iVar2 = *(int *)(param_4 + 0x28);               /* PaintOptions.passMode */
if      (iVar2 == 0) lVar9 = 1;
else if (iVar2 == 1) lVar9 = 2;
else if (iVar2 == 2) lVar9 = 5;                 /* nº de passadas de suavizacao */
```

## Suavizacao (media ponderada de vizinhos) e clamp

Para cada indice de stop, o corpo soma contribuicoes dos vizinhos com pesos que decrescem
linearmente (`(uVar14 - uVar16 + 1) / uVar14`, desenrolado de 4 em 4 para desempenho) e depois
escreve o valor limitado entre dois valores de referencia:

```c
local_b8 = local_b8 / dVar24;                                   /* media ponderada */
local_118 = *(double *)((longlong)local_120 + 8 + local_c8);     /* limite de listA */
local_120 = *(double *)((longlong)local_120 + 8 + local_c0);     /* limite de listB */
pdVar11 = &local_120; if (local_120 <= local_b8) pdVar11 = &local_b8;
pdVar10 = &local_118; if (local_b8 <= local_118) pdVar10 = pdVar11;   /* clamp min/max */
*(double *)((longlong)local_128 + (longlong)dVar22 + 8) = *pdVar10;
```

## Ajuste de stops apos a construcao

```c
FUN_18000c3c0(param_1, param_2, param_3, &local_110);    /* gera o gradiente */
fVar1 = *(float *)(param_4 + 0x30);                      /* limite maximo de posicao */
if (fVar1 != 0.0)
    for (cada stop) if (*pfVar7 <= fVar1 && fVar1 != *pfVar7) *pfVar7 = fVar1;   /* clamp */

if (flag*(param_4 + 0x34) && limite != 0.0)              /* normalizacao opcional */
    for (cada gradiente) {
        soma = soma dos stops;
        if (limite < soma) for (cada stop) *pfVar7 = (limite * *pfVar7) / soma;
    }
FUN_18000c090(param_1);                                   /* finaliza/valida */
```

## Confianca por afirmacao

- **Alta:** existencia de 3 modos de passo (5%/15%/40% sobre um valor em `opts+0x08`) e 3 modos
  de passada (1/2/5), com `round()`.
- **Alta:** clamp superior por `opts+0x30` e normalizacao proporcional opcional por `opts+0x34`.
- **Media:** os valores lidos de `listA`/`listB` sao usados como limite inferior/superior
  (min/max) de cada stop.
- **Baixa:** o significado fisico do valor em `opts+0x08` (base do passo) nao e nomeado no
  binario; nao afirmar unidade sem validar `FUN_18000c3c0`.

## Callees

`FUN_18000c3c0`, `FUN_18000c090`, `FUN_180008310`, `FUN_180005a00`, `FUN_180007eb0`,
`round`, `memset`, `FUN_18000cb88` (alloc), `free`, `_invalid_parameter_noinfo_noreturn`.
