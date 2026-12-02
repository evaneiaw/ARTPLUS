# Relatório de Auditoria Geral de Maturidade — ArtPlus

> **Auditoria somente leitura.** Nenhum código, teste, manifest, agente ou configuração funcional foi alterado; nenhum commit/push foi executado; nenhuma correção foi iniciada.
> Data: 2026-12-02 · Árvore: `H:\Desktop\ArtPlus` · Branch: `master` · HEAD: `ae308f6515716d5dd92abec59e2228e159f28a24` · Build oficial: `H:\Desktop\ArtPlus\src\build`
> Referência única: Esko ArtPro+ **v24.03.10017** (`C:\Esko\bg_prog_artpro+_v240`).

**Veredito geral: maturidade insuficiente para considerar o clone "funcional completo".** O pipeline declara 18 features `auditado`, mas a auditoria independente comprova **1 falso `auditado` (F-013)**, **11 tokens de auditoria divergentes**, **18/18 specs com `status` defasado**, **51/52 triagens e 49/53 dumps estáticos da v25**, e **9 falsos sucessos de código** (incluindo gravação e lote). A base técnica (toolchain, build, CTest 23/23, Qt 6.8.3, parser PDF) é sólida; a camada de prova e integração não é.

---

## 0. Método, pré-voo e desvios

| Verificação | Comando | Resultado |
|---|---|---|
| Raiz canônica | `git rev-parse --show-toplevel` | `H:/Desktop/ArtPlus` — OK |
| Branch | `git rev-parse --abbrev-ref HEAD` | `master` — OK |
| WIP | `git status --short` | 37 entradas no pré-voo (preservadas; 41 ao final, por artefatos de outros agentes) |
| HEAD | `git log -1 --format=%H` | `ae308f6515716d5dd92abec59e2228e159f28a24` |
| Pré-voo | `python scripts/preflight.py` | **PASS 3/3** |
| Gate 0 versão | `python scripts/check_version.py --strict` | **APROVADO** (0 v25 em arquivos ativos; 2392 em históricos) |
| Inventário | `python scripts/gate.py --inventory` | **exit 0** |
| HALT | `python scripts/gate.py --all` | **exit 2** — HALT de escopo (F-007/BLO-008), não parada global |

**Desvio autorizado (registrado):** a gravação em `docs/reports/` era negada pela configuração (nenhum agente é dono da pasta; o `orquestrador` não tinha a permissão). Com autorização explícita do proprietário foi adicionada **uma linha** `edit: docs/reports/*` em `.opencode/agents/orquestrador.md`. Nenhuma outra configuração foi tocada.

**Destino do relatório:** `reports/` na raiz **não existe**. A estrutura de relatórios já usada é `docs/reports/` (existia vazia) e `RELATORIO_7FASES.MD` na raiz. Este relatório está em `docs/reports/RELATORIO_AUDITORIA_GERAL_ARTPLUS.md` — sem estrutura paralela.

**Método:** quatro especialistas reais do OpenCode (`testes`, `rea`, `implementacao`, `auditor`) mais medição direta do orquestrador. Toda afirmação P0 foi reproduzida pelo orquestrador com comando e exit code. A coleta não usou o OpenBot (descontinuado).

**Alterações concorrentes observadas (não feitas por esta auditoria):** entre o pré-voo (23:01) e o fechamento (00:04), `RELATORIO_7FASES.MD` — arquivo **rastreado** — foi **deletado** do worktree (`git status`: `D RELATORIO_7FASES.MD`), e `docs/agents/DELEGACAO_F014.md` + `DELEGACAO_F014_F015.md` passaram a constar como modificados. Nenhum comando desta sessão tocou nesses arquivos. O conteúdo é recuperável com `git checkout -- RELATORIO_7FASES.MD`; a decisão de restaurar é do proprietário. WIP alheio não foi descartado por esta auditoria.

---

## 1. Arquitetura de IA (agentes, skills, hooks, comandos, MCPs, ferramentas, modelos, permissões, memória e RAG)

### 1.1 Inventário medido

| Componente | Quantidade | Fonte |
|---|---|---|
| Agentes | **9** (1 primary `orquestrador` + 8 subagents) | `.opencode/agents/*.md` |
| Skills | **34** | `python scripts/validate_skills.py` → `agents: 9 | skills: 34 | commands: 19`, **ERROS: 0** |
| Comandos | **19** | idem; 6 avisos "sem `$ARGUMENTS`" (`/dash`, `/doctor`, `/halt`, `/processo`, `/progress`, `/ui`) |
| Hooks | **0** | `.opencode/` sem `hooks/`; nenhum plugin carregado |
| Plugins | `@opencode-ai/plugin@1.2.27` instalado, **nenhum plugin ativo** | `.opencode/package.json` |
| MCPs | **2**: `rea` (provider Ghidra 12.2) e `pc-control` | `~/.config/opencode/opencode.jsonc` |
| Ferramentas | shell + edit + subagent + webfetch por agente; `rea` expõe ~255 operações | frontmatter dos agentes; catálogo MCP |
| Modelos | 9 fixados, **todos existem** no provider `opencode-go` | catálogo de modelos consultado |
| Memória/RAG | `rag/index/features.jsonl` (14), `functions.jsonl` (215), `rag/metadata/*`, `dossiers/INDEX.md` + `knowledge.jsonl` | leitura direta |
| Config de projeto | `opencode.jsonc` = só `default_agent: orquestrador` (86 B) | arquivo |
| Config global | `~/.config/opencode/opencode.json` (provider `9router` + modelo) e `opencode.jsonc` (MCPs) | arquivos |

### 1.2 Modelos por agente (verificados um a um no catálogo)

| Agente | Modelo fixado | Existe? |
|---|---|---|
| orquestrador | `opencode-go/kimi-k3.1-pro` | sim |
| rea | `opencode-go/deepseek-v4.1-flash` | sim |
| ghidra | `opencode-go/deepseek-v4-pro` | sim |
| comportamento | `opencode-go/glm-5.3` | sim |
| documentacao | `opencode-go/qwen3.8-flash` | sim |
| arquitetura | `opencode-go/qwen4-max` | sim |
| implementacao | `opencode-go/minimax-m3` | sim |
| testes | `opencode-go/glm-5.3-flash` | sim |
| auditor | `opencode-go/step-5` | sim |

> Os 9 `model:` foram adicionados em WIP não commitado (1 linha por agente). São alteração legítima de configuração, mas **não versionada** — se outro clone rodar o commit anterior, os agentes usam o modelo global (`9router/Evanei_Combo2`).

### 1.3 Permissões

