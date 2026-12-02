---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18003A8F0
funcao: DocumentWarp::SetWarpGrid
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180042A00 GetGridInfo, 0x18003F020 GetWarpGrid, 0x180039980 GetDestination, 0x180039850 GetBoundaryCompound, 0x18003A500 FUN_, 0x180039DD0 FUN_]
strings: []
---

# DocumentWarp::SetWarpGrid — 0x18003A8F0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18003A8F0` |
| Nome Ghidra | `DocumentWarp::SetWarpGrid` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
void __cdecl DocumentWarp::SetWarpGrid(ArtDoc::Content&, std::function<bool(DocumentWarp::GridObject const&)> const&, std::shared_ptr<DocumentWarp::WarpGrid const> const&)
```

## Xrefs

- `0x180042A00 GetGridInfo`
- `0x18003F020 GetWarpGrid`
- `0x180039980 GetDestination`
- `0x180039850 GetBoundaryCompound`
- `0x18003A500 FUN_`
- `0x180039DD0 FUN_`

## Strings associadas

_Nenhum literal associado diretamente._

## Pseudocodigo / comportamento observado

```
  ArtDoc::SimpleVisitor<GridObject> + Content::Accept(...)  // varre GridObjects
  para cada GridObject:
    FUN_18003a500(local_150, this, param_3)     // calcula novo GridInfo
    ContentAction::ctor(...) + ActionList::DoAction(...)   // aplica via undo/acao
    GridObject::GetGridInfo(this) -> GridInfo::GetWarpGrid
    Grid::GetBoundaryCompound(...) -> FUN_18003ae70(...)   // atualiza contorno origem
    WarpGrid::GetDestination -> Grid::GetBoundaryCompound -> FUN_18003ae70(...) // destino

Troca a grade de todos os GridObjects filtrados, atualizando contornos de origem e
destino dentro de uma ContentAction (portanto reversivel por undo).
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
