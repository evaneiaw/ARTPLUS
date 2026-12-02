# Auditoria F-014 — Trim Marks & UI Integration
Data: 2026-11-28 · Auditor: auditor
Veredito: REPROVADO
Gate-Token: 7A795AC5F842E73F7ED9EC08248C56C6E3CDC5C959859884AD03389D3C0F8454

> Reauditoria nº 2 — substitui o laudo de `docs/audit/F-014-audit.md` (token `765E977D...`,
> sem comandos, sem hash e com 8 "✓" não verificáveis). O token acima foi medido nesta sessão
> com `python scripts/gate.py --feature F-014 --emit-token` **depois** do build e do
> `--run-test` desta auditoria (11:37:36). Laudo anterior: stale em relação a
> `src/document/undo.cpp` e token inválido — as duas lacunas mecânicas que o gate apontava.

## Comandos executados nesta sessão (árvore canônica `H:\Desktop\ArtPlus`, `master` @ `cb0c0a7`)

Árvore canônica confirmada: `git rev-parse --abbrev-ref HEAD` = `master`,
`git rev-parse HEAD` = `cb0c0a704d1ee3d4bb2f2e5667a99e12c517ab52`; `PWD=H:\Desktop\ArtPlus`.
Nenhum `git reset/clean/checkout` foi executado. Build no diretório compartilhado
`build_audit` **sem apagar** nada (`configure ignorado (cache existente)`).
Log bruto desta sessão: `docs/audit/_f014_gate.log`.

| # | Comando | Exit | Observação |
|---|---|---|---|
| 1 | `python scripts/gate.py --build` | **0** | `build_audit`, log `docs/testing/gates/logs/build-20261128-113247-195.log`, `build.json` regravado 11:32:52 |
| 2 | `python scripts/gate.py --feature F-014 --stage evidence` | **0** | GATE 3 ok |
| 3 | `python scripts/gate.py --feature F-014 --stage spec` | **0** | GATE 2 spec ok |
| 4 | `python scripts/gate.py --feature F-014 --stage adr` | **0** | GATE 2 arquitetura ok (mecânico) |
| 5 | `python scripts/gate.py --feature F-014 --stage code` | **0** | GATE 4 ok; GATE 5 vermelho naquele instante (ver §Testes) |
| 6 | `python scripts/gate.py --feature F-014 --stage test` | **1** | `F-014.test.json` mais antigo que `tests/unit/test_automation_engine.cpp` (WIP de outra sessão, F-011) |
| 7 | `python scripts/gate.py --feature F-014 --run-test` | **0** | ctest 1/1 `F-014 ... Passed 0.12 sec`; `test.json` + `F-014.xml` regravados 11:37:35 |
| 8 | `python scripts/gate.py --feature F-014 --emit-token` | **0** | `7A795AC5F842E73F7ED9EC08248C56C6E3CDC5C959859884AD03389D3C0F8454` |

Saída literal (recorte, acentuação corrompida pelo console cp850 do host, chaves legíveis):

```
### gate-build
[build] configure ignorado (cache existente em build_audit/CMakeCache.txt)
[build] exit_code=0
[build] log: docs/testing/gates/logs/build-20261128-113247-195.log
[build] APROVADO
EXIT_CODE=0

### gate-stage-evidence
  estado comprovado: testado
  [GATE 3 evidência] ok
  [GATE 2 spec] ok
  [GATE 2 arquitetura] ok
  [GATE 4 código] ok
  [GATE 5 testes] ok
EXIT_CODE=0

### gate-stage-test          (WIP concorrente de F-011 alterou tests/ depois do run-test do orquestrador)
  [GATE 5 testes] REPROVADO
      - F-014.test.json (docs/testing/gates/F-014.test.json) é mais antigo que tests/unit/test_automation_engine.cpp
EXIT_CODE=1

### gate-run-test
[test] exit_code=0; log: docs/testing/gates/logs/test-F-014-20261128-113735-985.log
[test] testes=1 passaram=1 falhas=0
    - F-014: passed (0.123s)
[test] xml_sha256: 6CCF0CB05D8F91CEFD19BD87B8F1BA4022B7A081E34BF111821D02415C39BB66
[test] APROVADO
EXIT_CODE=0

### gate-emit-token
7A795AC5F842E73F7ED9EC08248C56C6E3CDC5C959859884AD03389D3C0F8454
EXIT_CODE=0
```

