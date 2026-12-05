# RE — F-021 R1: `Create Warp Grid` (v24.03.10017)

- **Requisito:** R1 de `docs/features/F-021.md` — “dos parâmetros de arco para um
  `WarpGrid` e um `GridObject`”.
- **Referência exclusiva:** Esko ArtPro+ **v24.03.10017**
  (`C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows`).
- **Natureza:** engenharia reversa estática + releitura da captura `CAP-20261201-09`.
  Nenhum código de produção foi alterado.
- **Data:** 2026-12-05.

---

## 1. Procedimento

1. Releitura integral dos artefatos Ghidra de R1 já existentes:
   - `GHIDRA-DocumentWarp-0x1800219A0` (implementação complexo-cônica);
   - `GHIDRA-DocumentWarp-0x180029A20` (wrapper da variante complexa);
   - `GHIDRA-DocumentWarp-0x180029A40` (wrapper da variante simples).
2. Decompilação nova, no projeto `DocumentWarp_v240` (v24 confirmada por SHA-256):
   - `0x180028AE0` — implementação da variante simples (3.897 bytes);
   - `0x18003BCD0` / `0x18003BFA0` — `GridFactory` / `WarpGridFactory`;
   - `0x180039990` — indexação de nós;
   - `0x1800119D0` — cópia de `ConicalLabelParameters` (tamanho 0x38).
3. Importação e análise do `NDLModelLocal.dll` v24 em projeto novo
   `NDLModelLocal_v240` (SHA-256 `660C726E…15BD` conferido no próprio Ghidra).
   Decompilação de:
   - `0x18048F1E0` — chamador que monta `ConicalLabelParameters` e chama
     `DocumentWarp::GetWarpGridFromParameters`;
   - `0x18049C650`, `0x18049CB10`, `0x1804827B0`, `0x1804853C0` — cadeia de ação
     que transporta os parâmetros até o executor.
4. Extração dos textos do diálogo do pacote de recursos
   `English.lproj/ArtProPlusView.strings` (UTF-16, SHA-256 `373675A7…BFC3`).
5. **RE-02 (fechamento):** desmontagem do `ArtPro+.exe` v24
   (SHA-256 `9D331661…0F03`) para localizar a conversão dos três modos:
   - `0x140962170` — conversão `Total Width`/`Angle`/`Outer Arc Length` → ângulo;
   - `0x140962E40` — montagem de `NDLModel::ConicalLabelParameters` e chamada de
     `AddWarpGrid`.
   Importação do `NDLModel.dll` v24 (`NDLModel_v240`, SHA-256 `A7D68D70…0453`)
   para conferir as estruturas `ConicalLabelParameters` (0x28) e
   `CalculatedConicalLabelParameters` (0x68).
6. **Execução controlada** do backend v24: harness que chama
   `DocumentWarp::GetWarpGridFromParameters` e lê os nós de origem/destino
   (`CAP-20261205-01`), com casos para os três modos, flag up/down, baseline e erros.
7. Cruzamento aritmético com os valores medidos em `CAP-20261201-09`.

Nenhuma captura nova de GUI foi executada: o ArtPro+ não estava em execução. A captura
existente foi usada como comportamento observado, e a execução controlada do backend
(`CAP-20261205-01`) substituiu a variação de parâmetros na GUI.

---

## 2. Evidências e identificadores

