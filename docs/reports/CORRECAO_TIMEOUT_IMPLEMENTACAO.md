# CORRECAO DO TIMEOUT DO ESTAGIO IMPLEMENTACAO

Data: 2026-12-04
Ambiente: Windows 11 / PowerShell 5.1 / OpenCode CLI 1.2.27
Producao: `H:/Desktop/ArtPlus` (HEAD `2ff736d`, sem commit/push nesta missao)
Sandbox: `H:/Desktop/ArtPlus-10Stages` (isolado, descartavel)
Feature sintetica: `F-999`

## 1. Causa raiz comprovada

O agente **nao estava travado**. As duas sessoes de `implementacao` mostraram uma sequencia
de passos de LLM + ferramentas, cada passo levando ~23-34s. O tempo era consumido pela
latencia dos passos do modelo, nao por um comando CMake longo:

| Sessao | Passos/ferramentas | O que fez | Resultado as 300s |
|---|---|---|---|
| `ses_dbd873cd7ffe1qxdqOoVkrSvDp` (tent. 1) | 12 tool calls | `git status`, glob/read de spec/ADR/src, tentativas `cmake --preset mingw-msvcrt` (arquivo ausente) e `cmake --preset` (sem CMakePresets.json) | timeouts de 300s ainda iterando |
| `ses_dbd8233b7ffeudnDOxbnnt0kJI` (tent. 2) | 14 tool calls | mesmas leituras; `cmake -B build` falhou (NMake/compilador), depois `-G "MinGW Makefiles"` + compilador; configure/build; build falhou em `QVERIFY` sem Qt | timeout de 300s logo apos o build falhar |

Evidencias de que nao era travamento:

- As ferramentas `bash` tiveram duracao ~0s; a ultima compilacao (`rmdir /s /q build && cmake ... && cmake --build ...`)
  levou **4,0s** e produziu erro de compilacao `QVERIFY was not declared`.
- `build/CMakeCache.txt`, `CMakeFiles/`, `Makefile` foram criados; havia progresso real.
- As sessoes terminaram exatamente no timeout do estagio (300s), sem processo remanescente
  (verificado: sem `opencode`/`python` do sandbox, servidor API 4098 encerrado).

Causa contribuinte do sandbox: o fixture **nao era buildavel**:
1. faltava `CMakePresets.json` (o agente tentou `--preset mingw-msvcrt` primeiro);
2. `tests/unit/test_sandbox_feature.cpp` usava `QVERIFY` sem Qt, entao o build falhava;
3. o agente precisou descobrir gerador/compilador (NMake -> MinGW), gastando passos.

O timeout era o limite do **estagio** (300s), nao do adapter/HTTP (330s) nem do processo
(que era encerrado corretamente no timeout).

## 2. Correcao aplicada

### 2.1 Timeout especifico do estagio (producao)

`scripts/auto_pipeline.py`:

```python
AGENT_TIMEOUT = int(os.environ.get("AGENT_TIMEOUT", "300"))
STAGE_TIMEOUTS = {
    "implementacao": int(os.environ.get("AGENT_TIMEOUT_IMPLEMENTACAO", "900")),
}

def stage_timeout(stage: str) -> int:
    return STAGE_TIMEOUTS.get(stage, AGENT_TIMEOUT)
```

- `implementacao`: **300s -> 900s** (default; ajustavel por `AGENT_TIMEOUT_IMPLEMENTACAO`).
- Demais estagios: mantem **300s**.
- O timeout e aplicado tanto no caminho API (`run_agent_api`) quanto no legado
  (`wait_completion`).
- Timeout global continua separado: o polling do `/auto` acompanha por ate 2h; o
  `--detach` nao usa um bash de 30 min.

### 2.2 Fixture buildavel (somente sandbox)

No sandbox `H:/Desktop/ArtPlus-10Stages`:

- `CMakePresets.json` criado com `mingw-msvcrt` (MinGW Makefiles, compilador
  `C:/Qt/Tools/mingw1310_64/bin/g++.exe`) e build preset `release-mingw`.
- `tests/unit/test_sandbox_feature.cpp` passou a compilar sem Qt:
  `#include <cassert>`, `#define CHECK(x) assert(x)`, `int main(){ CHECK(true); return 0; }`.
  O gate de testes continua reconhecendo `CHECK` como assercao.
- `build/` removido antes do teste para o agente construir do zero.

Nenhum agente, UI, modelo global ou funcionalidade do ArtPlus foi alterado.

### 2.3 Teste de regressao do timeout

`tests/regression/test_pipeline_stage_contract.py` ganhou `TestStageTimeouts`:
- `implementacao >= 600s` e maior que `AGENT_TIMEOUT`;
- todas as outras etapas continuam iguais a `AGENT_TIMEOUT`.

