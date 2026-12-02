---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18000B1E0
funcao: DocumentWarp::GridNode::GridNode(GridNode const&) / (GridNode&&)
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180038CA0 GridNode(PointBase<Milli>), chamadores: InsertColumn, Smooth, GridFactory, 0x18003B1D0, 0x18000C000, 0x180012345*]
strings: []
---

# DocumentWarp::GridNode::GridNode(GridNode const&) / (GridNode&&) — 0x18000B1E0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18000B1E0` |
| Nome Ghidra | `DocumentWarp::GridNode::GridNode(GridNode const&) / (GridNode&&)` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
DocumentWarp::GridNode::GridNode(struct DocumentWarp::GridNode const&) __ptr64
```

## Xrefs

- `0x180038CA0 GridNode(PointBase<Milli>)`
- `chamadores: InsertColumn, Smooth, GridFactory, 0x18003B1D0, 0x18000C000, 0x180012345*`

## Strings associadas

_Nenhum literal associado diretamente._

## Pseudocodigo / comportamento observado

```
Tamanho do no = 0xC0. Campos copiados:
  +0x00 : PointBase<Milli>      (24 bytes: x,y,? ) - ponto de origem
  +0x20 : optional Point        ( usado quando byte +0x40 == 1 )
  +0x48 : optional Point        ( flag em +0x68 )
  +0x70 : optional Point        ( flag em +0x90 )
  +0x98 : optional Point        ( flag em +0xB8 )

Cada no guarda 1 ponto obrigatorio + 4 pontos opcionais. Estrutura compativel com
grade de warp: ponto original e pontos de destino por estagio/derivada.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