| ID | Endereço / arquivo | O que prova |
|---|---|---|
| `GHIDRA-DocumentWarp-0x180028AE0` | `rag/evidence/F-021/ghidra/DocumentWarp__0x180028AE0.md` | algoritmo da grade cônica simples (validação, colunas/linhas, grade de origem plana, grade de destino polar) |
| `GHIDRA-DocumentWarp-0x1800219A0` | `.../DocumentWarp__0x1800219A0.md` (seção “Aprofundamento R1”) | variante complexa: `Warp.cfg`, chaves, erros 2–5, amostragem 5–500 |
| `GHIDRA-DocumentWarp-0x180029A20` | `.../DocumentWarp__0x180029A20.md` | wrapper `ComplexConicalLabelParameters` → `0x1800219A0` |
| `GHIDRA-DocumentWarp-0x180029A40` | `.../DocumentWarp__0x180029A40.md` | wrapper `ConicalLabelParameters` → `0x180028AE0` |
| `GHIDRA-DocumentWarp-0x180029B70` | `.../DocumentWarp__0x180029B70.md` | `CreateGridObjectFromWarpGrid`: `GridInfoFactory`, `GridObject` tipo 3, contorno, transformação, separação |
| `GHIDRA-DocumentWarp-0x180038C50` / `-0x180039990` | `.../DocumentWarp__0x180038C50.md`; export `180039990_GetGridNodeAt.c` | `Grid` (`rows` em `+0x00`, `columns` em `+0x08`, nós em `+0x10`) e indexação row-major × 0xC0 |
| `GHIDRA-NDLModelLocal-0x18048F1E0` | `rag/evidence/F-021/ghidra/NDLModelLocal__0x18048F1E0.md` | ponte v24: raios em metros ×1000 → mm; baseline/ângulo copiados; flag `(tipo==1)`; chamada de `GetWarpGridFromParameters` e `CreateGridObjectFromWarpGrid` |
| `GHIDRA-ArtProExe-0x140962170` | `rag/evidence/F-021/ghidra/ArtProExe__0x140962170.md` | **conversão dos três modos**: `2·asin(W/2R)`, `Angle` em radianos, `L/R`, clamps e constantes |
| `GHIDRA-ArtProExe-0x140962E40` | `rag/evidence/F-021/ghidra/ArtProExe__0x140962E40.md` | montagem de `NDLModel::ConicalLabelParameters` (R, R−H, baseline, ângulo, flag) e chamada de `AddWarpGrid` |
| `CAP-20261201-09` | `rag/evidence/F-021/behavior/CAP-20261201-09.md` | diálogo, defaults, resultado `209,44 × 100,00 mm`, objeto `Warp Grid` |
| `CAP-20261205-01` | `rag/evidence/F-021/behavior/CAP-20261205-01.md` | execução controlada do backend: casos A/B/C, flag up/down, baseline, erros e controles Bézier |
| `RESOURCE-20261205-01` | `rag/evidence/F-021/behavior/RESOURCE-20261205-01.md` | rótulos, abas, limites de validação do diálogo |

Decompilados/desmontagens usados:

- `rag/ghidra/exports/DocumentWarp.dll/decompiled_addr/180028ae0__FUN_180028ae0.c`
- `rag/ghidra/exports/NDLModelLocal.dll/decompiled_range/18048f1e0__FUN_18048f1e0.c`
- `rag/ghidra/exports/NDLModelLocal.dll/decompiled_addr/18049c650__FUN_18049c650.c`
- `rag/ghidra/exports/NDLModelLocal.dll/decompiled_addr/1804827b0__FUN_1804827b0.c`
- `rag/ghidra/exports/NDLModel.dll/decompiled_addr/180059100__operator_.c`
- desmontagem `objdump` de `ArtPro+.exe` `0x140962170`–`0x140962374` e
  `0x140962E40`–`0x14096319E` (ver evidências acima)
- harness: `rag/evidence/F-021/behavior/harness/f021_grid_harness.cpp`

Binários:

| Arquivo | SHA-256 |
|---|---|
| `DocumentWarp.dll` | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |
| `NDLModelLocal.dll` | `660C726E77661FE465FF9210FD1394E1CB87CB49AA3DDE58A61550C0D57315BD` |
| `NDLModel.dll` | `A7D68D70F503388623FAAA64A8CF1DC4C106EF55635352EFB951C3C439C90453` |
| `ArtPro+.exe` | `9D33166126305F25C50349BB881F7D9ACDC996F3C0C9181D0BE61295D70B0F03` |
| `ArtProPlusView.strings` | `373675A7D89FB3B4F3C06691BF1FDC54FB291DDF08D7A9D2FA3ADF6C16EFBFC3` |

---

## 3. Comportamento confirmado (variante simples)

### 3.1 Despacho

```
GetWarpGridFromParameters(ConicalLabelParameters const&)   [export, 0x180029A40]
        └─ FUN_180028AE0                                   [implementação]
              ├─ valida parâmetros
              ├─ calcula contagem de linhas/colunas
              ├─ monta grade de origem plana
              ├─ monta grade de destino (setor anular)
              └─ WarpGridFactory(rows, cols, source, destination)
```

A variante complexa é independente:

```
GetWarpGridFromParameters(ComplexConicalLabelParameters const&, Debug&) [0x180029A20]
        └─ FUN_1800219A0                                           [implementação]
```

### 3.2 Estrutura `ConicalLabelParameters`

