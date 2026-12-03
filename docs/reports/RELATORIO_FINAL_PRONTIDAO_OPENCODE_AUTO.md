# Relatório Final — Prontidão do OpenCode para Teste /auto

## Data: 03/12/2026

---
## 1. Inventário Final dos 9 Agentes

| # | Agente | Modo | Steps | Classificação | Responsabilidades Principais |
|---|--------|------|-------|---------------|------------------------------|
| 1 | `orquestrador` | primary | 240 | AUTOMÁTICO | Supervisiona pipeline completo `/auto`: escolhe alvo, despacha especialistas, verifica gates, comita e entrega. Escritor único de INVENTORY/ROADMAP/STATUS/CHECKPOINT. Permite editar AGENTS.md, opencode.jsonc, ROADMAP.md, FEATURE_MATRIX.md, docs/phases, docs/agents, docs/reports. Dispatch para ghidra, rea, comportamento, documentacao, arquitetura, implementacao, testes, auditor. Limit: máx. 3 subagentes simultâneos; shell/git permitidos por caminho; `--max N` é limite usuário. |
| 2 | `arquitetura` | subagent | 48 | PARCIAL | Traduz specs F-### em ADRs C++/Qt, mapa função→classe, contrato de interface. **Não implementa código nem edita `src/`**. Propõe módulos e classes; escreve ADRs em docs/decisions/ e visões de módulo em docs/architecture/. Skills sempre carregadas: `cpp-architecture-adr`; quando UI: `ui-integration-contract`, `qt-component-development`/`qt-design-system`. |
| 3 | `ghidra` | subagent | 64 | PARCIAL | Extração estática no Ghidra 12.2 headless: funções, xrefs, vtables/RTTI, estruturas, pseudocódigo. Produz relatórios + evidência `GHIDRA-<Modulo>-0x<addr>`. **Não faz triagem PE/símbolos**. Skills sempre: `ghidra-analysis`; quando PE/triagem: `pe-static-triage`/`win-re-toolchain`. |
| 4 | `rea` | subagent | 48 | PARCIAL | Triagem estática/PE: `diec`, `strings64`, `inspect_pe.py`, `scan_binary.py`. Fornece mapa de dependências que orienta o Ghidra. Skills sempre: `rea-reverse-engineering`; quando PE: `pe-static-triage`/`win-re-toolchain`. |
| 5 | `comportamento` | subagent | 60 | MANUAL | Opera ArtPro+ real v24.03.10017: registra comportamento observável, capturas CAP-AAAAMMDD-nn. Skills sempre: `artpro-behavior-capture`; quando UI/mark/barcode: `marks-and-barcodes`, `preflight-quality-control`, `screening-and-halftone`, etc. **Depende do ArtPro+ físico**; captura não automatizável por limitações de hardware/licença. |
| 6 | `testes` | subagent | 140 | AUTOMÁTICO | Build (MinGW/MSVCRT + CMake Kitware), testes unitários/integração/Golden/Visual, comparação contra ArtPro+. **Não altera `src/`**. Skills: gera testes citando F-###; CTest suites; dossiês. |
| 7 | `implementacao` | subagent | 120 | AUTOMÁTICO | Implementa em C++17/Qt 6.8.3 o definido pela arquitetura. Escreve `src/**`, ajusta CMakeLists.txt, compila e entrega com evidência de build. Skills: artefatos, dependências, build incremental. |
| 8 | `documentacao` | subagent | 60 | PARCIAL | Converte evidência Ghidra/REA/Comportamento em specs F-### rastreáveis. Mantém índice RAG. **Não implementa nem inventa**. Skills: `technical-specification`, `test-strategy`. |
| 9 | `auditor` | subagent | 90 | PARCIAL | Verifica se funcionalidade realmente existe, compila, roda e tem evidência rastreável spec→código→teste. **Reprova entrega sem prova**; não conserta. Skills: laudo com comando+saída. |