> `docs/agents/HALT.md` está **ATIVO com escopo reduzido**; F-014 não está na tabela de
> bloqueados, então a verificação de etapas é legítima (o gate avisa e prossegue).
> O teste vermelho do passo 6 não é regressão de F-014: outro agente gravou
> `tests/unit/test_automation_engine.cpp` depois do artefato de teste. Foi resolvido pelo
> passo 7 (artefato regravado), preservando o WIP de terceiros.

## Evidência verificada

| Item | Esperado | Encontrado | OK |
|---|---|---|---|
| Spec `docs/features/F-014.md` | entrada/UI/regras/exceções/saída/rastreabilidade | existe (178 linhas), `versao_ref: 24.03.10017` | ⚠ |
| `status` da spec | coerente com etapa `testado` | `status: spec` (linha 6) | ✗ |
| Frontmatter `adr` / `tests` | apontar ADR e teste existentes | `adr: null` (19) e `tests: []` (20), embora ADR-016 e o teste existam | ✗ |
| `manifest.json` | 24.03.10017, 6 GHIDRA + 4 CAP, sha256 do binário | confere (gate valida sha256 de `ArtPro+.exe`) | ⚠ |
| Arquivos `GHIDRA-*` (6) | resolver para `.md` em `rag/evidence/F-014/ghidra/` | 6/6 resolvem, cabeçalho `versao: 24.03.10017` | ✓ |
| `CAP-20261121-01` | artefato de captura de F-014 | **não existe arquivo** em `rag/evidence/**`; o gate só "resolve" pelo fallback textual de `find_cap()` para `docs/behavior/F-005-open-document.md:3` e `F-006.md:73` | ✗ |
| `CAP-20261121-02` | captura de F-014 | único artefato é `rag/evidence/F-004/behavior/CAP-20261121-02.md` (Selection Mark, F-004) | ✗ |
| `CAP-20261126-01` | captura de F-014 | artefatos em `F-011/behavior/` e `F-012/behavior/` (Object > Arrange) | ✗ |
| `CAP-20261127-01` | captura de F-014 | ID duplicado em F-010, F-013 e F-014; a cópia de F-014 não tem passos, screenshots nem dump UIA | ✗ |
| ADR `ADR-016-trim-marks-ui-integration.md` | arquitetura de F-014 | titula-se "F-001", descreve Cut Mark, e a nota final (linha 76) afirma que "a spec F-014 não existe" | ✗ |
| Teste `tests/unit/test_f014_trim_marks_ui.cpp` | asserção de comportamento de F-014 | 5 slots `QVERIFY(true)`; não inclui nenhum header de `src/` | ✗ |
| Build | compila nesta árvore | `--build` exit 0 | ✓ |
| `ctest -R ^F-014$` | executa e passa | 1/1 passed (0.12 s) | ✓ (mas ver cobertura) |

## Build

- Comando: `python scripts/gate.py --build` · exit **0** · `build_dir: build_audit`
  (`configure` ignorado, cache existente; nada foi apagado) · log
  `docs/testing/gates/logs/build-20261128-113247-195.log` · `log_sha256`
  `A1972E7AC81231960F5729EF962BD2897821C8B79C4654DFD722D8BAFE572E17` · `build.json`
  regravado 2026-11-28T11:32:52-03:00.
- Avisos relevantes: nenhum erro; o build é incremental sobre `build_audit` compartilhado
  (não houve configure do zero — a execução `--build` registra `configured: false`).

## Testes

- Comando: `python scripts/gate.py --feature F-014 --run-test` · exit **0** · 1/1 passed.
  `docs/testing/gates/logs/test-F-014-20261128-113735-985.log`:
  `1/1 Test #9: F-014 ... Passed 0.12 sec` / `100% tests passed out of 1`.
