# INVENTORY.md — fila de módulos e estado de cobertura

Fonte única da verdade de versão: `docs/agents/REFERENCE_VERSION.md` — Esko ArtPro+ **v24.03.10017**.

**Estado comprovado**, derivado por `python scripts/gate.py` e revalidado em **2026-12-04** (restauração; ver Histórico) (árvore canônica, build única em `src/build`; 6 laudos medidos na sessão). Nenhum estado pode ser elevado à mão: o que o gate não prova, o inventário não declara.

Estados do pipeline: `triado` → `analisado` → `comportamento` → `spec` → `arquitetado` → `implementado` → `testado` → **`bloqueado`**. Terminal alternativo para funcionalidades fora do escopo v24: **`fora-do-escopo-v24`** (não implementar no clone).

## Tabela de cobertura

| # | Feature | Módulo/Binário | Estado comprovado | Declared (INVENTORY) | Pendência | Próxima ação |
|---|---|---|---|---|---|---|
| 1 | Cut Mark (F-001) | DocumentMarks.dll | **auditado** | testado | Evidência v240 (37 `.md`, hash `E47328BD…4B3C0FA102`), `CutMarkTests` 1/1 passed. Laudo F-001 stale. | reauditar |
| 2 | Mark Set (F-002) | DocumentMarks.dll | implementado | implementado | Evidência v240 (13 IDs), `MarkSetProcessor` 19/19 passed. Laudo F-002 stale. | reauditar |
| 3 | Bearer Bar (F-003) | DocumentMarks.dll | **auditado** | testado | `BearerBarTests` 11/11 passed. Laudo F-003 stale. | reauditar |
| 4 | Selection Mark (F-004) | PDFObjectActions.dll | **fora-do-escopo-v24** | fora-do-escopo-v24 | CAP-20261121-02 confirma ausência na v24. UI existente baseia-se em v25. | manter fora-do-escopo |
| 5 | Open Document (F-005) | Document.dll | auditado | auditado | R1–R9 restaurados na UI nova (dispatcher único, rota por m_dispatcher.open, título U+2013, relayout). Laudo r1 APROVADO COM RESSALVAS (token 731D48A8...6821B, rc0). Ressalvas: Ctrl+O vs ADR R1, legenda Open vs Open File, spec cita TODO inexistente, contagem 16 slots. | corrigir ressalvas |
| 6 | Save Document (F-006) | Document.dll | **auditado** | auditado | E10 corrigido (QSaveFile + saveToDevice) e provado (30 slots, E10 executado sob ctest); auditoria r2 APROVADO COM RESSALVAS (token 18F8C447...CF75CF67) e --stage audit rc0. Ressalva A: UI reescrita descarta SaveResult e nao avisa falha de I/O; demais ressalvas declaradas. | corrigir ressalva A (UI) e R1.2/backupPath |
| 7 | Step & Repeat (F-007) | LayoutEngine.dll | **bloqueado** (BLO-008, ACEITO) | bloqueado | **Aceito pelo proprietário (2026-12-01):** dependência de módulo/licença não adquirida. `LayoutEngine.dll` não tem UI/diálogo; parâmetros reais vivem no Grid Inspector (`GRID INSPECTOR/*`), e a string de licença exige ArtPro+ Advanced/Layout. Não implementar; não redistribuir. Evidência: `rag/evidence/F-007/rea/LayoutEngine_steprepeat_strings.md`. | manter aceito |
| 8 | Color Management (F-008) | ColorManipulationLayer.dll | **auditado** | testado | `ColorManagement` 28 funções/121 asserções passed. Laudo F-008 stale. | reauditar |
| 9 | Gerenciamento de Objetos (F-009) | Document.dll | **auditado** | auditado | R1–R5 implementados (R1 escopos/targetLayer, R5 applyProperties transacional); ObjectManagerTests 23 slots verdes; auditoria r2 APROVADO COM RESSALVAS (token 8B1D43BD...DA20D, --stage audit rc0). Ressalvas: spec §175-176 cita integração inexistente, manifest aponta ArtPro+.exe, status spec desatualizado. | manter / corrigir ressalvas |
| 10 | Trapping (F-010) | PDFObjectLayer.dll | auditado | auditado | Backend Info/XMP corrigido (D1 token, D4 XMP por valor, D5 /Info preservado) e coberto por 4 testes reais (18 slots); controle Trapping habilitado/ligado; laudo r3 APROVADO COM RESSALVAS (token 33F76A13...7AB0, rc0). Ressalvas: diálogo real de Trapping e status bar declarados nao implementados; build incremental. | manter / ressalvas declaradas |
| 11 | Automation Engine (F-011) | DocumentAutomationEngine.dll | **auditado** | auditado | `AutomationEngineTests` 1/1 passed; gate `--stage audit` verde em 2026-11-30 após build única em `src/build`. | manter |
| 12 | DocumentEdit (F-012) | DocumentEdit.dll | **auditado** | auditado | R1–R8 implementados conforme spec revista; teste real 7 slots (DocumentEditF012Tests) e build rc0; auditoria r3 APROVADO COM RESSALVAS (token 99C00E4A...BF6D, --stage audit rc0). Ressalvas: paint CMYK sem evidência, build incremental, determinismo 1 execução pós-fix, cobertura parcial de ramos. | manter / fechar ressalvas |
| 13 | Trim Marks UI (F-014) | ArtPro+.exe | auditado | auditado | Teste real F014TrimMarksUITests (8 slots); Trapping ligado (sinal/save/open sync) e ColorManipulationLayer inicializado; laudo r3 APROVADO COM RESSALVAS (token 95729198...48DA, --stage audit rc0). Ressalvas: ADR-017 ainda com texto pré-correção, codigo: omite trapping_flag, resumo histórico; D2 declaradas. | corrigir ressalvas documentais |
| 14 | Trim Marks (F-013) | DocumentMarks.dll | **auditado** | auditado | Gate: evidence/spec/adr/code/test/audit ok (estado comprovado auditado). Nota de registro: feature rastreada fora da tabela historica; incluir nos relatorios. | manter |
| 15 | Action List Integration (F-015) | NDLModelActionList/automation | auditado | auditado | R1 implementado (ActionType 75/76/77, Group/Ungroup corrigidos) e 39 slots reais; falhas honestas em play/playAction/ActionImpl; CAP real CAP-20261201-02; laudo r3 APROVADO COM RESSALVAS (token 22A6EDD7...B13A, rc0). Ressalvas: R2/R4/UI, R3 parcial, validate stub, batch inerte, build incremental. | manter / ressalvas declaradas |
| 16 | LayoutEngine backend (F-017) | LayoutEngine.dll | **bloqueado** (BLO-012, ACEITO) | bloqueado | Stubs honestos (bool -> false; Load nao valida; sem falso sucesso); LayoutEngineF017Tests 5 slots; spec corrigida (7 IDs sao enderecos de secao; 7 nomes sao scaffolding). Laudo r2 APROVADO COM RESSALVAS (token C8CE863A...5909, --stage audit rc0). Nao implementado por BLO-012. Ressalvas: CAP fraco, evidencia duplicada, build incremental. | manter aceito |
| 17 | Variables backend (F-018) | VariablesViewLayer.dll | **auditado** | auditado | Backend Gvv* honesto (UpdateGraph/load/save -> false + TODO; m_enabled=false); 22 slots (VariablesF018Tests); CAP-20261201-06 real (12 shots do ArtPro+: Variables sem UI nos caminhos varridos; Variable Data = F-016); laudo r3 APROVADO COM RESSALVAS (token ED09BAF4...B093, --stage audit rc0). Ressalvas: submenus nao varridos, XML por suite, build incremental, D4/D6 ausentes declaradas. | manter / ressalvas declaradas |
| 18 | Variable Data (F-016) | DocumentVariableData.dll | **auditado** | auditado | Backend `variable_data.h/.cpp` (contrato D3) e 25 slots reais; CAP positivo (CAP-20261201-03/04/05) da UI original; paineis Variable Data nao existem no clone (UI nao tocada). Laudo r1 APROVADO COM RESSALVAS (token 59700414...7351, rc0). Ressalvas: expandObject/idempotencia, BOM, build incremental. | manter / ressalvas declaradas |
| 19 | Barcode (F-019) | DocumentBarCode.dll | auditado | auditado | Backend EAN-13 + Code128 Set B (`barcode.h/.cpp`), check digit, grupo Path+Text, metadata e undo; `Add Barcode`/Ctrl+Shift+B e toolbar ligados; `Convert to Barcode` segue desabilitado; 13 slots; CAP-20261201-07; laudo r1 APROVADO COM RESSALVAS (token BDEAD706...6AB5, --stage audit rc0). Ressalvas: quiet zone ISO nao medida, fonte 9 pt TODO, 37 simbologias/2D fora, build incremental. | manter / ressalvas declaradas |
| 20 | Dimensions (F-020) | DocumentDimensions.dll | auditado | auditado | `src/prepress/dimensions.h/.cpp`: caixa de cotas (Path+Text), marca do TrimBox (210/297 mm), metadata `metadata.Dimensions` e undo (`Place PDF files`/`Unlink Placed Art`); `Add Dimensions` (Ctrl+Shift+L) e `Add Dimensions Mark` ligados; 20 casos (DimensionsF020Tests); CAP-20261201-08; laudo r7 docs/audit/F-020-audit-20261202-r7.md APROVADO COM RESSALVAS (token 69B2024DE145B1B2CAA2C005E276E3548404DF7F00D7E1B5CD8B0D683176E77A); ressalvas: Esko_DimensionObject nao escrito, flyout nao recriado, lineStyle/rotation sem efeito, camada permanece no undo, build incremental | manter / ressalvas declaradas |
| 21 | Placed Art (F-023) | DocumentPlacedArt.dll | **auditado** | auditado | `src/prepress/placed_art.h/.cpp`: place de paginas PDF (link), clip por page box (canvas e export), unlink/embed, metadata e undo (`Place PDF files`/`Unlink Placed Art`); `File > Place File...` ligado; painel/dialogos ausentes por LEI MAXIMA. 16 slots (PlacedArtF023Tests); CAP-20261201-11; laudo r2 APROVADO COM RESSALVAS (token 6A6709BB...E86E, --stage audit rc0). Ressalvas: Update/Replace/missing link fora da v1, Esko_PlacedArt nao escrito, build incremental. | manter / ressalvas declaradas |
| 22 | Warp (F-021) | DocumentWarp.dll | spec | spec | Evidência: 20 GHIDRA-DocumentWarp + CAP-20261201-09; spec completa; ADR/código/testes/auditoria ausentes (gate adr/code/test/audit rc1). | arquitetura -> ADR -> implementacao -> testes -> auditoria |
| 23 | Ink Eater Areas (F-022) | DocumentInkEater.dll | analisado | analisado | Evidência: manifest + CAP-20261201-10; sem docs/features/F-022.md, sem src/prepress/ink_eater.* e sem testes no tree (gate spec/code/test/audit rc1). | documentacao (spec) -> arquitetura -> implementacao -> testes -> auditoria |
| 24 | F-024 (não documentada) | — | triado | triado | FEATURE_MATRIX declara Bloqueado, mas não há registro em BLOQUEIOS/HALT, spec, evidência ou auditoria; gate prova triado. | confirmar bloqueio com o proprietário; não implementar sem registro formal |
| 25 | Marks Engine (F-025) | DocumentMarks.dll | triado | triado | FEATURE_MATRIX/INVENTORY declaram auditado; laudo F-025-audit-20261203-r1.md ausente; gate prova triado (evidence/spec/adr/code/test/audit reprovados). | reconstituir evidência/laudo e reauditar; não elevar a auditado sem prova |
| 26 | LayoutEngine - Processamento de Layout e Marcas (F-026) | LayoutEngine.dll | triado | triado | Spec e ADR-F-026 existem; BLO-012 aceito (licença Advanced/Layout); manifest de evidência ausente; auditoria F-026 REPROVADO; gate prova triado. | manter bloqueado BLO-012; não implementar |

