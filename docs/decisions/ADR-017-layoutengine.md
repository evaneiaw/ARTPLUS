---
id: ADR-017
feature: F-017
titulo: LayoutEngine — backend estático e limitação de licença (sem UI)
status: aprovado
data: 2026-12-01
versao_ref: 24.03.10017
autor: arquitetura
---

# ADR-017 — LayoutEngine: backend estático e limitação declarada (F-017)

## Contexto

A referência desta decisão é o par **spec `docs/features/F-017.md` (`id: F-017`,
`versao_ref: 24.03.10017`) + esta ADR (`id: ADR-017`, `feature: F-017`, `status: aprovado`)**.
O vínculo está no frontmatter dos dois arquivos e é checado por
`python scripts/gate.py --feature F-017 --stage adr`.

A versão anterior deste arquivo declarava `status: Approved` (inglês, rejeitado pelo gate, que
exige `aprovado`/`implementado`) e afirmava "Implement LayoutEngine.dll with 7 backend functions",
ou seja, **apresentava F-017 como funcionalidade implementada**. As evidências abaixo mostram que
essa afirmação não se sustenta: o que existe em `src/prepress/LayoutEngine.h/.cpp`
(`.h:45-70`, `.cpp:30-68`) é scaffolding declarado — os cinco métodos `bool` devolvem `false`
(`.cpp:38,44,50,61,67`), os dois `void` são no-op com `TODO(F-017)` (`.cpp:30-33,53-56`) e
`LoadLayoutMarks()` **não** marca estado válido —, e a semântica real de grade/layout no original é
**condicionada a licença não adquirida**.

O contrato do stub honesto é fixado pelo teste `LayoutEngineF017Tests`
(`tests/unit/test_layoutengine_f017.cpp`, 5 slots, 40 `QCOMPARE`):
`layoutMarksDefaultAndSetValid_F017`, `stubsReturnFalseInDefaultState_F017`,
`loadLayoutMarksDoesNotValidate_F017`, `constructorIdempotentAndRepeatedCallsStayFalse_F017`,
`voidMethodsHaveNoObservableStateChange_F017`. Nenhum slot aceita sucesso falso; esse é o contrato
medido nesta ADR.

Evidências que sustentam esta ADR (medidas, caminho + hash no próprio documento):

