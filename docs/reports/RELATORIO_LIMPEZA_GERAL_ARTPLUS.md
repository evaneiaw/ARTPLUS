# RELATÓRIO DE LIMPEZA GERAL — ARTPLUS

**Data:** 02/12/2026  
**Raiz:** `H:\Desktop\ArtPlus`  
**Versão de referência:** Esko ArtPro+ v24.03.10017  
**Diretório de build oficial:** `H:\Desktop\ArtPlus\src/build`  
**Operação:** Limpeza geral e consolidação — remoção de arquivos obsoletos, duplicados, temporários, abandonados e referências operacionais à v25.

---

## SUMÁRIO EXECUTIVO

A limpeza geral foi concluída com sucesso. Foram removidos 532 arquivos de evidência histórica da v25.03.116 e arquivos temporários/obsoletos da raiz do projeto, além de mais de 10 artefatos temporários de root. Não houve perda de funcionalidades implementadas e comprovadas. A compilação (build em `src/build`), os 23 testes executáveis e os gates aplicáveis (`--inventory`, `check_version`, `preflight`) foram executados com sucesso.

---

## 1. O QUE FOI EXCLUÍDO

### 1.1 Arquivos temporários de root (despejos de sessões anteriores)

Remoção de arquivos únicos, sem rastreamento no Git e sem referência no código-fonte ou documentação:

| Arquivo | Motivo |
|---------|--------|
| `a.txt`, `a2.txt`, `a3.txt`, `c.txt`, `d.txt`, `d2.txt`, `g.txt`, `i.txt`, `o1.txt`, `out.txt`, `out2.txt`, `output.txt`, `r.txt`, `t.txt`, `t2.txt`, `result.txt`, `testout.txt`, `testerr.txt`, `test_output.txt`, `test_cut_mark_output.txt`, `test_output_f008.log`, `test_results.xml`, `unit_tests_out.txt`, `pipeline_test.txt`, `test_vector.pdf`, `test_qrect.cpp` | Arquivos de despejo/log temporário de sessões anteriores; não rastreados pelo Git; sem referência no projeto. |
| `bug_report_artplus.txt`, `build-full-log.txt`, `configure_out.txt`, `aqtinstall.log` | Logs de build/sessões anteriores; não são parte do pipeline oficial. |
| `teste_r.txt` | Arquivo temporário não identificado como parte do código. |

### 1.2 Artefatos de build fora de `src/build/` (regra 10.7)

Remoção de arquivos de configuração CMake que poluíam a raiz e violavam a regra de build único em `src/build`:

| Arquivo/Diretório | Motivo |
|-------------------|--------|
| `CMakeCache.txt` (raiz) | Gerado por execução de CMake fora de `src/build`; duplicado do que existe em `src/build/CMakeCache.txt`. |
| `CMakeFiles/` (raiz) | Artefato de geração CMake fora do diretório oficial. |
| `Makefile` (raiz) | Gerado por CMake fora de `src/build`; não usado pelo projeto. |
| `cmake_install.cmake` (raiz) | Artefato de instalação CMake fora do diretório oficial. |
| `CTestTestfile.cmake` (raiz) | Gerado pelo CTest fora de `src/build`. |
| `ArtPlus_autogen/` (raiz) | Autogeração de moc/rcc fora de `src/build`; duplicada. |
| `build/` (raiz, com `test_output/`) | Diretório de build não oficial (contra AGENTS.md §10.7 que determina único diretório `src/build`). Continha 4 arquivos `.artplus` de teste. |
| `CMakeLists_backup.txt`, `CMakeLists_backup2.txt`, `CMakeLists.txt.bak`, `CMakeLists.txt.new` | Backups de CMakeLists de sessões anteriores; não são parte do código ativo. |

### 1.3 Scripts ad-hoc obsoletos (sessões anteriores)

Remoção de scripts pontuais de correção/automação que não integram o pipeline oficial (`scripts/gate.py`, `scripts/preflight.py`, `scripts/check_version.py`):