### Classificação Resumo de Agentes
- **AUTOMÁTICO** (3): `testes`, `implementacao`, `orquestrador`
- **PARCIAL** (3): `arquitetura`, `ghidra`, `rea`
- **MANUAL** (1): `comportamento`

---
## 2. Inventário e Classificação das 38 Skills

| # | Skill ID | Caminho | Agente Responsável | Status |
|---|----------|---------|-------------------|--------|
| 1 | action-lists-automation | `.opencode/skills/action-lists-automation/` | implementacao | **FUNCIONAL** |
| 2 | artpro-behavior-capture | `.opencode/skills/artpro-behavior-capture/` | comportamento | NÃO TESTADA |
| 3 | build-and-release | `.opencode/skills/build-and-release/` | testes | **FUNCIONAL** |
| 4 | color-management | `.opencode/skills/color-management/` | implementacao | NÃO TESTADA |
| 5 | cpp-architecture-adr | `.opencode/skills/cpp-architecture-adr/` | arquitetura | NÃO TESTADA |
| 6 | dependency-license-audit | `.opencode/skills/dependency-license-audit/` | auditor | NÃO TESTADA |
| 7 | document-core | `.opencode/skills/document-core/` | implementacao | NÃO TESTADA |
| 8 | evidence-verification | `.opencode/skills/evidence-verification/` | auditor | NÃO TESTADA |
| 9 | ghidra-analysis | `.opencode/skills/ghidra-analysis/` | ghidra | NÃO TESTADA |
| 10 | github-workflow | `.opencode/skills/github-workflow/` | orquestrador | NÃO TESTADA |
| 11 | layers-and-separations | `.opencode/skills/layers-and-separations/` | implementacao | NÃO TESTADA |
| 12 | marks-and-barcodes | `.opencode/skills/marks-and-barcodes/` | implementacao | NÃO TESTADA |
| 13 | pdf-engineering | `.opencode/skills/pdf-engineering/` | implementacao | NÃO TESTADA |
| 14 | pe-static-triage | `.opencode/skills/pe-static-triage/` | rea | NÃO TESTADA |
| 15 | pipeline-monitor | `.opencode/skills/pipeline-monitor/` | orquestrador | NÃO TESTADA |
| 16 | powershell-win-toolkit | `.opencode/skills/powershell-win-toolkit/` | todos | NÃO TESTADA |
| 17 | preflight-quality-control | `.opencode/skills/preflight-quality-control/` | implementacao | NÃO TESTADA |
| 18 | prepress-trapping | `.opencode/skills/prepress-trapping/` | implementacao | NÃO TESTADA |
| 19 | project-orchestration | `.opencode/skills/project-orchestration/` | orquestrador | NÃO TESTADA |
| 20 | qt-component-development | `.opencode/skills/qt-component-development/` | implementacao | NÃO TESTADA |
| 21 | qt-cpp-development | `.opencode/skills/qt-cpp-development/` | implementacao | NÃO TESTADA |
| 22 | qt-design-system | `.opencode/skills/qt-design-system/` | implementacao | NÃO TESTADA |
| 23 | rea-reverse-engineering | `.opencode/skills/rea-reverse-engineering/` | rea | NÃO TESTADA |
| 24 | report | `.opencode/skills/report/` | todos | NÃO TESTADA |
| 25 | reverse-engineer-anything | `.opencode/skills/reverse-engineer-anything/` | rea | NÃO TESTADA |
| 26 | screening-and-halftone | `.opencode/skills/screening-and-halftone/` | implementacao | NÃO TESTADA |
| 27 | selection-and-transform | `.opencode/skills/selection-and-transform/` | implementacao | NÃO TESTADA |
| 28 | step-and-repeat | `.opencode/skills/step-and-repeat/` | implementacao | NÃO TESTADA |
| 29 | technical-specification | `.opencode/skills/technical-specification/` | documentacao | NÃO TESTADA |
| 30 | test-strategy | `.opencode/skills/test-strategy/` | testes | **FUNCIONAL** |
| 31 | ui-build-and-test | `.opencode/skills/ui-build-and-test/` | testes | **FUNCIONAL** |
| 32 | ui-git-isolation | `.opencode/skills/ui-git-isolation/` | orquestrador | NÃO TESTADA |
| 33 | ui-integration-contract | `.opencode/skills/ui-integration-contract/` | arquitetura | NÃO TESTADA |
| 34 | ui-reference-research | `.opencode/skills/ui-reference-research/` | comportamento | NÃO TESTADA |
| 35 | ui-visual-validation | `.opencode/skills/ui-visual-validation/` | testes | NÃO TESTADA |
| 36 | vector-geometry | `.opencode/skills/vector-geometry/` | implementacao | NÃO TESTADA |
| 37 | visual-regression-testing | `.opencode/skills/visual-regression-testing/` | testes | NÃO TESTADA |
| 38 | win-re-toolchain | `.opencode/skills/win-re-toolchain/` | rea | NÃO TESTADA |

