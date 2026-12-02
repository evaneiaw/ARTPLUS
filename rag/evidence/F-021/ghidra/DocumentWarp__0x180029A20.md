---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180029A20
funcao: DocumentWarp::GetWarpGridFromParameters(ComplexConicalLabelParameters const&, ComplexConicalLabelDebugProperties&)
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x1800219A0 FUN_ (implementacao)]
strings: [DocumentWarp::GridInfoResources]
---

# DocumentWarp::GetWarpGridFromParameters(ComplexConicalLabelParameters const&, ComplexConicalLabelDebugProperties&) — 0x180029A20

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180029A20` |
| Nome Ghidra | `DocumentWarp::GetWarpGridFromParameters(ComplexConicalLabelParameters const&, ComplexConicalLabelDebugProperties&)` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
std::variant<DocumentWarp::ComplexConicalWarpGridProperties, DocumentWarp::CreateGridErrorType> __cdecl DocumentWarp::GetWarpGridFromParameters(DocumentWarp::ComplexConicalLabelParameters const&, DocumentWarp::ComplexConicalLabelDebugProperties&)
```

## Xrefs

- `0x1800219A0 FUN_ (implementacao)`

## Strings associadas

- `DocumentWarp::GridInfoResources`

## Pseudocodigo / comportamento observado

```
  FUN_1800219a0((undefined8 *)param_1, param_2, in_R8);
  return param_1;      // retorno por valor oculto (RVO): param_1 e o destination do variant

Wrapper fino: toda a construcao da grade complexa conica esta em 0x1800219A0.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
