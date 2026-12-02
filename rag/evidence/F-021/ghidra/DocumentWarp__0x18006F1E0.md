---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18006F1E0
funcao: DocumentWarp::WarpedArt::WarpedArt(shared_ptr<GridInfo const>, TransformationBase<Milli>, WarpInfo const&)
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x18006D960 WarpObjects, 0x180064880 FUN_ (WarpedArtReader)]
strings: [Esko_WarpedArt, WarpedArt]
---

# DocumentWarp::WarpedArt::WarpedArt(shared_ptr<GridInfo const>, TransformationBase<Milli>, WarpInfo const&) — 0x18006F1E0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18006F1E0` |
| Nome Ghidra | `DocumentWarp::WarpedArt::WarpedArt(shared_ptr<GridInfo const>, TransformationBase<Milli>, WarpInfo const&)` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
DocumentWarp::WarpedArt::WarpedArt(std::shared_ptr<DocumentWarp::GridInfo const>, YAGL::TransformationBase<YAGL::MilliPointCoordinateSystem> const&, DocumentWarp::WarpInfo const&) __ptr64
```

## Xrefs

- `0x18006D960 WarpObjects`
- `0x180064880 FUN_ (WarpedArtReader)`

## Strings associadas

- `Esko_WarpedArt`
- `WarpedArt`

## Pseudocodigo / comportamento observado

```
  ArtDoc::Group::Group((Group *)this, 0x1fe);   // tipo de grupo do WarpedArt
  ... armazena shared_ptr<GridInfo>, TransformationBase e WarpInfo
  vtable(s): ListItem<ArtDoc::ContentObject> + Visitable

Estrutura: o objeto deformado e um Group (0x1FE) que carrega (a) o GridInfo com a
grade usada, (b) a transformacao aplicada (TransformationBase<Milli>) e (c) WarpInfo
(parametros do warp). E esse par GridInfo+transformacao que a serializacao Esko_WarpedArt
grava.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
