# TESTES OFICIAIS DA F-021 ? WARP

Data: 2026-12-04
Repositorio: `H:/Desktop/ArtPlus`
Branch: `master`
HEAD: `2ff736d`
Modo: Build (execucao direta da etapa; sem commit/push)

## 1. Pre-voo

- Feature ativa: `F-021`.
- Estado do motor antes: `stage=testes`, `status=pending`, `attempt=0`; implementacao ja
  concluida (`implementado`, gate code rc=0).
- Sem lock/executor ativo; servidor API 4098 `down`.
- Lidos: `docs/features/F-021.md`, `docs/decisions/ADR-021-warp.md`,
  `docs/reports/IMPLEMENTACAO_F021_WARP.md`, `tests/unit/test_warp.cpp`,
  `docs/testing/gates/F-020.test.json` (schema), `scripts/gate.py` (test_artifact_errors).

## 2. Testes existentes e novos

Antes: 9 slots QtTest em `tests/unit/test_warp.cpp`, cobrindo GridNode, Grid, WarpGrid,
WarpOptions, tags/camada, grupo e `NotMeasured`.

Adicionados 9 slots de limites/consistencia (todos sustentados pelo contrato medido):

1. `gridNodeRejectsOutOfRangeOptionalPoint` ? indice 4 e no-op; flags/optional consistentes.
2. `gridRowsHandlesInvalidColumns` ? columns 0 / shape nao multiplo invalidos.
3. `gridNodeAtRejectsOutOfBounds` ? indices negativos e fora da grade.
4. `singleColumnGridIsValid` ? grade de 1 coluna, rows=nodes.
5. `warpGridRejectsInvalidGrids` ? destination invalido, source nulo.
6. `optionsIgnoreInvalidAndUnknownSettings` ? valores invalidos/desconhecidos nao alteram defaults.
7. `optionsBoolParsingIsCaseInsensitive` ? `TRUE`/`False`.
8. `engineDefaultOptionsMatchesDefaults` ? `WarpEngine::defaultOptions()` == defaults medidos.
9. `layerTagIsCaseSensitive` ? `DocumentWarp.WarpLayer` exato; variacoes de caixa falsas.

Total: **18 slots QtTest** no alvo `WarpF021Tests`.

## 3. Cobertura verificada

- `GridNode`: 1 ponto obrigatorio + 4 opcionais; flags; indice fora de faixa; constantes
  `kOptionalPointCount=4`, `kMeasuredSizeBytes=0xC0`.
- `Grid`: stride/colunas, rows, isValid, nodeAt (limites/negativos), coluna unica.
- `WarpGrid`: source/destination obrigatorios, validade, sleeve default falso.
- `WarpOptions`: defaults medidos (`1e-3`, `300 dpi`, `2,0%`, `0,00 mm`), opcionais sem
  default inventado, chaves medidas, valores invalidos/desconhecidos, bool case-insensitive.
- Tags/grupos: `Esko_WarpGrid`, `Esko_WarpedArt`, `DocumentWarp::GridInfoResources`,
  `DocumentWarp.WarpLayer`, `Warp module`, `0x1FE`/`0x1FF`.
- `WarpError::NotMeasured`: todas as operacoes sem evidencia retornam erro explicito
  (nao ha stub silencioso).

Nao foram testadas/implementadas: matematica do warp, Collada, documento/undo completo,
PDF+ `Esko_WarpGrid`/`Esko_WarpedArt`, UI/presets/faixas/edicao interativa (ADR-021 ?Em aberto).

## 4. Build e execucao

- Build completo da implementacao (etapa anterior): `python scripts/gate.py --build`
  -> **rc=0**, `build.json` timestamp `2026-12-04T22:30:31-03:00`.
- Apos ampliar os testes: `cmake --build src/build --target WarpF021Tests -j 6`
  -> **rc=0** (compilou `test_warp.cpp` e linkou `WarpF021Tests.exe`).

Execucao real:

```powershell
ctest --test-dir src/build --output-junit H:\Desktop\ArtPlus\docs\testing\gates\F-021.xml --output-on-failure -R ^WarpF021Tests$
```

```text
1/1 Test #21: WarpF021Tests ... Passed  0.11 sec
100% tests passed, 0 tests failed out of 1
```