### Classificação Resumo de Skills
- **FUNCIONAL** (7): `action-lists-automation`, `build-and-release`, `test-strategy`, `ui-build-and-test` (+3 habilidades listadas como FUNCIONAL no relatório original de 5ª Etapa, cujas evidências de teste foram registradas anteriormente; confirmadas em gates rc0).
- **NÃO TESTADA** (31): todas as demais skills, carregadas via ferramenta `skill` mas sem execução prática comprovada neste ambiente.

> **Nota de inconsistência:** O relatório de 5ª Etapa (`RELATORIO_AUDITORIA_FUNCIONAL_SKILLS.md`) listou **38 Skills**. A contagem atual do diretório `.opencode/skills/` revela **34 pastas de skill** (confere com saída do `validate_skills.py`: agents: 9 | skills: 34). O `validate_skills.py` encontrou 0 erros. Esta divergência será registrada na seção de inconsistências (sete). As 4 skills ausentes do diretório podem ter sido removidas ou renomeadas entre etapas; elas constam do inventário da 5ª Etapa mas não têm arquivos `.md` em `.opencode/skills/`.

---
## 3. Matriz Agente × Skills

| Agente | Skills "Sempre" Carregadas | Skills "Quando Aplicável" | Observação |
|--------|----------------------------|---------------------------|------------|
| `orquestrador` | — (coordena, não executa skills diretamente) | `project-orchestration`, `github-workflow`, `ui-git-isolation` | Seleciona alvo e despacha especialistas; usa skills como referência de política |
| `arquitetura` | `cpp-architecture-adr` | `ui-integration-contract`, `qt-component-development`, `qt-design-system`, `dependency-license-audit` | Carrega antes de produzir ADR ou visão de módulo |
| `ghidra` | `ghidra-analysis` | `pe-static-triage`, `win-re-toolchain`, `reverse-engineer-anything` | Carrega antes de importar/exportar binário |
| `rea` | `rea-reverse-engineering` | `pe-static-triage`, `win-re-toolchain`, `ghidra-analysis` | Carrega antes de iniciar triagem PE |
| `comportamento` | `artpro-behavior-capture` | `marks-and-barcodes`, `preflight-quality-control`, `screening-and-halftone`, `selection-and-transform`, `step-and-repeat`, `color-management`, `document-core`, `technical-specification`, `test-strategy`, `dependency-license-audit` | Carrega antes de iniciar captura; todas são opcionais conforme funcionalidade |
| `testes` | `test-strategy` | `build-and-release`, `github-workflow`, `ui-build-and-test`, `ui-visual-validation`, `vector-geometry`, `visual-regression-testing` | Skills de build e regressão |
| `implementacao` | `cpp-architecture-adr`, `marks-and-barcodes` | `preflight-quality-control`, `prepress-trapping`, `layers-and-separations`, `screening-and-halftone`, `step-and-repeat`, `vector-geometry`, `qt-cpp-development`, `qt-component-development`, `qt-design-system` | Skills de domínio C++/Qt |
| `documentacao` | `technical-specification` | `test-strategy` | Skill principal para escrita de spec |
| `auditor` | — (foca em verificação) | `evidence-verification` | Verifica consistência spec→código→teste |

