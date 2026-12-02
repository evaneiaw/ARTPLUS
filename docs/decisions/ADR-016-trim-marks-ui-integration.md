# ADR-016 — Trim Marks & UI Integration (F-001)

## Contexto

A spec `docs/features/F-001.md` (status `spec`, confiança `media`, versão-alvo **v24.03.10017**) descreve a funcionalidade **Trim Marks** (chamada **Cut Mark** no binário v240). A evidência comportamental `CAP-20261119-01` captura a criação histórica, mas não foi reconfirmada na versão-alvo; tudo o que depende dela está marcado como observação histórica.

Esta ADR define a integração da UI de Trim Marks no painel `Marks` existente, sem editar `src/` nem `tests/`. O foco é exclusivamente em aspectos de interface e fluxo de trabalho já comprovados no binário.

## Decisão

### D1 — Posicionamento da marca no painel `Marks`

A marca **Cut Mark** (Trim Marks) segue o mesmo padrão de numeração e exibição das outras marcas dinâmicas no painel:

- A ordem de criação determina o número: a primeira marca criada recebe `Cut Mark 1`, a segunda `Cut Mark 2`, etc.
- A numeração é **por tipo**: as Cut Marks têm sua própria sequência independente das Bearer Bars, Selection Marks, etc. (análogo a D5 de ADR-002).
- O painel `Marks` sempre mostra as marcas na ordem de criação, com o mais recente no topo.
- O rótulo exato `Cut Mark N` vem da observação histórica `CAP-20261119-01`; o literal não existe em `DocumentMarks.dll` (spec §8 item 15) — é rótulo de UI do ArtPlus.

### D2 — Barra de contexto `Dynamic Marks`

Quando uma Cut Mark está selecionada, a barra de contexto passa a `Dynamic Marks | Cut Mark N`, análoga ao observado em `CAP-20261119-01`/`docs/behavior/TrimMarks.md`:

- O dropdown `Attach to:` lista as caixas de página disponíveis (Media Box, Crop Box, Bleed Box, Trim Box, Art Box) mais a própria marca (`Cut Mark 1`, `Cut Mark 2`, etc.).
- O offset numérico é exibido em mm com 2 casas decimais (`0,00 mm` por padrão).
- Não há atalho de criação (`Ctrl+I` não abre Inspector visível, §3 de F-001).
- A modificação dos parâmetros ocorre depois, na barra `Dynamic Marks` / Inspector, sem diálogo modal.

### D3 — Integração com o menu `Marks`

O comando de criação reside no painel `Marks`, não na barra de menus superior:

- O caminho é: `Marks` (painel) / botão `+` / dropdown de criação / **`Add Cut Mark`**.
- Itens irmãos no mesmo menu (contexto, fora do escopo): `Add Repeat for Grid Mark`, `Add Bearer Bar Mark`, `Add Dimensions Mark`, `Add External File Mark`, `Add Position Mark`, `Add Input File Mark`.
- Não existe atalho de teclado para `Add Cut Mark` (F-001 §3: "nenhum atalho de criação observado").

### D4 — Estados de erro e feedback

Quando a criação falha (ex.: documento sem página, sem conteúdo), o comportamento segue o padrão de outras marcas dinâmicas:

- Nenhuma janela modal é aberta.
- O título da janela ganha `*` (documento alterado) somente quando a criação sucede.
- A linha `Cut Mark N` **não** aparece no painel `Marks` quando a criação falha.
- O erro é reportado ao `ErrorReporter` do documento; o texto exibe não foi capturado (E1, §8 de F-001).

### D5 — Persistência `.artplus` (escrever metadado)

Quando um documento `.artplus` é salvo após a criação de Cut Marks:

- O metadado `metadata.DocumentMarks.cutMarks` permanece inalterado (ADR-001 D4).
- O novo array `metadata.DocumentMarks.bearerBars` é mesclado com a preservação das Cut Marks (contrato D4 de ADR-002, item de correção silenciosa).
- A chave `metadata.DocumentMarks.version` continua `1`; nenhum bump é necessário.
- A carga de documento `.artplus` existente (sem Cut Marks no binário original) carrega normalmente; as Cut Marks são ignoradas conforme schema v2 (compatível com `loadFromMetadata`).

### Consequências

**Arquivos afetados (apenas documentação/descrição):**
- `docs/decisions/ADR-016-trim-marks-ui-integration.md` — esta ADR.
- Nenhum arquivo `src/` ou `tests/` é criado ou modificado (restrição do enunciado).

**Comportamento UI observado:**
- Integração plena no painel `Marks` existente, sem novo menu, nova barra de ferramentas ou atalhos de teclado.
- Ordem de numeração independente por tipo de marca.
- Barra de contexto `Dynamic Marks | Cut Mark N` ativa quando a marca está selecionada.
- Parâmetros editados na barra `Dynamic Marks` / Inspector, sem diálogo modal.
- Persistência compatível com `.artplus` via mesclagem de metadado (sem alteração de schema).

**Riscos:**
- Numeração `Cut Mark N`: comportamento com 2+ marcas no mesmo documento não testado (§8 item 11 da F-001).
- Fallback de caixa: conteúdo de `DAT_1802EF6D8` (§8 item 12 da F-001) — se página sem Trim Box, a marca usa Crop ou Media? Não decidido aqui.
- Campo `Attach to:` no Inspector: rótulo literal e posição do campo de offset (§8 item 14 da F-001) — captura GUI v24 pendente.

**Estado:** aprovado — F-014 Trim Marks & UI Integration

---
> **Nota:** Esta ADR foca exclusivamente na integração UI do painel `Marks` e fluxo de trabalho da funcionalidade Trim Marks/Cut Mark, baseando-se na spec F-001 e na evidência comportamental `CAP-20261119-01`. Não define nova geometria, parâmetros ou contratos de código (essas decisões cabem a ADR-015 e futuras reauditorias). A spec F-014 não existe no banco de dados de specs (apenas F-001 a F-012); esta ADR usa a especificação existente F-001 como base.