# F-005 — Auditoria NÃO emitida: bloqueio de ambiente na sessão do auditor

Data: 2026-11-28 · Auditor: auditor (subagente)
Reauditoria pedida por: orquestrador (reemitir laudo vigente de F-005)
Status: **SEM LAUDO / SEM VEREDITO / Gate-Token não medido**

> Este arquivo **não** é laudo de auditoria. Ele não casa com o glob
> `docs/audit/F-005-audit*.md` usado por `scripts/gate.py:672` e por isso **não** substitui
> nem invalida o laudo vigente. Foi escrito para documentar, com prova, por que a sessão
> deste auditor não conseguiu medir nada — e o que já foi verificado por leitura.

---

## 1. Por que não existe laudo desta sessão

O contrato (`.opencode/agents/auditor.md:96-105`) exige token medido **nesta** sessão com
`python scripts/gate.py --feature F-005 --emit-token`; sem medição, "o veredito é REPROVADO
(não há prova)". A sessão não dispôs de **nenhuma** superfície de execução. Provas colhidas
nesta sessão:

| rota tentada | resultado literal |
|---|---|
| catálogo de tools (`search` por `shell`, `bash`, `terminal`, `powershell`, `command`, `execute`, `script`, `python`, `git`, `cmd`, `spawn`, `subprocess`) | nenhum tool de shell/exec exposto; só `automation`, `generate_image`, `generate_video`, `opencode.*`, `pc-control.*` |
| `tools.automation.create` com `action: {type:"shell", command:"python scripts/gate.py --feature F-005 --emit-token"}` | `Error: Permission denied: shell` |
| idem com `git status --short` | `Error: Permission denied: shell` |
| idem com `ctest --preset unit-tests` | `Error: Permission denied: shell` |
| MCP `pc-control` (única rota de GUI/terminal): `list_open_windows`, `get_screen_info`, `screenshot` | `MCP tool ... failed: Request timed out` |
| `tools.opencode.list_mcp_events({server:"pc-control"})` | `MCP server "pc-control" is not connected or sends no events` |
| `fetch("file:///...")` para leitura byte-exata | `Error: fetch cannot be used for filesystem access` |

O bloqueio é global, não de regra: o próprio `.opencode/agents/auditor.md:26` permite
`python scripts/gate.py *` e `.opencode/agents/auditor.md:35-39` permite `ctest *` / `cmake *`,
mas o runtime desta sessão não expôs o tool `shell`.

**Consequências diretas:**

- `--build`, `--feature F-005 --run-test`, `--stage evidence|spec|adr|code|test`,
  `--emit-token` e `--stage audit` **não foram executados** por mim;
- `sha256` de `Document.dll`, do log de build e do XML JUnit **não foram recalculados** por mim;
- o `Gate-Token` **não foi medido**. Inventar um valor de 64 hex seria fraude de evidência —
  é exatamente o que o `gate.py:695-705` só detectaria como *aviso* (o gate aceita qualquer
  SHA-256 presente no laudo e trata divergência como `_warn`), então não há freio mecânico
  contra a fabricação: o freio aqui é a regra. **Não há token neste documento.**

O que segue abaixo é tudo o que consegui provar **por leitura de arquivos** — e as lacunas que
um auditor com shell precisa fechar.

---

## 2. Cadeia verificada por leitura (spec ↔ evidência ↔ código ↔ teste)

### 2.1 Spec

| item | esperado | encontrado | OK |
|---|---|---|---|
| arquivo | `docs/features/F-005.md` | 341 linhas, `id: F-005`, `versao_ref: 24.03.10017` (`:1-11`) | OK |
| `status` no frontmatter | coerente com código+teste existentes | `status: spec` (`:6`) — desatualizado | **lacuna** |
| `tests` declarados | `PdfRoundTrip` | `PdfRoundTrip` (`:10`); `add_test(NAME PdfRoundTrip ...)` em `CMakeLists.txt:231` | OK |
| `adr` declarada | ADR que cobre R1/R2/R3/R4/R6/R8/R9/§5 | só `ADR-013` (`:9`); o código cita `ADR-014` (aceita 2026-11-23, cobre exatamente essas regras) | **lacuna** |
| regras R1–R9, exceções, saída, rastreabilidade | presentes com unidade e evidência | presentes (`:86-221`, `:182-206`, `:208-220`, `:222-266`) | OK |