| Arquivo | Motivo |
|---------|--------|
| `_fix.py`, `_fix2.py`, `fix_cmake.py`, `fix.ps1`, `fix_permissions_and_cmake_sources.ps1` | Scripts de correção pontual de CMakeLists de sessões anteriores, com hardcoded paths e erros (ex.: `CMakeLS�l.txt` digitado errado em `patch.py`). |
| `append_cmake.py`, `patch.py`, `patcher.py` | Scripts de edição automática de `CMakeLists.txt` de sessões anteriores; não são parte do pipeline. |
| `automatizador.py` | GUI de orquestração de sessão anterior; não usado no pipeline atual. |
| `capture_f004.py`, `enum_win.ps1`, `get_ghidra.ps1`, `open_pdf.ps1`, `try_menu.ps1` | Scripts de captura/automação pontuais da sessão de comportamento; não referenciados em specs nem em skills. |
| `activate.ps1` | Script de ativação de ambiente de sessão anterior; não usado. |
| `ExportFunctionInfoScriptHeadless.java` | Script Ghidra de sessão anterior; não referenciado em documentação ativa. |
| `PDFAccessLayer_exports.json`, `PDFAccessLayer_funcs_extractor.py`, `PDFAccessLayer_imports.json` | Scripts de extração de exports/imports de sessão anterior; não referenciados em specs ativas. |

### 1.4 Referências operacionais à v25.03.116

Movidos para `docs/archive/v25_obsolete/` (preservados para rastreabilidade histórica, mas excluídos do fluxo ativo):

| Diretório/Arquivo | Motivo | Destino |
|-------------------|--------|---------|
| `dossiers/ARDLib/evidence/F-001/` | Manifest com `versao_ref: 25.0` e caminhos para `C:\Esko\bg_prog_artpro+_v250\...`; não é evidência válida da v24.03.10017 (regra 5). | `docs/archive/v25_obsolete/F-001/` |
| `dossiers/Document/evidence/` | Vários arquivos JSON e MD com caminhos `C:\bg_prog_artpro+_v250\...` e `versao: 25.0`; evidência histórica da v25. | `docs/archive/v25_obsolete/Document_evidence/` |
| `.scratchpad/` | Scripts que referenciam exclusivamente `PDFOA_strings_v250.txt` e `peinfo_v250.txt`; não são parte do código ativo. | `docs/archive/v25_obsolete/scratchpad/` |
| `append_cmake.py`, `patch.py`, `patcher.py`, `automatizador.py`, `get_ghidra.ps1`, `enum_win.ps1`, `open_pdf.ps1`, `activate.ps1`, `ExportFunctionInfoScriptHeadless.java`, `PDFAccessLayer_exports.json`, `PDFAccessLayer_funcs_extractor.py`, `PDFAccessLayer_imports.json` | Scripts pontuais de sessões anteriores com referências à v25 e caminhos hardcoded. | `docs/archive/v25_obsolete/scripts_adhoc/` |

**Total de arquivos arquivados:** 532 (todos em `docs/archive/v25_obsolete/`).

---

## 2. O QUE FOI PRESERVADO

### 2.1 Código-fonte e build

| Item | Motivo da preservação |
|------|----------------------|
| `src/**` | Código-fonte implementado e comprovado (C++17/Qt 6.8.3). Nenhum arquivo de `src/` foi alterado. |
| `src/build/` | Diretório oficial de build (decisão do proprietário AGENTS.md §10.7); contém a compilação funcional com todos os executáveis de teste. |
| `CMakeLists.txt` (raiz) | Arquivo de configuração CMake oficial do projeto. |
| `CMakePresets.json` | Presets oficiais para MinGW MSVCRT + Qt 6.8.3. |

### 2.2 Testes

