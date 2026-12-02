---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180062450
funcao: DocumentWarp::GridInfoResources (lookup de propriedade do documento)
confianca: media
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180061C90 FUN_, 0x180061820 FUN_]
strings: [DocumentWarp::GridInfoResources]
---

# DocumentWarp::GridInfoResources (lookup de propriedade do documento) — 0x180062450

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180062450` |
| Nome Ghidra | `DocumentWarp::GridInfoResources (lookup de propriedade do documento)` |
| Confianca | **media** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
longlong* __cdecl FUN_180062450(ArtDoc::Document* param_1)  [nome inferido pelo literal]
```

## Xrefs

- `0x180061C90 FUN_`
- `0x180061820 FUN_`

## Strings associadas

- `DocumentWarp::GridInfoResources`

## Pseudocodigo / comportamento observado

```
  ArtDoc::Document::GetProperties(documento)            // mapa de propriedades
  procura chave de 0x1F caracteres == "DocumentWarp::GridInfoResources" (memcmp 0x1F)
  ao achar: devolve o valor (variant) e compara type_info (__std_type_info_compare)
  senao: caminho LAB_18006250e (valor nulo)

Confianca media: o literal e inequivoco, mas a funcao e um getter generico de propriedade
do documento; nao foi provado qual recurso (grade embutida no documento) ele carrega.
```

## Notas de confianca

Confianca media: o papel foi inferido de literais, vftable e ordem de chamadas; nao ha tipo/simbolo completo recuperado para todos os parametros.