- `orquestrador`: `edit` negado por padrão, allowlist só para arquivos de estado + `.opencode/*`; shell por allowlist (git de inspeção/commit/push-master + scripts de gate). **Não tinha `docs/reports/*`** até a autorização desta auditoria.
- `auditor`: `edit` só em `docs/audit/*`; shell restrito a git/gate/preflight/ctest/cmake/`C:/Qt/*`. `CHECKPOINT.md` registra sessões em que o shell foi negado ao auditor (pendência aberta).
- `comportamento` e `implementacao`: shell `*` (amplitude máxima).
- `testes`: pode editar `scripts/gate.py` — **quem consome o gate pode alterá-lo**; mitigação apenas por revisão do orquestrador.
- **Nenhum agente era dono de `docs/reports/`** — relatórios não tinham lar formal (corrigido nesta sessão com autorização).

### 1.4 Memória, RAG e continuidade

- `docs/agents/CHECKPOINT.md` está atualizado (entradas de 2026-12-01 22:20–23:00), com despachos, sessões, tokens e pendências. É o melhor artefato de continuidade do projeto.
- **`rag/metadata/coverage.json` está defasado:** `features.total = 14`, `audited = 0`, `modules.total = 289` com 287 `nao-tratado` — contra **21 features** no gate e **18 `auditado`**. `rag/index/features.jsonl` tem 14 linhas.
- `rag/index/functions.jsonl` tem 215 linhas para 289 módulos — cobre um subconjunto.

### 1.5 Achados da camada de IA

| # | Sev | Achado | Evidência |
|---|---|---|---|
| IA-1 | P1 | `coverage.json`/`features.jsonl` defasados (14 features, `audited=0`) | `rag/metadata/coverage.json` |
| IA-2 | P1 | **Nenhum hook/plugin ativo**: proteções (bloqueio de `cd`/`&&`, dono de diretório, serialização de build) dependem só do texto dos agentes | `.opencode/` |
| IA-3 | P1 | `docs/reports/` sem dono/permissão (lacuna de contrato §3) — corrigido só para esta sessão | `AGENTS.md` §3 |
| IA-4 | P2 | API key em texto claro (`9router`, `127.0.0.1:20128`) | `~/.config/opencode/opencode.json:8` |
| IA-5 | P2 | `.claude/settings.local.json` residual e remote git legado `openbot` | `.claude/`, `git remote -v` |
| IA-6 | P2 | `scripts/monitor-auto.sh` chama `python -m scripts.auto_monitor`, módulo **inexistente** | `scripts/monitor-auto.sh:10` |
| IA-7 | P2 | 6 comandos aceitam `$ARGUMENTS` e não usam | `validate_skills.py` |
| IA-8 | P2 | `testes` pode editar `scripts/gate.py` (auto-modificação do medidor) | `.opencode/agents/testes.md` |
| IA-9 | P3 | 9 alterações de `model:` não commitadas | `git diff --stat .opencode/agents` |

---

## 2. Arquitetura do software (C++, Qt, CMake, módulos, dependências)

### 2.1 Estado medido

| Item | Veredito | Evidência |
|---|---|---|
| C++17 | **OK** | `CMakeLists.txt:4-5` |
| Qt 6.8.3 mingw_64 | **OK** | `CMakeLists.txt:7`; `src/build/CMakeCache.txt` (`Qt6_DIR`) |
| Release `-O3 -DNDEBUG` | **OK** | `src/build/CMakeCache.txt` |
| Toolchain MinGW 13.1.0 MSVCRT | **OK** | `CMakeCache.txt:42` (`C:/Qt/Tools/mingw1310_64`) |
| Dependências externas | **Nenhuma** além de Qt6 (zlib via `Qt6::ZlibPrivate`) | `CMakeLists.txt:7,154,224` |
| AUTOMOC/AUTOUIC/AUTORCC | **ON, mas AUTORCC inefetivo** (`.qrc` fora dos alvos) | `CMakeLists.txt:9-11,62-86` |
| `windeployqt` | **OK** pós-build | `CMakeLists.txt:473-502` |
| Portabilidade | **Fraca**: 4 caminhos absolutos no preset, 23× `PATH=C:/Qt/...`, caminho de fonte no `StyleLoader` | `CMakePresets.json:12-15`; `CMakeLists.txt:211-470`; `src/ui/styles/StyleLoader.cpp:24,33` |
| Include dirs vazios | `target_include_directories(... PUBLIC )` sem argumento em 3 libs | `src/color_management/CMakeLists.txt:19-20`; `src/prepress/CMakeLists.txt:7-8,18-19` |

### 2.2 Mapa de módulos

| Módulo | Arquivos / linhas | Papel | No executável? |
|---|---|---|---|
| `src/document` | 12 pares (~2 300) | Modelo, undo, object manager, serializer `.artplus`, save manager, dispatcher | Sim — **4 classes sem consumidor** |
| `src/pdf` | 9 pares (~2 600) | Lexer/parser/escrita PDF próprios | Sim |
| `src/prepress` | 18 pares (~6 500) | Marcas, barcode, cotas, placed art, trapping-flag, action lists, variable data, LayoutEngine, imposition, packaging | Sim — **6 motores código morto** |
| `src/color_management` | 6 pares (~700) | ICC, cache, render intent, conversor | Sim (lib `ColorManagement`) |
| `src/ui` | `main_window` 3 402 linhas + painéis/diálogos/styles (~8 000) | Interface única | Sim |
| `src/automation` | 4 pares (~1 200) | Action list, scripting, recovery, performance | Sim — **nenhuma instanciada** |
| `src/color` | 3 headers, **0 .cpp** | ColorManager/Profile/Transform | **Não** (órfão) |
| `src/geometry` | 2 headers header-only | Bézier/offset/boolean | **Não** (órfão) |
| `src/dialogs` | `recolor_dialog` + `.ui` + `.qrc` | Recolor (F-008) | **Não** (fora do build) |

**Duplicação em `src/ui/`:** 18 arquivos no nível raiz (`ArtProDialogs.cpp`, `ArtProPanels.cpp`, `LayersPanel.cpp`, `ObjectsPanel.cpp`, `InspectorPanel.cpp`, `DynamicMarksPanel.cpp`, `StyleLoader.cpp`, `ToolbarButton.cpp` + headers) e `src/ui/styles.qss` são cópias **não compiladas**; as versões em subpastas são as reais — e uma já divergiu (branding).

### 2.3 Achados de arquitetura

| # | Sev | Achado | Evidência |
|---|---|---|---|
| ARQ-1 | **P0** | `resources/ui.qrc` não está no CMake ⇒ **o executável não embute o QSS**; `qresource` ausente do binário (verificado byte a byte) | `CMakeLists.txt` sem `.qrc`; `src/build/ArtPlus.exe` |
| ARQ-2 | P1 | ~4 200 linhas compiladas sem caminho de execução | `src/prepress/marks.cpp:28-278` etc. |
| ARQ-3 | P1 | `src/color`, `src/geometry`, `src/dialogs` fora do build; `color_manager.h` sem `.cpp` | `CMakeLists.txt` |
| ARQ-4 | P2 | 18 duplicatas órfãs em `src/ui/` + `src/ui/styles.qss` | arquivos |
| ARQ-5 | P2 | `src/ui/test.h` vazio com `Q_OBJECT` e construtor sem definição | `src/ui/test.h:1-5` |
| ARQ-6 | P2 | `StyleLoader` com caminho absoluto do source tree — quebra em release empacotado | `src/ui/styles/StyleLoader.cpp:33-34` |