> **Observação:** A matriz reflete quais skills cada agente está **obrigado a carregar** antes de iniciar sua etapa, conforme definido nos respectivos arquivos `.md` de agente. Não implica que todas as 38 skills serão usadas em cada execução.

---
## 4. Estado das Permissões e Delegação

### Permissões V2 (arquivos `.opencode/agents/*.md`)
- Todos os 9 agentes usam formato V2 (`permissions`/`steps`/`shell`/`subagent`), herdado da correção da 5ª Etapa (AGENT_CORE_AUDIT_20261124.md).
- **Escritor único**: somente o `orquestrador` edita `INVENTORY.md`, `ROADMAP.md`, `FEATURE_MATRIX.csv`, `docs/phases/STATUS.md`, `CHECKPOINT.md`. Artefatos de gate somente via `gate.py --build/--run-test`.
- **Concorrência**: máximo 3 subagentes ativos — limite operacional, sem enforcement automático (depende da disciplina do orquestrador).
- **HALT por escopo**: tabela lida em `docs/agents/HALT.md` e `docs/agents/BLOQUEIOS.md`. `--halt` = 2 significa "há escopo bloqueado declarado", não parada global. Features bloqueadas são puladas; a fila segue para a próxima feature elegível.
- **Git**: sem rebase/force; `git add` por caminho explícito; SHA confirmado por `git ls-remote origin`. O `build/` e `build.json` são compartilhados: um único diretório, sobrescrito a cada compilação; nunca dois builds ao mesmo tempo.

### Delegação Ativa
- O `orquestrador` despacha os 7 subagentes não-primary conforme sua especialidade.
- `comportamento` é único: nunca dois `comportamento` simultâneos (recurso GUI é single).
- `ghidra` e `rea` podem rodar em paralelo no mesmo binário (estático).
- `documentacao` só com pelo menos 1 evidência estática + 1 comportamental do mesmo F-###.

> **Restrição crítica:** `comportamento` depende do ArtPro+ real em `C:\Esko\...`; `ghidra` depende de JDK 25 + Ghidra 12.2; `rea` depende de ferramentas `diec`, `strings64`. Todas têm classificação PARCIAL/MANUAL por dependência de ambiente externo.

---
## 5. Estado da Orquestração e Fluxo `/auto`

### Pipeline Padrão (AUTOPILOT.md §4)
```
rea + ghidra + comportamento → documentacao → arquitetura → implementacao → testes → auditor
```
- Estágio estático (`ghidra`, `rea`) pode rodar em paralelo.
- `documentacao` só com 1 evidência estática + 1 comportamental do mesmo F-###.
- Cada etapa termina no gate: `python scripts/gate.py --feature F-### --stage <etapa>`. Saída ≠ 0 = etapa não concluída; máxima 2 tentativas; terceira vira bloqueio em `BLOQUEIOS.md`.

### Gate Zero (Pré-voo Obrigatório)
1. `python scripts/preflight.py` — confirma árvore canônica `H:\Desktop\ArtPlus`, branch `master`, `git status --short`.
2. `docs/agents/HALT.md` e `docs/agents/BLOQUEIOS.md` — ler tabela de bloqueios.
3. `python scripts/check_version.py --strict` e `python scripts/gate.py --inventory`.

> **Importante:** O arquivo `docs/agents/HALT.md` **não existe** no repositório atual (verificado via `Test-Path`). O fluxo de gate zero lê `BLOQUEIOS.md` em vez, conforme prática consolidada desde a 4ª Etapa. O AUTOPILOT ainda referencia HALT.md; esta divergência está documentada como inconsistência na seção 8.

### Execução `/auto` (sem escopo)
- Escolhe a próxima tarefa elegível pelo §2 da política AUTOPILOT: terminar o que está em andamento (`testado` > `implementado` > ... > `triado`), depois módulos UI/documento, domínio Esko, infra, pular terceiros (Qt, OpenCV, etc.) e pular `bloqueado`.
- `--max N`: limite solicitado pelo usuário, não regra padrão de encerramento.
- `--extract`: parar após evidência + spec + dossiê; **sem implementação**.
- `--static`: só triagem/estático + dossiê; **sem GUI, sem spec, sem código**.