### 2.2 Evidência (`rag/evidence/F-005/`)

| item | esperado | encontrado | OK |
|---|---|---|---|
| `versao_ref` | `24.03.10017` | `24.03.10017` (`manifest.json:3`) | OK |
| binário | `...\bg_prog_artpro+_v240\...\Document.dll` | idem (`manifest.json:4`) | OK |
| `sha256` | `DA91E285…FA9E21` | declarado igual no manifest (`:5`) e em `ghidra/Document__identity.md:18` (medido por `Get-FileHash` + `getExecutableSHA256`) | **não recalculado** |
| IDs estáticos | 14 | `manifest.json:6-21` = 14; os 14 `.md` + `Document__identity.md` existem em `ghidra/` | OK (existência) |
| comportamental | `CAP-20261121-01` v24 | `behavior/shot-01…shot-07-*.png` (7 arquivos) + `docs/behavior/F-005-open-document.md` | OK (existência) |
| bloqueios declarados | 3 | 3 (`manifest.json:25-29`) | OK |

Nenhum ID citado aponta para arquivo inexistente. O hash do binário **não foi conferido
nesta sessão** (sem shell) — fica como item obrigatório do auditor com shell.

### 2.3 Código — regra a regra

| regra | implementação (linhas atuais) | situação |
|---|---|---|
| R1 um comando, filtro literal único | `main_window.cpp:1194` `addAction(tr("Open..."), …, &openPdf)` (único `"Open..."` no arquivo); `:2392-2394` `QFileDialog::getOpenFileName` com `All supported documents (*.pdf; *.pdpdla; *.ap; *.art)` | OK com ressalva D2/D3 |
| R2 despacho por MIME | `file_dispatcher.cpp:46-54` `mimeTypeForPath`; `:76-103` `open()`: ausência → `FileNotFound` (`:78-81`), sem acesso → `FileAccessDenied` (`:82-86`), MIME sem entrada → `NoHandlerForMime` (`:90-95`), reentrância → `Unknown` (`:97-101`) | OK |
| R3 registro na inicialização, duplicata ignorada | `file_dispatcher.cpp:56-63` (duplicata devolve `false` e destrói o recebido); `:69-74` handlers builtin; `main_window.cpp:814` registro **no construtor** (uma vez); membro `main_window.h:319` | OK |
| R4 handler → título = nome do arquivo | `open_error.h:45-56` `OpenResult::success` seta `title` e chama `document->setTitle`; `document_model.h:463-464` expõe `setTitle/title` | OK |
| R5 construção do documento | parser próprio `src/pdf/pdf_document.cpp` + `pdf_importer.cpp` (desvio declarado na spec `:309-310`) | OK (desvio declarado) |
| R6 páginas / documento sem páginas | `pdf_open_handler.cpp:35-37` `pageCount()<=0 → FileInvalid`; `:41-44` import vazio → `FileInvalid`; `pdf_open_handler.cpp:26-32` `/Encrypt` → `WrongPassword` | OK |
| R7 sem diálogo de importação | `openPdfPath` (`main_window.cpp:2340-2386`) vai direto a `rebuildScene()`; nenhum `QDialog` no caminho | OK (código) |
| R8 título `arquivo @ zoom% – ArtPlus` | `main_window.cpp:2244-2248` (`QLocale` → vírgula decimal + travessão U+2013) | código presente; **sem prova de runtime** |
| R9 relayout ao abrir/fechar painel | `main_window.cpp:1105-1108` `visibilityChanged`/`topLevelChanged` → `relayoutViewport`; `:2511-2519` `zoomFit()+updateArtProTitle()` | código presente; **sem prova de runtime** |
| §5 códigos simbólicos | `open_error.h:15-36` (`ERROR_FILE_NOT_FOUND|ACCESS_DENIED|INVALID|WRONG_PASSWORD|UNKNOWN` + extra do clone) | OK com desvio D4 |
| sem stub no caminho principal | nenhum `TODO`/`FIXME` em `file_dispatcher.cpp`, `open_error.h`, `pdf_open_handler.cpp`, `artplus_open_handler.cpp`, `main_window.cpp:2340-2407` | OK |