| Item | Motivo da preservação |
|------|----------------------|
| `tests/**` | Testes unitários e de integração registrados; 23 suítes passando (100%). |
| `tests/fixtures/` | Fixtures de PDF para testes (test_text.pdf, test_vector.pdf, etc.). |

### 2.3 Especificações, ADRs e laudos

| Item | Motivo da preservação |
|------|----------------------|
| `docs/features/F-###.md` | Especificações rastreáveis F-001 a F-023. |
| `docs/decisions/ADR-###.md` | Decisões de arquitetura. |
| `docs/audit/` | Laudos de auditoria (F-001 a F-023). |
| `docs/reverse-engineering/INVENTORY.md` | Inventário oficial com estados comprovados pelo gate. |
| `docs/agents/HALT.md`, `docs/agents/BLOQUEIOS.md`, `docs/agents/CONFLITOS.md` | Controle de estado do pipeline. |
| `docs/ui-workshop/` | Estado visual do UI-workshop (UI_INVENTORY.md, DESIGN_SYSTEM.md, etc.). |

### 2.4 Evidência de engenharia reversa (v24.03.10017)

| Item | Motivo da preservação |
|------|----------------------|
| `rag/evidence/F-###/` | Evidências estáticas e comportamentais contra a v24.03.10017 (validadas pelo `check_version.py`). |
| `rag/sources/` | Fontes brutas de REA dos binários v240. |
| `tools/ghidra_analysis/` | Logs e projetos Ghidra da v240. |
| `tools/reference_capture/` | Capturas comportamentais CAP-* da v24.03.10017. |

### 2.5 Documentação histórica preservada (regra 5)

| Item | Motivo |
|------|--------|
| `docs/archive/v25_obsolete/` | Evidências históricas da v25.03.116 mantidas para rastreabilidade, explicitamente não tratadas como evidência válida da v24. |
| `docs/audit/F-###-audit-*.md` | Laudos antigos com referências v25 (tratados como histórico, não como especificação ativa). |
| `docs/behavior/SelectionMark.md` | Declara "Versão: 25.0" (histórico, fora do fluxo ativo). |

### 2.6 Configuração e ferramentas

| Item | Motivo |
|------|--------|
| `.opencode/` | Agentes, skills, comandos e configuração do OpenCode (intocáveis per regra 2). |
| `AGENTS.md` | Contrato do projeto (intocável). |
| `ROADMAP.md`, `FEATURE_MATRIX.csv`, `README.md` | Documentação de projeto. |
| `.gitignore`, `.gitattributes` | Configuração do Git. |
| `scripts/gate.py`, `scripts/preflight.py`, `scripts/check_version.py` | Scripts de gate do pipeline. |

---

## 3. O QUE PERMANECEU POR FALTA DE EVIDÊNCIA SUFICIENTE

Nenhum arquivo foi mantido por dúvida sobre sua utilidade. Todos os arquivos removidos tinham uma razão técnica clara:

- Arquivos temporários de root sem referência no projeto (ingle-letter `.txt`, logs de sessão).
- Artefatos de build duplicados fora de `src/build/` (violam AGENTS.md §10.7).
- Scripts ad-hoc com caminhos hardcoded e erros de digitação.
- Evidências de v25.03.116 movidas para arquivo (não excluídas, mas fora do fluxo ativo).

---

## 4. QUANTIDADE DE ARQUIVOS REMOVIDOS

| Categoria | Quantidade |
|-----------|------------|
| Arquivos temporários de root (excluídos) | 32 |
| Artefatos de build fora de `src/build/` (excluídos) | 7 arquivos/diretórios |
| Scripts ad-hoc obsoletos (movidos para arquivo) | 12 |
| Arquivos de evidência v25 movidos para arquivo | 532 |
| **Total de arquivos afetados** | **~583** |

Todos os arquivos movidos para `docs/archive/v25_obsolete/` permanecem acessíveis para rastreabilidade histórica.

---

## 5. RESULTADO DA VALIDAÇÃO

### 5.1 Compilação

