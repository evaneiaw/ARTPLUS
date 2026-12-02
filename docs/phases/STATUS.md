# STATUS — estado do projeto ArtPlus

Atualizado: 2026-12-01T13:00 - Supervisor: `orquestrador` - Cobertura derivada de `python scripts/gate.py --inventory`. 15 features auditadas; F-016 (Variable Data) fechada em 2026-12-01 (laudo r1 APROVADO COM RESSALVAS, token medido, rc0).

## Referência de versão

Esko ArtPro+ **v24.03.10017** (`C:\Esko\bg_prog_artpro+_v240`). Fonte única: `docs/agents/REFERENCE_VERSION.md`.

## Modo de operação

Desenvolvimento autônomo do núcleo (H:\Desktop\ArtPlus), isolamento total de ArtPlus-UI. Build Release real (`-O3 -DNDEBUG`) em `build_f008`, CTest 11/11.

## Estado comprovado

| Item | Estado |
|---|---|
| GATE 0 versão | ok (gate) |
| F-001 Cut Mark | **auditado** — `F-001-audit-20261124-final5.md`; GATE 6 ok em 2026-11-28 |
| F-002 Mark Set | **auditado** — `F-002-audit-20261124-final5.md`; GATE 6 ok em 2026-11-28 |
| F-003 Bearer Bar | **auditado** — `F-003-audit-20261124-final6.md`; GATE 6 ok em 2026-11-28 |
| F-004 Selection Mark | **fora-do-escopo-v24** — CAP-20261121-02 negativo (UI inexistente na v24) |
| F-005 Open Document | **auditado** (reauditada 2026-12-01) - laudo r1 APROVADO COM RESSALVAS (token medido, rc0); R1–R9 na UI nova. Ressalvas declaradas. |
| F-006 Save Document | **auditado** — laudo r2 APROVADO COM RESSALVAS (token medido, rc0); E10 provado por 30 slots. Ressalva A: UI reescrita descarta SaveResult e não avisa falha de I/O. |
| F-007 Step & Repeat | **bloqueado (BLO-008) — ACEITO** — dependência de módulo/licença não adquirida; sem UI em LayoutEngine.dll; parâmetros no Grid Inspector. Não implementar. |
| F-017 LayoutEngine backend | **bloqueado (BLO-012) - ACEITO** - backend depende de semantica/licenca ArtPro+ Advanced/Layout; stubs honestos + teste 5 slots; laudo r2 APROVADO COM RESSALVAS (token medido, rc0). Nao promovido. |
| F-008 Color Management | **auditado** — `F-008-audit-20261124-final5.md`; GATE 6 ok em 2026-11-28 |
| F-009 Gerenciamento de Objetos | **auditado** — laudo r2 APROVADO COM RESSALVAS (token medido, rc0); R1–R5 backend implementados; ObjectManagerTests 23 slots. Ressalvas de spec/manifest a corrigir. |
| F-010 Trapping | **auditado** (reauditada 2026-12-01) - laudo r3 APROVADO COM RESSALVAS (token medido, rc0); D1/D4/D5 corrigidos e cobertos; Trapping ligado. Diálogo real/status bar declarados. |
| F-011 Automation Engine / DataCenter | **auditado** - laudo `F-011-audit-20261201-r2.md` APROVADO COM RESSALVAS (token medido, rc0); teste real 19 slots. |
| F-012 DocumentEdit | **auditado** — laudo r3 APROVADO COM RESSALVAS (token medido, rc0); R1–R8 backend; teste real 7 slots. Ressalvas declaradas. |
| F-014 Trim Marks & UI Integration | **auditado** (reauditada 2026-12-01) - laudo r3 APROVADO COM RESSALVAS (token medido, rc0); teste real 8 slots; Trapping ligado e ColorManipulationLayer init. |
| F-016 Variable Data | **auditado** - laudo r1 APROVADO COM RESSALVAS (token medido, rc0); backend variable_data.h/.cpp + 25 slots; CAP positivo da UI original; paineis nao existem no clone. |
| F-018 Variables backend | **auditado** - backend Gvv* honesto + 22 slots; CAP-20261201-06 real (Variables sem UI; Variable Data = F-016); laudo r3 APROVADO COM RESSALVAS (token medido, rc0). |
| F-019 Barcode | **auditado** (reauditada 2026-12-01) - EAN-13 + Code128 Set B, check digit, grupo Path+Text, undo; `Add Barcode`/toolbar ligados, `Convert` desabilitado; laudo r1 APROVADO COM RESSALVAS (token medido, rc0). |
| F-020 Dimensions | **auditado** (reauditada 2026-12-01) - caixa de cotas + marca do TrimBox, metadata e undo; `Add Dimensions`/`Add Dimensions Mark` ligados; 20 casos; laudo r2 APROVADO COM RESSALVAS (token medido, rc0). |
| F-023 Placed Art | **auditado** - place PDF, clip por page box (canvas/export), unlink/embed, metadata/undo; `Place File` ligado; 16 slots; laudo r2 APROVADO COM RESSALVAS (token medido, rc0). |
| CTest `src/build` | suites verdes: F-011 (19), F-015 (39), F-016 (25), Trapping (18), F-014 (8), F-012 (7), ObjectManager (23), Save (30). |
| `gate --inventory` | **0** (declarado == comprovado; medido 2026-12-01) |

