# IMPLEMENTACAO DA F-021 ? WARP (BACKEND MEDIDO)

Data: 2026-12-04
Repositorio: `H:/Desktop/ArtPlus`
Branch: `master`
HEAD: `2ff736d`
Modo: Build (implementacao direta; sem commit/push)

## 1. Pre-voo

- Feature ativa: `F-021`.
- Etapa do motor: `implementacao`, status `pending`, `attempt=0`, sem lock/executor ativo.
- Spec `docs/features/F-021.md` e ADR `docs/decisions/ADR-021-warp.md` lidas.
- Evidencias: 20 IDs `GHIDRA-DocumentWarp-*` + `CAP-20261201-09` + `rag/evidence/F-021/manifest.json`.
- Gate antes da implementacao:
  `python scripts/gate.py --feature F-021 --stage implementacao` -> **rc=1**
  (?spec nao declara arquivos de implementacao?; nenhum teste cita F-021).
- Nenhuma etapa anterior (REA/GHIDRA/comportamento/documentacao/arquitetura) foi reiniciada.

## 2. Arquivos criados e modificados

Criados:

- `src/prepress/warp.h` (5.788 bytes) ? contrato do backend medido.
- `src/prepress/warp.cpp` (5.447 bytes) ? implementacao da superficie medida.
- `tests/unit/test_warp.cpp` (5.846 bytes) ? testes QtTest da superficie medida.
- `docs/reports/IMPLEMENTACAO_F021_WARP.md` ? este relatorio.

Modificados:

- `CMakeLists.txt` ? `src/prepress/warp.cpp/.h` em `PREPRESS_SOURCES`; alvo
  `WarpF021Tests` + `add_test`.
- `docs/features/F-021.md` ? somente o frontmatter `codigo: []` passou a listar
  `src/prepress/warp.h` e `src/prepress/warp.cpp` (declaracao factual dos arquivos
  implementados; `status`, regras, evidencias e ?Em aberto? **nao** foram alterados).
- `docs/testing/gates/build.json` + `docs/testing/gates/logs/build-20261204-223003-769.log`
  ? gerados pelo build oficial.
- `logs/auto/pipeline-engine-state.json` e `docs/status/pipeline.html` ? estado/painel.
- Nenhuma alteracao em `src/ui/`, agentes, ADR, evidencias, gate ou adapter.

## 3. Estruturas e funcoes implementadas

### 3.1 Modelo medido (compilado e testado)

| Elemento | Implementacao | Evidencia |
|---|---|---|
| `GridNode` | 1 ponto obrigatorio + 4 pontos opcionais com flags; constantes `kOptionalPointCount=4`, `kMeasuredSizeBytes=0xC0` | `GHIDRA-DocumentWarp-0x18000B1E0` (GridNode 0xC0, +0x40/+0x68/+0x90/+0xB8) |
| `Grid` | `columns` (stride +0x08), vetor de nos (+0x10), duas flags (+0x28), contornos origem/destino (+0x30..+0x68); `rows()`, `isValid()`, `nodeAt(row,col)` | `GHIDRA-DocumentWarp-0x180038C50` (Grid 0x00-0x68, stride +0x08, `GetGridNodeAt`) |
| `WarpGrid` | `source`/`destination` (`shared_ptr<const Grid>`) + `sleeveMode`; `isValid()` | `GHIDRA-DocumentWarp-0x180038C50` (par source/destination + sleeve), R8.4 |
| `WarpPoint` | ponto semantico em mm | `PointBase<Milli>` medido em `-0x18000B1E0` (layout binario nao replicado) |
| `WarpGridMode` / `ConicalLabelParameters` | modo `TotalWidth`/`Angle`/`OuterArcLength`; campos e defaults medidos do dialogo | `CAP-20261201-09` (shot-10/11), R1.1 |
| `WarpOptions` | defaults medidos: epsilon `1e-3`, min. res. `300 dpi`, ruido `2,00%`, outside `0,00 mm`; `sampleDistance`/bools opcionais (sem default medido) | `GHIDRA-DocumentWarp-0x18006B1F0`, R3 |
| `WarpOptions::fromUserSettings` | le chaves medidas `WarpEpsilonDistance`, `WarpSampleDistance`, `MinimumImageResolution`, `CreateCompoundFromWarpGrid`, `ExecuteInMultipleThreads` | `GHIDRA-DocumentWarp-0x18006B1F0` (chaves/offsets/defaults) |
| `WarpEngine` tags/constantes | `Esko_WarpGrid`, `Esko_WarpedArt`, `DocumentWarp::GridInfoResources`, `DocumentWarp.WarpLayer`, `Warp module`, grupos `0x1FE`/`0x1FF` | `-0x18005F620`, `-0x180064A90`, `-0x180062450`, `-0x180054DB0`, `-0x18007A3A0`, `-0x18006C780` |
| `isWarpLayerTag` | compara exatamente `DocumentWarp.WarpLayer` (nao `LogicalLayerExpression`) | `GHIDRA-DocumentWarp-0x180054DB0`, R4.2 |

### 3.2 Operacoes explicitamente nao implementadas

Retornam `WarpError::NotMeasured` ? sem stub silencioso:

