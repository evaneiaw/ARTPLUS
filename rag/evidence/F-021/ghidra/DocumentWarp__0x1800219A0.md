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