## Cobertura

- **auditado**: 18 (F-001/F-002/F-003/F-005/F-006/F-008/F-009/F-010/F-011/F-012/F-013/F-014/F-015/F-016/F-018/F-019/F-020/F-023).
- **testado**: 0.
- **implementado**: 0.
- **fora-do-escopo-v24**: 1 (F-004).
- **bloqueado**: 2 (F-007/BLO-008, F-017/BLO-012) - ambos aceitos como dependencia nao adquirida; F-017 com stubs honestos e laudo r2 rc0.
- **spec**: 0
- **triado**: 0
- **analisado**: 0
- **Total rastreado**: 21 (F-001-F-023, excluindo lacunas).

Detalhe em `docs/reverse-engineering/INVENTORY.md`, `FEATURE_MATRIX.csv`, `ROADMAP.md` e `docs/agents/CHECKPOINT.md`.

## Pendências (não bloqueiam auditoria)

1. **F-006**: rollback E10 resolvido (D4, laudo `F-006-audit-20261127c.md`); ressalva: backup nome `.bak`; rollback falho reporta `.bak`.
2. **F-003b**: zeragem silenciosa de `SizeReference` em runtime — **RESOLVIDA** (R-a do laudo F-003 fechado).
3. **F-007**: aceito pelo proprietário como dependência não adquirida (não redistribuir).
4. **F-009**: ressalvas de produto — UI "Gerenciar Objetos" não existe na v24 (CAP-04 negativo); CAP-01/02/03 referenciam screenshots ausentes; setZOrder stub honesto `TODO(F-009)`; undo transacional fora do v1 (`p.undoable` ignorado); Scope::ThisLayer/OtherLayers não diferenciado.
5. **F-010**: ressalvas de produto — wiring `/Trapped`+`pdf:Trapped` em `src/pdf` não ligado (API TrappingManager exposta); sem efeito visual de trapping; menu Prepress > Trapping custom-drawn não acessível via UIA.
6. **F-011**: REA + Ghidra + CAP-20261126-01 concluídos; servidor AE real / Action Lists / campos login/UI conectada fora de escopo v1; spec §8.13 cita ADR-011 em vez de ADR-017 (corrigir em ciclo de doc).
7. Infra: **a afirmação de 2026-11-24 não se sustenta no `scripts/gate.py` atual (WIP de outra sessão)** — `compute_token()` inclui o hash do `build.json` global (gate.py:554-561) e `test_artifact_errors` compara cada `.test.json` contra todo `src/`+`tests/` (gate.py:533). Consequência: qualquer build ou teste novo invalida o token/artefato de TODAS as features (a "cascata"). Contrato aplicável: AGENTS §10.7 (frescor pelos arquivos que a feature declara). Correção estrutural pendente, dono `testes`/`scripts/gate.py`.
8. Nenhuma reauditoria pendente nas features auditadas (rc 0 confirmado 2026-11-25 e 2026-11-27).
9. **Não confundir** funcionalidade Automation Engine/DataCenter com Action Lists (`NDLModelActionList.dll`) — fora de escopo do F-011 v1.