| Evidência | O que prova |
|---|---|
| `rag/evidence/F-007/rea/LayoutEngine_steprepeat_strings.md` §1.1-§1.3 (SHA-256 `7BB0ACD6…97A5`) | `LayoutEngine.dll` importa 17 DLLs e **nenhuma** de UI (`USER32`, `GDI32`, `COMCTL32`, `Qt6*`, MFC ausentes): o binário não constrói diálogo. `Make Grid`/`Spacing`/`Margin`/`Preview`/`Trap` = 0 ocorrências. |
| idem §2 | Não existe RTTI com `StepRepeat`, `MakeGrid`, `Dialog`, `Panel`, `Inspector`, `Wizard`, `Command`, `Ui`/`UI`. Existe `LayoutEngine::MakeGridLayout`, `ManualLayoutEngine::GenerateBleedLayout`, `NestingSheetGenerator::*`, `SeamlessRepetitionOptions`. |
| idem §3 | A superfície real de parâmetros é `GridParameters@LayoutParameters` (`GetCellSizeX/Y`, `GetCellNumbersX/Y`, `GetCellGapX/Y`, `GetCellRotation`, `GetBleed`, `GetHeadTurn`, `GetStagger*`, `GetGridSizeX/Y`, etc.) + `RunlistItem` (handle one-up + contagem). |
| idem §5.2 | `PLACED ART INSPECTOR/MAKE GRID DISABLED DUE TO LICENSE` = *"Making a grid requires an ArtPro+ Advanced or ArtPro+ Layout license."* |
| idem §5.3 (`GRID INSPECTOR/GRID LAYOUT/INSUFFICIENT LICENSE`) e §5.4 (`LAYOUT INSPECTOR/GRID LAYOUT/INSUFFICIENT LICENSE`) | *"Editing grid and layout properties requires an ArtPro+ Advanced or ArtPro+ Layout license."* — a edição de grade/layout é gated na própria UI do original. |
| idem §5, §6 | As chaves de UI (`MENU/PREPRESS/MAKE GRID`, `GRID INSPECTOR/*`, `LAYOUT INSPECTOR/*`) vivem em `Contents/Resources/*.lproj/*.strings` e em `ArtPro+.exe`; **0 ocorrências** em `LayoutEngine.dll`. Não existe diálogo "Make Grid": o comando executa a ação e a parametrização é feita por Grid/Layout Inspector. |
| `docs/agents/BLOQUEIOS.md` BLO-008 (ACEITO pelo proprietário em 2026-12-01) | `CAP-20261201-01` mediu o item `Make Grid` com `IsEnabled=False` em todos os contextos; depende de licença ArtPro+ Advanced/Layout não adquirida. Decisão do proprietário: **não implementar**. |
| `rag/evidence/F-017/manifest.json` + `CAP-20261129-01` | O único artefato comportamental de F-017 resolve por fallback para `docs/behavior/CAP-20261129-01.md`, que **não é captura**: 4 linhas sobre token de auditoria, sem screenshots, sem `shots`, sem exploração de menus/painéis/UIA; cita `F-017-audit-20261127.md` (inexistente) e conclui "Estado comprovado: auditado" (falso). A spec o classifica como **evidência fraca** (`docs/features/F-017.md:58,194-195,256-260`) e `rag/evidence/F-017/behavior/` está ausente. Portanto: a **ausência de UI de layout na v24.03.10017 não está confirmada por captura válida** — é ressalva (R1 do laudo `docs/audit/F-017-audit-20261201-r1.md`). O que sustenta a ausência de UI **no clone** é o código (nenhum `QWidget`/`QDialog`/`QMenu`/`QAction` em `src/prepress/LayoutEngine.h/.cpp`), não o CAP. |

A lei de interface do projeto (`AGENTS.md`, LEI MÁXIMA) proíbe criar, mover ou reestilizar
controles. Esta ADR, portanto, **não autoriza UI nova** e não promove stub a funcionalidade.

## Decisão

### D1 — Escopo real de F-017: backend estático declarado, não funcionalidade concluída

F-017 cobre **apenas** a declaração do backend em `src/prepress/LayoutEngine.h/.cpp`, com as 7
funções exportadas mapeadas por nome para as 7 entradas estáticas de `LayoutEngine.dll`. Nada
além disso está implementado. Estado medido no código nesta data (reemissão r1, 2026-12-01):

| Função (`src/prepress/LayoutEngine.h:52-58` / `.cpp:30-68`) | Comportamento real hoje |
|---|---|
| `ExportLayout()` | `void` no-op com `TODO(F-017)` (`.cpp:30-33`) — sem contrato de destino |
| `ParseLayoutMarks()` | `return false` com `TODO(F-017)` (`.cpp:35-39`) |
| `ApplyLayoutMarks()` | `return false` com `TODO(F-017)` (`.cpp:41-45`) — não recebe documento |
| `GenerateLayoutGraph()` | `return false` com `TODO(F-017)` (`.cpp:47-51`) |
| `RenderLayout()` | `void` no-op com `TODO(F-017)` (`.cpp:53-56`) |
| `SaveLayoutMarks()` | `return false` com `TODO(F-017)` (`.cpp:58-62`) — não grava arquivo |
| `LoadLayoutMarks()` | `return false` com `TODO(F-017)` (`.cpp:64-68`) — **não** lê arquivo e **não** marca `s_marks` válido |

