---
modulo: NDLModelLocal.dll
versao: 24.03.10017
endereco: 0x18048F1E0
funcao: NDLModelLocal — adaptador ConicalLabelParameters/NDLModel::WarpGrid → DocumentWarp::GetWarpGridFromParameters + CreateGridObjectFromWarpGrid
confianca: alta
sha256: 660C726E77661FE465FF9210FD1394E1CB87CB49AA3DDE58A61550C0D57315BD
xrefs: [0x1804886F0 (vtable WarpInterface+0x18), DocumentWarp!GetWarpGridFromParameters IAT 0x18056F120, DocumentWarp!CreateGridObjectFromWarpGrid IAT 0x18056F258]
strings: []
---

# NDLModelLocal — ponte de criação de grade — 0x18048F1E0

## Identidade

| Campo | Valor |
|---|---|
| Módulo | `NDLModelLocal.dll` (v24.03.10017) |
| Image base | `0x180000000` |
| Endereço | `0x18048F1E0` |
| Faixa | `0x18048F1E0`–`0x18048F51C` (0x33C bytes, `.pdata`) |
| Binário | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\NDLModelLocal.dll` |
| SHA-256 | `660C726E77661FE465FF9210FD1394E1CB87CB49AA3DDE58A61550C0D57315BD` |
| Projeto Ghidra | `NDLModelLocal_v240` (import/analyze 2026-12-05) |

## Por que este endereço importa para R1

`NDLModelLocal.dll` importa a função exportada de `DocumentWarp.dll`:

| IAT | Símbolo | Chamada |
|---|---|---|
| `0x18056F120` | `?GetWarpGridFromParameters@DocumentWarp@@YA?AV?$variant@V?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@W4CreateGridErrorType@DocumentWarp@@@std@@AEBUConicalLabelParameters@1@@Z` | `0x18048F245` |
| `0x18056F258` | `?CreateGridObjectFromWarpGrid@DocumentWarp@@YAPEAVContentObject@ArtDoc@@AEAVContent@3@AEBV?$shared_ptr@$$CBVWarpGrid@DocumentWarp@@@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@6@V?$optional@V?$TransformationBase@UMilliPointCoordinateSystem@YAGL@@@YAGL@@@6@@Z` | `0x18048F2AE`, `0x18048F595` |

A função é chamada pela interface `WarpInterface` (vtable `0x1805EEFA8`, slot `+0x18` =
`0x1804886F0`), registrada por `SetWarpInterface` em `0x18011EE2D`. Essa interface recebe
o `ConicalLabelParameters` de alto nível (0x28 bytes) e constrói a ação de documento.

## Preenchimento do `DocumentWarp::ConicalLabelParameters` (desmontagem 0x18048F206–0x18048F245)

```
; rcx = NDLModel::WarpGrid*  (entrada)
; rdx aponta para a saída variant; a struct é montada em [rsp+0x68]

movsd  xmm0, [rcx+0x30]        ; raio externo (m)
mulsd  xmm0, [0x180590068]     ; * 1000.0  → mm
movsd  [rsp+0x70], xmm0        ; ConicalLabelParameters +0x08 (largeRadius)

movsd  xmm0, [rcx+0x38]        ; raio interno (m)
mulsd  xmm0, [0x180590068]     ; * 1000.0  → mm
movsd  [rbp-0x80], xmm0        ; +0x18 (innerRadius)

movups xmm0, [rcx+0x40]        ; 16 bytes
movups [rbp-0x78], xmm0        ; +0x20 (baseline) e +0x28 (angle)

cmp    dword [rcx+0x50], 1
sete   byte [rbp-0x68]         ; +0x30 = (tipo == 1)

lea    rdx, [rsp+0x68]         ; &ConicalLabelParameters
lea    rcx, [rsp+0x50]         ; &variant de saída
call   [0x18056F120]           ; DocumentWarp::GetWarpGridFromParameters
```

Confirmado: a constante `[0x180590068]` vale `1000.0` (metros → milímetros) e os campos
`+0x20`/`+0x28` são copiados **sem** conversão (baseline fracionário e ângulo já em
radianos no modelo NDL). O campo `+0x50` (inteiro) produz a flag `+0x30 == (tipo == 1)`.

## Continuação

- Se o `variant` retorna erro, a mensagem é enviada ao `ErrorReporter` do documento
  (`0x18048F2xx`, ramo `cStack_108 == 1`).
- Se retorna grade, chama `CreateGridObjectFromWarpGrid(content, grid, nome, transformação)`
  e insere o objeto com `DocumentEdit::InsertNewObjectOnTop(..., 1)`, registrando o ID em
  um vetor (`0x18048F2AE`–`0x18048F2xx`).

## Limitações

- A conversão `Total Width`/`Angle`/`Outer Arc Length` → `+0x48` **não** ocorre nesta
  função; o valor já chega resolvido no modelo NDL. O local exato dessa conversão não foi
  identificado nesta passagem.
- O significado do inteiro `+0x50` (comparado a `1`) não foi correlacionado com a aba/preset
  da UI.