`sizeof == 0x38` (cópia em `0x1800119D0`). Campos lidos por `0x180028AE0`:

| Offset | Tipo | Campo | Regra observada |
|---|---|---|---|
| `+0x08` | double | `largeRadius` (mm) | `> 0` |
| `+0x18` | double | `innerRadius` (mm) | `>= 0` e `<= largeRadius` |
| `+0x20` | double | `baselineShift` (fração) | fora de `[0,1]` → `0.5` |
| `+0x28` | double | `angle` (rad) | normalizado para `(0, 2π]` |
| `+0x30` | byte | flag de orientação | `!= 0` → grade espelhada em Y |

`+0x00` e `+0x10` são copiados pelo operador de atribuição, mas **não lidos** por esta
função.

### 3.3 Validação (backend)

- `innerRadius < 0` **ou** `largeRadius <= 0` **ou** `largeRadius < innerRadius` →
  `variant` índice 1 com `CreateGridErrorType` valor `0`.
- Ângulo: normalizado por soma/subtração de `2π`; `0` vira `2π`.
- Baseline: `fora de [0,1]` → `0.5`.
- Sem exceção para parâmetros inválidos.

Na ponte `NDLModelLocal` (v24), o raio interno já chega calculado e o ângulo já chega
em radianos. O chamador da UI (`GHIDRA-ArtProExe-0x140962E40`) monta
`innerRadius = largeRadius − height` (`subsd`) e passa o ângulo convertido. A validação
`Height ≤ Large Radius` da UI corresponde exatamente a `innerRadius ≥ 0`;
`Total Width ≤ 2×Large Radius` corresponde à corda máxima.

### 3.4 Contagem de linhas e colunas

Constantes lidas do binário:

- `0x18009DA20 = 1.0471975511965976` = **π/3** (passo angular base de 60°);
- `0x18009CC18 = 0.5`, `0x18009CC20 = 1.0`, `0x18009CC28 = π/2`,
  `0x18009CCE8 = 1/3`, `0x18009D6D8 = −1.0`.

```
height      = largeRadius − innerRadius
arcBaseline = (height × baselineShift + innerRadius) × angle

segments = clamp( 2 × ceil(angle / (π/3)), 4, 96 )
columns  = segments + 1

rowRaw   = ceil( height / (arcBaseline / segments) )
rows     = clamp(rowRaw, 3, 96) + 1
```

`rows` e `columns` são gravados em `Grid+0x00` / `Grid+0x08`
(`GridFactory`, `0x18003BCD0`), e a indexação é
`nodes + (row × columns + col) × 0xC0` (`0x180039990`).

### 3.5 Grade de origem (plana)

```
rowStep = height / (rows − 1)

for i in 0..rows−1:
    y = largeRadius − i × rowStep
    for j in 0..columns−1:
        x = −arcBaseline/2 + j × (arcBaseline / segments)
        source[i][j] = (x, y)
```

Ou seja: retângulo de **largura `arcBaseline`** e **altura `height`**, centrado em `x=0`,
com `y` de `largeRadius` até `innerRadius`, em ordem row-major.

### 3.6 Grade de destino (setor anular)

Cada nó usa coordenadas polares com o mesmo raio da linha de origem e ângulo

```
φ(i,j) = −angle/2 + j × (angle / segments)
```

(distribuído de `−angle/2` a `+angle/2`). O decompilado expressa a mesma construção
como uma rotação em torno de `π/2`; a forma acima é a que reproduz os nós medidos em
`CAP-20261205-01`. Cada aresta angular é um `YAGL::Segment` (Bézier cúbica) construído
a partir de `sin/cos` de metade do passo angular. As expressões observadas no
decompilado para os coeficientes intermediários são

```
k1 = ((3 − cos θ)(1 − cos θ)) / (3 sin θ)
k2 = (4 − cos θ) / 3
```

com `θ = (angle/segments)/2`.

**Regra efetiva dos controles (comprovada por execução):** para uma aresta de passo
angular `Δ = angle/segments`, em cada extremidade o ponto de controle fica sobre a
tangente, a uma distância

```
d = (4/3) · tan(Δ/4) · r
```

do nó, onde `r` é o raio daquela linha; o raio do ponto de controle é
`sqrt(r² + d²)`. Cada nó armazena dois controles: um para a aresta anterior e um para
a seguinte (`CAP-20261205-01`). Para `R=200`, `Δ=20,00046°`, o controle previsto é
`(-90,329314955, +179,958171771)`, idêntico ao retornado (resíduo `< 1e-9 mm`).