---

## 3. Interface gráfica (menus, barras, painéis, diálogos e integração com o motor)

`src/ui/` é a única interface (`src/UI_PERFEITA/` não existe). Nenhuma mudança visual foi proposta ou feita.

### 3.1 Indicadores de maturidade da UI

| Indicador | Medição |
|---|---|
| Ações de menu **desabilitadas** | **55 de ~90 (61%)** via `addDisabledAction` — `main_window.cpp:1258-1666` |
| Submenus inteiros desabilitados | 15 (Path, Compound, Clipping Mask, Opacity Mask, Image, Text, Placed Art, Remove Color Profile, Ink Eater, Convert Separations, Thin Parts, Warp, Variable Data, Flexo Tools, Create Seamless Repetition) |
| Botões de toolbar desabilitados | 7 de 10 (`Clean`, `Recolor`, `Shaper`, `Screening`, `Warp`, `3D`, `Preview`) — `:1231-1249` |
| Controles de contexto desabilitados | 4 (`RegistrationCombo`, `ExpandCheck`, `TagsCombo`, `PreviewCombo`) — `:980-1017` |
| Painéis **mortos** (nunca instanciados) | `LayersPanel`, `ObjectsPanel`, `InspectorPanel`, `DynamicMarksPanel`, `DocumentMarksPanel` — **0 referências** em `main_window.cpp` |
| Diálogos vivos | `OptionsDialog` (26 connects), `PageBoxesSetupDialog`, `DocumentSetupDialog`, `AboutDialog`, `MarkInspector` |
| Seções vivas | `MarksSection`, `LayersSection`, `SeparationsSection`, `ColorsSection`, `ObjectBrowserSection`, `QualityControlSection`, `DocumentSection` |

### 3.2 Handlers que simulam trabalho (falso sucesso) — confirmados

| Handler | Linha | Efeito real |
|---|---|---|
| `batchProcessing()` | `main_window.cpp:3290-3313` | Pergunta o número de documentos e escreve **"Batch processing completed: N documents processed"** sem processar nada (3312) |
| `executeAction()` | `:3264-3288` | 4 tipos de ação apenas `showMessage` — playback inerte |
| `presets()` | `:3315-3351` | 4 de 6 ramos só `showMessage` |
| `scripting()` | `:3353-3396` | "Execute Script" → "execution not implemented"; "Save Script" cria arquivo vazio |
| `reports()` / `performance()` / `recovery()` | `:3398-3488` | Todos `showMessage` |
| `notImplemented()` | `:3143-3147` | Definido, **nunca conectado** |

### 3.3 Integração UI ↔ motor

- **UI presente, backend ausente/stub:** Warp (F-021), Ink Eater (F-022), Screening, Preflight, Thin Parts, Flexo Tools, Convert Separations, Update Trap Layer, Add Bleed, Recolor.
- **Backend pronto, UI desligada/inexistente:** F-009 (`ObjectManager`), F-012 (`ZOrderRestructurer`/`StrokeProperties`/`Expander`), F-016 (`VariableDataTemplate`), F-018 (`VariablesManager`), F-015 (`ActionListEngine`), F-011 (`AutomationEngineAdapter`), F-002 (`MarkSetProcessor` — painel morto).
- **Duas implementações paralelas:** Action Lists — a UI usa `Action`/`ActionList` próprios (`main_window.h:144-183`, `main_window.cpp:3633-3690`) e ignora `ActionListEngine` (647 linhas testadas).
- **Conflito de contrato:** `Prepress > Step & Repeat...` está **habilitado** (`main_window.cpp:1536`) com handler real (`:2700-2777`, grade + undo), enquanto `BLOQUEIOS.md` BLO-008 (aceito em 2026-12-01) determina **não implementar Step & Repeat**.

### 3.4 Achados de UI

| # | Sev | Achado | Evidência |
|---|---|---|---|
| UI-1 | **P0** | `Save`/`Save As` ignoram `SaveResult` e anunciam "Saved" mesmo em falha | `main_window.cpp:2568,2587` |
| UI-2 | **P0** | `batchProcessing` reporta sucesso sem processar | `main_window.cpp:3312` |
| UI-3 | **P0** | F-002 inalcançável: único consumidor do `MarkSetProcessor` é `DocumentMarksPanel`, nunca instanciado; 7 handlers do painel são stubs | `src/ui/document_marks_panel.cpp:196-266`; 0 refs em `main_window.cpp` |
| UI-4 | **P0** | Step & Repeat implementado apesar de BLO-008 | `main_window.cpp:1536,2700-2777` |
| UI-5 | **P0** | Cópia órfã `src/ui/ArtProDialogs.cpp` com "ArtPro+ Advanced"/"Copyright © 2024 Esko Software BV" | `src/ui/ArtProDialogs.cpp:858,869` |
| UI-6 | P1 | 55 ações + 15 submenus + 7 botões + 4 controles inertes | §3.1 |
| UI-7 | P1 | F-009/F-012/F-016/F-018 sem rota de UI | §3.3 |
| UI-8 | P2 | `m_impositionAct` nunca atribuído; guarda morta | `main_window.h:383`; `main_window.cpp:3625` |

---

## 4. Engenharia reversa (binários, evidência, specs, ADRs, comportamento v24.03.10017)

### 4.1 O que está sólido

| Verificação | Resultado |
|---|---|
| Binários declarados existem em `bg_prog_artpro+_v240` | **16/16** |
| `sha256` do manifest confere com o binário real | **24/24** |
| `id` do manifest == diretório | **24/24** |
| `versao_ref: 24.03.10017` | **24/24** |
| IDs `GHIDRA-*` declarados | **435** |
| IDs que resolvem para arquivo em `rag/evidence/F-###/ghidra/` | **435/435** |
| Placeholders em campo de evidência | **0** |
| Laudos em `docs/audit/` | **152 arquivos** |

### 4.2 Cobertura por feature (resumo)

