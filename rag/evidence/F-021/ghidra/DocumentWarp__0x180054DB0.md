---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180054DB0
funcao: DocumentWarp::IsWarpLayer
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180054AA0 GetOrCreateWarpLayer, 0x180054C40 FUN_, 0x180054CE0 FUN_, 0x1800643A0 FUN_, 0x180054D70 IsOriginalObjectsLayer]
strings: [DocumentWarp.WarpLayer]
---

# DocumentWarp::IsWarpLayer — 0x180054DB0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180054DB0` |
| Nome Ghidra | `DocumentWarp::IsWarpLayer` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
bool __cdecl DocumentWarp::IsWarpLayer(std::variant<std::shared_ptr<ArtDoc::LayerProperties>, ArtDoc::LogicalLayerExpression> const&)
```

## Xrefs

- `0x180054AA0 GetOrCreateWarpLayer`
- `0x180054C40 FUN_`
- `0x180054CE0 FUN_`
- `0x1800643A0 FUN_`
- `0x180054D70 IsOriginalObjectsLayer`

## Strings associadas

- `DocumentWarp.WarpLayer`

## Pseudocodigo / comportamento observado

```
  LayerProperties::GetProperties(...)
  memcmp da chave de 0x1F caracteres == "DocumentWarp.WarpLayer"
  __std_type_info_compare (descarta a alternativa LogicalLayerExpression)
  return true/false

Predicado usado para reconhecer a camada de warp em qualquer lugar do documento.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
