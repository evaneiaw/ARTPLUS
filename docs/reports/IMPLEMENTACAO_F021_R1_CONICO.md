# Implementação F-021 R1 — caminho cônico simples

- **Feature:** F-021 (Warp)
- **Escopo autorizado:** `docs/decisions/DECISAO-IMPLEMENTACAO-F021-R1-CONICO.md`
- **Referência:** Esko ArtPro+ v24.03.10017
- **Data:** 2026-12-05
- **Estado:** implementação do caminho cônico simples; R1 **não** declarado completo

## 1. Arquivos alterados

| Arquivo | Alteração |
|---|---|
| `src/prepress/warp.h` | novos campos de `ConicalLabelParameters` (`angleRad`, `outerArcLengthMm`, `mirrorVertically`), `GridObjectSpec` e `createGridObjectSpec`; comentários de escopo |
| `src/prepress/warp.cpp` | implementação de `createWarpGridFromParameters` e `createGridObjectSpec`; helpers de normalização/espelhamento |
| `tests/unit/test_warp.cpp` | 13 novos testes de R1 e atualização do teste de operações não medidas |
| `docs/reports/IMPLEMENTACAO_F021_R1_CONICO.md` | este relatório |

Nenhum arquivo em `src/ui/`, `CMakeLists.txt`, `docs/features/F-021.md` ou
`logs/` foi alterado.

## 2. Comportamentos implementados e evidência

| Comportamento | Implementação | Evidência |
|---|---|---|
| `Total Width` → ângulo | `W > 2R → π`; senão `2·asin(W/(2R))` | `GHIDRA-ArtProExe-0x140962170` |
| `Angle` → ângulo | `min(angleRad, 2π)`; normalização para `(0, 2π]` | `GHIDRA-ArtProExe-0x140962170`; `GHIDRA-DocumentWarp-0x180028AE0` |
| `Outer Arc Length` → ângulo | `L ≥ 2πR → 2π`; senão `L/R` | `GHIDRA-ArtProExe-0x140962170` |
| `innerRadius` | `largeRadius − height` | `GHIDRA-ArtProExe-0x140962E40` |
| Validação | `R > 0`; `0 ≤ innerRadius ≤ R`; baseline fora de `[0,1]` → `0.5` | `GHIDRA-DocumentWarp-0x180028AE0` |
| `arcBaseline` | `(height·baseline + innerRadius)·angle` | `GHIDRA-DocumentWarp-0x180028AE0` |
| `segments/columns` | `clamp(2·ceil(angle/(π/3)), 4, 96)`; `columns = segments+1` | `GHIDRA-DocumentWarp-0x180028AE0` |
| `rows` | `clamp(ceil(height/(arcBaseline/segments)), 3, 96) + 1` | `GHIDRA-DocumentWarp-0x180028AE0` |
| Grade de origem | retângulo `arcBaseline × height`, `x` centrado, `y` de `R` a `innerRadius`, row-major | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` |
| Grade de destino | `φ = −angle/2 + j·step`; `(r·sinφ, r·cosφ)`; raios de `R` a `innerRadius` | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` |
| Controles Bézier | `d = (4/3)·tan(step/4)·r` na tangente; slots 0/1/2/3 conforme medido | `GHIDRA-DocumentWarp-0x180028AE0`; `CAP-20261205-01` |
| Espelhamento up/down | `mirrorVertically` nega `y` de nós e controles | `GHIDRA-ArtProExe-0x140962E40`; `CAP-20261205-01` |
| `GridObject` tipo 3 | `createGridObjectSpec`: tipo 3, nome `Warp Grid`, `GridInfo`/`WarpGrid` | `GHIDRA-DocumentWarp-0x180029B70` |

### 2.1 Layout de `GridNode` de destino

Os quatro pontos opcionais medidos:

| Slot | Conteúdo |
|---|---|
| `0` | controle angular para a coluna anterior (se `column > 0`) |
| `1` | controle radial para a linha anterior, `r + rowStep/3` (se `row > 0`) |
| `2` | controle angular para a coluna seguinte (se `column < columns−1`) |
| `3` | controle radial para a linha seguinte, `r − rowStep/3` (se `row < rows−1`) |

A grade de origem não recebe pontos opcionais (flags 0), conforme medido.

## 3. Testes