## Rebaixamento e reauditoria de 2026-12-01 (frescor, não regressão de produto)

`src/ui/main_window.cpp` foi reescrito pela sessão de F-023 (Placed Art) às 22:18:55, depois do
build e dos `.test.json` das 22:09 — as 6 features que declaram esse arquivo caíram para
`implementado` no gate por artefato stale. Foram então regenerados os artefatos e reauditadas uma
a uma, com token medido na sessão do auditor e `--stage audit` rc0 **reexecutado pelo orquestrador**:

| Feature | Laudo | Token (medido) |
|---|---|---|
| F-005 | `docs/audit/F-005-audit-20261201-r6.md` | `07C728EAB81538BB31A41B0DB3698513924F78422D4AB0B2CC0FBE9778E4252E` |
| F-010 | `docs/audit/F-010-audit-20261201-r6.md` | `3FFFAA08245D4089B61F266ADF58C6E247343BC1776B91996AA6FE11E5457599` |
| F-014 | `docs/audit/F-014-audit-20261201-r7.md` | `BC1AE0954E01EB1475B9FDCA2EF91330BFCC286B9A7088205097B010D19621BB` |
| F-015 | `docs/audit/F-015-audit-20261201-r7.md` | `740A220B1620DE3F16484CD57E11D24C9474FACE769C2C72A5A3D251AB66498C` |
| F-019 | `docs/audit/F-019-audit-20261201-r3.md` | `3B1C4B151FBAE4B0DFB120E31E3A59096730D5D3A5AAE98C07AC32C125292B93` |
| F-020 | `docs/audit/F-020-audit-20261201-r3.md` | `E91549DF9DDCAC930A5ACF25A8736E678F6E1119F1E7D0A5770E90B3A75A62EE` |