| Feature | Estático | Comportamental | Manifest | Problema principal |
|---|---|---|---|---|
| F-001 | 24 IDs / 143 arq. | CAP só por menção | OK | laudo 29/11 < evidência 30/11; 5 arquivos v25 |
| F-002 | 13 / 32 | CAP-20261121-03 real | OK | spec sem `codigo:`; 4 arquivos de layout v25 |
| F-003 | 37 / 78 | 4 CAP (1 só menção) | OK | R5 invertida declarada e não corrigida; mojibake |
| F-004 | 13 / 46 | CAP-20261121-02 (negativo) | OK | 12 arquivos v25 em `_quarantine_color`; spec cita CAPs que diz removidos |
| F-005 | 14 / 15 | CAP só por menção | OK | `behavior/` sem registro CAP; 2 docs `rea/` de outros módulos |
| F-006 | 21 / 29 | CAP-20261124-01 real | OK | **dumps crus v25** (`inspect_pe.txt` → `C:\bg_prog_artpro+_v250\...`); `CutMark.md` com `versao: 25.0` |
| F-007 | 50 / 59 | 4 CAP | OK | **10 arquivos extraídos de `...v250.../DocumentLayout.dll`**, 4 citados no manifest; **spec ausente** |
| F-008 | 5 / 15 | CAP-20261122-02 | OK | `ColorManipulationLayer_TRIAGE.md` é v25 |
| F-009 | 7 / 7 | 4 CAP | **`binario: ArtPro+.exe`** | IDs são de `Document.dll` |
| F-010 | 7 / 22 | 2 CAP | OK | CAP na pasta de F-014; spec sem `codigo:`/`tests:` |
| F-011 | 24 / 75 | CAP-20261126-01 (em F-012) | OK | CAP cross-feature |
| F-012 | 10 / 10 | CAP-20261126-01 | OK | mesmo ID de CAP de F-011 |
| F-013 | 6 / 6 | CAP na pasta de F-014 | OK | **`0x18013ee90` é v25**; `0x180319368` inexistente; laudo 1,8 KB |
| F-014 | 6 IDs **reutilizados** | 4 CAP | **`binario: ArtPro+.exe`** | IDs de outros módulos |
| F-015 | 2 IDs (DAE) | CAP-20261201-02 | OK | declarado `ActionList.dll` **sem evidência dele** |
| F-016 | 50 / 96 | 3 CAP | OK | laudo stale vs `CMakeLists.txt` 21:36 |
| F-017 | 7 / 14 | CAP-20261129-01 | OK | IDs são endereços de seção (scaffolding admitido); laudo stale |
| F-018 | 27 / 27 | CAP-20261201-06 | OK | laudo stale |
| F-019 | 45 / 110 | CAP-20261201-07 | OK | — |
| F-020 | 28 / 38 | CAP-20261201-08 | OK | — |
| F-021 | 20 / 21 | CAP-20261201-09 (22 shots) | OK | **fora do INVENTORY** |
| F-022 | 6 / 7 | CAP-20261201-10 (26 shots) | OK | **sem spec**; fora do inventário |
| F-023 | 13 / 21 | CAP-20261201-11 | OK | — |
| F-025 | **0** | **0** | sha ok | stub `estatico: []`; triagem com tamanho errado (4 625 280 vs 4 841 904); sem spec |

### 4.3 Contaminação v25 → v24 (ponto cego do gate)

- `rag/sources/*.die.json`: **49 de 53** com tamanho diferente do binário v240 (lote de 27/11, toolchain 19.41/14.41 = v25).
- `docs/reverse-engineering/*_AUTO_TRIAGE.md`: **51 de 52** com toolchain `19.41.34435` / linker `14.41.34435` (v25) declarando caminho `…v240…`.
- `rag/evidence/`: **63 arquivos** com marcador v25 — F-001 (17), F-002 (8), F-004 (12), F-006 (8), F-007 (11), F-013 (3).
- `gate.py` valida `sha256` do manifest e o campo `versao:` do arquivo; **não valida dumps crus nem arquivos não citados**.
- Casos que **materialmente** comprometem a especificação: **F-013** (ID v25 na spec), **F-007** (4 IDs de v250 no manifest) e **F-006** (dumps crus sem proveniência v24).

### 4.4 Cobertura de módulos

- 291 DLLs em `…\Windows`; **53 com documento dedicado**; **238 sem doc** (~86 terceiros + **~152 módulos Esko**).
- Sem triagem e de alto valor: `NDLModel`, `StepAndRepeat`, `LayoutParameters`, `YAGL`, `Offset`, `SmartNames`, `DocumentFlattener`, `DocumentTracedImage`, `PDFTools`, `Snapping`, `FontNDSLayer`.
- Com evidência em `rag/evidence` mas sem doc em `docs/reverse-engineering`: `DocumentDimensions` (F-020), `DocumentInkEater` (F-022), `DocumentPlacedArt` (F-023), `DocumentWarp` v240 (F-021).

### 4.5 Achados de RE

| # | Sev | Achado | Caminho |
|---|---|---|---|
| RE-1 | **P0** | F-013 sustenta-se em ID v25 e cita `0x180319368`, que **não existe** (verificado) | `rag/evidence/F-013/ghidra/DocumentMarks__0x18013ee90.md`; `docs/features/F-013.md:9,243` |
| RE-2 | **P0** | F-007: 4 IDs do manifest vêm de `DocumentLayout.dll` da **v250**; spec inexistente | `rag/evidence/F-007/ghidra/documentlayout/` |
| RE-3 | **P0** | F-006: dumps crus de `...v250.../DocumentMarks.dll` (verificado no `inspect_pe.txt`) | `rag/evidence/F-006/*` |
| RE-4 | **P0** | 4 CAPs declarados sem artefato de captura (aceitos só por menção) | manifests F-001/F-003/F-005/F-014 |
| RE-5 | P1 | `manifest.binario` errado em F-009 e F-014 | manifests |
| RE-6 | P1 | 4 colisões de ID de captura | `CAP-20261124-01`, `CAP-20261130-04`, `CAP-20261127-01`, `CAP-20261126-01` |
| RE-7 | P1 | F-025 stub com manifest vazio e triagem de tamanho errado | `rag/evidence/F-025/` |
| RE-8 | P1 | 49/53 `die.json` e 51/52 AUTO_TRIAGE da v25 | `rag/sources/`, `docs/reverse-engineering/` |
| RE-9 | P2 | Laudos stale: F-001, F-002, F-004, F-016, F-017, F-018 | `docs/audit/` |
| RE-10 | P2 | `FEATURE_MATRIX.csv` com tokens superados (F-005/010/011/014/015/019/020) | matriz vs INVENTORY |

---

## 5. PDF e pré-impressão

