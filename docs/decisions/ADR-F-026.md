---
id: ADR-F-026
feature: F-026
status: aprovado
data: 2026-12-03
versao_ref: 24.03.10017
---

# ADR-F-026 — LayoutEngine (Layout e Marcas)

Estado: aprovado

## Contexto

A spec `docs/features/F-026.md` (`status: spec`, `confianca: alta`, `versao_ref: 24.03.10017`)
descreve o processamento de layout e aplicação de marcas pelo módulo `LayoutEngine.dll`
no ArtPlus v24.03.10017. A evidência cobre 4 funções estáticas em Ghidra (`ApplyBleedOnGridLayout`,
`ClassicFillSheet`, `ClassicMinimalLayouts`, `GenerateBleedLayout`) e 1 evideência comportamental
(`CAP-20261121-03`) que valida os fluxos de criação de cotas e dimensões (`Add Dimensions`,
`Add Dimensions Mark`).

## Decisão

O módulo `LayoutEngine.dll` proverá as seguintes responsabilidades de layout ao ArtPlus:

1. **`ApplyBleedOnGridLayout`** — Aplicar bleed (largura de impressão) ao layout usando
   `GridParameters` e `VectorPath::Transform`. Decorado pelo dispatch legado
   (`0x1800717f4` → `0x18007e8ac`). Evidência: GHIDRA-LayoutEngine-0x180009fc0, CAP-20261121-03.
2. **`ClassicFillSheet`** — Implementar preenchimento de folhas com dados de marca.
   Parte do fluxo normal de criação de marcas. Evidência: GHIDRA-LayoutEngine-0x180025820.
3. **`ClassicMinimalLayouts`** — Implementar layouts minimamente preenchidos para validação.
   Parte do fluxo normal de criação de marcas. Evidência: GHIDRA-LayoutEngine-0x1800261f0.
4. **`GenerateBleedLayout`** — Implementar geração de layout com bleed.
   Parte do fluxo normal de criação de marcas. Evidência: GHIDRA-LayoutEngine-0x180022600.

As operações comportamentais validadas (`CAP-20261121-03`) são:

- **Fluxo A** — `Prepress > Add Dimensions` cria cota atômica (1 undo) em camada própria com
  separação `#5` (`Dimensions and text`). Objeto persistido em `Esko_DimensionObject`.
- **Fluxo B** — `Marks > + > Add Dimensions Mark` usa a `Trim Box` como referência para marca
  da página (`210,00 mm × 297,00 mm`), criando camadas dinâmicas (`Dynamic M... | Legend` →
  `Dimensions ...`) e registro no painel `Marks`.

O `status` atual de F-026 está `spec` (especificação documentada) mas **nenhuma implementação
C++ ainda foi escrita** (`src/` não declara arquivos novos para LayoutEngine). A próxima fase
é **Arquitetura** (concluída nesta ADR) seguida por **Implementação** e **Testes**.

## Consequências

- A implementação deve seguir as assinaturas observadas nas funções Ghidra
  (`ApplyBleedOnGridLayout(LayoutEngine * this)`, etc.) sem adicionar lógica de UI.
- Gaps de UI (campos editáveis, valores numéricos de enum) ficarão como `Em aberto` na spec
  F-026, pendendo para captura comportamental posterior.
- O pipeline deve avançar para a fase `implementacao` apenas após confirmação de build.

## Alternativas consideradas

- **Não implementar**: deixaria o pipeline bloqueado indefinitely; não recomendado.
- **Implementar apenas o fluxo A**: cobriria a cotação básica, mas deixaria marcas de página
  sem suporte (feature incompleta vs concorrentes ArtPro+).

## Rastreabilidade

| Evidência | Referência |
|---|---|
| `GHIDRA-LayoutEngine-0x180009fc0` | `ApplyBleedOnGridLayout` |
| `GHIDRA-LayoutEngine-0x180025820` | `ClassicFillSheet` |
| `GHIDRA-LayoutEngine-0x1800261f0` | `ClassicMinimalLayouts` |
| `GHIDRA-LayoutEngine-0x180022600` | `GenerateBleedLayout` |
| `CAP-20261121-03` | Fluxos comportamentais (dimensionamento/marcas) |
| `docs/features/F-026.md` | Especificação funcional (status: spec) |
| `rag/evidence/F-026/manifest.json` | Binário SHA256, versao 24.03.10017 |
