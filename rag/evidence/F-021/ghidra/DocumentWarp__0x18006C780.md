---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18006C780
funcao: DocumentWarp::ReleaseWarpedArt
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180068D00 FUN_ (enumera WarpedArt), 0x1800691F0 FUN_ (visitor de camadas), 0x180054C40 FUN_ (camada de warp)]
strings: []
---

# DocumentWarp::ReleaseWarpedArt — 0x18006C780

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18006C780` |
| Nome Ghidra | `DocumentWarp::ReleaseWarpedArt` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
std::vector<ArtDoc::ContentObject*> __cdecl DocumentWarp::ReleaseWarpedArt(ArtDoc::Content&, std::function<bool(ArtDoc::ContentObject const&)>)
```

## Xrefs

- `0x180068D00 FUN_ (enumera WarpedArt)`
- `0x1800691F0 FUN_ (visitor de camadas)`
- `0x180054C40 FUN_ (camada de warp)`

## Strings associadas

_Nenhum literal associado diretamente._

## Pseudocodigo / comportamento observado

```
Objetivo inferido (nome exportado no RTTI/simbolo): desfaz o agrupamento do warp,
devolvendo os objetos originais a arvore do documento.

  FUN_180068d00(...)                 // coleta objetos WarpedArt do Content
  FUN_1800691f0(...)                 // visita camadas/candidatos
  ArtDoc::Group::Group(pGVar10, 0x1ff)   // grupo auxiliar (tipo 0x1FF)
  DocumentEdit::ExtractObjectFromParent(...)
  DocumentEdit::InsertObjectOnTop(psVar12, grupo, true)
  DocumentEdit::Delete(pCVar4)       // remove o WarpedArt esvaziado
  return vector<ContentObject*>

O par Group(0x1FE) em WarpedArt ctor e Group(0x1FF) aqui indica dois tipos internos de
grupo: o container warp e o container temporario de release.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