| Item | Classificação | Evidência | Lacuna principal |
|---|---|---|---|
| Lexer PDF | **IMPLEMENTADO** | `src/pdf/pdf_lexer.cpp` (250) | — |
| Parser | **PARCIAL** | `pdf_parser.h` (106) | `parseXref` no-op (`pdf_document.cpp:305-308`); sem `/ObjStm`, `/XRefStm`, update incremental; objetos por varredura |
| Import PDF | **IMPLEMENTADO** | `pdf_importer.cpp:44-354` (paths, texto, imagens, CMYK/spot, clips, soft masks, Form XObject) | Sem decriptação; `DCTDecode`/`LZW`/`Predictor` ausentes |
| Export PDF | **PARCIAL** | `pdf_exporter.cpp:29-554` | Só `/MediaBox` (sem `/TrimBox`/`/BleedBox`); fonte só Helvetica WinAnsi; sem OutputIntent; sem `/Separation`/`/DeviceN` de saída; `/BM` fixo `/Normal` |
| **PDF/X** | **NÃO IMPLEMENTADO** | `grep OutputIntent\|PDF/X` em `src/` → 0 | Sem OutputIntent/GTS_PDFXVersion/ICCBased/DestOutputProfile |
| ICC / gestão de cor | **PARCIAL (stub declarado)** | `icc_profile.cpp` lê ICC; `color_manipulation_layer.cpp:162-177` stubs lcms2/Pantone | Sem motor de conversão; UI nunca converte cor; `Recolor` desabilitado |
| Separações | **PARCIAL (leitura)** | `pdf_content.cpp:152,188` resolve `/Separation` e `/DeviceN` | Sem saída por tinta nem relatório de separação |
| Overprint | **PARCIAL (lido e descartado)** | `pdf_content.cpp:118-119,421-424` detecta `B/B*/b/b*` | Não é guardado no modelo nem emitido no export (`/OP` ausente) |
| Trapping (flag) | **IMPLEMENTADO E TESTADO** | `trapping_flag.cpp` + `/Trapped` + XMP (`pdf_exporter.cpp:494-540`) | — |
| Trapping (motor) | **NÃO IMPLEMENTADO** | `trapping.cpp:29-33` → `success=true` **sem traps**; 7 helpers vazios | Sem spread/choke/zona/regra preto-branco/trap manual; nunca instanciado |
| Transparência / SMask | **IMPLEMENTADO** | import `pdf_content.cpp:539-593`; export `pdf_exporter.cpp:449-492` | Blend mode fixo `/Normal`; sem `/Group` |
| Marcas — cut/bearer/dimensions/barcode | **IMPLEMENTADO E TESTADO** | `cut_mark.cpp`, `bearer_bar.cpp`, `dimensions.cpp`, `barcode.cpp` | Geometria sintetizada; `Esko_DimensionObject` não escrito; 2 de 37 simbologias |
| Marcas — registro/barra de cor/nº página/vinco/dobra/alvos | **NÃO IMPLEMENTADO** | `marks.cpp:28-278` (~20 stubs); nunca instanciado | Conjunto inteiro ausente |
| Sangria (bleed) | **PARCIAL (só box)** | BleedBox lido/serializado/diálogo | Sem comando de sangria (`Add Bleed...` desabilitado); export não escreve `/BleedBox` |
| Imposição | **PARCIAL (UI sem motor)** | `main_window.cpp:2779-2856` reordena páginas, **sem undo** | `ImpositionEngine` stub; `m_impositionAct` nunca atribuído |
| Step & Repeat | **BLOQUEADO (BLO-008)** | `StepRepeatEngine` stub honesto; **UI implementa inline** | Conflito de contrato (UI-4) |
| PDF+ proprietário | **NÃO IMPLEMENTADO** | menus desabilitados; só `markset_pdf_loader.cpp` | — |
| Preflight | **NÃO IMPLEMENTADO** | menu desabilitado; aba é um label | — |
| Screening / meio-tom | **NÃO IMPLEMENTADO** | menu/botão desabilitados; sem código | — |

---

## 6. Classificação de maturidade por funcionalidade (F-001…F-023 + F-025)

Critério: **IMPLEMENTADO E TESTADO** = código real + teste que cita o F-### (com asserção) + build; **IMPLEMENTADO, MAS NÃO TESTADO** = código real sem teste; **PARCIAL** = parte do fluxo, stub declarado ou sem rota de UI; **NÃO IMPLEMENTADO**; **BLOQUEADO**; **SEM EVIDÊNCIA**.

| F-### | Funcionalidade | Classificação | Justificativa |
|---|---|---|---|
| F-001 | Cut Mark | **IMPLEMENTADO E TESTADO** | `cut_mark.cpp:99-323`; `test_cut_mark.cpp` (88 QVERIFY/85 QCOMPARE); UI `main_window.cpp:2890-2914` |
| F-002 | Mark Set | **PARCIALMENTE IMPLEMENTADO** | `markset_processor.cpp:32-692` + teste (73/35), mas **UI inalcançável** (painel morto) |
| F-003 | Bearer Bar | **IMPLEMENTADO E TESTADO** | `bearer_bar.cpp` (472); teste (86/70); UI `:2916-2938` |
| F-004 | Selection Mark | **NÃO IMPLEMENTADO (fora do escopo v24)** | CAP-20261121-02 negativo |
| F-005 | Open Document | **IMPLEMENTADO E TESTADO** | `file_dispatcher.cpp:46-103`, `pdf_importer.cpp`, UI `:2438-2512`; `test_pdf_roundtrip.cpp` + `pdf_smoke.cpp` |
| F-006 | Save Document | **PARCIALMENTE IMPLEMENTADO** | 12 `TODO(F-006)`; `fromSaveOptions` → `{}`, `revertToSaved`/`applyEncryption` ausentes; UI **descarta SaveResult** |
| F-007 | Step & Repeat | **BLOQUEADO (BLO-008)** — com violação na UI | motor stub; UI implementa inline (`:2700-2777`) |
| F-008 | Color Management | **PARCIALMENTE IMPLEMENTADO** | ICC lido, cache/render intent; `initLCMS`/`initPantone` stubs; sem conversão; UI não usa |
| F-009 | Gerenciamento de Objetos | **PARCIALMENTE IMPLEMENTADO** | `object_manager.cpp:158-380` + teste (110/56); **0 uso em `src/ui`** |
| F-010 | Trapping | **PARCIALMENTE IMPLEMENTADO** | flag + XMP testados (110/19); **motor é stub com falso sucesso** |
| F-011 | Automation Engine | **PARCIALMENTE IMPLEMENTADO** | 24 `TODO(F-011)`; `connect()` "not implemented"; adapter nunca instanciado; teste 131/54 |
| F-012 | DocumentEdit | **PARCIALMENTE IMPLEMENTADO** | z-order/stroke/expand testados (24/14); **sem UI** (`Object > Arrange` inexistente) |
| F-013 | Trim Marks (análise) | **SEM EVIDÊNCIA DE TESTE / AUDITORIA INVÁLIDA** | reusa `cut_mark.*`; teste `QVERIFY(true)` fora do build; ID v25; laudo 1,8 KB; `--run-test` exit 3 |
| F-014 | Trim Marks & UI | **IMPLEMENTADO E TESTADO** | `test_f014_trim_marks_ui.cpp` (73/12); init de cor e controle Trapping ligados |
| F-015 | Action List | **PARCIALMENTE IMPLEMENTADO** | `action_list.cpp` honesto (play=false) + 115/109 testes; UI usa **implementação paralela inerte** e reporta lote concluído |
| F-016 | Variable Data | **PARCIALMENTE IMPLEMENTADO** | backend 535 linhas + teste (168/185); **menu desabilitado, sem UI** |
| F-017 | LayoutEngine | **BLOQUEADO (BLO-012)** | stubs honestos + 40 QCOMPARE; sem implementação |
| F-018 | Variables | **PARCIALMENTE IMPLEMENTADO** | backend 266 linhas + teste (90/56); `UpdateGraph` false; sem UI |
| F-019 | Barcode | **IMPLEMENTADO E TESTADO** | EAN-13 + Code128, teste (120/124), UI `:2940-2956`; 2 de 37 simbologias |
| F-020 | Dimensions | **IMPLEMENTADO E TESTADO** | `dimensions.cpp` (864), teste (154/227), UI + MarksSection |
| F-021 | Warp | **NÃO IMPLEMENTADO** (spec/evidência prontas) | `codigo: []`; botão/submenu desabilitados |
| F-022 | Ink Eater | **SEM EVIDÊNCIA DE SPEC** (evidência pronta) | sem `docs/features/F-022.md`; UI desabilitada |
| F-023 | Placed Art | **PARCIALMENTE IMPLEMENTADO** | `placed_art.cpp` (688) + teste (224/90); Update/Replace ausentes; painel é `EmptySideSection` |
| F-025 | (stub de marcas) | **SEM EVIDÊNCIA** | manifest vazio; triagem com tamanho errado; sem spec |

