---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180038C50
funcao: DocumentWarp::Grid::Grid(Grid::Key)
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x18003BB30 GridFactory, 0x18003BCD0 GridFactory]
strings: []
---

# DocumentWarp::Grid::Grid(Grid::Key) — 0x180038C50

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180038C50` |
| Nome Ghidra | `DocumentWarp::Grid::Grid(Grid::Key)` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
DocumentWarp::Grid::Grid(DocumentWarp::Grid::Key) __ptr64
```

## Xrefs

- `0x18003BB30 GridFactory`
- `0x18003BCD0 GridFactory`

## Strings associadas

_Nenhum literal associado diretamente._

## Pseudocodigo / comportamento observado

```
  zeracao total (0x00..0x68).
Layout usado por GetGridNodeAt (0x180039990):
  Grid+0x00 : (tag/chave)
  Grid+0x08 : largura de linha em nos (row stride)
  Grid+0x10 : ponteiro para o vetor de GridNode (0xC0 bytes por no)
  Grid+0x18 : fim do vetor
  Grid+0x28 : dois bytes (flags)
  Grid+0x30..0x68 : shared_ptr de contorno/destino (BoundaryCompound)
Zeragem: 0x00,0x08,0x10,0x18,0x20,0x28(word),0x30..0x68.

Indexacao confirmada em 0x180039990:
  return *(Grid+0x10) + (row * *(Grid+0x08) + col) * 0xC0
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
