---
modulo: ArtPro+.exe
versao: 24.03.10017
endereco: 0x140B930F0
funcao: ArtProPlusView — criação das abas do diálogo Create Warp Grid
confianca: alta
sha256: 9D33166126305F25C50349BB881F7D9ACDC996F3C0C9181D0BE61295D70B0F03
xrefs: []
strings: [:/CreateWarpGrid/WarpGrid_ConicalDown.png, :/CreateWarpGrid/WarpGrid_ConicalUp.png, :/CreateWarpGrid/WarpGrid_ComplexConical.png, :/CreateWarpGrid/WarpGrid_StructuralDesign.png]
---

# ArtPro+.exe — abas do `Create Warp Grid` — 0x140B930F0

## Identidade

| Campo | Valor |
|---|---|
| Módulo | `ArtPro+.exe` (v24.03.10017) |
| Endereço | `0x140B930F0`–`0x140B936E3` |
| Binário | `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\ArtPro+.exe` |
| SHA-256 | `9D33166126305F25C50349BB881F7D9ACDC996F3C0C9181D0BE61295D70B0F03` |

## Ordem de inserção das abas (desmontagem)

Chamadas `addTab` (`[0x14138BC48]`) com o índice em `edx`:

| Instrução | Ícone | Índice `edx` | Aba (tooltip de recurso) |
|---|---|---|---|
| `0x140B932E1` | `WarpGrid_ConicalDown.png` | `1` | `Conical Down Label` |
| `0x140B9334A` | `WarpGrid_ConicalUp.png` | `0` | `Conical Up Label` |
| `0x140B933B3` | `WarpGrid_ComplexConical.png` | `2` | `From Conical Label Outline` |
| `0x140B9341F` | `WarpGrid_StructuralDesign.png` | `3` | `From Structural Design` |

Como `ConicalDown` é inserida primeiro no índice 1 e `ConicalUp` depois no índice 0,
a ordem final visível é:

```
0 = Conical Up Label
1 = Conical Down Label
2 = From Conical Label Outline
3 = From Structural Design
```

A primeira aba (índice 0) é a selecionada por default — coerente com a captura
`CAP-20261201-09` (primeiro pictograma ativo).

## Relação com a flag up/down

- O chamador `0x140962E40` lê `UI+0x28` e faz `flag = (tipo == 1)`.
- A ordem provada acima mostra `Conical Up = 0` e `Conical Down = 1`.
- Se `UI+0x28` recebe o índice da aba, então:
  - `Conical Up` → `flag 0` (sem espelhamento);
  - `Conical Down` → `flag 1` (espelhamento em Y).
- A transferência índice-da-aba → `UI+0x28` **não** foi observada diretamente;
  a correspondência acima é a única compatível com a ordem provada e com o
  `comparação == 1` do chamador.