A redução algébrica de `k1`/`k2` até `d = (4/3)tan(Δ/4)r` não foi concluída; a regra
efetiva acima é a que reproduz exatamente os nós e controles retornados.

### 3.7 Flag up/down (`+0x30`)

- Valores observados: **0** e **1**. O chamador da UI calcula
  `flag = (tipo == 1)`, onde `tipo` é o inteiro em `ArtProPlusView::ConicalLabelParameters +0x28`
  (`GHIDRA-ArtProExe-0x140962E40`).
- Efeito comprovado (`CAP-20261205-01`): `flag=1` **nega o `y` de todos os nós**
  (origem e destino) e dos controles; `x`, raios, ângulos, linhas, colunas e dimensões
  permanecem idênticos. É **espelhamento em Y**, não mudança de geometria.
- `+0x30 == 0`: `WarpGridFactory(rows, columns, sourceNodes, destNodes)` direto.
- `+0x30 != 0`: monta dois `Grid` e aplica a ambos a transformação afim
  `diag(1, −1)` antes de `WarpGridFactory(source, destination)`.
- Ordem das abas provada em `ArtPro+.exe 0x140B930F0`
  (`GHIDRA-ArtProExe-0x140B930F0`): `0 = Conical Up`, `1 = Conical Down`,
  `2 = From Conical Label Outline`, `3 = From Structural Design`. Se `UI+0x28` recebe
  o índice da aba, então **Conical Up → flag 0** e **Conical Down → flag 1**. A
  transferência índice→`+0x28` não foi observada diretamente; é a correspondência
  compatível com o `== 1` do chamador.

### 3.8 Criação do objeto de documento

`CreateGridObjectFromWarpGrid` (`0x180029B70`):

- `GridInfoFactory(WarpGrid)` → `GridInfo`;
- `FUN_180029FD0(..., 3)` cria o `GridObject` **tipo 3**;
- `Grid::GetBoundaryCompound` fornece o contorno;
- `Transformable::SetTransformation(..., 0)` aplica a transformação (ou calcula uma
  a partir do bounding box);
- `DocumentEdit::SetSeparationInfo` fixa a separação (`Bleed` na captura).

Na ponte v24, o objeto é inserido com `DocumentEdit::InsertNewObjectOnTop(..., 1)`.

---

## 4. Variante complexa (aba “From Conical Label Outline”)

Releitura de `0x1800219A0`:

| Item | Evidência |
|---|---|
| Configuração | `%APPDATA%/Warp.cfg` (`ExtraBoostFilesystem::UserApplicationDataDirectory` + `"Warp.cfg"`) |
| Chaves | `CreateCompoundsForCreateWarpGrid` (default `true`), `DistanceBetweenSamplePoints`, `UseSmoothenedPaths` (default `true`), `UseOvershootPaths` (default `true`), `FitGridOnOriginalPaths` (default `false`) |
| Entrada | `ComplexConicalLabelParameters` (2 subpaths + seções) e `ComplexConicalLabelDebugProperties` |
| Contagem de amostras | `ceil(pathLength / sampleDistance)` com clamp **5..500** |
| Erros | `2` (comprimento/seção), `3` (subpaths/contagem/smoothness), `4` (interseção/ordem), `5` (distância entre paths acima do limite) |
| Retorno | `variant<ComplexConicalWarpGridProperties, CreateGridErrorType>` |

A UI mostra `__COUNT__ WARP GRID SECTIONS` e exige duas paths abertas e suaves mais
segmentos verticais (`RESOURCE-20261205-01`, linhas 3165–3174).

---

## 5. Diálogo e parâmetros (comportamento medido)

De `CAP-20261201-09` + `RESOURCE-20261205-01`:

| Elemento | Observação |
|---|---|
| Abas/pictogramas | 3 visíveis; tooltips de recurso: `Conical Down Label`, `Conical Up Label`, `From Conical Label Outline` (e `From Structural Design` quando há Collada) |
| Modo | `Total Width` \| `Angle` \| `Outer Arc Length` |
| Defaults (sessão nova) | `Total Width = 257,12 mm`, `Baseline Shift = 50,00 %`, `Height = 100,00 mm`, `Large Radius = 200,00 mm`; primeiro pictograma selecionado |
| `Calculate from Selection` | desabilitado na captura |
| Resultado de `Create` | objeto `Warp Grid`, camada `Warp Grid`, tinta `Bleed #5`, `209,44 × 100,00 mm` |
| Validação `Height` | `≤ Large Radius` |
| Validação `Total Width` | `≤ 2 × Large Radius` |
| Validação `Outer Arc Length` | `≤` limite da grade circular (`2πR`) |
| Validação `Angle` | `≤ 360°` |

### 5.1 Conversão dos três modos (comprovada no binário)

A conversão está em `ArtPro+.exe 0x140962170` (evidência
`GHIDRA-ArtProExe-0x140962170`), chamada por `0x140962E40`. A struct da UI usada é:

| Offset UI | Campo |
|---|---|
| `+0x00` | `largeRadius` |
| `+0x08` | `height` |
| `+0x10` | `baselineShift` |
| `+0x18` | valor do modo |
| `+0x20` | modo (`int8`): `0=Total Width`, `1=Angle`, `2=Outer Arc Length` |
| `+0x28` | tipo/orientação → flag up/down |

Fórmulas exatas:

- **`Total Width` (modo 0)** — corda da circunferência externa:
  ```
  W > 2R  →  angle = π
  senão   →  angle = 2 × asin( W / (2R) )
  ```
- **`Angle` (modo 1)** — o valor entra em **radianos**:
  ```
  angle = min(W, 2π)
  ```
  A UI exibe graus (validação “≤ 360°”) e converte para radianos antes de preencher a
  struct; o ponto exato da conversão graus→radianos não foi isolado.
- **`Outer Arc Length` (modo 2)**:
  ```
  L ≥ 2πR  →  angle = 2π
  senão    →  angle = L / R
  ```

Depois, `0x140962E40` monta
`NDLModel::ConicalLabelParameters = {largeRadius, largeRadius − height, baselineShift, angle, flag}`
e chama `NDLModel::AddWarpGrid`.

### 5.2 Parâmetros e limites comprovados (resumo)

| Parâmetro | Domínio / limite | Origem da prova |
|---|---|---|
| `largeRadius` | `> 0` | backend `0x180028AE0` |
| `innerRadius` | `≥ 0` e `≤ largeRadius` | backend `0x180028AE0` |
| `Height` | `≤ Large Radius` | recurso `INVALID HEIGHT` + backend |
| `baselineShift` | `[0,1]`; fora → `0.5` | backend `0x180028AE0` |
| `angle` | normalizado para `(0, 2π]`; `0` → `2π` | backend `0x180028AE0` |
| `angle` — modo `Total Width` | `W > 2R` → `π`; senão `2·asin(W/2R)` | `ArtPro+.exe 0x140962170` |
| `angle` — modo `Angle` | `min(valor_rad, 2π)` | `ArtPro+.exe 0x140962170` |
| `angle` — modo `Outer Arc Length` | `L ≥ 2πR` → `2π`; senão `L/R` | `ArtPro+.exe 0x140962170` |
| `flag` up/down | `0`/`1`; `1` espelha Y | `ArtPro+.exe 0x140962E40` + `CAP-20261205-01` |
| `angle` (UI) | `≤ 360°` | recurso `INVALID ANGLE` |
| `Total Width` | `≤ 2 × largeRadius` | recurso `INVALID TOTAL WIDTH` |
| `Outer Arc Length` | `≤ 2π × largeRadius` | recurso `INVALID OUTER ARC LENGTH` |
| `segments` | `[4, 96]`, passo base 60° | backend (`π/3`, `0x60`) |
| `rows` | `[4, 97]` (mínimo 3 + 1; máximo 96 + 1) | backend |
| `columns` | `[5, 97]` (mínimo 4 + 1; máximo 96 + 1) | backend |
| Amostras (variante complexa) | `[5, 500]` | backend `0x1800219A0` |
| Defaults do diálogo | `257,12 mm` / `50 %` / `100 mm` / `200 mm`, modo `Total Width` | `CAP-20261201-09` |

---

## 6. Validação numérica contra a captura

Entrada medida em `CAP-20261201-09` (shot-11/12):

```
Total Width  = 257,12 mm
Large Radius = 200,00 mm
Height       = 100,00 mm
Baseline     = 50,00 %
```

Aplicando o modelo acima:

```
angle       = 2 × asin(257,12 / 400) = 80,0019° = 1,396296 rad
innerRadius = 200 − 100 = 100 mm
arcBaseline = (100 × 0,5 + 100) × 1,396296 = 209,444 mm
segments    = clamp(2 × ceil(80,0019 / 60), 4, 96) = 4
columns     = 5
rows        = clamp(ceil(100 / (209,444/4)), 3, 96) + 1 = clamp(2,3,96) + 1 = 4
```

Grade de origem resultante: **209,44 × 100,00 mm** — coincide exatamente com as
dimensões medidas na barra de seleção do objeto `Warp Grid` na captura (shot-13/15).
Interpretação: a barra reporta a grade de origem (retângulo plano); a grade de destino
é o setor anular correspondente. A altura `100,00` também coincide com `height`.

Observação: `2 × 200 × sin(40°) = 257,115 mm`, que arredonda para `257,12 mm`; o valor
default do diálogo corresponde a um ângulo “redondo” de 80°.

---

## 7. O que está comprovado e o que não está

### Comprovado por decompilação/desmontagem

- Assinaturas e despacho das duas variantes (simples/complexa).
- Layout de `ConicalLabelParameters` (0x38) e campos usados.
- Validação do backend, normalização de ângulo e baseline.
- Fórmulas de `arcBaseline`, `segments`, `columns`, `rows`.
- Grade de origem plana e construção polar da grade de destino.
- Ordem row-major e indexação `(row × columns + col) × 0xC0`.
- Flag `+0x30`: origem (`UI+0x28 == 1`), valores 0/1 e transformação `diag(1,−1)`.
- **Conversão dos três modos** em `ArtPro+.exe 0x140962170`:
  `2·asin(W/2R)`, `Angle` em radianos, `L/R`, com os clamps `π`, `2π`, `2π`.
- Montagem de `NDLModel::ConicalLabelParameters` em `0x140962E40`
  (`R`, `R−H`, baseline, ângulo, flag).
- `GridObject` tipo 3 e sequência de criação/inserção.
- Ponte v24: raios em metros ×1000, baseline/ângulo diretos.
- Variante complexa: chaves de `Warp.cfg`, erros 2–5, amostragem 5–500.

### Comprovado por comportamento (harness `CAP-20261205-01`)

- Casos A/B/C: ângulos `0,50536051`, `π/2` e `0,7854` rad produzem grades de
  origem `75,804`, `235,619` e `117,810` mm, respectivamente.
- `flag=1` nega `y` de todos os nós/controles; nada mais muda.
- Controles Bézier: `d = (4/3)·tan(Δ/4)·r` na tangente, resíduo `< 1e-9 mm`.
- `angle=0` → 2π; `baseline=2,0` → 0,5; `innerRadius > R` → erro 0.
- `Total Width` como corda (cota no preview + limite 2R + conferência numérica).

### Não comprovado (lacunas remanescentes)

1. **Correspondência aba ↔ `tipo`** (Conical Up/Down → 0/1). A ordem das abas foi
   provada (`0=Conical Up`, `1=Conical Down`, ... em `0x140B930F0`) e o chamador usa
   `tipo==1`; a transferência índice→`UI+0x28` não foi observada diretamente.
2. **Ponto exato da conversão graus→radianos** do modo `Angle` na UI. A fórmula do
   modo 1 trata o valor como radianos e o limite é 360°, mas o local da multiplicação
   por `π/180` não foi isolado.
3. **Persistência dos defaults**: medidos em sessão nova; o `ArtPro+.exe` **não**
   referencia `Warp.cfg` nem as chaves da variante complexa. Se os defaults são
   constantes de código ou estado de sessão/documento não foi provado.
4. **Armazenamento do modo selecionado**: a struct da UI carrega o modo em `+0x20` por
   chamada; não foi encontrada persistência em `Warp.cfg`/preferências.
5. **Nomes dos enumeradores de `CreateGridErrorType`** (códigos 0, 2, 3, 4, 5 e
   condições observadas; nomes não recuperados).
6. **Redução algébrica de `k1`/`k2`** até a regra `d=(4/3)tan(Δ/4)r`. A regra efetiva
   está provada numericamente; a equivalência formal das expressões não foi concluída.
7. **Variante complexa**: mapeamento seção ↔ linhas verticais e significado completo
   de `ComplexConicalWarpGridProperties`.