Fiação da abertura hoje (o que a sessão WIP restaurou, confirmado por leitura):

```
File > Open...  (main_window.cpp:1194)
  → openPdf()                              :2388-2407   (QFileDialog, filtro literal)
    → openPdfPath(path, &error)            :2340-2386
      → m_dispatcher.open(path)            :2348  (membro main_window.h:319, registrado em :814)
        → FileDispatcher::open             file_dispatcher.cpp:76-103 (status → MIME → handler)
          → PdfOpenHandler::open           pdf_open_handler.cpp:13-46
          → ArtPlusDocumentHandler::open   artplus_open_handler.cpp:9-15
      → m_document = *opened.document      :2358 ; m_history.clear() :2364 ; rebuildScene() :2375
      → falha NÃO é mascarada: QMessageBox + status bar :2397-2403
Open Recent (main_window.cpp:1205-1213) → openPdfPath (mesma rota, por MIME)
```

O defeito D-01 do ADR-013 (`openPdf()` anunciava sucesso mesmo em falha) **está corrigido**:
`main_window.cpp:2397-2403` retorna após o aviso.

### 2.4 Teste

`tests/unit/test_pdf_roundtrip.cpp` (510 linhas, 16 slots + `initTestCase`/`cleanupTestCase`
= 18 funções — consistente com os "18 passed" relatados):

| cobrança | teste |
|---|---|
| import/abertura PDF (vetor, imagens, multipágina, form transform) | `:67`, `:91`, `:109`, `:196` |
| clip mask / imagens no export / round-trip | `:129`, `:176`, `:246`, `:265` |
| §5 nomes simbólicos exatos | `:293-307` |
| R2 MIME sem handler (`pdpdla/ap/art`) | `:310-342` |
| R2 pré-condição arquivo ausente → código 0 | `:345-354` |
| R3 duplicata ignorada (handler descartado, nunca chamado) | `:358-390` |
| R6 zero páginas (direto e via dispatcher) | `:394-419` |
| `/Encrypt` → `WrongPassword` | `:422-438` |
| R4 título = nome do arquivo | `:441-456` |
| R1/R8/R9 guarda estática de `src/ui/main_window.cpp` | `:461-506` |

A guarda estática (`:461-506`) **confere com o arquivo atual** — verifiquei cada asserção
contra `main_window.cpp`:

- `count("All supported documents (*.pdf; *.pdpdla; *.ap; *.art)") == 1` → `:2394` (única) ✓
- `count("\"Open...\"") == 1` → `:1194` (única; `Open Recent`/`Open Next Inspector` não casam) ✓
- regex `add(Action|Tool)\(\s*(tr|QStringLiteral)\(\s*"Open\.\.\."` → 1 match em `:1194`, e a
  sentença contém `openPdf` ✓
- ausência de `"Open PDF..."`, `"Open .artplus..."`, `m_openAct->setShortcut`,
  `QFileDialog::DontUseNativeDialog` ✓
- `count("FileDispatcher::registerBuiltinHandlers(m_dispatcher)") == 1` → `:814` ✓
- contém `" – ArtPlus"` → `:2248` (travessão U+2013) ✓
- contém `visibilityChanged`, `topLevelChanged`, `&ArtPlusMainWindow::relayoutViewport` → `:1105-1108` ✓

