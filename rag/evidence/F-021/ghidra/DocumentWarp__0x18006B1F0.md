---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18006B1F0
funcao: DocumentWarp::(leitura de WarpOptions/parametros de warp, nome nao recuperado)
confianca: media
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x18006D960 WarpObjects]
strings: [WarpObjects, WarpSampleDistance, WarpEpsilonDistance, MinimumImageResolution, CreateCompoundFromWarpGrid, ExecuteInMultipleThreads]
---

# DocumentWarp::(leitura de WarpOptions/parametros de warp, nome nao recuperado) — 0x18006B1F0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18006B1F0` |
| Nome Ghidra | `DocumentWarp::(leitura de WarpOptions/parametros de warp, nome nao recuperado)` |
| Confianca | **media** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
void* __cdecl FUN_18006b1f0(void* out_params, void* in_defaults)  [nome nao recuperado]
```

## Xrefs

- `0x18006D960 WarpObjects`

## Strings associadas

- `WarpObjects`
- `WarpSampleDistance`
- `WarpEpsilonDistance`
- `MinimumImageResolution`
- `CreateCompoundFromWarpGrid`
- `ExecuteInMultipleThreads`

## Pseudocodigo / comportamento observado

```
Defaults gravados antes de ler as chaves:
  out[0x08] = 0x3F50624DD2F1A9FC   // double 1e-3
  out[0x18] = 0x4072C00000000000   // double 300.0
  out[0x20] = 2                    // contagem (threads/etapas)
  out[0x28] = 0x4072C00000000000   // double 300.0
  out[0x30..0x31] = bits booleanos; out[0x33] = 0

Chaves lidas (std::map<string, variant> a partir de %APPDATA%,
ExtraBoostFilesystem::UserApplicationDataDirectory):
  "WarpObjects"                -> out[0x00]
  "WarpEpsilonDistance"        -> out[0x08]
  "WarpSampleDistance"         -> out[0x10]
  "MinimumImageResolution"     -> out[0x28]
  "CreateCompoundFromWarpGrid" -> out[0x30]  (bool)
  "ExecuteInMultipleThreads"   -> out[0x31]  (bool)

Numeros de F-021: WarpEpsilonDistance default 1e-3 (unidade do sistema: mm),
MinimumImageResolution default 300 (dpi). Confianca media porque a associacao
chave->offset vem da ordem das chamadas FUN_180068b10, nao de tipos recuperados.
```

## Notas de confianca

Confianca media: o papel foi inferido de literais, vftable e ordem de chamadas; nao ha tipo/simbolo completo recuperado para todos os parametros.