8. **`Calculate from Selection`**: lógica e condição de habilitação não investigadas.
9. **Aba “From Structural Design” (Collada)** pertence a R7, não a R1; não foi tocada.

### 7.1 Tabela de lacunas (estado final)

| Lacuna | Evidência obtida | Estado |
|---|---|---|
| Conversão `Total Width` → ângulo | `ArtProExe 0x140962170`: `2·asin(W/2R)`; casos A/B/C no harness | **comprovada** |
| Conversão `Angle` → ângulo | `ArtProExe 0x140962170`: valor em rad, clamp 2π | **comprovada** (fórmula); ponto graus→rad parcial |
| Conversão `Outer Arc Length` → ângulo | `ArtProExe 0x140962170`: `L/R`, clamp 2π | **comprovada** |
| `innerRadius = R − height` | `ArtProExe 0x140962E40` (`subsd` R−H) | **comprovada** |
| Flag up/down: origem e valores | `ArtProExe 0x140962E40`: `(tipo==1)`; efeito medido | **comprovada** |
| Aba ↔ valor de `tipo` (0/1) | ordem das abas `0=Up,1=Down` em `ArtProExe 0x140B930F0`; `tipo==1` no chamador | **parcialmente comprovada** (transferência ao `+0x28` não observada) |
| Efeito da flag na geometria | harness: nega `y` de nós/controles; resto idêntico | **comprovada** |
| Controles Bézier (`k1`/`k2`) | decomp + controles medidos: `d=(4/3)tan(Δ/4)r`, resíduo <1e-9 mm | **comprovada** (regra efetiva); redução algébrica **parcial** |
| Erros 0, 2–5 | backend simples/complexo: códigos e condições | **parcialmente comprovada** (nomes não recuperados) |
| Defaults do diálogo | `CAP-20261201-09`: 257,12 / 50 % / 100 / 200 | **comprovada** (valores); persistência **não comprovada** |
| Persistência via `Warp.cfg` | `ArtPro+.exe` não referencia `Warp.cfg`; complexo referencia | simples: **não comprovada/ausente**; complexo: **comprovada** |
| Modo selecionado persistido | modo em `UI+0x20`, por chamada | **não comprovada** |
| Variante complexa (seções/propriedades) | `0x1800219A0`: `Warp.cfg`, erros, amostragem 5–500 | **parcialmente comprovada** |
| `Calculate from Selection` | não investigado | **não comprovada** |
| Collada “From Structural Design” | fora de R1 (R7) | **fora do escopo** |

---

## 8. Suficiência para implementar R1

**Conclusão: o caminho cônico simples de R1 está suficientemente evidenciado; a
variante complexa (“From Conical Label Outline”) ainda não.**

- **Suficiente para implementar** (abas cônicas simples, modos Total Width/Angle/Outer
  Arc Length): validação, conversão dos três modos, `innerRadius = R − height`,
  contagens, grade de origem, grade de destino, flag up/down (efeito e origem no
  chamador) e criação do `GridObject` tipo 3.
- **Parcialmente evidenciada**: a variante complexa (duas paths + seções), o
  mapeamento aba↔tipo, a persistência dos defaults e o `Calculate from Selection`.
- Lacunas de nomenclatura (enum de erro) e de redução algébrica de `k1`/`k2` não
  bloqueiam a implementação, pois a regra efetiva dos controles foi medida.

Como R1 inclui a aba “From Conical Label Outline”, **R1 como um todo não deve ser
liberado ainda**. A decisão de liberar implementação é do proprietário/orquestrador;
esta missão não a toma.

Próximo passo mínimo para fechar a variante complexa:

1. Executar `Create Warp Grid` na aba “From Conical Label Outline” com duas paths
   abertas e 0/1/2 seções, medindo a grade resultante.
2. Decompilar `FUN_1800219A0` nas seções (mapeamento `ComplexConicalLabelParameters +0x20`
   → linhas verticais) e o preenchimento de `ComplexConicalWarpGridProperties`.
3. Opcional: observar na GUI qual aba define `tipo=0` e `tipo=1` (flag up/down).

---

## 9. Arquivos produzidos / alterados nesta missão