- `createWarpGridFromParameters` ? matematica de amostragem/fit/compostos nao decodificada (D1).
- `createGridObjectFromWarpGrid` ? fluxo de documento R1.4 medido em pseudocodigo, mas sem contrato de documento/teste nesta etapa.
- `placeGrid` ? `Artpro Warp File V1.0`/Collada nao medidos em runtime (D2).
- `warpObjects` ? matematica/CloneStrategy/`WarpedArt` nao medidos (D1/D6).
- `releaseWarpedArt` ? fluxo de documento 0x1FE/0x1FF medido em pseudocodigo, sem contrato/teste.
- `setWarpGrid`/`regenerateGridObject` ? fluxo de documento nao implementado nesta etapa.
- PDF+ (`Esko_WarpGrid`/`Esko_WarpedArt`), UI, presets/modos, faixas, edicao interativa:
  permanecem fora do escopo por falta de evidencia (ADR-021 ?Em aberto).

## 4. Compilacao

```powershell
python scripts/gate.py --build
```

- Exit code: **0**.
- Log: `docs/testing/gates/logs/build-20261204-223003-769.log`.
- `build.json`: timestamp `2026-12-04T22:30:31-03:00`, `exit_code=0`, `build_dir=src/build`.
- `WarpF021Tests` compilou e linkou; `src/prepress/warp.cpp` entrou em `PREPRESS_SOURCES`.

## 5. Testes

```powershell
ctest --test-dir src/build -R WarpF021Tests --output-on-failure
```

```text
1/1 Test #21: WarpF021Tests ... Passed  0.55 sec
100% tests passed, 0 tests failed out of 1
```

Casos cobertos: GridNode (1 + 4 pontos), indexacao retangular de Grid, rejeicao de
shape invalido, WarpGrid source/destination/sleeve, defaults de WarpOptions,
leitura das chaves medidas, tag da camada, tags/grupos medidos e falha explicita
`NotMeasured` das operacoes sem evidencia.

Observacao: o artefato oficial `F-021.test.json` pertence a etapa `testes` e nao
foi gerado nesta missao (o mapeamento feature?suite do gate e responsabilidade do
fluxo `testes`; nao alterei o gate). A validacao direta via CTest passou.

## 6. Gate de implementacao

```powershell
python scripts/gate.py --feature F-021 --stage implementacao
```

- Exit code: **0**.
- Estado comprovado: `implementado`.
- `[GATE 4 codigo] ok`.
- `[GATE 5 testes]` e `[GATE 6 auditoria]` seguem REPROVADOS porque pertencem as
  etapas seguintes (`testes`/`auditor`), ainda pendentes por decisao do fluxo.

## 7. Estado do pipeline

Antes: `F-021`, `implementacao`, `pending`, `attempt=0`, sem sessao/agent.

Depois da reconciliacao oficial (historico preservado, 43 entradas):

- `stage=testes`, `status=pending`, `attempt=0`;
- `agent/session/real_session/dispatcher = null`; `dispatched_at=null`;
- `artifacts` inclui ADR-021, `src/prepress/warp.h`, `src/prepress/warp.cpp`,
  `tests/unit/test_warp.cpp`;
- historico: `reconcile_administrative` (implementacao, gate code rc=0, build/tests),
  `complete` (implementacao) e `advance` (implementacao?testes, testes pendente);
- nenhum `dispatch` para `testes` ? a etapa nao foi iniciada.
- O registro e administrativo/t?cnico: **nao** foi fabricado ACK nem sessao do
  subagente `implementacao` (a implementacao foi direta, em modo Build).

## 8. Nenhuma etapa anterior reiniciada

O historico contem toda a sequencia anterior (`gate_zero`?...?`arquitetura`) e a
reconciliacao de arquitetura. Nesta missao nao houve dispatch de `gate_zero`, `rea`,
`ghidra`, `comportamento`, `documentacao` ou `arquitetura`; apenas a etapa
`implementacao` foi executada/registrada.

## 9. Diff e Git

- `git diff --check -- CMakeLists.txt docs/features/F-021.md` -> **rc=0**.
- Arquivos novos (`warp.h`, `warp.cpp`, `test_warp.cpp`) sem trailing whitespace.
- `git diff --check` global -> rc=2 por dois achados **preexistentes/gerados**:
  `AGENTS.md` (3 linhas historicas com espacos finais, preservadas para manter o hash
  do contrato restaurado) e `docs/status/pipeline.html` (saida gerada pelo executor).
  Nenhum achado nos arquivos introduzidos por esta implementacao.
- Sem commit/push; HEAD permanece `2ff736d`.

## 10. Limitacoes e proximo passo

- A F-021 **nao esta completa**: a matematica do warp, Collada, documento/undo,
  PDF+ e UI permanecem sem evidencia e retornam `NotMeasured`.
- A etapa `implementacao` esta concluida para a superficie medida; a proxima etapa
  oficial e `testes` (pendente, nao iniciada). O artefato `F-021.test.json` e a
  auditoria serao produzidos pelas etapas seguintes.
- Nao alterei gate/ADR/spec de comportamento; a unica mudanca na spec foi declarar
  os arquivos implementados em `codigo`.
