---
modulo: ArtPro+.exe
versao: 24.03.10017
endereco: 0x140962E40
funcao: ArtProPlus — PerformWarpGridCreationOnSpecifiedLayer (monta NDLModel::ConicalLabelParameters e chama AddWarpGrid)
confianca: alta
sha256: 9D33166126305F25C50349BB881F7D9ACDC996F3C0C9181D0BE61295D70B0F03
xrefs: [0x140962FC5 chama NDLModel!AddWarpGrid(ConicalLabelParameters)]
strings: []
---

# ArtPro+.exe — montagem de `NDLModel::ConicalLabelParameters` — 0x140962E40

## Identidade

| Campo | Valor |
|---|---|
| Módulo | `ArtPro+.exe` (v24.03.10017) |
| Endereço | `0x140962E40`–`0x14096319E` |
| Binário | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\ArtPro+.exe` |
| SHA-256 | `9D33166126305F25C50349BB881F7D9ACDC996F3C0C9181D0BE61295D70B0F03` |
| Chamada externa | IAT `0x14137F4D0` = `NDLModel::AddWarpGrid(Selection, ConicalLabelParameters const&, string, string, optional<TransformationBase>)` |

## Fluxo

1. `0x140962E81` chama `0x140962170` (conversão dos modos) com `r8` = struct da UI.
2. Lê os resultados:
   - `out+0x00` = `largeRadius`
   - `out+0x08` = `height`
   - `out+0x10` = `baselineShift`
   - `out+0x20` = `angle` (radianos)
3. Lê `UI+0x28` (tipo/orientação) e calcula `flag = (tipo == 1)`.
4. Escreve `NDLModel::ConicalLabelParameters` em `[rbp+0xE0]`:

| Offset NDL | Valor | Origem |
|---|---|---|
| `+0x00` | `largeRadius` | `out+0x00` |
| `+0x08` | `largeRadius − height` | `out+0x00 − out+0x08` |
| `+0x10` | `baselineShift` | `out+0x10` |
| `+0x18` | `angle` (rad) | `out+0x20` |
| `+0x20` | `flag` (0/1) | `UI+0x28 == 1` |

5. `0x140962FC5` chama `NDLModel::AddWarpGrid`.

## Instruções-chave (desmontagem)

```
140962e86  movsd  xmm0,[rsp+0x70]          ; largeRadius
140962e8c  movaps xmm1,xmm0
140962e8f  subsd  xmm1,[rsp+0x78]          ; largeRadius - height
140962e95  movsd  xmm2,[rbp-0x70]          ; angle (out+0x20)
140962e9a  mov    ecx,[rbx+0x28]           ; tipo/orientação da UI
140962eb7  unpcklpd xmm0,xmm1
140962ebb  movups [rbp+0xe0],xmm0          ; +0x00, +0x08
140962ec2  movsd  xmm1,[rbp-0x80]          ; baseline (out+0x10)
140962ec7  unpcklpd xmm1,xmm2
140962ecb  movups [rbp+0xf0],xmm1          ; +0x10, +0x18
140962ed2  movsd  xmm0,[rbp+0x90]          ; flag (0/1)
140962eda  movsd  [rbp+0x100],xmm0         ; +0x20
140962fc5  call   [NDLModel!AddWarpGrid]
```

O cálculo da flag está em `0x140962E9A–0x140962EB1`:
`eax = (tipo == 1) ? 1 : 0` para `tipo` 0 ou 1; qualquer outro valor → 0.

## Consequência para R1

- O raio interno é `largeRadius − height` (não é um campo separado da UI).
- O ângulo já chega resolvido pela função de conversão `0x140962170`.
- A orientação up/down é um **booleano derivado do tipo**, não um parâmetro geométrico.