| Arquivo | Ação |
|---|---|
| `rag/evidence/F-021/ghidra/DocumentWarp__0x180028AE0.md` | novo |
| `rag/evidence/F-021/ghidra/DocumentWarp__0x1800219A0.md` | seção “Aprofundamento R1” acrescentada |
| `rag/evidence/F-021/ghidra/NDLModelLocal__0x18048F1E0.md` | novo |
| `rag/evidence/F-021/ghidra/ArtProExe__0x140962170.md` | novo — conversão dos três modos |
| `rag/evidence/F-021/ghidra/ArtProExe__0x140962E40.md` | novo — montagem de `NDLModel::ConicalLabelParameters` |
| `rag/evidence/F-021/ghidra/ArtProExe__0x140B930F0.md` | novo — ordem das abas (Up=0, Down=1) |
| `rag/evidence/F-021/behavior/RESOURCE-20261205-01.md` | novo (recurso de UI) |
| `rag/evidence/F-021/behavior/CAP-20261205-01.md` | novo — execução controlada do backend |
| `rag/evidence/F-021/behavior/harness/f021_grid_harness.cpp` / `.exe` / `cases.txt` | novos (harness e saídas) |
| `rag/evidence/F-021/manifest.json` | +5 IDs estáticos, +1 CAP e `binarios_extra` |
| `docs/reports/RE_F021_R1_CREATE_WARP_GRID.md` | este relatório (RE-02) |
| `tools/ghidra_analysis/ghidra_scripts/ProgramInfo.java` | novo (ferramenta) |
| `tools/ghidra_analysis/ghidra_scripts/DecompileRange.java` | novo (ferramenta) |

Nenhum arquivo em `src/`, `tests/` ou `CMakeLists.txt` foi alterado. `BLO-001` e o
estado `F-021 / auditor / blocked / attempt=1` permanecem intactos. Nenhum commit/push.
Nenhuma captura de GUI foi executada (o aplicativo não estava em execução); a variação
de parâmetros foi feita por execução controlada do backend (`CAP-20261205-01`).

### 9.1 Gate de evidência

```text
python scripts/gate.py --feature F-021 --stage evidence
exit=0
[GATE 0 versão] ok
[GATE 3 evidência] ok
[GATE 2 spec] ok
[GATE 2 arquitetura] ok
[GATE 4 código] ok
[GATE 5 testes] ok
[GATE 6 auditoria] REPROVADO
  - F-021-audit-20261204.md está REPROVADO
  - laudo é mais antigo que rag/evidence/F-021/manifest.json (stale)
```

O laudo anterior não foi alterado. O gate de evidência passa; a etapa de auditoria
continua reprovada e não foi reemitida.

---

## 10. Conclusão e fronteira de implementação (RE-03)

A decisão técnica está registrada em
`docs/decisions/DECISAO-IMPLEMENTACAO-F021-R1-CONICO.md`.

### 10.1 Autorizado para implementação futura (somente caminho cônico simples)

- Conversão `Total Width` (`2·asin(W/2R)`, clamp π).
- Conversão `Angle` (contrato interno em radianos, `min(valor, 2π)`).
- Conversão `Outer Arc Length` (`L/R`, clamp 2π).
- `innerRadius = largeRadius − height`, baseline fracionário e validação.
- `rows`, `columns`, `arcBaseline` e grade de origem plana.
- Grade de destino polar e controles Bézier (`d = (4/3)·tan(Δ/4)·r`).
- Espelhamento Up/Down (`flag=1` nega `y`).
- Criação do `GridObject` tipo 3 (`CreateGridObjectFromWarpGrid`).

### 10.2 Fora da autorização

- Variante complexa `From Conical Label Outline`.
- Persistência dos defaults do diálogo.
- `Calculate from Selection`.
- Associação exata aba ↔ flag (Up/Down → 0/1).
- Conversão graus→radianos da UI para `Angle` (o backend consome radianos).
- Qualquer alteração visual em `src/ui/`.
- R2–R8.

### 10.3 Estado de R1

**R1 permanece parcialmente investigado.** O caminho cônico simples está
suficientemente evidenciado para implementação futura, mas R1 como um todo **não pode
ser declarado completo** enquanto a variante complexa e os itens 10.2 não forem
resolvidos. R1–R8 continuam exigidos pela spec; esta decisão não reduz escopo, não
aprova a feature, não desbloqueia `BLO-001` e não altera
`F-021 / auditor / blocked / attempt=1`.

Nenhum código foi implementado nesta missão. Nenhum arquivo em `src/`, `tests/` ou
`CMakeLists.txt` foi alterado; nenhum commit/push foi feito.
