---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x180029A40
funcao: DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters const&)
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x180028AE0 FUN_ (implementacao)]
strings: []
---

# DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters const&) — 0x180029A40

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x180029A40` |
| Nome Ghidra | `DocumentWarp::GetWarpGridFromParameters(ConicalLabelParameters const&)` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
std::variant<std::shared_ptr<DocumentWarp::WarpGrid const>, DocumentWarp::CreateGridErrorType> __cdecl DocumentWarp::GetWarpGridFromParameters(DocumentWarp::ConicalLabelParameters const&)
```

## Xrefs

- `0x180028AE0 FUN_ (implementacao)`

## Strings associadas

_Nenhum literal associado diretamente._

## Pseudocodigo / comportamento observado

```
  FUN_180028ae0((undefined8 *)param_1, in_RDX);
  return param_1;

Variante para rotulo conico simples: devolve shared_ptr<WarpGrid> ou erro, em vez das
propriedades da grade.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
