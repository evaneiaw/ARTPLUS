---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18005EAD0
funcao: DocumentWarp::PlaceGrid
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180028960 CreateGridFromFile, 0x18003BB30 GridFactory, 0x18003BED0 WarpGridFactory, 0x18003E4B0 Smooth, 0x18003DB30 SetDestination, 0x18003F0B0 SetUri]
strings: [Artpro Warp File V1.0]
---

# DocumentWarp::PlaceGrid — 0x18005EAD0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18005EAD0` |
| Nome Ghidra | `DocumentWarp::PlaceGrid` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
ArtDoc::ContentObject* __cdecl DocumentWarp::PlaceGrid(ArtDoc::Content&, boost::filesystem::path const&, std::basic_string<char> const&, std::optional<YAGL::Anchor>, YAGL::TransformationBase<Milli> const&)
```

## Xrefs

- `0x180028960 CreateGridFromFile`
- `0x18003BB30 GridFactory`
- `0x18003BED0 WarpGridFactory`
- `0x18003E4B0 Smooth`
- `0x18003DB30 SetDestination`
- `0x18003F0B0 SetUri`

## Strings associadas

- `Artpro Warp File V1.0`

## Pseudocodigo / comportamento observado

```
  CreateGridFromFile(path)        // carrega WarpGrid do arquivo .warp/.grid
  GridFactory(...) / WarpGridFactory(...)
  Smooth(...)                     // suavizacao da grade importada
  SetDestination(...) / SetUri(...) // destino e URI de origem da grade
  DocumentEdit::SetSeparationInfo(documento, ...)
  ArtDoc::Transformable::SetTransformation(this, transformacao)
  return ContentObject

Fluxo de "colocar grade" (menu de warp): arquivo -> WarpGrid -> GridObject posicionado
com anchor + transformacao.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