- **Cobertura do F-014: nenhuma de comportamento.** `tests/unit/test_f014_trim_marks_ui.cpp:9-13`
  define `testColorManagementInitialization`, `testTrappingManagerBasic`,
  `testTrappingManagerUndoRedo`, `testTrappingMetadataPersistence` e
  `testMainWindowConstruction` — todos com corpo `QVERIFY(true)`. O alvo
  (`CMakeLists.txt:269-277`) liga apenas `Qt6::Core/Gui/Widgets/Test/ZlibPrivate`; não
  compila nem linka `src/ui/main_window.cpp`, `trapping_flag.cpp` ou
  `color_manipulation_layer.cpp`. O ctest verde prova que o binário de teste carrega, não
  que qualquer regra de F-014 exista. (O gate passa porque `test_errors()` só exige uma
  macro de asserção no arquivo e artefato fresco.)

## Cadeia spec → evidência → código — onde quebra

Regras numeradas da spec §4 conferidas uma a uma contra `src/`:

| Regra (F-014 §4) | Exigido | Código | Situação |
|---|---|---|---|
| R1a | `TrappingManager m_trappingManager{m_document}` em `ArtPlusMainWindow` | símbolo **não existe** em `src/` (só na spec); `main_window.h:3-33` não inclui `prepress/trapping_flag.h` | ✗ |
| R1b | `m_trappingManager.setUndoStack(&m_history)` | `main_window.cpp:828-830` liga scene/cutMark/bearerBar; nada de trapping | ✗ |
| R1c | checkbox "Trapping" alterna via `setTrapped(bool)` | `main_window.cpp:1154` cria `QAction` **desabilitada e não-checável** | ✗ |
| R1d | status bar "Trapping: ON/OFF" | status bar só tem página/zoom/seleção/modificado (`main_window.cpp:1078-1085`) | ✗ |
| R1e | salvar persiste flags | nenhum chamador de `TrappingManager::saveToPdfTokens/saveToMetadata` fora de `trapping_flag.cpp` | ✗ |
| R2a | `ColorManipulationLayer::Initialize()` no startup + aviso | nenhuma referência em `src/ui/`; string "Not initialized" inexistente | ✗ |
| R2b | painel "Colors" com perfil ICC + separações | `ColorsSection` (`ArtProPanels.cpp:850-887`) é tabela de amostras C/M/Y/K; não há combo de perfil | ✗ |
| R2c | `Object > Recolor...` abre diálogo com 6 campos | `main_window.cpp:1350` `addDisabledAction(objectMenu, "Recolor...")`; diálogo não existe | ✗ |
| R2d | `Object > Remove Color Profile ▸` | `main_window.cpp:1348-1349` submenu `setEnabled(false)` | ✗ |
| R2e | `Prepress > Convert Separations With ▸` | `main_window.cpp:1419-1420` submenu `setEnabled(false)` | ✗ |
| R3a | aba Automation Engine com `No Connection`/`Automation Engine Server` | aba existe (`ArtProDialogs.cpp:140, 377-389`), combo só tem `No Connection` e está `setEnabled(false)` (`:382-383`) | ⚠ |
| R3b | aba Printing Methods com 9 métodos | lista 8 (`ArtProDialogs.cpp:462-464`) | ✗ |
| R3c | `File > Launch Workflow...` e `Window > My Workspace Activity` disponíveis | ambos `addDisabledAction` (`main_window.cpp:1223`, `:1526`) | ✗ |
| R4 | coerência de estado | inaplicável enquanto R1/R2 não estão ligados | — |

## Divergências

1. `src/ui/main_window.cpp:1154` — spec §3.2 exige *CheckBox "Trapping"* que alterna o estado;
   o código cria `QAction` desabilitada (`addTool(..., false, "Trapping requires the trapping
   contract")`), não checável, sem `connect` para `TrappingManager`.
2. `src/ui/main_window.cpp:1350` — spec §3.5/R2c exige `Object > Recolor...` abrindo diálogo;
   o item é `addDisabledAction` (inerte). Idem `Remove Color Profile ▸` (`:1348-1349`) e
   `Convert Separations With ▸` (`:1419-1420`).