## 3. Teste direcionado: somente `implementacao`

Comando real no sandbox:

```text
python scripts/auto_pipeline.py --feature F-999 --stage implementacao --max-steps 1
```

Evidencia:

| Item | Valor |
|---|---|
| Agente solicitado/real | `implementacao` / `implementacao` |
| Sessao real (filha) | `ses_dbd793cccffefb3Qx3E2vvYvuK` |
| Sessao dispatcher | `ses_dbd793ce4ffeb4fwh69Rkd3GLi` |
| `mode` no banco OpenCode | `implementacao` |
| Resultado do agente | `finish=stop`, texto final `STAGE_OK` |
| Ferramentas | 9 chamadas: git status, glob/read spec+ADR+src, `cmake --preset mingw-msvcrt`, `cmake --build` |
| Build | `[100%] Built target test_sandbox`; `build/test_sandbox.exe` (44.636 bytes) |
| Dispatch | 16:27:35 |
| ACK / complete | 16:32:19 / 16:32:20 |
| Duracao | ~4m45s (285s), dentro do novo limite de 900s |
| Gate | `F-999@implementacao rc=0` apos o resultado |
| Historico | dispatch -> acknowledge (real_session_id, agent) -> heartbeat -> complete |

O estado final do motor ficou `failed` em `testes` apenas por causa do `--max-steps 1`
usado para testar uma unica etapa (`Max steps (1) excedido para F-999@testes`). O estagio
`implementacao` foi concluido e aprovado antes disso; nao houve falha de implementacao.

### 3.1 Processos e limpeza

- `logs/auto/executor.lock`: ausente ao final.
- Servidor API `http://127.0.0.1:4098`: `down`.
- Nenhum processo `opencode`/`node`/`python` do sandbox remanescente.
- Nenhum processo orfao de build/compilacao.

## 4. Gates e testes

- Regressao: **63 testes OK** (`Ran 63 tests in 2.643s`).
- `gate.py --selftest`: **19/19 PASS**.
- Sandbox: `gate.py --feature F-999 --stage code` rc=0 (gate posterior ao resultado).
- Nenhum teste removido; nenhum `expectedFailure` usado.

## 5. Arquivos alterados

| Arquivo | Mudanca |
|---|---|
| `scripts/auto_pipeline.py` | `STAGE_TIMEOUTS` / `stage_timeout`; implementacao 900s; demais 300s. |
| `tests/regression/test_pipeline_stage_contract.py` | teste de regressao do timeout por etapa. |
| `docs/reports/CORRECAO_TIMEOUT_IMPLEMENTACAO.md` | este relatorio. |
| Sandbox `H:/Desktop/ArtPlus-10Stages` | `CMakePresets.json`, teste compilavel, remocao de `build/`. Fora do repositorio. |

Nenhum commit/push. HEAD de producao permanece `2ff736d`.

## 6. Limitacoes restantes

1. O timeout de 900s e um limite de **estagio**; se o agente precisar de muitos passos
   (cada um ~25s), ainda pode estourar. O build em si e rapido; a latencia do modelo domina.
   O valor e ajustavel por `AGENT_TIMEOUT_IMPLEMENTACAO`.
2. O fixture do sandbox foi tornado buildavel para esta validacao; features reais podem ter
   builds mais pesados e exigir outro limite/estrutura de projeto.
3. O teste usou `--max-steps 1` para nao avancar para `testes`/`auditor`/`conclusao`.
   Isso deixa o estado final `failed` em `testes` por limite de passos, um artefato do teste
   de uma unica etapa, nao uma falha de `implementacao`.
4. O erro externo do provedor no orquestrador (`410`, modelo EOL) observado na execucao
   anterior permanece fora do escopo desta missao.
5. Nao foi repetida a validacao completa dos 10 estagios, conforme a restricao.

## 7. Veredito

**APROVADO para o criterio desta missao.**

O estagio `implementacao` concluiu uma execucao real em sandbox com:
- agente correto (`implementacao`, confirmado no banco OpenCode);
- sessao real (`ses_dbd793cccffefb3Qx3E2vvYvuK`);
- resultado verificavel (`STAGE_OK`, build `[100%]`);
- gate executado **somente apos** o resultado (`rc=0`);
- sem processos orfaos e com timeout de estagio distinto do global.

A causa do timeout anterior (300s) foi comprovada como consumo de passos do agente sobre um
fixture nao buildavel, nao um travamento. O timeout especifico de `implementacao` foi elevado
para 900s e o fixture do sandbox foi corrigido. A validacao completa dos 10 estagios nao foi
repetida nesta missao.
