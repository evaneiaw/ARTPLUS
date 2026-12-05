---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180028AE0
funcao: DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters const&) — implementação
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180029A40 GetWarpGridFromParameters (wrapper simples)]
strings: [0x18009DA20=pi/3, 0x18009DA30=2pi]
---

# DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters const&) — 0x180028AE0

## Identidade

| Campo | Valor |
|---|---|
| Módulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereço | `0x180028AE0` |
| Nome Ghidra | `FUN_180028AE0` |
| Símbolo exportado (wrapper) | `?GetWarpGridFromParameters@DocumentWarp@@YA?AV?$variant@V?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@W4CreateGridErrorType@DocumentWarp@@@std@@AEBUConicalLabelParameters@1@@Z` (`0x180029A40`) |
| Projeto Ghidra | `DocumentWarp_v240` |
| Binário | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |
| Tamanho do corpo | 3.897 bytes (23 callees) |

## Assinatura

```
std::variant<std::shared_ptr<DocumentWarp::WarpGrid const>, DocumentWarp::CreateGridErrorType>
__cdecl DocumentWarp::GetWarpGridFromParameters(DocumentWarp::ConicalLabelParameters const&)
```

O wrapper exportado `0x180029A40` apenas repassa `(param_1, in_RDX)` para `FUN_180028AE0`
(RVO: `param_1` é o destino do `variant`). Toda a geração está em `0x180028AE0`.

## Estrutura `ConicalLabelParameters` (observada no código)

O operador de atribuição `0x1800119D0` copia 7 qwords (`0x00`–`0x37`), logo
`sizeof(ConicalLabelParameters) == 0x38`. Campos efetivamente lidos por `0x180028AE0`:

| Offset | Tipo | Uso observado |
|---|---|---|
| `+0x00` | qword | copiado, **não lido** por esta função |
| `+0x08` | `double` | `largeRadius` (mm); precisa ser `> 0` |
| `+0x10` | qword | copiado, **não lido** por esta função |
| `+0x18` | `double` | `innerRadius` (mm); precisa ser `>= 0` e `<= largeRadius` |
| `+0x20` | `double` | `baselineShift` como fração `0..1`; fora da faixa vira `0.5` |
| `+0x28` | `double` | `angle` total em **radianos**; normalizado para `(0, 2π]` |
| `+0x30` | byte | flag de construção alternativa (ver “Duas construções”) |

> A UI não possui campo “inner radius”: o raio interno é `largeRadius − height`
> (`R1` da spec usa `Height`, `Large Radius`). A validação `height <= largeRadius`
> da UI é exatamente `innerRadius >= 0`. A correspondência
> `innerRadius = largeRadius − height` é **inferência** sustentada pela geometria e
> pelas mensagens de validação, ainda não observada no chamador (ver lacunas).

## Pseudocódigo reconstruído (a partir do decompilado)

```
variant<shared_ptr<WarpGrid>, CreateGridErrorType>
GetWarpGridFromParameters(p):
    R      = p.largeRadius          # +0x08
    rInner = p.innerRadius          # +0x18
    if rInner < 0 or R <= 0 or R < rInner:
        return error(0)

    angle = p.angle                 # +0x28 (radianos)
    while angle > 2*pi: angle -= 2*pi
    while angle <= 0:   angle += 2*pi

    base = p.baselineShift          # +0x20
    if base < 0 or base > 1: base = 0.5

    height       = R - rInner
    arcBaseline  = (height*base + rInner) * angle   # comprimento de arco na linha de base

    # colunas: passo angular base de 60 graus (pi/3)
    halfSteps    = ceil(angle / (pi/3))             # 0x18009DA20 = pi/3
    segments     = clamp(2*halfSteps, 4, 96)
    columns      = segments + 1

    # linhas: células aproximadamente quadradas
    rowStepCount = ceil(height / (arcBaseline / segments))
    rows         = clamp(rowStepCount, 3, 96) + 1

    rowStep      = height / (rows - 1)              # (rows-1) usado no código

    # grade de origem (plana): x centralizado em 0, y de R até rInner
    for i in 0..rows-1:
        y = R - i*rowStep
        for j in 0..columns-1:
            x = -arcBaseline/2 + j*(arcBaseline/segments)
            sourceNode[i][j] = (x, y)
```

### Valores das constantes (lidas do binário)

