---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x1800219A0
funcao: DocumentWarp::GetWarpGridFromParameters (impl. ComplexConicalLabelParameters)
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180029A20 GetWarpGridFromParameters (wrapper variant)]
strings: [CreateCompoundsForCreateWarpGrid, DistanceBetweenSamplePoints, FitGridOnOriginalPaths, GridInfoResources]
---

# DocumentWarp::GetWarpGridFromParameters (impl. ComplexConicalLabelParameters) — 0x1800219A0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x1800219A0` |
| Nome Ghidra | `DocumentWarp::GetWarpGridFromParameters (impl. ComplexConicalLabelParameters)` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
std::variant<DocumentWarp::ComplexConicalWarpGridProperties, DocumentWarp::CreateGridErrorType> (impl.) __cdecl(ComplexConicalLabelParameters const&, ComplexConicalLabelDebugProperties&)
```

## Xrefs

- `0x180029A20 GetWarpGridFromParameters (wrapper variant)`

## Strings associadas

- `CreateCompoundsForCreateWarpGrid`
- `DistanceBetweenSamplePoints`
- `FitGridOnOriginalPaths`
- `GridInfoResources`

## Pseudocodigo / comportamento observado

```
Rotulo de estagio (instrumentacao de desempenho) presente na funcao:
  s_CreateCompoundsForCreateWarpGrid_18009d448  -> FUN_18001cfb0(local_3d0, &local_380)
  s_DistanceBetweenSamplePoints_18009d470       -> usado no calculo de passo da grade
  s_FitGridOnOriginalPaths (0x18009D4C0)        -> FUN_180009500(&local_2e0, "FitGridOnOriginalPaths", 0x16)

Chamadas de dominio observadas (via xrefs): YAGL::GetSubpaths, YAGL::Segment,
YAGL::GetBeginPoint/GetEndPoint, YAGL::GetDistance, YAGL::IsClosed,
YAGL::CompoundFactory, YAGL::CreateCompoundFromSubpath, YAGL::append_v3, YAGL::convert,
Grid::GetRowCount/GetColumnCount/GetGridNodeAt, Grid::GetDestination, ceil().

Leitura: e o gerador de grade para rotulos conicos complexos. A grade e amostrada ao longo
dos paths originais (DistanceBetweenSamplePoints), ajustada aos paths
(FitGridOnOriginalPaths) e cada celula vira um GridNode; os compostos de destino sao
criados por CreateCompoundFromSubpath. Retorna variant<ComplexConicalWarpGridProperties,
CreateGridErrorType>, ou seja, ou as propriedades da grade gerada ou um codigo de erro.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).

## Aprofundamento R1 (2026-12-05)

Releitura integral de `0x1800219A0` (8.831 bytes; o arquivo
`tools/ghidra_analysis/DocumentWarp_v240/decompiled_core/1800219a0_FUN_1800219a0.c`
tem 1.286 linhas) para o requisito R1.

### Configuração lida de `%APPDATA%/Warp.cfg`

A função monta o caminho com `ExtraBoostFilesystem::UserApplicationDataDirectory()`
+ `"Warp.cfg"` e lê as chaves abaixo por `FUN_180019680`:

| Chave | Tipo | Default inicial observado |
|---|---|---|
| `CreateCompoundsForCreateWarpGrid` | bool | `true` (`local_948[0] = 1`) |
| `DistanceBetweenSamplePoints` | double | — (lida por `FUN_180028740`; se ausente, `local_7d8[0] = 0`) |
| `UseSmoothenedPaths` | bool | `true` (`local_93e[0] = 1`) |
| `UseOvershootPaths` | bool | `true` (`local_93f = 1`) |
| `FitGridOnOriginalPaths` | bool | `false` (`local_940 = 0`) |

Essas chaves **não** são parâmetros do diálogo `Create Warp Grid`; são preferências
de usuário. A função simples (`0x180028AE0`) não as lê.

### Entrada

`ComplexConicalLabelParameters` (cópia em `0x180010B50`): dois `shared_ptr` de
subpath em `+0x00`/`+0x10`, vetor de seções em `+0x20`..`+0x30` (elementos de
`0x40` bytes) e um campo em `+0x38`. A função recebe também
`ComplexConicalLabelDebugProperties&`.

### Validação e códigos de erro observados

| Código | Condição observada |
|---|---|
| `2` | falha de comprimento/ajuste de seção (`local_808[0] == 1`) |
| `3` | contagem/inicialização das subpaths inválida (`GetSubpaths` ≠ 1 ou path fechado sem `FUN_180023EF0`) e divergência de smoothness entre as duas paths |
| `4` | interseção/ordem inválida dos pontos (detecção em `local_938`) |
| `5` | distância entre paths acima do limite (`GetDistance > dVar3`) |

Os erros são devolvidos no `variant` (índice `1`), não por exceção.

### Amostragem e contagem de nós

```
sampleDist = config(DistanceBetweenSamplePoints)
samples    = ceil(pathLength / sampleDist)
samples    = clamp(samples, 5, 500)          # 0x0x5 e 0x1F4 no decompilado
```

O limite `5..500` foi lido nas linhas 714–732 do decompilado (`local_8d0 = 5`,
`local_900 = 0x1F4`, com os dois testes de faixa). O passo angular/paramétrico
correspondente é derivado do comprimento total.

### Construção

- Converte as subpaths em compostos (`YAGL::CreateCompoundFromSubpath`,
  `CompoundFactory`) quando `CreateCompoundsForCreateWarpGrid` está ligado.
- `FUN_18001F670` amostra a path; `FUN_180021250`/`FUN_1800215D0` interpolam
  nós intermediários.
- `FitGridOnOriginalPaths == false` usa os nós amostrados diretos; `true` combina
  os nós ajustados com os originais (`FUN_180021250`).
- Monta a grade e devolve `ComplexConicalWarpGridProperties` (grids/compostos de
  origem e destino, além dos limites `local_868`/`local_858`).

### Limitações

- Não foi provada a semântica exata de cada campo de
  `ComplexConicalWarpGridProperties`.
- O valor numérico real de `DistanceBetweenSamplePoints` depende de
  `%APPDATA%\Warp.cfg`; não há `Warp.cfg` nesta máquina, então o default efetivo
  não foi medido em runtime.
- A correspondência entre as seções (`+0x20`) e as linhas verticais descritas nas
  mensagens de UI não foi decompilada linha a linha.