Regra dura: **nenhuma dessas funções pode ser promovida a `implementado` enquanto não houver
evidência de semântica**. `return false` é falha explícita (correta para stub) e `return true`
seria sucesso falso; nenhum dos dois é implementação (§6 de `AGENTS.md`: "função que finge
funcionar não é [aceitável]"). A ausência de parâmetro `Document&`/`Page&` já mostra que o
contrato atual não consegue produzir efeito no documento — é assinatura de stub, não de motor.
O contrato acima é o que `LayoutEngineF017Tests` verifica nos 5 slots (`.cpp` estados default,
`LoadLayoutMarks` sem efeito observável, construtor idempotente, `void` sem mudança de estado).

### D2 — Limitação bloqueante: semântica de grade/layout depende de licença não adquirida

O motor de grade do original (`LayoutEngine::MakeGridLayout` `0x18000c1f0` e satélites
`MakeSimpleGridLayout`, `ApplyStaggerOnGridLayout`, `ApplyBleedOnGridLayout`,
`ApplyHeadTurnOnGridLayout`, `ApplyPartialLabelStaggerOrContinuousPrintingOnGridLayout`,
`FetchGridStationLayoutList`, `GetGridBoxForPartialLabel`) consome `GridParameters` e produz
estações/one-ups. A **entrada de usuário** correspondente está desabilitada por licença na
v24.03.10017 (BLO-008, `CAP-20261201-01`: `Make Grid` `IsEnabled=False` em todos os contextos;
mensagem `... requires an ArtPro+ Advanced or ArtPro+ Layout license`). Sem a licença,
**nenhum estado de UI habilitado foi observado**, e portanto não há como medir:
valores default dos campos, ordem de aplicação stagger/head turn/bleed, efeito de
`Clip bleed at`/`Clip overlaps at`, e o resultado materializado da grade.

Consequência normativa: os parâmetros de grade **não** podem ser implementados por inferência a
partir dos nomes decorados dos getters. Nome de getter prova existência do campo, não sua
semântica (unidade, sinal, interação), e a própria evidência classifica esse vínculo como
confiança **média** (§10 do documento de triagem).

### D3 — UI não implementada e não autorizada nesta fase

Não existe UI de Layout/Make Grid/Grid Inspector no ArtPlus, e esta ADR não a autoriza:

- `CAP-20261129-01` (único CAP de F-017) é **fraco e não é captura** (sem screenshots; texto
  sobre token de auditoria). Ele **não** confirma ausência de UI de layout no original: a ausência
  na v24.03.10017 é **não confirmada por captura válida** (R1). A ausência de UI **no clone** é
  fato de código, verificável sem CAP.
- As chaves `GRID INSPECTOR/*` e `LAYOUT INSPECTOR/*` existem no original, mas o *estado habilitado*
  delas está condicionado a licença (§5.3/§5.4 da triagem) — que não temos.
- Criar `GvvLayoutPlugin`, `GvvLayoutResultPane` ou equivalente (mencionados na spec §Saída) seria
  **invenção de UI** sem CAP positivo e violaria a LEI MÁXIMA. Fica fora do escopo.

### D4 — Mapeamento binário → ArtPlus

| Função (Ghidra, v24.03.10017) | Classe/método ArtPlus | Observação |
|---|---|---|
| `ExportLayout` (export F-017, `GHIDRA-LayoutEngine-0x180000000`) | `LayoutEnginePlugin::ExportLayout()` | stub `void` no-op; sem contrato de destino |
| `ParseLayoutMarks` (`GHIDRA-LayoutEngine-0x180001000`) | `LayoutEnginePlugin::ParseLayoutMarks()` | stub `false`; `LayoutMarks` só tem flag `m_valid` |
| `ApplyLayoutMarks` (`GHIDRA-LayoutEngine-0x180063000`) | `LayoutEnginePlugin::ApplyLayoutMarks()` | stub `false`; não recebe documento |
| `GenerateLayoutGraph` (`GHIDRA-LayoutEngine-0x18007c000`) | `LayoutEnginePlugin::GenerateLayoutGraph()` | stub `false`; sem tipo de grafo/contorno |
| `RenderLayout` (`GHIDRA-LayoutEngine-0x18007e000`) | `LayoutEnginePlugin::RenderLayout()` | stub `void` no-op; sem superfície de render |
| `SaveLayoutMarks` (`GHIDRA-LayoutEngine-0x180082000`) | `LayoutEnginePlugin::SaveLayoutMarks()` | stub `false`; não grava arquivo |
| `LoadLayoutMarks` (`GHIDRA-LayoutEngine-0x180083000`) | `LayoutEnginePlugin::LoadLayoutMarks()` | stub `false`; não lê arquivo |
| `LayoutEngine::MakeGridLayout` `0x18000c1f0` + satélites (§4 da triagem F-007) | **não mapeado** — nenhum método ArtPlus | bloqueado por D2 (licença/semântica) |
| `GridParameters@LayoutParameters` (20 getters, §3 da triagem F-007) | **não mapeado** — nenhuma estrutura ArtPlus | bloqueado por D2; `RunlistItem` (handle+contagem) idem |

O mapeamento acima é **nominal** (nome de export ↔ nome de método). Ele não afirma equivalência
de comportamento — afirmação que exigiria pseudocódigo das funções e CAP positivo, ambos ausentes
para F-017.

### D5 — Contrato de interface: o que fica declarado e o que não fica prometido

```cpp
// src/prepress/LayoutEngine.h — estado atual (não alterado por esta ADR)
namespace ArtPlus {

struct LayoutMarks {                       // flag booleana, sem geometria
    bool isValid() const;
    void setValid(bool v);
};

class LayoutEnginePlugin {
public:
    static void ExportLayout();
    static bool ParseLayoutMarks();
    static bool ApplyLayoutMarks();
    static bool GenerateLayoutGraph();
    static void RenderLayout();
    static bool SaveLayoutMarks();
    static bool LoadLayoutMarks();
};

} // namespace ArtPlus
```

Este contrato é mantido **como declaração estática**, sem promessa funcional. A evolução para um
motor real exige, no mínimo: (a) parâmetro de documento/página, (b) `GridParameters` próprio ou
mapeado, (c) `RunlistItem` (one-up + contagem), (d) evidência de semântica por campo. Nada disso é
decidido aqui.

## Alternativas descartadas

- **Manter `status: Approved` e a redação "7 backend functions implemented".** Descartada: reprova
  no gate (`adr_errors` exige `aprovado`/`implementado`) e afirma funcionalidade inexistente —
  os 7 métodos são stubs (`LayoutEngine.cpp:30-68`).
- **Declarar F-017 `implementado` com base na existência dos arquivos.** Descartada: `gate.py
  --stage code` checa existência + build, mas existência de stub não é funcionalidade;
  `AGENTS.md` §6.6 proíbe stub silencioso e §10.3 exige asserção que cubra o comportamento.
- **Implementar a semântica de grade a partir dos getters de `GridParameters`.** Descartada:
  depende de licença não adquirida (D2/BLO-008) e o vínculo getter↔rótulo é confiança média;
  implementar seria inferência virando código (`AGENTS.md` §1).
- **Criar a UI de Grid/Layout Inspector para "fechar" F-017.** Descartada: sem CAP positivo nem
  captura válida na v24.03.10017 (`CAP-20261129-01` é artefato fraco, sem screenshots) e viola a
  LEI MÁXIMA da interface.
- **Descartar F-017 do inventário.** Descartada: o backend estático é rastreável e útil como
  fronteira declarada; apagar perderia o registro do que foi mapeado e do que está bloqueado.

## Consequências

**Arquivos afetados:**

- `docs/decisions/ADR-017-layoutengine.md` — esta ADR (único arquivo escrito).
- `src/prepress/LayoutEngine.h` (`:45-70`) e `src/prepress/LayoutEngine.cpp` (`:30-68`) — lidos,
  **não alterados**; permanecem como stub declarado.
- `docs/features/F-017.md` — precisa de alinhamento pelo dono da spec (ver "Divergências").
- `rag/evidence/**` — nenhuma alteração; as evidências citadas são de F-007 e F-017 já existentes.

**Migração de dados:** nenhuma. Não há serialização de layout, nem schema, nem token de PDF
envolvido (a triagem §8 registra 0 dados de layout no PDF da referência).

**Riscos:**

- Risco de promoção indevida: alguém ler `LayoutEnginePlugin` e assumir backend pronto. Mitigação
  declarada: D1 fixa o comportamento real de cada método e proíbe `implementado` sem evidência.
- Risco de a licença ArtPro+ Advanced/Layout nunca ser adquirida: F-017 fica permanentemente no
  estado de limitação. Isso é **aceito** (decisão do proprietário em BLO-008/BLO-012: não
  implementar), não é pendência a resolver.
- Risco de a spec induzir UI inexistente (§Saída fala em "criar os widgets Gvv*"): a UI não é
  autorizada por esta ADR nem pelos CAPs disponíveis.

**Divergências da spec (para o dono da spec, não decididas aqui):**

1. `docs/features/F-017.md` §Regras itens 3 e 4 contradizem a §Rastreabilidade: a regra 3 atribui
   `ApplyLayoutMarks` a `0x18007c000` e a regra 4 atribui `GenerateLayoutGraph` ao mesmo
   `0x18007c000`, enquanto a tabela de rastreabilidade mapeia `ApplyLayoutMarks` para
   `GHIDRA-LayoutEngine-0x180063000` e `GenerateLayoutGraph` para `0x18007c000`. Dois nomes para o
   mesmo endereço na mesma spec.
2. §Regras enumera "7" funções e o §Resumo fala em "17 funções exportadas"/"17 DLLs importadas"
   (este último número confere com a triagem §1.1; o primeiro, não) — numeração de funções no
   texto não fecha com a tabela.
3. §Em aberto item 1 e item 2 são perguntas **bloqueantes** (existe caminho de UI? implementar
   backend?) que a própria evidência já responde negativamente quanto à UI, mas a spec continua
   tratando F-017 como "17 funções disponíveis para implementação". Pela regra do pipeline, item
   bloqueante em "Em aberto" impede arquitetar por inferência — esta ADR **não** resolve a pergunta;
   registra a limitação e devolve.
4. Os endereços `0x180000000`, `0x180001000`, `0x180063000`, `0x18007c000`, `0x18007e000`,
   `0x180082000`, `0x180083000` são alinhados a página (múltiplos de 0x1000), padrão típico de
   início de seção/entrada de tabela, não de início de função. A triagem F-007 mede funções em
   endereços não alinhados (`0x18000c1f0`, `0x18000c410`, …). A coluna "função" da spec precisa ser
   reconferida no Ghidra antes de qualquer mapeamento comportamental.

**Estado de F-017:** **aceito como limitação** — dependência (licença ArtPro+ Advanced/Layout) não
adquirida + semântica de grade/layout não medida. **Não** é feature concluída, **não** é
`implementado`, **não** é `testado`. Permanece como declaração estática de fronteira de módulo.

## Estado

**aprovado** — ADR de escopo e limitação de F-017 (LayoutEngine). Cobre D1 (backend estático e
stubs medidos), D2 (licença/semântica bloqueante, BLO-008/BLO-012), D3 (UI não implementada e não
autorizada), D4 (mapeamento nominal) e D5 (contrato declarado sem promessa funcional).
F-017 fica **aceito como limitação**, não como funcionalidade concluída (BLO-012 aceito em
2026-12-01; nenhum dos 7 métodos é promovido).

**Reemissão r1 (2026-12-01).** Esta versão corrige as ressalvas R1 e R3 do laudo
`docs/audit/F-017-audit-20261201-r1.md`: (a) a tabela de D1 e o texto do Contexto passam a
refletir o código real (`return false` em todos os `bool` — `.cpp:38,44,50,61,67` —, `void` no-op
com `TODO(F-017)`, `LoadLayoutMarks` sem marcar estado) e citam o teste `LayoutEngineF017Tests`;
(b) a linha do CAP deixa de afirmar "exploração exaustiva" como fato e declara o artefato
comportamental como **fraco, sem capturas** — a ausência de UI de layout na v24.03.10017 é
**não confirmada por captura válida**. A limitação permanece: BLO-012 **aceito**.