| VA | Bytes | Valor | Papel |
|---|---|---|---|
| `0x18009DA20` | `65 73 2d 38 52 c1 f0 3f` | `1.0471975511965976` = π/3 | passo angular base (60°) |
| `0x18009DA28` | `00 00 00 00 00 00 10 40` | `4.0` | limite inferior de amostragem angular |
| `0x18009DA30` | `18 2d 44 54 fb 21 19 40` | `6.283185307179586` = 2π | normalização do ângulo |
| `0x18009DA38` | `18 2d 44 54 fb 21 19 c0` | `−6.283185307179586` = −2π | normalização do ângulo |
| `0x18009CC18` | `00 00 00 00 00 00 e0 3f` | `0.5` | baseline padrão / fator |
| `0x18009CC20` | `00 00 00 00 00 00 f0 3f` | `1.0` | limite superior de baseline |
| `0x18009CC28` | `18 2d 44 54 fb 21 f9 3f` | `1.5707963267948966` = π/2 | orientação da grade de destino |
| `0x18009CCE8` | `55 55 55 55 55 55 d5 3f` | `0.3333333333333333` = 1/3 | pontos de controle Bézier |
| `0x18009D6D8` | `00 00 00 00 00 00 f0 bf` | `−1.0` | sentido do eixo radial |

### Grade de destino

O código monta a grade de destino célula a célula (linhas ~263–359 do decompilado):
cada nó é obtido em coordenadas polares, com raio igual ao `y` da grade de origem e
ângulo `φ = −angle/2 + j × (angle/segments)`, distribuído de `−angle/2` a `+angle/2`.
O decompilado expressa a mesma construção como uma rotação em torno de `π/2`; a forma
acima é a que reproduz os nós medidos em `CAP-20261205-01`. Cada aresta angular é
construída como um `YAGL::Segment` (Bézier cúbica) com pontos de controle calculados a
partir de `sin/cos` de metade do passo angular; as expressões observadas no decompilado
são `k1 = ((3 − cos θ)(1 − cos θ)) / (3 sin θ)` e `k2 = (4 − cos θ)/3`.

> A construção exata da matriz de rotação/translação e dos dois pontos de controle
> está no decompilado, mas não foi reduzida a uma fórmula final verificada; o
> resultado é a grade setorial (anéis concêntricos recortados pelo ângulo total)
> vista em `CAP-20261201-09` shot-11/12.

### Duas construções (`+0x30`)

- `p[+0x30] == 0`: `WarpGridFactory(rows, columns, sourceNodes, destNodes)` — nós
  prontos, sem transformação adicional.
- `p[+0x30] != 0`: cria `Grid` de origem e de destino e aplica uma transformação
  afim com diagonal `(1, −1)` (espelhamento em Y) antes de `WarpGridFactory(src, dst)`.

Nenhuma das duas é identificada com um nome de aba/preset nesta análise.

### Retorno e erros

- Sucesso: `variant` no índice `0`, contendo `shared_ptr<WarpGrid const>`.
- Falha: `variant` no índice `1`, com `CreateGridErrorType`; observado o código `0`
  nesta função (parâmetros inválidos). A variante complexa usa `2`, `3` e `4`.
- Não há exceção lançada para parâmetros inválidos neste caminho.

## Relação com `Grid`, `GridFactory` e `WarpGridFactory`

- `GridFactory(rows, columns, vector<GridNode>&&)` grava `rows` em `Grid+0x00` e
  `columns` em `Grid+0x08` (`0x18003BCD0`, `0x1800399C0`, `0x1800398A0`).
- Os nós são preenchidos em ordem row-major, `columns` nós por linha.
- `WarpGridFactory(rows, columns, source, destination)` cria dois `Grid` e um
  `WarpGrid` (`0x18003BFA0`).

## Limitações desta evidência

1. O chamador (`NDLModelLocal.dll` `0x18048F1E0`) não é analisado neste arquivo; a
   conversão `Total Width`/`Angle`/`Outer Arc Length` → `angle` e
   `Height` → `innerRadius` foi resolvida em `ArtPro+.exe`
   (`GHIDRA-ArtProExe-0x140962170` / `-0x140962E40`) e validada em
   `CAP-20261205-01`.
2. O significado semântico da flag `+0x30` (orientação/aba) não foi correlacionado
   com a UI.
3. A fórmula fechada dos pontos de controle Bézier de destino não foi reduzida.
4. Os nomes dos enumeradores de `CreateGridErrorType` não foram recuperados (enum
   sem símbolo no binário); apenas os valores numéricos observados.