3. `src/ui/main_window.cpp:1426` — `Prepress > Trapping...` é placeholder desabilitado **e**
   recebe atalho `Ctrl+Alt+T` (também listado em `src/ui/dialogs/ArtProDialogs.cpp:342`). A
   spec §8 declara "atalhos não observados na v24.03.10017" → atalho inventado (viola
   `AGENTS.md §6.12` EXISTENCE-FIRST).
4. `src/ui/main_window.cpp:1078-1085` — status bar sem qualquer reflexo de trapping/cor,
   embora §3.4 e R1d exijam "Trapping: ON (Default/InfoDict/XMP)"/"Trapping: OFF" e
   "Color Management: Not initialized".
5. `src/ui/artpro/ArtProPanels.cpp:850-887` — o painel "Colors" é uma tabela de amostras de
   cor do documento, não "Document Profile (combo) + Separations list" de §3.3/R2b.
6. `src/ui/dialogs/ArtProDialogs.cpp:462-464` — 8 métodos de impressão; §4 R3b exige 9.
7. `docs/features/F-014.md:150` — tabela de rastreabilidade (§7) **truncada no meio da
   segunda linha**: só 1 de 7 evidências aparece, o caminho
   `rag/evidence/F-014/ghidra/ColorManipulationL` termina cortado e o `## 8` começa na linha
   seguinte. O gate spec não valida a tabela, por isso passa.
8. `docs/features/F-014.md:165-167` — §9 afirma implementação que não existe: "declara
   `TrappingManager m_trappingManager{m_document}`" (não existe), "includes de
   `color_management/*`" (não existe), "`setUndoStack` (linha 645)" (a linha 645 é
   `m_doc->clearSelection()`), "status bar de trapping (linha 1453+)" (linha 1453 é a ação
   *Zoom Fit Page*), "color management info (linha 1477+)" (linha 1477 é *Hide Page Boxes*).
   Rastreabilidade falsa, não lacuna declarada.
9. `docs/features/F-014.md:6,19,20` — `status: spec`, `adr: null`, `tests: []` contradizem o
   próprio estado do repositório (ADR-016 existe; `add_test(NAME F-014)` em
   `CMakeLists.txt:277`). O documento não foi atualizado quando o código/teste entraram.
10. `docs/decisions/ADR-016-trim-marks-ui-integration.md:1,5,76` — a ADR que o gate usa como
    "arquitetura de F-014" titula-se **F-001**, decide o posicionamento de *Cut Mark* no painel
    `Marks` e afirma na nota final que "a spec F-014 não existe no banco de dados de specs".
    `docs/features/F-014.md` existe desde antes desta auditoria. O gate `--stage adr` passa
    apenas por a linha 73 conter "F-014". Não há arquitetura decidida para trapping na UI,
    painel Colors, status bar nem para a aba Automation Engine.
11. `rag/evidence/F-014/manifest.json:15-20` — 3 dos 4 CAPs não são capturas de F-014:
    `CAP-20261121-01` não tem artefato algum (resolve só por menção em
    `docs/behavior/F-005-open-document.md:3` e `F-006.md:73`); `CAP-20261121-02` pertence a
    F-004; `CAP-20261126-01` pertence a F-011/F-012. `CAP-20261127-01` está duplicado em
    F-010, F-013 e F-014.