Arquivo: `tests/unit/test_warp.cpp` (Qt Test). 13 novos testes:

1. `conicalDefaultParametersProduceMeasuredGrid` — defaults e nós 209,44 × 100 mm.
2. `conicalTotalWidthConvertsToAngle` — Total Width 100 e limites 2R.
3. `conicalAngleConvertsAndClamps` — π/2, 0→2π e >2π.
4. `conicalOuterArcLengthConvertsAndClamps` — 157,08 e 2πR.
5. `conicalRejectsInvalidRadiiAndHeight` — R ≤ 0, H > R, H negativo.
6. `conicalNormalizesAngleAndBaseline` — baseline fora de faixa e ângulo negativo.
7. `conicalComputesRowsAndColumns` — 4×5, 7×5 e 5×5.
8. `conicalSourceGridMatchesMeasuredDimensions` — largura/altura e ausência de opcionais.
9. `conicalDestinationGridMatchesMeasuredNodes` — coordenadas e raios.
10. `conicalBezierControlsMatchMeasuredValues` — slots 0/1/2/3 e bordas.
11. `conicalMirrorsUpDown` — y negado em nós/controles.
12. `gridObjectSpecHasMeasuredType3` — tipo 3/nome/grade e grade inválida.
13. `unmeasuredOperationsFailExplicitly` (atualizado) — R1 simples passa; R2–R8 e
    materialização no documento continuam `NotMeasured`.

Resultado:

```text
Totals: 32 passed, 0 failed, 0 skipped, 0 blacklisted
```

## 4. Build e gate

```text
cmake --build src/build --target WarpF021Tests -j 6   -> exit 0
ctest --test-dir src/build -R WarpF021Tests           -> 1/1 passed
cmake --build src/build --target ArtPlus -j 6         -> exit 0
python scripts/gate.py --build                         -> exit 0 (APROVADO)
docs/testing/gates/logs/build-20261205-091433-654.log
```

`git diff --check` nos arquivos desta implementação: sem erros de whitespace
(arquivos novos não são cobertos pelo diff normal; varredura direta OK).

Gate de código (somente leitura):

```text
python scripts/gate.py --feature F-021 --stage code
exit=0
[GATE 4 código] ok
[GATE 5 testes] REPROVADO  (F-021.test.json anterior a tests/unit/test_warp.cpp)
[GATE 6 auditoria] REPROVADO (laudo anterior)
```

O gate de código passa. O gate de testes está vermelho apenas porque o artefato
`docs/testing/gates/F-021.test.json` precisa ser regenerado após a mudança de
`tests/unit/test_warp.cpp`; isso pertence à etapa `testes` e não foi feito aqui para
não alterar artefatos de gate fora do escopo.

## 5. Lacunas e limites

1. **Variante complexa** (`From Conical Label Outline`) não implementada; continua
   `NotMeasured`/fora de escopo.
2. **Materialização/inserção do `GridObject` no documento** não implementada: o modelo
   ArtPlus (`src/document`) não possui `GridObject`/`DocumentEdit` correspondente.
   `createGridObjectSpec` entrega somente o conteúdo medido (tipo 3 + grid + nome);
   `createGridObjectFromWarpGrid` continua `NotMeasured` para não simular sucesso.
3. **Persistência de defaults**, **`Calculate from Selection`** e **aba ↔ flag** não
   implementados (fora da decisão).
4. **Conversão graus→radianos da UI** não implementada; o backend consome `angleRad`.
5. **R2–R8** (warp, unwarp, serialização, Collada, PDF+) permanecem não implementados
   e retornam erro explícito.
6. **Separação, transformação e undo** do `GridObject` não modelados nesta etapa.
7. **Guardas de implementação:** `arcBaseline <= 0` e `Total Width < -2R` retornam
   `InvalidGrid` para evitar divisão por zero/`asin` fora de domínio. O binário não
   mostra tratamento explícito desses casos; a UI os impede. São guardas defensivas,
   não comportamento medido.

## 6. Conclusão

O caminho cônico simples de R1 está implementado e testado contra as evidências
`CAP-20261205-01`/`GHIDRA-ArtProExe-*`. **R1 não é declarado completo**: a variante
complexa e os itens 5 continuam pendentes. `BLO-001` e o estado
`F-021 / auditor / blocked / attempt=1` permanecem inalterados; nenhum commit/push foi
feito.
