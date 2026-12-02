---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18007A3A0
funcao: DocumentWarp::WarpModule::WarpModule
confianca: media
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180064290 FUN_ (registro de fabrica de GridObject), 0x18005F630 FUN_ (registro de WarpGridWriter), 0x180064AA0 FUN_ (registro de WarpedArtWriter), ArtDoc::Module::Module]
strings: [Warp module]
---

# DocumentWarp::WarpModule::WarpModule — 0x18007A3A0

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18007A3A0` |
| Nome Ghidra | `DocumentWarp::WarpModule::WarpModule` |
| Confianca | **media** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
DocumentWarp::WarpModule::WarpModule(void) __ptr64
```

## Xrefs

- `0x180064290 FUN_ (registro de fabrica de GridObject)`
- `0x18005F630 FUN_ (registro de WarpGridWriter)`
- `0x180064AA0 FUN_ (registro de WarpedArtWriter)`
- `ArtDoc::Module::Module`

## Strings associadas

- `Warp module`

## Pseudocodigo / comportamento observado

```
  ArtDoc::Module::Module(this+0x10)
  _vbtable_ / _vftable_ ajustados
  FUN_180064290();   // registra fabricas/objetos do modulo de warp
  FUN_18005f630();   // registra WarpGridWriter (tag Esko_WarpGrid)
  FUN_180064aa0();   // registra WarpedArtWriter (tag Esko_WarpedArt)

Ponto de entrada do modulo de documento; e aqui que a leitura/escrita de Esko_WarpGrid
e Esko_WarpedArt entra no sistema de serializacao. Nome de modulo: "Warp module".
```

## Notas de confianca

Confianca media: o papel foi inferido de literais, vftable e ordem de chamadas; nao ha tipo/simbolo completo recuperado para todos os parametros.