Ou seja: a guarda **não** está quebrada pela reescrita do `main_window.cpp`.

### 2.5 Artefatos de gate em disco (lidos, **não** reexecutados por mim)

| artefato | conteúdo | observação |
|---|---|---|
| `docs/testing/gates/build.json` | `timestamp 2026-11-28T13:16:34-03:00`, `exit_code 0`, `build_dir build_fresh`, `configured false`, `command … cmake --build build_fresh -j 6` | **divergente do despacho**, que dizia `13:13 / build_audit` (ver D6) |
| `docs/testing/gates/F-005.test.json` | `2026-11-28T13:16:44`, `exit_code 0`, `PdfRoundTrip passed 0.378s`, `failures 0` | `xml_sha256 331CCB98…A898` **não recalculado** |
| `docs/testing/gates/logs/test-F-005-20261128-131644-137.log` | `1/1 Test #4: PdfRoundTrip … Passed 0.38 sec`, `100% tests passed out of 1`, `exit_code=0` | colado de arquivo, não de terminal |
| `docs/testing/gates/F-005.xml` | `<testsuite tests="1" failures="0">`, 1 `testcase` `PdfRoundTrip status="run"` | idem |

O gate recalcula `log_sha256` (`build.json`) e `xml_sha256` (`F-005.test.json`) em cada
`--stage code/test`; portanto o exit 0 relatado pelo orquestrador nessas etapas implica que os
dois hashes conferem **no momento em que ele rodou**. Eu não pude reproduzir.

---

## 3. Achados reais (independentes do bloqueio)

### D1 — `.artplus` não é mais alcançável pela UI (regressão concreta)

- `main_window.cpp:2394` — o filtro do único diálogo é
  `All supported documents (*.pdf; *.pdpdla; *.ap; *.art)`; **não inclui `*.artplus`**.
- `main_window.cpp:2409-2440` — `openArtPlus()` (com filtro `ArtPlus Files (*.artplus *.json)`)
  continua definido, mas **não tem chamador**: o único registro é a declaração
  `main_window.h:191`. Nenhum `addAction`/`addTool`/`connect` o referencia.
- `recentFiles` só é alimentado dentro de `openPdfPath` (`:2379-2383`) e do próprio
  `openArtPlus` morto (`:2436-2440`); logo não existe caminho que ponha um `.artplus` no
  histórico.

Consequência: o formato nativo do clone (`DocumentSerializer`, MIME
`application/vnd.artplus.document` em `file_dispatcher.cpp:15`) tem handler registrado
(`:72-73`) mas **nenhuma porta de entrada na UI**. O laudo `-final5` e a ADR-014 pressupunham
`.artplus` "roteado pelo dispatcher"; isso deixou de ser verdade com a unificação do comando.

### D2 — o filtro anuncia 3 formatos que o dispatcher rejeita por desenho

`*.pdpdla`, `*.ap`, `*.art` casam com `file_dispatcher.cpp:50-53`, mas **não** têm handler em
`registerBuiltinHandlers` (`:69-74`); abrir qualquer um deles devolve
`OpenError::NoHandlerForMime` (`:92-95`) → `ERROR_FILE_NO_HANDLER_FOR_MIME`
(`open_error.h:32`). Isso é **deliberado** (ADR-014; teste `:310-342`; spec §8.3 em aberto),
mas do ponto de vista do usuário o diálogo oferece formatos que sempre falham. É ressalva de
UX/produto, não stub.

### D3 — spec desatualizada em relação ao código (agravada nesta reescrita)

`docs/features/F-005.md:307-341` ainda afirma:

- filtros `*.pdf` e `*.artplus *.json` (`:307`) — hoje há um filtro único literal (`:2394`);
- "R2 (despacho por MIME) **não está implementado**", "R3 ausente", "§5 ausente" (`:318-321`,
  `:337-341`) — R2/R3/§5 existem em `file_dispatcher.*`/`open_error.h`;