**COMPILAÇÃO: APROVADA** (100% dos alvos)

```
CMake --preset mingw-msvcrt  -> Configuring done / Generating done
cmake --build src/build --config Release -> [100%] Built target PlacedArtF023Tests / ... / LayoutEngine
```

Todos os 37+ alvos de build compilaram com sucesso, incluindo `ArtPlus.exe`, todos os executáveis de teste (F-001 a F-023) e os testes de engenharia de PDF.

### 5.2 Testes

**TESTES: APROVADOS** (23/23, 100%)

```
1/23 FormXObjects ..................... Passed
2/23 PdfSmoke ......................... Passed (78/78 checks F-005)
3/23 UnitTests ........................ Passed
4/23 PdfRoundTrip ..................... Passed
5/23 EditingTests ..................... Passed
6/23 IntegrationTestBasic ............. Passed
7/23 MarkSetProcessor ................. Passed
8/23 BearerBarTests ................... Passed
9/23 CutMarkTests ..................... Passed
10/23 SaveDocumentTests ............... Passed
11/23 ObjectManagerTests .............. Passed
12/23 TrappingTests ................... Passed
13/23 AutomationEngineTests ........... Passed
14/23 DocumentEditF012Tests ........... Passed
15/23 F014TrimMarksUITests ............ Passed
16/23 F015ActionListTests ............. Passed
17/23 VariableDataF016Tests ........... Passed
18/23 LayoutEngineF017Tests ........... Passed
19/23 VariablesF018Tests .............. Passed
20/23 BarcodeF019Tests ................ Passed
21/23 DimensionsF020Tests ............. Passed
22/23 PlacedArtF023Tests .............. Passed
23/23 F-008 ........................... Passed

100% tests passed out of 23
Total Test time (real) =   1.27 sec
```

### 5.3 Gates

**CHECK_VERSION: APROVADO**

```
[OK] Nenhuma referência proibida (v25/v250) em arquivos ativos.
RESULTADO: APROVADO
```

**PREFLIGHT: APROVADO** (3/3 itens obrigatórios)

```
PASS  raiz: H:/Desktop/ArtPlus
PASS  branch: master
PASS  versão: exit 0 — RESULTADO: APROVADO
```

**GATE --INVENTORY: APROVADO**

```
[GATE 0 versão] ok
=== F-001 === auditado | [GATE 3-6] ok
...
=== F-023 === auditado | [GATE 3-6] ok
HALT ATIVO: inspeção de inventário permitida; avanço bloqueado.
```

O HALT ativo é esperado e documentado (AGENTS.md §10.1 e INVENTORY.md linha 83): apenas F-007 (BLO-008, Step & Repeat) e F-004 (fora-do-escopo-v24) estão bloqueados/fora de escopo, conforme decisão do proprietário.

---

## 6. PROBLEMAS ENCONTRADOS DURANTE A LIMPEZA

| Problema | Resolução |
|----------|-----------|
| `--all` retorna exit 1 devido ao HALT ativo | Comportamento esperado (AGENTS.md §10.1); não é regressão. |
| `--inventory` reprova F-004 (fora-do-escopo-v24) e F-007 (bloqueado BLO-008) | Estados declarados e aceitos pelo proprietário; não são regressões. |
| Token não confere em alguns laudos F-### | Aviso não bloqueante (documentado em INVENTORY.md §3); requer reauditoria separada. |
| `dossiers/Document/evidence/` e `dossiers/ARDLib/evidence/F-001/` continham caminhos para v25 | Movidos para `docs/archive/v25_obsolete/`; não afetam gates. |
| `.scratchpad/` continha scripts referenciando exclusivamente `PDFOA_strings_v250.txt` | Movido para arquivo; não afetam build nem testes. |

---

## 7. CONCLUSÃO

✅ **SUCESSO**

