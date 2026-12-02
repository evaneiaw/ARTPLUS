---
modulo: DocumentInkEater.dll
versao: 24.03.10017
endereco: 0x1800039b0
funcao: "StationCompoundGetter (helper): forma de DocumentStructuralDesign::Station por PrintSide/PageBox"
nome: FUN_1800039b0
assinatura: "shared_ptr<YAGL::Compound const>* FUN_1800039b0(shared_ptr<YAGL::Compound const>* out, DocumentStructuralDesign::Station const& station, int kind)"
confianca: alta
binario_sha256: f6cd6b7d14ab26195e8b2627e76ad091eec54752b5373755bffcdcb42f2e162f
xrefs: [0x1800046d0]
strings: []
---

# DocumentInkEater.dll :: FUN_1800039b0 @ 0x1800039b0

**Rotulo de trabalho:** produz o compound da `DocumentStructuralDesign::Station` conforme
`kind` (0/1/2) e o `PrintSide`, tratando espelhamento e rotacao da pagina.
**Confianca:** alta (imports nomeados: `GetPrintSide`, `GetStationMask`, `GetFormInstance`,
`GetPageBox`, `GetRectangleCompound`, `GetAbsoluteTransformation`).

## Xrefs

- Entrada: `0x1800046d0` (unico chamador — `Visit` de `DocumentStructuralDesign::Station`).
- Saidas (imports): `DocumentStructuralDesign::Station::GetPrintSide`,
  `...::GetStationMask`, `...::GetFormInstance`, `DocumentEdit::GetPageBox`,
  `YAGL::GetRectangleCompound`, `YAGL::Compound::GetBoundingBox`,
  `ArtDoc::GetAbsoluteTransformation`, `ArtDoc::Fillable::GetFillPaint`, `YAGL::operator*`, `atan2`, `cos`, `sin`.

## Ramo 0 — mascara da estacao com tratamento de lado de impressao

```c
if (param_3 == 0) {
    ArtDoc::GetAbsoluteTransformation((Transformable *)&local_3f8);
    PVar6 = DocumentStructuralDesign::Station::GetPrintSide((Station *)(param_2 + 0x370));
    if (PVar6 == 0) {
        uVar9 = ...GetStationMask((Station *)(param_2 + 0x378));
        pdVar13 = &local_3f8;                       /* sem espelho */
    } else {
        if (PVar6 == 1) { local_440 = -1.0; dStack_428 = 1.0; ... }   /* espelha X */
        else            { local_480 =  1.0; dStack_468 = -1.0; ... }  /* espelha Y */
        ... combina com GetBoundingBox + centro (dVar4/dVar5) e atan2 ...
        _X = atan2(local_3f0, local_3f8);
        dVar15 = cos(-_X); dStack_438 = sin(-_X); local_430 = -dStack_438;
        dVar15 = cos(_X);  dStack_478 = sin(_X);  local_470 = -dStack_478;
        pdVar13 = &local_3b8;                        /* transformacao final rotacionada */
    }
    YAGL::operator*(param_1, pdVar13, uVar9);        /* mascara em coordenadas absolutas */
    return param_1;
}
```

## Ramo 1 — instancia de formulario, PageBox 3

```c
if (param_3 == 1) {
    pPVar7 = ...GetFormInstance((Station *)(param_2 + 0x378));
    psVar8 = ArtDoc::Fillable::GetFillPaint((Fillable *)pPVar7);
    pFVar14 = *(FormPaint **)psVar8;
    if (pFVar14 != (FormPaint *)0x0) {
        DocumentEdit::GetPageBox(pFVar14, 3);                 /* PageBox 3 */
        uVar9  = YAGL::GetRectangleCompound(local_368);
        uVar10 = ArtDoc::GetAbsoluteTransformation(local_218);
        YAGL::operator*(param_1, uVar10, uVar9);
        return param_1;
    }
    ...
}
```

## Ramo 2 — instancia de formulario, PageBox 0 (mesma estrutura, `GetPageBox(...,0)`)

```c
if (param_3 != 2) { *param_1 = 0; param_1[1] = 0; return param_1; }   /* kind invalido -> nulo */
pPVar7 = ...GetFormInstance(...);
...
DocumentEdit::GetPageBox(pFVar14, 0);
uVar9 = YAGL::GetRectangleCompound(local_378);
uVar10 = ArtDoc::GetAbsoluteTransformation(local_258);
YAGL::operator*(param_1, uVar10, uVar9);
```

## Confianca por afirmacao

- **Alta:** `kind == 0` usa `Station::GetStationMask`; `kind == 1` usa `GetPageBox(...,3)`;
  `kind == 2` usa `GetPageBox(...,0)`; outro valor devolve compound nulo.
- **Alta:** `PrintSide` 0 = sem espelho, 1 = espelho em X (`-1,1`), demais = espelho em Y (`1,-1`).
- **Baixa:** a semantica de `PrintSide` (frente/verso) nao e nomeada no binario — apenas os
  valores 0/1/2 e as matrizes resultantes foram observados.

## Callees

`FUN_180001650`, `FUN_180002aa0` (produto de matrizes 3x3/afim), `FUN_18000db7e atan2`,
`cos`, `sin`, e os imports de `ArtDoc`/`YAGL` listados acima.
