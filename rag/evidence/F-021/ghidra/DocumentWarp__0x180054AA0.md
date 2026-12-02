---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180054AA0
funcao: DocumentWarp::GetOrCreateWarpLayer
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180054580 FUN_, 0x1800548C0 FUN_, 0x180054DB0 IsWarpLayer]
strings: [Warp Layer, DocumentWarp.WarpLayer]
---

# DocumentWarp::GetOrCreateWarpLayer — 0x180054AA0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180054AA0` |
| Nome Ghidra | `DocumentWarp::GetOrCreateWarpLayer` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
std::shared_ptr<ArtDoc::LayerProperties> __cdecl DocumentWarp::GetOrCreateWarpLayer(ArtDoc::Document&, std::basic_string<char> const&)
```

## Xrefs

- `0x180054580 FUN_`
- `0x1800548C0 FUN_`
- `0x180054DB0 IsWarpLayer`

## Strings associadas

- `Warp Layer`
- `DocumentWarp.WarpLayer`

## Pseudocodigo / comportamento observado

```
  Document::GetAllLayers / GetLayers           // procura camada existente
  IsWarpLayer(variant<shared_ptr<LayerProperties>, LogicalLayerExpression>)  // teste
  se nao existe: Document::AddLayer(...)       // cria a camada de warp
  FUN_18002b2f0(...)/FUN_180053610(...)        // configura propriedades (tag "Warp Layer")

A camada e identificada pelo nome "Warp Layer" e pela propriedade
"DocumentWarp.WarpLayer"; o nome recebido por parametro permite uma camada por warp.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
