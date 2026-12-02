---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180064A90
funcao: WarpedArtWriter::GetTagName (slot +0x08 da vftable 0x1800A2670)
confianca: media
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [vftable WarpedArtWriter @ 0x1800A2670, 0x180064AA0 FUN_ (registro do writer)]
strings: [Esko_WarpedArt]
---

# WarpedArtWriter::GetTagName (slot +0x08 da vftable 0x1800A2670) — 0x180064A90

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180064A90` |
| Nome Ghidra | `WarpedArtWriter::GetTagName (slot +0x08 da vftable 0x1800A2670)` |
| Confianca | **media** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
void __cdecl FUN_180064a90(void* this, void* out_string)
```

## Xrefs

- `vftable WarpedArtWriter @ 0x1800A2670`
- `0x180064AA0 FUN_ (registro do writer)`

## Strings associadas

- `Esko_WarpedArt`

## Pseudocodigo / comportamento observado

```
  *out = PTR_s_Esko_WarpedArt_1800a24d0;   // "Esko_WarpedArt"
  out[1] = _UNK_1800a24d8;
  return out;

Nome de elemento XML da arte deformada: "Esko_WarpedArt".
```

## Notas de confianca

Confianca media: o papel foi inferido de literais, vftable e ordem de chamadas; nao ha tipo/simbolo completo recuperado para todos os parametros.