**Distribuição:** 6 implementadas e testadas · 11 parciais · 1 não implementada (F-021) · 1 fora do escopo (F-004) · 2 bloqueadas (F-007, F-017) · 3 sem evidência válida (F-013, F-022, F-025). **Nenhuma feature atinge "maturidade completa" nos 6 domínios** (código+teste+UI+PDF/prepress+RE+auditoria): as 6 "testadas" ainda têm ressalvas declaradas (geometria sintetizada, 2 simbologias, falta de UI de diálogos).

---

## 7. Build e testes

| Item | Comando | Exit | Resultado |
|---|---|---|---|
| Cache de build | leitura `src/build/CMakeCache.txt` | 0 | Kitware 4.4.4; `CMAKE_CXX_COMPILER=C:/Qt/Tools/mingw1310_64/bin/g++.exe` (MSVCRT); `CMAKE_BUILD_TYPE=Release`; `Qt6_DIR=.../6.8.3/mingw_64`; MinGW Makefiles |
| Presets | leitura `CMakePresets.json` | 0 | `mingw-msvcrt`, `release-mingw`, `unit-tests`; binDir `src/build` |
| Build incremental | `cmake --build src/build -j 8` | **0** | 100% "Built target", zero warnings; 28 executáveis + `ArtPlus.exe` |
| CTest | `ctest --preset unit-tests` | **0** | **23/23 passed, 0 fail, 0 skip, 2,79 s** |
| Lista de testes | `ctest --test-dir src/build -N` | 0 | 23 suítes; **`F-013` ausente** |
| Alvos | `--target help` + grep | 0 | 29 `add_executable`, 23 `add_test` |
| Deploy DLL | leitura de `src/build` | 0 | Qt6 Core/Gui/Widgets/PrintSupport/Svg/Network, D3Dcompiler, opengl32sw, libgcc/stdc++/winpthread, `platforms/qwindows.dll`, styles, imageformats, iconengines, tls; **`Qt6Test.dll` ausente** |
| Artefatos de gate | leitura `docs/testing/gates/` | 0 | `build.json` 2026-12-01T22:25:39 exit 0; 19 `F-###.test.json` verdes; **`ctest-full.xml` de 23/11 com 11 testes (defasado)** |
| Executável | — | — | Linka (2,87 MB, 01/12 22:23); **início não exercitado** (GUI não aberta por regra) |

**Classificação:** compilador, Qt, link, CTest e build = **IMPLEMENTADO E TESTADO**; deploy de DLL para testes = **PARCIAL** (`Qt6Test.dll` ausente, suprido por `PATH` nos testes); `ArtPlus.exe` = **IMPLEMENTADO, MAS NÃO TESTADO**; artefatos de gate = **PARCIAL**.

**Problemas:** (1) F-013 não existe no CTest; (2) logs de gate git-ignorados (`*.log` + `logs/`, sem negação) → `build.json` aponta log que não vai para clone limpo; (3) **`CMakeCache.txt` na raiz gerado por WinLibs UCRT** — risco de misturar CRT; (4) `ctest-full.xml` defasado; (5) ~15 arquivos scratch na raiz.

---

## 8. Git (branch, remote, arquivos rastreados e alterações pendentes)

| Item | Medição |
|---|---|
| Branch | `master`, tracking `origin/master` |
| Remotes | `origin` = `https://github.com/evaneiaw/ARTPLUS.git`; **`openbot` = `https://github.com/evaneiaw/artplus-openbot.git`** (legado do OpenBot descontinuado) |
| Rastreados | 2993 |
| Não rastreados | 327 (inclui `rag/evidence/F-021/`, `F-022/`, `tools/ghidra_analysis/*`, `docs/features/F-021.md`, o novo `docs/reports/`) |
| Modificados | 11 (9 agentes + 2 docs de delegação) |
| Ignorados corretamente | `build/`, `src/build`, `dossiers/`, `rag/ghidra/exports/`, `tools/ghidra_projects/`, `tools/ghidra_12.2_PUBLIC/` |
| Ignorado **indevidamente** | `docs/testing/gates/logs/*.log` (regra `*.log`/`logs/` sem negação) |

Observações: a grafia do remote (`ARTPLUS` vs canônico `artplus`) diverge do `CHECKPOINT.md`; `CMakeCache.txt`, `Makefile`, `ArtPlus.exe`, `a.txt`…`t2.txt`, `CMakeLists_backup*.txt`, `_fix.py` poluem a raiz (a maioria ignorada, o cache UCRT não).

---

## 9. Governança do estado e integridade do gate

