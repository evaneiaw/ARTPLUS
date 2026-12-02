---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180028960
funcao: DocumentWarp::CreateGridFromFile
confianca: media
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x18005EAD0 PlaceGrid]
strings: [Artpro Warp File V1.0]
---

# DocumentWarp::CreateGridFromFile — 0x180028960

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180028960` |
| Nome Ghidra | `DocumentWarp::CreateGridFromFile` |
| Confianca | **media** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
std::shared_ptr<DocumentWarp::WarpGrid const> __cdecl DocumentWarp::CreateGridFromFile(boost::filesystem::path const&)
```

## Xrefs

- `0x18005EAD0 PlaceGrid`

## Strings associadas

- `Artpro Warp File V1.0`

## Pseudocodigo / comportamento observado

```
  FUN_18000e0c0(...)   // abre/valida o arquivo
  FUN_18000c2f0(...)   // le o conteudo (formato Artpro Warp File V1.0)
  FUN_180030880(...)   // converte em WarpGrid/GridNode
  return shared_ptr<WarpGrid const>

Confianca media: a leitura do arquivo esta delegada a tres rotinas cujo contrato nao foi
decompilado em detalhe nesta passada; o literal "Artpro Warp File V1.0" (0x18009C818)
delimita o formato esperado.
```

## Notas de confianca

Confianca media: o papel foi inferido de literais, vftable e ordem de chamadas; nao ha tipo/simbolo completo recuperado para todos os parametros.