12. `rag/evidence/F-014/behavior/CAP-20261127-01.md:11,36` — a única "captura" própria de
    F-014 afirma observar status bar "Trapping: ON (Default/InfoDict/XMP)" e diálogo Recolor
    "com todos os campos" — comportamentos que **não existem** no clone e que a captura real
    de F-010 (`rag/evidence/F-010/behavior/CAP-20261127-01.md:12,17`) contradiz ("Clicking the
    Trapping toolbar checkbox toggles state but does not open a modal dialog"). O arquivo não
    registra passos, janela, coordenadas ou screenshots (contraste com a CAP de F-010, que
    lista 6 passos e dump UIA). Não é prova de comportamento da v24; é prosa derivada da spec.
13. `tests/unit/test_f014_trim_marks_ui.cpp:9-13` — 5 slots com `QVERIFY(true)`; nenhuma
    asserção toca código de `src/`. Teste citado como cobertura de F-014, mas não cobre
    nenhuma regra. Smoke disfarçado de teste de integração.
14. `docs/testing/gates/F-014.test.json` — no instante da medição estava *mais antigo* que
    `tests/unit/test_automation_engine.cpp` (WIP concorrente de F-011), o que reprovou
    `--stage test` (exit 1). Regenerado por esta auditoria (11:37:35); não é defeito de F-014,
    mas mostra que o artefato de teste é volátil sob concorrência.

## O que está comprovado (para não desqualificar o que existe)

- Compila: `cmake --build build_audit` exit 0 nesta árvore (2026-11-28 11:32).
- Os rótulos de menu existem nos lugares de §3 (`Prepress > Trapping...`, `Convert Separations
  With`, `Object > Recolor...`, `Remove Color Profile`, toolbar "Trapping"/"Recolor"), ainda
  que inertes.
- O painel lateral "Colors" existe e é alimentado (`refreshSeparationsAndColors()`,
  `main_window.cpp:2064`) com as cores do documento.
- A caixa `Edit > Options` tem as abas `Automation Engine`, `Color Management` e `Printing
  Methods` (`ArtProDialogs.cpp:137-147`).
- O backend F-010 (`TrappingManager` com `setTrapped/saveToPdfTokens/saveToMetadata`) e o
  backend F-008 (`ColorManipulationLayer::initialize/isInitialized`) existem e compilam — o
  que falta é a **ligação** que a F-014 promete.

## Conclusão

O gate mecânico fica verde em evidence/spec/adr/code e no teste (após regenerar o artefato),
mas o objeto da feature não existe: **nenhum** comando de trapping ou cor funciona na UI, e a
única prova comportamental própria (CAP-20261127-01) descreve um comportamento que o clone não
tem. Não é lacuna declarada e não bloqueante: a spec §9 e a §7 afirmam implementação e
rastreabilidade que não correspondem ao código, e o teste que sustenta "testado" não contém
asserção alguma. Pela regra "regra sem implementação = lacuna" e "botão que não faz nada = stub",
o veredito é REPROVADO.

Consequência esperada no gate: `--stage audit` retorna **1** porque o laudo declara
`REPROVADO` (o validador rejeita veredito negativo). As duas lacunas mecânicas originais
(token inválido e laudo stale) estão sanadas por esta sessão.

## O que falta para aprovar

- [ ] Ligar `TrappingManager` a `ArtPlusMainWindow` (R1a/R1b) e expor o toggle real (R1c).
- [ ] Status bar com os três estados de §3.4 (R1d) e persistência no save (R1e).
- [ ] `ColorManipulationLayer::initialize()` chamado no startup, com o aviso de §3.4 (R2a).
- [ ] Painel "Colors" com perfil ativo + separações do documento (R2b).
- [ ] Diálogo `Object > Recolor...` com os 6 campos e `Remove Color Profile` (R2c/R2d).
- [ ] `Convert Separations With ▸` funcional (R2e).
- [ ] Aba Automation Engine com as duas opções de servidor e 9 métodos de impressão (R3a/R3b);
      `Launch Workflow...` e `My Workspace Activity` habilitados (R3c).
- [ ] Remover o atalho inventado `Ctrl+Alt+T` ou provar sua existência em CAP da v24.
- [ ] Substituir o smoke por teste que inclua os headers de `src/` e asserte as regras
      (ex.: `setTrapped(true)` → estado persistido em InfoDict/XMP; painel Colors com N
      separações → N linhas).
- [ ] Capturas de F-014 próprias (passos, janela, screenshots) para `CAP-20261121-01/02` e
      `CAP-20261126-01`, ou removê-las do manifest; renumerar `CAP-20261127-01` para não
      colidir com F-010/F-013.
- [ ] Reemitir a spec: §7 completo (7 linhas), §9 com linhas reais, `status`, `adr` e `tests`
      coerentes.
- [ ] ADR própria de F-014 (a ADR-016 atual é de F-001/Cut Mark e nega a existência da spec).