| # | Sev | Achado | Evidência / reprodução |
|---|---|---|---|
| GOV-1 | **P0** | **F-013 é falso `auditado`.** `--stage test` e `--stage audit` = **0**, mas `--run-test` = **3** ("mapeamento feature->teste desconhecido"); teste é `QVERIFY(true)` fora do CMake; `.test.json` aponta `--test-dir build` (raiz) e suíte `F-013` inexistente | `gate.py --feature F-013 --run-test` → exit 3; `ctest -N` → 23 sem F-013 (verificado) |
| GOV-2 | **P0** | Gate aceita `.test.json` sem validar `add_test`, diretório canônico ou inventário CTest; `test_errors()` só procura citação textual do ID | `scripts/gate.py:582-622,689-698` |
| GOV-3 | P1 | **11 tokens divergem** (F-001, F-002, F-003, F-006, F-008, F-009, F-011, F-012, F-013, F-016, F-018) e o gate trata como **aviso** | `--stage audit` + `--emit-token` |
| GOV-4 | P1 | 18/18 specs com `status:` anterior ao estado derivado (`spec`/`tested` vs `auditado`) | `docs/features/*.md` frontmatter |
| GOV-5 | P1 | `parse_inventory()` lê a coluna 4 (comprovado) e ignora a 5 (declarado) — “declarado” exibido não é o texto da coluna declarada | `scripts/gate.py:854-871`; `INVENTORY.md:13-20` |
| GOV-6 | P1 | `check_halt()` só testa existência do arquivo → `--all` = 2 mesmo com features liberadas verdes, contrariando `HALT.md` (escopo, não global) | `scripts/gate.py:329-330` |
| GOV-7 | P1 | **Contradições de estado:** `STATUS.md:3` diz "15 auditadas" e `:42` diz "18"; F-013/F-015 fora da tabela; `STATUS.md:11` cita `build_f008`; `INVENTORY.md:89` manda usar `build_fresh`; `.test.json` citam `build_audit`/`build_fresh`/`build` | arquivos citados |
| GOV-8 | P1 | `FEATURE_MATRIX.csv` **sem linha F-013** e com tokens superados (F-005 r1 vs r6; F-010 r3 vs r6; F-014 r3 vs r7; F-015 r3 vs r7; F-019 r1 vs r3; F-020 r2 vs r3; F-011 laudo de 27/11) | matriz vs INVENTORY |
| GOV-9 | P1 | F-021/F-022 **invisíveis** ao gate agregado (`--all`/`--inventory` só enumeram o INVENTORY) | `scripts/gate.py:1578-1580` |
| GOV-10 | P2 | Validação de placeholders incompleta (só `0x...`/`MANUAL_PENDING` em IDs estáticos) | `scripts/gate.py:402-404` |

---

## 10. Problemas priorizados (consolidado)

### P0 — quebram a confiança no estado ou no produto (9)

1. **F-013 falso `auditado`** — teste fake, fora do build, laudo de 1,8 KB, ID v25. `docs/reports` mostra: gate etapa 0 / execução 3.
2. **Gate não valida execução real** — aceita `.test.json` de build inexistente e token divergente como aviso. `scripts/gate.py:582-622,689-698,726-736`.
3. **`ui.qrc` fora do CMake** — `ArtPlus.exe` não embute o QSS (`qresource` ausente; verificado). UI perde o estilo em release.
4. **Save anuncia sucesso sem checar `SaveResult`** — `main_window.cpp:2568,2587`.
5. **`batchProcessing` reporta "completed" sem processar** — `main_window.cpp:3312`.
6. **`TrappingEngine::calculateTraps` → `success=true` sem traps** — `src/prepress/trapping.cpp:29-33`.
7. **`DynamicMarksController::relinkMark` → `true` incondicional** em caminho real — `dynamic_marks_controller.cpp:54-63`.
8. **Step & Repeat implementado na UI apesar de BLO-008 aceito** — `main_window.cpp:1536,2700-2777`.
9. **Evidência v25 citada como v24** em F-013 (ID), F-007 (4 IDs v250) e F-006 (dumps crus) — verificado em `inspect_pe.txt`.

### P1 — integridade de prova e integração (16)

10. 11 tokens divergentes → reauditar/reemitir.
11. 18 specs com `status` defasado.
12. `INVENTORY` × `FEATURE_MATRIX` × `STATUS` × `coverage.json` desalinhados (GOV-7/8/9, IA-1).
13. F-021/F-022 fora do inventário; F-022 sem spec; F-025 stub.
14. 4 CAPs sem artefato de captura; 4 colisões de ID de CAP.
15. `manifest.binario` errado (F-009, F-014).
16. 4 200 linhas compiladas sem execução; backends sem UI (F-009/F-012/F-016/F-018).
17. Action Lists com duas implementações (UI paralela inerte).
18. F-002 inalcançável (painel morto).
19. 55 ações de menu inertes (UI presente, função ausente).
20. PDF/X ausente; xref no-op; fontes Type1 only; sem `/TrimBox`/`/BleedBox` no export.
21. Motor de trapping ausente; overprint lido e descartado; sem separações de saída.
22. Conjunto de marcas (registro/cor/página/vinco/dobra/alvos) ausente.
23. 49/53 `die.json` e 51/52 AUTO_TRIAGE da v25.
24. Logs de gate git-ignorados; `Qt6Test.dll` ausente; `ctest-full.xml` defasado; `CMakeCache.txt` UCRT na raiz.
25. F-006 incompleto (save manager) e F-010 só flag.

### P2 — higiene (13)

26. 18 duplicatas órfãs em `src/ui/` + `styles.qss` divergente.
27. `src/color`, `src/geometry`, `src/dialogs` fora do build; `color_manager.h` sem `.cpp`; `src/ui/test.h` vazio.
28. `monitor-auto.sh` morto; `.claude/` residual; remote `openbot`.
29. API key em texto claro no config global.
30. ~15 arquivos scratch na raiz; `CMakeLists_backup*.txt`.
31. Include dirs vazios (3 libs); 23× `PATH` de Qt; preset não portável.
32. `m_impositionAct`/`m_regMarkAct`/`m_colorBarAct`/`m_gradStripAct` mortos; `notImplemented()` nunca conectado.
33. 4 comandos sem `$ARGUMENTS`; `testes` pode editar `gate.py`.
34. Cópia órfã `ArtProDialogs.cpp` com branding antigo.
35. 152 DLLs Esko sem triagem.
36. 6 specs sem `codigo:`; F-004 spec cita CAPs removidos.
37. Barcode com 2 de 37 simbologias; `Convert to Barcode` desabilitado.
38. F-023 Update/Replace e painel placeholder.

---

## 11. Arquivos examinados

**Configuração de IA e estado:** `AGENTS.md`, `opencode.jsonc`, `.opencode/agents/*.md` (9), `.opencode/commands/*.md` (19), `.opencode/skills/**` (34), `.opencode/scripts/monitor-auto.sh`, `.opencode/package.json`, `~/.config/opencode/{opencode.json,opencode.jsonc,service.json}`, `.claude/settings.local.json`, `docs/agents/{HALT.md,BLOQUEIOS.md,CHECKPOINT.md,AUTOPILOT.md,REFERENCE_VERSION.md}`, `docs/phases/STATUS.md`, `FEATURE_MATRIX.csv`, `ROADMAP.md`, `docs/reverse-engineering/INVENTORY.md`.

**Código:** `CMakeLists.txt`, `CMakePresets.json`, `src/{document,pdf,prepress,color,color_management,geometry,dialogs,automation,ui}/**` (leitura dirigida; `main_window.cpp` em pontos-chave), `src/ui/styles/StyleLoader.cpp`, `src/build/CMakeCache.txt`, `src/build/ArtPlus.exe` (verificação de `qresource`).

