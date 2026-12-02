---
modulo: DocumentInkEater.dll
versao: 24.03.10017
endereco: 0x180002be0
funcao: "_anon_9E634229::StationCompoundGetter::CollectStationCompound (Visit de Station com spread/intersecao)"
nome: FUN_180002be0
assinatura: "void FUN_180002be0(ctx *this, DocumentLayout::Station const& station, undefined8 kind, double amount)"
confianca: alta
binario_sha256: f6cd6b7d14ab26195e8b2627e76ad091eec54752b5373755bffcdcb42f2e162f
xrefs: [0x180004a50]
strings: []
---

# DocumentInkEater.dll :: FUN_180002be0 @ 0x180002be0

**Rotulo de trabalho:** membro do visitor `StationCompoundGetter` que converte uma
`DocumentLayout::Station` em compound: pega a mascara da estacao (ou a forma alternativa),
aplica a transformacao absoluta, opcionalmente **expande por `YAGL::Spread`** e opcionalmente
**intersecta** com um compound de recorte, empurrando o resultado para o vetor do collector.
**Confianca:** alta (chamadas a `GetStationMask`, `Spread`, `Intersect`, `operator*` sao diretas
e os imports estao nomeados).

## Xrefs

- Entrada: `0x180004a50` (unico chamador — `Visit` de `DocumentLayout::Station`).
- Saidas (imports): `DocumentLayout::Station::GetStationMask`, `DocumentLayout::Station::GetAbsoluteTransformation`,
  `YAGL::operator*`, `YAGL::Intersect`, `YAGL::Spread`, `__security_check_cookie`.

## Selecao da forma base (campo `AreaOptions.mode`, collector+0x28)

```c
iVar6 = *(int *)(*param_1 + 0x28);
if (iVar6 == 0) {
    pRVar11 = DocumentLayout::Station::GetStationMask((Station *)(param_2 + 0x370));   /* mascara da estacao */
} else if ((iVar6 == 1) || (iVar6 != 2)) {
    pRVar11 = FUN_180003480(&local_138, param_2, 3);        /* forma variante 3 */
} else {
    pRVar11 = FUN_180003480(&local_138, param_2, 0);        /* forma variante 0 */
}
```

## Variante opcional da mascara (collector+0x40 = `bool`)

```c
if (*(char *)(*param_1 + 0x40) != '\0') {
    pvVar12 = FUN_180003260(local_e8, &local_138);   /* substitui o compound */
    ... troca local_138/plStack_130 pelo resultado ...
}
```

## Transformacao, spread e intersecao

```c
uVar13 = DocumentLayout::Station::GetAbsoluteTransformation((Station *)(param_2 + 0x370));
YAGL::operator*(&local_128, uVar13, &local_f8);            /* compound em coordenadas absolutas */

if (param_1[1] != 0) {                                     /* existe compound de recorte */
    puVar14 = YAGL::Intersect(local_d8, (shared_ptr<Compound> *)&local_128);  /* intersecao */
    ... adota o resultado em local_128/pRStack_120 ...
}

lVar8 = *param_1;
if ((local_128 == NULL) || (*(double *)(lVar8 + 0x38) == 0.0)) {
    ... usa o compound sem expandir ...
} else {
    YAGL::Spread((Compound *)&local_118, local_128, (int)lVar8 + 0x30, param_4, 1.42, ...);
}

/* push do resultado no vetor do collector (offset 0x48/0x50/0x58) */
puVar14 = *(undefined8 **)(lVar8 + 0x50);
if (puVar14 == *(undefined8 **)(lVar8 + 0x58)) {
    FUN_180002240((longlong *)(lVar8 + 0x48), (longlong)puVar14, &local_118);  /* push_back realocando */
} else { *puVar14 = local_118; puVar14[1] = pRStack_110; *(lVar8 + 0x50) += 0x10; }
```

## Leitura do que foi chamado

| operacao | import mangled | parametros observados |
|---|---|---|
| `Spread` | `?Spread@YAGL@@YA...AEBVCompound@1@AEBVCoordinateBase...W4Join@1@NNAEBV?$optional@...>@boost@@@Z` | compound, `Join` (collector+0x30), distancia = `param_4` (double), **1.42** (segundo double, constante no codigo) |
| `Intersect` | `?Intersect@YAGL@@YA?AV?$shared_ptr@$$CBVCompound@YAGL@@@std@@AEBV23@0@Z` | compound transformado × compound de recorte do contexto |

## Confianca por afirmacao

- **Alta:** a distancia do `Spread` vem do 3º double do `AreaOptions` (`+0x38` no collector),
  e `== 0.0` desliga a expansao.
- **Alta:** o resultado (expandido ou nao) e sempre empurrado para o vetor em `collector+0x48`.
- **Media (inferencia):** `param_1[1]` e um `shared_ptr`/ponteiro de compound "de recorte" usado
  como segundo operando de `Intersect`; o decompilador colapsou um argumento na chamada.
- **Baixa:** significado de `1.42` (provavel limite de miter) — constante sem simbolo.
- **Baixa:** unidade da distancia. O sistema de coordenadas e `YAGL::MilliPointCoordinateSystem`
  e nao ha conversao no corpo; assumir `mm` exige validacao em `YAGL.dll`.

## Callees

`FUN_180003480`, `FUN_180003260`, `FUN_180002240`, `FUN_180001650`, `YAGL::Spread`,
`YAGL::Intersect`, `YAGL::operator*`, `Station::GetStationMask`, `Station::GetAbsoluteTransformation`,
`__security_check_cookie`.