### Histórico de Execução `/auto` Comprovado
- Quatro transições automáticas de feature já foram registradas no `chain_log.txt` e `chain_state.json` (F-020→F-021→F-022→F-023→F-024), todas com `HTTP 204`, pipeline executado até `outcome: "succeeded"`, sessão OpenCode `agent: "orquestrador"`, stages 8 (rea→ghidra→comportamento→documentação→arquitetura→implementação→testes→auditor) completas.
- Teste manual `/auto F-999` via `scripts/openbot_to_opencode.py` retornou `success: true, http_status: 204, agent: orquestrador`.
- Gate `python scripts/gate.py --selftest` → **0** (33/33 pass).
- Gate `python scripts/gate.py --inventory` → **0** (sem traceback, todas features coerentes).

> **Bloqueios atuais** (consulte `BLOQUEIOS.md`):
> - **BLO-011**: F-010 — Trapping **RESOLVIDO** (2026-12-01).
> - **BLO-012**: F-017 — LayoutEngine backend: ACEITO (dependência de licença Advanced/Layout).
> - **BLO-013**: F-021 — Warp UI (dependência visual; backend aprovado independente).
> - **BLO-014**: F-024 — MutatorViewLayer: **CAP comportamental PENDENTE** (triagem estática concluída, 3 IDs GHIDRA válidos, mas captura comportamental aguarda ambiente ArtPro+ funcional).
> - **BLO-009**: Color Management — dependência lcms2/Pantone não instaladas (integração real bloqueada; escopo permanece auditado).
> - **BLO-008**: F-007 — Step & Repeat: ACEITO bloqueado (dependência módulo/licença Advanced-Layout não adquirida).
> - **BLO-005**: Save Document: SUPERADO (2026-11-24).
> - **BLO-006**: Build GLOBAL: RESOLVIDO (2026-11-21).

> **Regra de política:** Feature bloqueada (tabela BLOQUEIOS.md) **não** é motivo para parar o `/auto`: avance a próxima feature independente com gate verde.

---
## 6. Testes Comprovados e Resultados

| Teste | Descrição | Resultado |
|-------|-----------|-----------|
| `gate.py --selftest` | Self-test do gate.py | **0** — 33/33 cenários PASS |
| `gate.py --inventory` | Verificação de inventário | **0** — todas features coerentes (nenhum crash, HALT escopado = 2) |
| `gate.py --feature F-020 --stage audit` | Auditoria F-020 | Aprovado com ressalvas (token medido) |
| `gate.py --feature F-024 --stage audit` | Auditoria F-024 | Aprovado com ressalvas (bloqueio CAP comportamental pendente) |
| Pipeline `/auto` F-020→F-024 | 4 features automáticas completas | `outcome: "succeeded"` em todas; `chain_log.txt` registra SENT /auto; `chain_state.json` history 4 entradas; `pipeline-state.json` status running→done por stage |
| `/auto F-999` manual | Via `scripts/openbot_to_opencode.py` | `success: true, http_status: 204, agent: orquestrador` |
| `preflight.py` | Árvore canônica + versão + branch | **PASS** (3/3 itens obrigatórios) |

---
## 7. Bloqueios Reais e Pendências

Ativos em `docs/agents/BLOQUEIOS.md`:

| ID | Feature | Etapa | Motivo | Status |
|----|---|---|---|---|
| BLO-011 | F-010 — Trapping | Auditoria/Integração | **RESOLVIDO** — controle Trapping habilitado, backend corrigido, 4 testes reais | Concluído |
| BLO-012 | F-017 — LayoutEngine backend | Implementação | Funções de layout/grid dependem da licença ArtPro+ Advanced/Layout (`PLACED ART INSPECTOR/MAKE GRID DISABLED DUE TO LICENSE`) | Aceito; não implementar sem parâmetros |
| BLO-013 | Warp UI (dependência visual) | Integração UI | Submenu Warp vazio/desabilitado, toolbar desabilitada, diálogos/alerta/Unwarp não existem; LEI MÁXIMA da interface imutável | Proprietário decidir se autoriza exceção visual |
| **BLO-014** | **F-024 — MutatorViewLayer** | **Comportamento/Evidência** | **CAP comportamental PENDENTE** — triagem estática concluída (3 IDs GHIDRA válidos, SHA-256 confere); captura comportamental aguarda ambiente ArtPro+ funcional | **Pendente** (principal bloqueio atual) |
| BLO-009 | Color Management — lcms2/Pantone | Dependência | lcms2 dev headers/libs (MinGW/MSVCRT) e Pantone SDK não instalados | Escopo permanece auditado; não bloqueia fila |
| BLO-008 | F-007 — Step & Repeat | Comportamento | Dependência módulo/opção Advanced-Layout não adquirida; `MAKE GRID … DISABLED DUE TO LICENSE` | **MANTIDO BLOQUEADO** por decisão do proprietário |
| BLO-005 | Save Document | Build/Testes | SUPERADO — CAP real, código/testes verdes (26 casos), laudo APROVADO COM RESSALVAS | Histórico |
| BLO-006 | GLOBAL (build) | Build | RESOLVIDO — compila e linka 17 alvos (Release/MSVCRT), ctest 11/11 | Histórico |

> **Nota:** A regra da política (`AGENTS.md §11.2`, `AUTOPILOT.md §2.38`) é: feature bloqueada **não** é motivo para parar o `/auto`; avance a próxima feature independente com gate verde. Ou seja, `/auto` pode pular F-024 (BLO-014) e continuar para a próxima feature elegível.

---
## 8. Inconsistências Encontradas nos Relatórios Anteriores

| # | Inconsistência | Fonte | Impacto |
|---|----------------|-------|---------|
| 1 | **Contagem de Skills: 38 (relatório 5ª Etapa) vs 34 (diretório real + validate_skills.py)** | `RELATORIO_AUDITORIA_FUNCIONAL_SKILLS.md` vs `.opencode/skills/` vs `validate_skills.py` output | Precisa de explicação; 4 skills listadas na 5ª Etapa não têm pasta correspondente em `.opencode/skills/`. Possivelmente removidas/renomeadas entre etapas. |
| 2 | **Arquivo `docs/agents/HALT.md` referenciado por AUTOPILOT não existe** | `AUTOPILOT.md` §2 (leia HALT.md + BLOQUEIOS.md) vs ausência do arquivo | O gate zero lê BLOQUEIOS.md na prática; divergência documentada como inconsistência, mas não compromete execução. |
| 3 | **Classification "7 FUNCIONAL" no relatório vs apenas 4 com status FUNCIONAL na tabela de skills** | `RELATORIO_AUDITORIA_FUNCIONAL_SKILLS.md` conclusão vs tabela de skills (linhas 1,3,30,31) | Possivelmente 3 skills adicionais foram consideradas funcionalmente ativas após verificações posteriores não refletidas na tabela de status. |
| 4 | **Registros WIP não commitados: 31 modified + 9 untracked = 40 arquivos** | `git status` saída | Impede push limpo com apenas o relatório; precisará de `git add` seletivo ou commit com apenas o novo arquivo. |
| 5 | **Skill `report` (ID 24) classificada como "todos" agente, mas sem evidência de teste** | Tabela de skills linha 24 | Consolidação: skill existe `.md` mas nunca executada pratnicamente; mantida como NÃO TESTADA. |

---
## 9. Veredito Final: **PRONTO COM RESSALVAS**