**Testes e gates:** `tests/**` (29 arquivos .cpp/.h), `docs/testing/gates/{build.json,ctest-full.xml,F-*.test.json,F-*.xml}`, `scripts/{gate,check_version,preflight,status,validate_skills}.py`.

**Evidência e documentação:** `rag/evidence/**` (24 manifests, 435 IDs), `rag/sources/*.die.json` (53), `rag/index/*` (2), `rag/metadata/*` (3), `docs/features/F-*.md` (21), `docs/audit/F-*.md` (152), `docs/behavior/**`, `docs/reverse-engineering/**` (53 módulos + triagens), `docs/architecture/**`, `docs/decisions/**`, `dossiers/INDEX.md`.

**Git:** `git status --short`, `git log -1`, `git remote -v`, `git rev-parse`, `git check-ignore`, `git ls-files`.

---

## 12. Evidências (comandos e exit codes)

```
python scripts/preflight.py                         -> exit 0 (PASS 3/3)
python scripts/check_version.py --strict            -> exit 0 (APROVADO)
python scripts/gate.py --inventory                  -> exit 0 (18 auditado / 1 fora / 2 bloqueado)
python scripts/gate.py --all                        -> exit 2 (HALT de escopo)
python scripts/validate_skills.py                   -> exit 0 (9 agentes / 34 skills / 19 comandos; 0 erros)
cmake --build src/build -j 8                        -> exit 0 (100% built, 0 warnings)
ctest --preset unit-tests                           -> exit 0 (23/23 passed, 2,79 s)
ctest --test-dir src/build -N                       -> 23 testes, F-013 ausente
python scripts/gate.py --feature F-013 --stage test -> exit 0  (falso verde)
python scripts/gate.py --feature F-013 --stage audit-> exit 0  (token diverge: aviso)
python scripts/gate.py --feature F-013 --run-test   -> exit 3  (mapeamento desconhecido)
python scripts/gate.py --feature F-013 --emit-token -> C993CF2B...A04A (laudo tem 21166C50...04A4)
python scripts/gate.py --feature F-021 --stage spec -> exit 0 (spec ok; testes/auditoria reprovados)
python scripts/gate.py --feature F-022 --stage evidence -> exit 0 (evidência ok; spec ausente)
Get-FileHash dos 16 binários v24                    -> 16/16 conferem com os manifests
Resolução de 435 IDs GHIDRA-*                       -> 435/435
Varredura de placeholders em manifests              -> 0
Comparação rag/sources/*.die.json vs binário v240   -> 49 divergem de 53
Select-String 'v250' em rag/evidence/F-006/inspect_pe.txt -> ARQUIVO: C:\bg_prog_artpro+_v250\...
Get-ChildItem rag/evidence -Filter '*180319368*'    -> nenhum resultado
Leitura de bytes de src/build/ArtPlus.exe           -> 'qresource' ausente; 'styles/styles.qss' 5 literais
```

---

## 13. Prioridades de execução (proposta; **nada será executado sem autorização**)

| Ordem | Ação | Dono | Critério de saída |
|---|---|---|---|
| 1 | Rebaixar F-013 no estado e decidir seu destino (teste real ou remoção da alegação) | orquestrador + testes | `--feature F-013 --run-test` = 0 **ou** estado `implementado` sem auditoria |
| 2 | Endurecer `gate.py`: exigir `add_test`/CTest real, diretório `src/build`, token divergente = reprovação, HALT por escopo | testes | `--feature F-013 --stage test` ≠ 0 no estado atual |
| 3 | Corrigir falsos sucessos P0 (SaveResult, batch, trapping, relink) | implementacao | teste que falha antes e passa depois; sem mensagem de sucesso sem efeito |
| 4 | Embarcar `resources/ui.qrc` no alvo da UI | implementacao | `qresource` presente no binário; QSS aplicado em diretório limpo |
| 5 | Resolver BLO-008 × Step & Repeat na UI (registrar em `CONFLITOS.md`) | proprietário | decisão registrada; UI alinhada ao bloqueio |
| 6 | Revalidar/retirar evidência v25 em F-013, F-007, F-006 | rea/ghidra | IDs v24 provados ou removidos do manifest/spec |
| 7 | Reauditar as 11 features com token divergente | auditor | `--stage audit` = 0 com token medido na sessão |
| 8 | Reconciliar INVENTORY, FEATURE_MATRIX, STATUS e `coverage.json`; inscrever F-021/F-022 | orquestrador + documentacao | `--inventory` = 0 e os 4 registros idênticos |
| 9 | Criar `docs/features/F-022.md` e decidir F-025 | documentacao | `--feature F-022 --stage spec` = 0 |
| 10 | Ligar backends testados à UI (F-009/F-012/F-016/F-018) conforme contrato | arquitetura → implementacao | ADR + integração testada |
| 11 | PDF/X, xref real, motor de trapping, marcas de produção | documentacao → arquitetura | specs + ADR antes de código |
| 12 | Higiene: logs de gate versionáveis, `Qt6Test.dll`, `ctest-full.xml`, cache UCRT da raiz, duplicatas de `src/ui/`, remotes, `.claude/`, API key | testes/orquestrador | `git check-ignore` correto; raiz limpa; sem segredo em texto claro |

---

## 14. Resumo executivo

| Dimensão | Nota de maturidade | Base |
|---|---|---|
| Build e toolchain | **Alta** | build exit 0, 0 warnings, CTest 23/23, Qt 6.8.3/MSVCRT |
| Núcleo document/PDF | **Média-alta** | lexer/parser/import reais; export parcial; xref no-op |
| Marcas e produção | **Média-baixa** | 4 tipos de marca reais; registro/cor/página/vinco/dobra ausentes |
| Pré-impressão (trapping/PDF-X/separ.) | **Baixa** | flag de trapping sim; motor/PDF-X/overprint/separ. ausentes |
| Interface | **Média** | UI rica, mas 61% dos menus inertes; 5 painéis mortos; Save/batch falsos |
| Evidência de RE | **Média** | 435/435 IDs resolvem e hashes conferem; 63 arquivos v25; 4 CAPs sem artefato |
| Integridade do estado/gate | **Baixa** | 1 falso auditado, 11 tokens divergentes, 4 registros desalinhados |
| Camada de IA | **Média** | 9 agentes/34 skills válidos; sem hooks; RAG defasado; sem dono de relatórios |

**Conclusão:** o ArtPlus tem fundação de engenharia boa e um pipeline de evidência numericamente impressionante, mas **o estado declarado está acima do comprovado**. Antes de qualquer nova feature, é necessário corrigir a integridade do gate e rebaixar F-013 — caso contrário, todo avanço herda a mesma falha de prova.

**Aguardando autorização do proprietário para qualquer correção.** Nenhuma alteração de código, teste, manifest ou estado foi feita nesta auditoria.