Build de referência: `build.json` 2026-12-01T22:25:39, exit 0. Testes: `.test.json` 22:37:37–40,
exit 0, 1 suíte passed / 0 falhas em cada. Qualquer nova edição em `src/ui/main_window.cpp`,
`src/pdf/pdf_exporter.cpp`, nas specs ou nos artefatos invalida estes laudos e exige nova rodada —
não basta reescrever a linha. `F-004` permanece `fora-do-escopo-v24` (CAP negativo na v24; o gate
não compara estágios nesse estado).

## Cobertura por estado comprovado

- **auditado**: 18 (F-001, F-002, F-003, F-005, F-006, F-008, F-009, F-010, F-011, F-012, F-013, F-014, F-015, F-016, F-018, F-019, F-020, F-023).
- **implementado**: 0.
- **fora-do-escopo-v24**: 1 (F-004).
- **bloqueado**: 2 (F-007/BLO-008, F-017/BLO-012) - ambos aceitos como dependencia nao adquirida.
- **Total rastreado**: 21 (F-001–F-020 + F-023).

## Pendentes de reauditoria

Para elevar estados acima de `testado`, é necessário reauditoria com token medido na sessão corrente. Features listadas com "Laudo stale" acima requerem:

```powershell
# Gerar token novo (medido na sessão corrente)
python scripts/gate.py --feature F-### --emit-token

# Reexecutar testes com build atualizado
python scripts/gate.py --feature F-### --run-test

# Auditoria (abre UI, mede token, compara, grava laudo)
```