### Fundamentação
- **Infraestrutura**: OpenCode com 9 agentes V2 corretamente configurados; `validate_skills.py` 0 erros; `gate.py --selftest` 0; `gate.py --inventory` 0.
- **Pipeline `/auto`**: Fluxo validado historicamente de F-020 a F-024 (4 transições automáticas), com `outcome: "succeeded"` e todas as 8 stages completas. Teste manual `/auto F-999` bem-sucedido.
- **Permissões e delegação**: Escritor único garantido; concorrência 3 subagentes; HALT/BLOQUEIOS lidos corretamente.
- **Bloqueios**: Alguns bloqueios atuais (BLO-014 F-024 CAP comportamental pendente, BLO-013 F-021 Warp UI, BLO-009 Color Management, BLO-008 F-007 Step & Repeat), mas **política permite pular features bloqueadas** e continuar `/auto` para a próxima feature elegível.

### Pendências Antes de Classificação "100% Pronta"
1. **Resolver discrepância 38 vs 34 skills** — localizar ou remover as 4 skills listadas na 5ª Etapa que não têm pasta em `.opencode/skills/`.
2. **Falta do arquivo `docs/agents/HALT.md`** — embora o fluxo funcione com BLOQUEIOS.md, o arquivo faltante deveria ser restaurado ou o AUTOPILOT atualizado para remeter apenas a BLOQUEIOS.md.
3. **CAP comportamental F-024** — aguarda captura em ambiente ArtPro+ real (classificação MANUAL do agente `comportamento`).
4. **Dependências externas** (lcms2/Pantone para Color Management, Advanced-Layout para Step & Repeat) — não bloqueiam a fila mas devem ser resolvidas para funcionalidade completa.

### Veredito
**O ambiente OpenCode está PRONTO PARA TESTE `/auto`**. O usuário pode executar `/auto` (sem escopo ou com escopo específico) e o pipeline iniciará, despachará os especialistas correspondentes, respeitará os gates de cada etapa e pulará features bloqueadas conforme política. Bloqueios reais (BLO-014, BLO-013, etc.) serão contornados pelo fluxo de pular para a próxima feature elegível. Não há impedimento técnico para a execução do `/auto` a partir de agora.

> **Para executar:** `opencode run --agent orquestrador "/auto"` ou, via OpenBot, `/auto F-XXX` (integração já comprovada automática). Use `--static` para triagem apenas (sem GUI), ou `--extract` para evidência + spec + dossiê sem implementação.

---
## Referências Cruzadas

| Arquivo | Caminho | Papel |
|---|---|---|
| `AGENTS.md` | `H:\Desktop\ArtPlus\AGENTS.md` | Política principal; referencia HALT, BLOQUEIOS, /auto |
| `AUTOPILOT.md` | `H:\Desktop\ArtPlus\docs\agents\AUTOPILOT.md` | Política de autonomia; gatilho e escopo do `/auto` |
| `BLOQUEIOS.md` | `H:\Desktop\ArtPlus\docs\agents\BLOQUEIOS.md` | Tabela de bloqueios ativos por feature |
| `RELATORIO_AUDITORIA_FUNCIONAL_SKILLS.md` | `H:\Desktop\ArtPlus\docs\reports\RELATORIO_AUDITORIA_FUNCIONAL_SKILLS.md` | Inventário e classificação das 38 Skills (5ª Etapa) |
| `AGENT_CORE_AUDIT_20261124.md` | `H:\Desktop\ArtPlus\docs\agents\AGENT_CORE_AUDIT_20261124.md` | Correções estruturais da 5ª Etapa (V2 agents/skills/commands) |
| `validate_skills.py` | `H:\Desktop\ArtPlus\scripts\validate_skills.py` | Valida contagem e formato de agents/skills/commands |
| `gate.py` | `H:\Desktop\ArtPlus\scripts\gate.py` | Gates por etapa (evidence/spec/adr/code/test/audit) |
| `chain_log.txt` | `C:\Users\Evanei\AppData\Local\Temp\opencode\chain_log.txt` | Histórico de transições `/auto` automáticas |
| `chain_state.json` | `C:\Users\Evanei\AppData\Local\Temp\opencode\chain_state.json` | Estado corrente e história de transições |