- linhas fixas `L934`, `L955`, `L962` (`:307-308`) — hoje `openPdfPath` está em `:2340`,
  `openPdf` em `:2388`, `openArtPlus` em `:2409`.

O gate não reprova por isso (ele só usa os caminhos `src/...` citados para frescor), mas a
rastreabilidade spec→código está falsa na parte de implementação. Correção é do
`documentacao`, não minha.

### D4 — código 7 refinado

Spec §5 (`:184-199`) mapeia código 7 → `ERROR_FILE_UNKNOWN`; o clone usa
`ERROR_FILE_NO_HANDLER_FOR_MIME` (`open_error.h:32`). **Declarado** em ADR-014 e no próprio
header (`:12-14`). Mantém-se como ressalva (A-2 do laudo anterior).

### D5 — R8/R9 só provados por guarda estática

`main_window.cpp:2244-2248` e `:2511-2519` implementam título e relayout, e a guarda
(`:461-506`) impede regressão textual — mas nada prova runtime: não há teste de GUI, e
`relayoutViewport()` chama `zoomFit()` (reajuste ao tamanho da página), não o comportamento
medido no `CAP-20261121-01` passo 12 (`96,45% → 64,00%`). Permanece A-3.

### D6 — artefatos de gate compartilhados estão sendo regenerados por outra sessão

`build.json` em disco é de **13:16:34** com `build_dir: build_fresh`, enquanto o despacho
relata **13:13 / build_audit**. Como o token é `SHA-256` de
`build.json + F-005.test.json + spec + manifest` (`gate.py:609-616`), **o valor muda a cada
build/teste de qualquer outra feature**. Um laudo só é válido se o token for medido
imediatamente antes de gravar — e está sujeito a virar aviso no próximo build de terceiros
(`gate.py:695-705`).

### D7 — triagem `rea/` divergente (já registrada)

`rag/evidence/F-005/rea/Document.dll.md` registra hash/tamanho diferentes do binário v240
(spec `:254`). Usado só como metadado PE; não é prova. Mantém-se como nota.

---

## 4. Estado dos gates que **não** pude medir

| gate | estado relatado pelo orquestrador | o que verifiquei |
|---|---|---|
| `--stage evidence` | ok | manifest e 15 arquivos de `ghidra/` + 7 capturas existem; hashes não recalculados |
| `--stage spec` | ok | spec completa, `status: spec` incoerente com código/teste (D3) |
| `--stage adr` | ok | ADR-013 e ADR-014 (aceita, cobre R1/R2/R3/R4/R6/R8/R9/§5) existem |
| `--stage code` | ok | build.json em disco diz `exit_code 0`; `sha256` do log não recalculado |
| `--stage test` | ok | F-005.test.json diz `exit 0`, 1/1 passed; `xml_sha256` não recalculado |
| `--emit-token` | **não medido** | bloqueio de ambiente (§1) |
| `--stage audit` | **não executado** | bloqueio de ambiente (§1) |

Nada aqui autoriza "APROVADO". Relato de outro agente não é prova (contrato do auditor).

---

## 5. Comandos exatos para fechar o GATE 6 (sessão com shell)

```powershell
# 0) provar a árvore
git rev-parse --show-toplevel            # H:/Desktop/ArtPlus
git rev-parse --abbrev-ref HEAD          # master
git status --short

# 1) hashes que eu não pude recalcular
(Get-FileHash 'C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\Document.dll' -Algorithm SHA256).Hash
#    deve ser DA91E28574C877D392D3E6BEF9CCBB7C4DCF3117EBD03655DE89834FC8FA9E21
$b = Get-Content docs/testing/gates/build.json -Raw | ConvertFrom-Json
(Get-FileHash $b.log_path -Algorithm SHA256).Hash          # deve == $b.log_sha256
$t = Get-Content docs/testing/gates/F-005.test.json -Raw | ConvertFrom-Json
(Get-FileHash $t.xml_path -Algorithm SHA256).Hash          # deve == $t.xml_sha256

# 2) gates de etapa
python scripts/gate.py --feature F-005 --stage evidence
python scripts/gate.py --feature F-005 --stage spec
python scripts/gate.py --feature F-005 --stage adr
python scripts/gate.py --feature F-005 --stage code
python scripts/gate.py --feature F-005 --stage test

# 3) build + teste isolados (nunca apagar build/ compartilhado)
$env:ARTPLUS_GATE_BUILD_DIR = 'build_audit_F-005'
python scripts/gate.py --build
python scripts/gate.py --feature F-005 --run-test

# 4) token — ÚLTIMO passo antes de gravar o laudo
python scripts/gate.py --feature F-005 --emit-token
```