## 5. Artefato oficial

`docs/testing/gates/F-021.test.json` gerado a partir do CTest real (nao simulado):

```json
{
  "feature": "F-021",
  "test_name": "WarpF021Tests",
  "exit_code": 0,
  "xml_path": "H:\\Desktop\\ArtPlus\\docs\\testing\\gates\\F-021.xml",
  "xml_sha256": "C80B96C434107ED756F3A43F5D12F9869F46F5279E2A806C23BDD9713F6088A0",
  "log_path": "docs/testing/gates/logs/test-F-021-20261204-223530-298.log",
  "tests": [{"name": "WarpF021Tests", "status": "passed", "time": 0.108285}],
  "failures": 0,
  "failure_details": []
}
```

XML JUnit e log existem no caminho declarado; hash confere. O schema segue o padrao de
`F-020.test.json` e foi aceito por `test_artifact_errors`.

## 6. Gate oficial

```powershell
python scripts/gate.py --feature F-021 --stage testes
```

- Exit code: **0**.
- Estado comprovado: **`testado`**.
- `[GATE 5 testes] ok`.
- `[GATE 6 auditoria] REPROVADO` (laudo ainda ausente; etapa seguinte, nao iniciada).
- `[GATE 3 evidencia]`, `[GATE 2 spec]`, `[GATE 2 arquitetura]`, `[GATE 4 codigo]`: ok.

## 7. Estado do pipeline

Antes: `F-021`, `testes`, `pending`, `attempt=0`.

Depois da reconciliacao oficial (historico preservado, **46 entradas**):

- `stage=auditor`, `status=pending`, `attempt=0`;
- `agent/session/real_session/dispatcher = null`; `dispatched_at=null`;
- `artifacts` inclui ADR-021, `src/prepress/warp.h/.cpp`, `tests/unit/test_warp.cpp`,
  `docs/testing/gates/F-021.test.json`, `F-021.xml`, log de teste;
- historico: `reconcile_administrative` (testes, gate rc=0/CTest 1/1),
  `complete` (testes) e `advance` (testes?auditor, auditor pendente);
- **nenhum `dispatch` para `auditor`** ? auditoria nao foi iniciada.

O registro e direto/t?cnico (modo Build), sem ACK ou sessao fabricada do subagente `testes`.

## 8. Arquivos alterados

- `tests/unit/test_warp.cpp` ? 18 slots de teste (9 existentes + 9 novos).
- `docs/testing/gates/F-021.test.json` ? novo artefato oficial.
- `docs/testing/gates/F-021.xml` ? JUnit real do CTest.
- `docs/testing/gates/logs/test-F-021-20261204-223530-298.log` ? log real.
- `logs/auto/pipeline-engine-state.json` ? estado do motor (fora do Git).
- `docs/status/pipeline.html` ? painel gerado.
- `docs/reports/TESTES_F021_WARP.md` ? este relatorio.
- Nenhuma alteracao em `src/prepress/warp.*`, `src/ui/`, ADR, spec, gate, adapter ou pipeline.

## 9. Etapas anteriores e Git

- Nenhuma etapa anterior reiniciada: o historico contem gate_zero->...->arquitetura->
  implementacao; nesta missao so `testes` foi executada/registrada.
- `git diff --check` global continua com 2 achados **preexistentes/gerados**
  (`AGENTS.md` historico com espacos finais e `docs/status/pipeline.html`); o teste
  `tests/unit/test_warp.cpp` e os artefatos novos nao tem trailing whitespace.
- Sem commit/push; HEAD permanece `2ff736d`.
- Sem lock (`logs/auto/executor.lock` ausente), servidor API 4098 `down`, sem processos orfaos.

## 10. Limitacoes e proximo passo

- `FEATURE_TEST_MAP` do gate nao possui F-021; por isso `gate.py --run-test` nao era
  aplicavel. O artefato foi gerado a partir do CTest real, no schema oficial, sem alterar
  o gate; o gate `--stage testes` aceitou (`rc=0`).
- A F-021 nao esta completa: partes sem evidencia continuam `NotMeasured`.
- Proxima etapa oficial: `auditor` (pendente, nao iniciada). Nao iniciar auditoria nesta missao.