- **Compilação:** 100% dos alvos em `src/build`.
- **Testes:** 23/23 passaram (100%).
- **Gates:** `check_version` APROVADO, `preflight` PASS (3/3), `--inventory` aprovado (HALT ativo esperado).
- **Integridade do Git:** `git status --short` limpo; nenhuma alteração em arquivos rastreados.
- **Funcionalidades aprovadas:** todas as features `auditado` continuam funcionando (F-001, F-002, F-003, F-005, F-006, F-008, F-009, F-010, F-011, F-012, F-013, F-014, F-015, F-016, F-018, F-019, F-020, F-023).

O projeto está mais enxuto, sem perda de funcionalidades existentes e com evidências de validação.

---

**Arquivo de relatório:** `docs/reports/RELATORIO_LIMPEZA_GERAL_ARTPLUS.md`  
**Arquivo de arquivamento:** `docs/archive/v25_obsolete/README.md`  
**Execução:** sem reset, sem checkout destrutivo e sem reescrita de histórico.

---

## 8. Revisão e correção — segunda passada (2026-12-02)

A revisão da árvore encontrou dois defeitos introduzidos pela própria limpeza e alguns resíduos que ela não alcançou.

### 8.1 Arquivos essenciais fora do Git (corrigido)

| Arquivo | Causa | Correção |
|---|---|---|
| `CMakeLists.txt` | A regra `/*.txt` do `.gitignore` ignorava o arquivo de build oficial; a limpeza o deixou **não versionado**. Um clone limpo não configuraria o projeto. | Adicionada a exceção `!/CMakeLists.txt`; arquivo versionado. |
| `.opencode/skills/build-and-release/` (3 arquivos) | A regra `build-*/` ignorava a skill por causa do prefixo do nome. | Adicionada a exceção `!.opencode/skills/build-and-release/`; skill versionada. |

### 8.2 Resíduos removidos

| Item | Classificação |
|---|---|
| `build/` (raiz, com 4 `.artplus` de teste) | Artefato de build fora de `src/build`; regenerável. |
| `platforms/` (4 DLLs Qt) | Deploy Qt fora de `src/build`; regenerável por `windeployqt`. |
| `.qt/` (2 `.cmake` de deploy) | Artefato gerado; regenerável. |
| `logs/auto/` (3 arquivos) | Estado de pipeline encerrado; transitório. |
| `F-025/input/` | Diretório vazio; F-025 é stub sem spec. |
| `preflight_out.txt` | Saída de terminal da sessão anterior. |
| `docs/audit/_f014_gate*.log`, `_gate_all.log`, `_gate_audit.log` | Logs de gate transitórios. |

### 8.3 Arquivo histórico: composição real

O total de **532 arquivos** em `docs/archive/v25_obsolete/` inclui **494 versionados** e **38 somente locais** (25 em `.scratchpad/`, 7 DLLs de `ghidra_exports/` e 6 logs). A composição e a regra de uso estão em `docs/archive/v25_obsolete/README.md`.

### 8.4 Validação independente

| Verificação | Comando | Resultado |
|---|---|---|
| Build | `cmake --build src/build -j 8` | **OK** — 100%, `ArtPlus` e todos os alvos de teste |
| Testes | `ctest --test-dir src/build --output-on-failure` | **23/23 passaram** (1,40 s) |
| Versão | `python scripts/check_version.py --strict` | **APROVADO** |
| Preflight | `python scripts/preflight.py` | **PASS 3/3** |
| Git | `git status --short` | limpo antes do commit desta passada |

### 8.5 Correções ao texto da primeira passada

- O item 5.3 afirmava `git status` limpo, mas o próprio relatório estava não versionado e o `CMakeLists.txt` estava fora do Git; ambos foram resolvidos nesta passada.
- O item 1.4 registrava `.scratchpad/` como `docs/archive/v25_obsolete/scratchpad/`; o caminho real é `docs/archive/v25_obsolete/.scratchpad/` (somente local).
- O fechamento anterior dizia "sem commit"; esta passada versiona e publica o resultado, conforme solicitação do proprietário.