Sem `--emit-token` colado no laudo, o veredito é **REPROVADO** por contrato
(`.opencode/agents/auditor.md:104-105`).

---

## 6. Borrador do laudo (sem veredito, sem token)

Não é laudo; não renomear para `F-005-audit-*.md` sem preencher `<TOKEN MEDIDO>` e os
`<EXIT>` com saída real. O conteúdo de §§2–3 acima é o corpo verificado.

```markdown
# Auditoria F-005 — Open Document
Data: 2026-11-28 · Auditor: auditor
Veredito: <preencher: APROVADO COM RESSALVAS se gates verdes; REPROVADO se qualquer gate vermelho>
Gate-Token: <TOKEN MEDIDO COM --emit-token NESTA SESSÃO>

## Build
- Comando: python scripts/gate.py --build (ARTPLUS_GATE_BUILD_DIR=build_audit_F-005) · exit: <EXIT>
- build_dir: <DIR> · log: <LOG> · log_sha256 conferido: <SIM/NÃO>

## Testes
- Comando: python scripts/gate.py --feature F-005 --run-test · exit: <EXIT>
- Passaram: <N>/<M> (PdfRoundTrip 1/1; binário 18 passed, 0 failed)

## Divergências
1. main_window.cpp:2394/2409 — `.artplus` sem porta de entrada na UI (openArtPlus órfão) [D1]
2. file_dispatcher.cpp:50-53/69-74 — filtro oferece *.pdpdla/*.ap/*.art sem handler [D2]
3. docs/features/F-005.md:307-341 — spec afirma R2/R3/§5 ausentes; estão implementados [D3]
4. open_error.h:32 — código 7 refinado para ERROR_FILE_NO_HANDLER_FOR_MIME [D4]
5. main_window.cpp:2511-2519 — R9 por zoomFit(); sem prova de runtime [D5]
```

---

## 7. HANDOFF

**Arquivos tocados:** `docs/audit/F-005-BLOQUEIO-AMBIENTE-20261128.md` (este arquivo). Nada
mais — `src/`, `tests/`, `docs/features/`, `rag/`, `INVENTORY` intocados; nenhum laudo
histórico apagado.

**Último comando → exit:** `tools.automation.create(shell:"ctest --preset unit-tests")` →
`Error: Permission denied: shell` (sem exit code; execução indisponível).

**Pendente:**
1. `Gate-Token` de F-005 não medido (sem shell e sem `pc-control` nesta sessão).
2. `--stage audit` não executado; o laudo vigente continua o `F-005-audit-20261124-final5.md`
   (stale) — GATE 6 permanece vermelho pelo motivo antigo, **sem** que eu tenha injetado um
   REPROVADO falso no namespace `F-005-audit*.md`.
3. `sha256` do `Document.dll`, do log de build e do XML JUnit não recalculados.
4. Achados D1–D3 exigem `implementacao`/`documentacao`; não são meus para corrigir.

**Próximo comando:** reexecutar o auditor em sessão **com tool de shell** (o config do agente já
autoriza `python scripts/gate.py *`, `ctest *`, `cmake *`, `git status/diff/rev-parse/log *`),
começando por `python scripts/gate.py --feature F-005 --emit-token` e seguindo §5.
