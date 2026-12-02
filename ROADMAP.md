# ROADMAP - ArtPlus

> **Referência funcional:** Esko ArtPro+ **v24.03.10017** (`C:\Esko\bg_prog_artpro+_v240`).
> Fonte única da verdade: `docs/agents/REFERENCE_VERSION.md`.

## Fases do Projeto

1.  **FASE 1**: Ambiente, inventário e documentação.
2.  **FASE 2**: Arquitetura, agentes, skills, RAG e dependências.
3.  **FASE 3**: Modelo central de documento e engine PDF.
4.  **FASE 4**: Visualização, seleção, edição e transformação.
5.  **FASE 5**: Layers, Separations, cores e geometria.
6.  **FASE 6**: Pré-impressão e Quality Control.
7.  **FASE 7**: Marks, Step & Repeat e produção.
8.  **FASE 8**: Action Lists e automação.
9.  **FASE 9**: Recursos avançados e distribuição.

## Estado atual (2026-11-27)

- **F-001 Cut Mark**: **auditado** — laudo `docs/audit/F-001-audit-20261124-final5.md`; `--stage audit` rc0 verificado (token vigente). Evidência v240 (24 IDs GHIDRA, hash `E47328BD…0FA102`, CAP v24), build Release `build_core_gate`, `CutMarkTests` pass. Ressalvas: R6 (`fx`), R7 geometria sintetizada, E5 fallback, campos órfãos, serialização `.artplus`.
- **F-002 Mark Set**: **auditado** — laudo `docs/audit/F-002-audit-20261124-final5.md`; `--stage audit` rc0 verificado. Evidência v240 (13 IDs + `CAP-20261121-03`), `MarkSetProcessor` pass. Ressalvas: `consolidateSeparations` stub, sem undo, `.tmp` residual.
- **F-003 Bearer Bar**: **auditado** — laudo `docs/audit/F-003-audit-20261124-final6.md`; `--stage audit` rc0 verificado. Correção R5/E3 aplicada. Ressalvas: offset×R6, geometria sintética.
- **F-004 Selection Mark**: **fora-do-escopo-v24** — CAP-20261121-02 negativo (UI inexistente na v24).
- **F-005 Open Document**: **auditado** (reauditada em 2026-12-01, `--stage audit` rc0) - laudo `docs/audit/F-005-audit-20261201-r1.md` APROVADO COM RESSALVAS (token medido, rc0). R1–R9 na UI nova; ressalvas: Ctrl+O vs ADR, legenda do diálogo, spec/TODO e contagem de slots.
- **F-006 Save Document**: **auditado** — laudo `docs/audit/F-006-audit-20261130-r2.md` APROVADO COM RESSALVAS (token medido, rc0). E10 corrigido e provado por 30 slots; ressalva A: UI descarta SaveResult e não avisa falha de I/O; R1.2/backupPath a corrigir.
- **F-007 Step & Repeat**: **bloqueado (BLO-008) — ACEITO pelo proprietário (2026-12-01)**: dependência de módulo/licença não adquirida. `LayoutEngine.dll` não tem UI; parâmetros no Grid Inspector. Não implementar; não redistribuir.
- **F-008 Color Management**: **auditado** — laudo `docs/audit/F-008-audit-20261124-final5.md`; `--stage audit` rc0 verificado. R3/R4/R5/R6 reais. Ressalvas: lcms2/Pantone adiados, R7/R9 parciais.
- **F-009 Gerenciamento de Objetos**: **auditado** — laudo `docs/audit/F-009-audit-20261130-r2.md` APROVADO COM RESSALVAS (token medido, `--stage audit` rc0). R1–R5 implementados no backend; ObjectManagerTests 23 slots verdes. Ressalvas: spec §175-176, manifest e status a corrigir; UI inexistente na v24 (CAP negativo).
- **F-010 Trapping**: **auditado** (reauditada em 2026-12-01, `--stage audit` rc0) - laudo `docs/audit/F-010-audit-20261201-r3.md` APROVADO COM RESSALVAS (token medido, rc0). D1/D4/D5 corrigidos e cobertos; controle Trapping ligado. Ressalvas: diálogo real e status bar declarados; build incremental.
- **F-011 Automation Engine / DataCenter**: **auditado** — laudo `docs/audit/F-011-audit-20261127.md`; `--stage audit` rc0 verificado. ADR-017 aprovada, código `src/prepress/automation_engine.h/.cpp`. Testes passam. Ressalvas: conexão real, campos de login/UI conectada fora de escopo v1.
- **F-012 DocumentEdit**: **auditado** — laudo `docs/audit/F-012-audit-20261130-r3.md` APROVADO COM RESSALVAS (token medido, rc0). R1–R8 no backend; teste real 7 slots. Ressalvas: evidência do paint, build do zero, determinismo e cobertura de ramos.
- **F-014 Trim Marks & UI Integration**: **auditado** (reauditada em 2026-12-01, `--stage audit` rc0) - laudo `docs/audit/F-014-audit-20261201-r3.md` APROVADO COM RESSALVAS (token medido, rc0). Trapping ligado (sinal/save/open sync), ColorManipulationLayer inicializado, teste real 8 slots. Ressalvas documentais e D2 declaradas.
- **F-015 Action List Integration**: **auditado** (reauditada em 2026-12-01, `--stage audit` rc0) - laudo `docs/audit/F-015-audit-20261201-r3.md` APROVADO COM RESSALVAS (token medido, rc0). R1 + falhas honestas; CAP real. Ressalvas: R2/R4/UI, R3 parcial, validate/batch stubs.
- **Build/testes**: Release em `build` (gate build.json exit 0). `gate --inventory` coerente para F-012; inventário global tem divergências históricas em outras features (tokens de laudo antigos) — ver `gate --inventory`.
- **F-016 Variable Data**: **auditado** - laudo `docs/audit/F-016-audit-20261201-r1.md` APROVADO COM RESSALVAS (token medido, rc0). Backend `src/prepress/variable_data.*` + 25 slots; CAP positivo da UI original (template CSV, conversao, Export Expand Variable Data); paineis Variable Data nao existem no clone. Ressalvas: contrato expandObject/idempotencia, BOM, build incremental.
- **F-017 LayoutEngine backend**: **bloqueado (BLO-012) - ACEITO**: backend depende de semantica/licenca ArtPro+ Advanced/Layout. Stubs honestos (bool -> false; Load nao valida) e `LayoutEngineF017Tests` 5 slots; laudo `docs/audit/F-017-audit-20261201-r2.md` APROVADO COM RESSALVAS (token medido, rc0). Nao promovido. Ressalvas: CAP fraco, evidencia duplicada, build incremental.
- **F-018 Variables backend**: **auditado** - backend `VariablesViewLayer` (Gvv*) honesto (falhas explicitas) e 22 slots; CAP `CAP-20261201-06` real (12 shots: Variables sem UI; Variable Data = F-016); laudo `docs/audit/F-018-audit-20261201-r3.md` APROVADO COM RESSALVAS (token medido, rc0).
- **F-019 Barcode**: **auditado** (reauditada em 2026-12-01, `--stage audit` rc0) - laudo `docs/audit/F-019-audit-20261201-r1.md` APROVADO COM RESSALVAS (token medido, rc0). EAN-13 + Code128 Set B, check digit, grupo Path+Text, undo; `Add Barcode`/Ctrl+Shift+B e toolbar ligados; `Convert to Barcode` segue desabilitado. Ressalvas: quiet zone ISO nao medida, fonte 9 pt TODO, 37 simbologias/2D fora, build incremental.
- **F-020 Dimensions**: **auditado** (reauditada em 2026-12-01, `--stage audit` rc0) - laudo `docs/audit/F-020-audit-20261201-r2.md` APROVADO COM RESSALVAS (token medido, rc0). Caixa de cotas + marca do TrimBox, metadata e undo; `Add Dimensions` (Ctrl+Shift+L) e `Add Dimensions Mark` ligados; 20 casos. Ressalvas: `Esko_DimensionObject` nao escrito, flyout nao recriado, lineStyle/rotation sem efeito, build incremental.
- **F-023 Placed Art**: **auditado** - laudo `docs/audit/F-023-audit-20261201-r2.md` APROVADO COM RESSALVAS (token medido, rc0). Place PDF, clip por page box no canvas/export, unlink/embed, metadata e undo; `File > Place File...` ligado; painel/dialogos ausentes (LEI MAXIMA). Ressalvas: Update/Replace/missing link fora da v1, `Esko_PlacedArt` nao escrito, build incremental.
