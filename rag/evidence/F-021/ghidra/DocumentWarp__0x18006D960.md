---
modulo: DocumentWarp.dll
versao: 24.03.10017
endereco: 0x18006D960
funcao: DocumentWarp::WarpObjects
confianca: alta
sha256: 8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3
xrefs: [0x18006D960 (externo: chamado pelo modulo/acao de warp; sem caller resolvido no DLL), 0x18006F1E0 WarpedArt, 0x18006B1F0 leitura de parametros de warp, 0x180073760 FUN_ (preparo do warp), 0x180074780 FUN_ (finalizacao do warp)]
strings: [WarpObjects]
---

# DocumentWarp::WarpObjects — 0x18006D960

## Identidade

| Campo | Valor |
|---|---|
| Modulo | `DocumentWarp.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereco | `0x18006D960` |
| Nome Ghidra | `DocumentWarp::WarpObjects` |
| Confianca | **alta** |
| Projeto Ghidra | `DocumentWarp_v240` (import 2026-12-01) |
| Binario | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentWarp.dll` |
| SHA-256 | `8E52E6C0413BEE7FC213ADACA42CA8ACC0ED6F7E7DCACB5ED47B2872E657C5C3` |

## Assinatura

```
WarpActionResult __cdecl DocumentWarp::WarpObjects(ArtDoc::Content&, std::function<bool(std::shared_ptr<ArtDoc::LayerProperties> const&)> const&, bool, std::function<bool(ArtDoc::ContentObject const&)>, DocumentWarp::GridObject const&, DocumentWarp::WarpOptions const&)
```

## Xrefs

- `0x18006D960 (externo: chamado pelo modulo/acao de warp; sem caller resolvido no DLL)`
- `0x18006F1E0 WarpedArt`
- `0x18006B1F0 leitura de parametros de warp`
- `0x180073760 FUN_ (preparo do warp)`
- `0x180074780 FUN_ (finalizacao do warp)`

## Strings associadas

- `WarpObjects`

## Pseudocodigo / comportamento observado

```
Fluxo observado (pseudocodigo resumido, nomes de locais originais omitidos):

  Document::GetDocument(Content)                          // documento alvo
  DocumentEdit::LayerVisitor(local_308, param_3, param_4) // selecao de camadas/objetos
  FUN_18006b1f0(&local_240, ...)    // carrega WarpOptions/parametros (sample/epsilon/threads)
  FUN_18006cc80(local_790, param_2, &local_838)  // coleta objetos a deformar
  FUN_18006cb70(&local_820, local_790)           // monta o conjunto de objetos
  FUN_18006ab40(&local_7b0, param_6, &local_820, ..., (double)param_7[2], Content, flag)
                                                 // monta o warp (grid de destino + transformacao)
  FUN_180056a70(local_228, ...)                  // aplica warp nos objetos (CloneStrategy)
  FUN_180073760(local_518, &local_7b0, &local_738) // gera WarpGrid resultante
  local_7b8 = FUN_18008dd7c(0x3d0);              // aloca WarpedArt (0x3D0 bytes)
  DocumentWarp::WarpedArt::ctor(...)             // cria grupo WarpedArt
  FUN_180074780(local_518)                       // finaliza/limpa estado do warp
  ...
  DocumentEdit::ExtractObjectFromParent / InsertObjectOnTop / Group::AddOnTop
  return WarpActionResult

Leitura: o warp e aplicado como acao de documento (ContentAction/ActionList::DoAction
aparece em SetWarpGrid e nas rotinas chamadas), com o resultado agrupado em um
objeto WarpedArt (id de grupo 0x1FE) sobre a camada de warp.
```

## Notas de confianca

Confianca alta: nome recuperado de RTTI/export do proprio binario e comportamento confirmado no pseudocodigo decompilado desta importacao (v24.03.10017).
