---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18005F620
funcao: WarpGridWriter::GetTagName (slot +0x08 da vftable 0x1800A1B48)
confianca: media
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [vftable WarpGridWriter @ 0x1800A1B48, 0x18005F630 FUN_ (registro do writer em WarpModule)]
strings: [Esko_WarpGrid]
---

# WarpGridWriter::GetTagName (slot +0x08 da vftable 0x1800A1B48) — 0x18005F620

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18005F620` |
| Nome Ghidra | `WarpGridWriter::GetTagName (slot +0x08 da vftable 0x1800A1B48)` |
| Confianca | **media** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
void __cdecl FUN_18005f620(void* this, void* out_string)
```

## Xrefs

- `vftable WarpGridWriter @ 0x1800A1B48`
- `0x18005F630 FUN_ (registro do writer em WarpModule)`

## Strings associadas

- `Esko_WarpGrid`

## Pseudocodigo / comportamento observado

```
  *out = PTR_s_Esko_WarpGrid_1800a1b00;    // "Esko_WarpGrid"
  out[1] = _UNK_1800a1b08;                  // tamanho/segundo campo do basic_string
  return out;

Confirma que a serializacao da grade usa o nome de elemento XML "Esko_WarpGrid".
Vftable 0x1800A1B48 (WarpGridWriter) tem 24 slots; +0x08 e este provedor de tag e
+0x70 (0x1800657C0) coincide com o slot de escrita usado tambem por WarpedArtWriter.
```

## Notas de confianca

Confianca media: o papel foi inferido de literais, vftable e ordem de chamadas; nao ha tipo/simbolo completo recuperado para todos os parametros.