## Observações técnicas

- **F-005 PdfRoundTrip**: Agora passa (`exit_code=0`) após build `build_fresh` + `--run-test`. Anteriormente falhava por state leak do crash handler Qt entre testes em sessão completa — agora resolvido.
- **F-014**: Teste é fumaça (5× `QVERIFY(true)`); spec truncada; ADR ausente; CAPs com problema. Priorizar após estabilizar demais.
- **HALT ativo**: Apenas BLO-008 (F-007) está ativo na tabela de bloqueio. `--all` retorna exit_code=2 por causa do HALT.md, mas todas as features técnicas passam.
- **F-004**: `arquitetado` comprovado vs `fora-do-escopo-v24` declarado — esperado. Gate reprova porque não há testes que citam F-004 e spec não declara arquivos em src/. Isso é consistente com fora-do-escopo.

## Como reproduzir este estado

```powershell
$env:ARTPLUS_GATE_BUILD_DIR="build_fresh"
python scripts/gate.py --all
python scripts/gate.py --inventory
```

## Histórico de atualização

- **2026-11-28**: INVENTORY.md atualizada para refletir estados comprovados pelo gate após rebuild do `build_fresh`. Estados: F-001/002/003 `auditado`, F-004 `fora-do-escopo-v24`, F-005 `testado` (anteriormente `implementado` — estado atualizado após `--build` + `--run-test`), F-006/008/009/010/011/012/014 `testado`, F-007 `bloqueado` (BLO-008). Build.json e test.json regenerados para todas as features F-001..F-014.

- **2026-12-04**: restauração de integridade após o commit `b8e6f4d` truncar `AGENTS.md` e `INVENTORY.md`. `AGENTS.md` restaurado de `457585a` (327 linhas). `INVENTORY.md` reconstruído da tabela completa de `457585a` (21 features), com a linha F-020 de `702b72a` e estados revalidados por `gate.run_feature/derived_state`; F-021/F-022/F-024/F-025/F-026 adicionadas. Divergências: F-002 rebaixada a `implementado` (laudo stale); F-025/F-026 rebaixadas a `triado` (laudo/manifest ausentes); F-024 declarada `Bloqueado` na FEATURE_MATRIX sem registro formal. Nenhum código, UI, agente ou pipeline alterado.
