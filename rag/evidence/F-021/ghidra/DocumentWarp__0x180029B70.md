---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180029B70
funcao: DocumentWarp::CreateGridObjectFromWarpGrid
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x18003ECD0 GridInfoFactory, 0x18003EE90 Get, 0x180039850 GetBoundaryCompound, 0x180029AB0 FUN_, 0x18002B890 FUN_, 0x1800532B0 ValidateImportProfile]
strings: [Esko_WarpGrid]
---

# DocumentWarp::CreateGridObjectFromWarpGrid — 0x180029B70

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180029B70` |
| Nome Ghidra | `DocumentWarp::CreateGridObjectFromWarpGrid` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
ArtDoc::ContentObject* __cdecl DocumentWarp::CreateGridObjectFromWarpGrid(ArtDoc::Content&, std::shared_ptr<DocumentWarp::WarpGrid const> const&, std::basic_string<char> const&, std::optional<YAGL::TransformationBase<Milli>>)
```

## Xrefs

- `0x18003ECD0 GridInfoFactory`
- `0x18003EE90 Get`
- `0x180039850 GetBoundaryCompound`
- `0x180029AB0 FUN_`
- `0x18002B890 FUN_`
- `0x1800532B0 ValidateImportProfile`

## Strings associadas

- `Esko_WarpGrid`

## Pseudocodigo / comportamento observado

```
  FUN_180029ab0(&local_3c8) / FUN_18002b890(...) / ValidateImportProfile(...)
  GridInfoFactory(...)   + GridInfoFactory::Get()      // GridInfo a partir do WarpGrid
  FUN_180029fd0(local_178, param_1, 3)                 // cria GridObject (tipo 3)
  GetBoundaryCompound(...)                             // contorno da grade
  ArtDoc::Transformable::SetTransformation(local_3b0, pTVar14, 0)
  DocumentEdit::SetSeparationInfo(documento, ...)

Cria o objeto de grade (GridObject) a partir de um WarpGrid + nome + transformacao opcional.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
