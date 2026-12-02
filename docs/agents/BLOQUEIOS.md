# BLOQUEIOS — bloqueios ativos

Registro obrigatório. Feature com bloqueio aqui aparece como `bloqueado` no `INVENTORY.md`
e **não é redistribuída** até resolução comprovada.

| ID | Feature | Etapa | Motivo | Evidência existente | Próximo passo |
|---|---|---|---|---|---|
| BLO-011 | F-010 — Trapping | Auditoria/Integração | **RESOLVIDO em 2026-12-01** — com autorização do proprietário o controle Trapping foi habilitado/ligado (toolbar+menu), backend Info/XMP corrigido (D1/D4/D5) e coberto por 4 testes reais; laudo r3 APROVADO COM RESSALVAS (token `33F76A139008648FBE1AFE8135B8C87FA62BB5FAFD707CA0B035199C44027AB0`, `--stage audit` rc0). Histórico: segunda auditoria reprovada em 30/11 antes da correção. Import/export Info/XMP e TrappingTests passam; ainda há leitura XMP ambígua, ausência de teste PDF ponta a ponta e R4 (`GOAnnotTrapNet`) sem decisão. O controle existente “Trapping” permanece desabilitado; habilitá-lo mudaria estado visual, vedado pela lei da interface imutável. Não adicionar nem habilitar controles. | `docs/audit/F-010-audit-20261130.md`, `docs/audit/F-010-audit-20261130-r1.md`, `docs/features/F-010.md`, `docs/decisions/ADR-015-trapping.md` | proprietário/arquitetura decidir se o estado visual disabled pode mudar; documentacao+arquitetura definem XMP/R4 e teste roundtrip; depois corrigir e reauditar |
| BLO-012 | F-017 — LayoutEngine backend | Implementação | **ACEITO pelo proprietário em 2026-12-01** — funções de layout/grid dependem da semântica e da licença ArtPro+ Advanced/Layout (`PLACED ART INSPECTOR/MAKE GRID DISABLED DUE TO LICENSE`); `LayoutEngine.dll` não tem UI e os 7 endereços do spec são alinhados de seção. Stubs atuais não são promovidos a implementado. | `docs/decisions/ADR-017-layoutengine.md`, `rag/evidence/F-007/rea/LayoutEngine_steprepeat_strings.md`, `rag/evidence/F-017/manifest.json` | manter aceito; não implementar sem parâmetro de documento + GridParameters + RunlistItem medidos |
| BLO-009 | (dependência externa — não bloqueia o escopo da feature) Color Management — integração lcms2/Pantone | Dependência | lcms2 dev headers/libs (MinGW/MSVCRT) e Pantone SDK não instalados; integração real bloqueada até provisionamento + ADR de dependência autorizado. Escopo atual da funcionalidade permanece **auditado** (laudo final5, stubs honestos, sem stub silencioso). | `docs/decisions/ADR-008-lcms2-pantone-dependency.md`, `docs/architecture/F-008-ADR.md` | provisionar lcms2 (MSVCRT-compat) e/ou Pantone SDK; emitir ADR de integração; implementar substituição funcional dos stubs; registrar evidência/teste |
| BLO-010 | F-009 — Gerenciamento de Objetos | Auditoria/Implementação | **RESOLVIDO em 2026-11-30** — R1/R5 implementados (ADR-016 rev2), ObjectManagerTests 23 slots verdes, build rc0 e auditoria r2 APROVADO COM RESSALVAS (token `8B1D43BDD38AD8BD4C4E25177B97F17937C39A9947E99E438C301264774DA20D`, `--stage audit` rc0). Histórico: segunda auditoria reprovada em 30/11 antes da correção. R2-R4 backend e testes reais passaram; permanecem R1 (`ThisLayer`/`OtherLayers` e `targetLayer` não aplicados às ações) e R5 (API apenas lê propriedades; edição/aplicação transacional ausente). Não criar controles novos na UI; resolver backend/spec com evidência e contrato formal. | `docs/audit/F-009-audit-20261130.md`, `docs/audit/F-009-audit-20261130-r1.md`, `docs/features/F-009.md`, `docs/decisions/ADR-016-gerenciamento-objetos.md` | definir semântica R1 sem alterar UI; para R5, provar contrato suportado ou revisar formalmente a regra com `documentacao` + `arquitetura`; então implementar/testar e reauditar |
| BLO-008 | F-007 — Step & Repeat | Comportamento | **ACEITO pelo proprietário em 2026-12-01** — `CAP-20261201-01` mede o item `Make Grid` com `IsEnabled=False` em todos os contextos (nada/path/All/multiple/group/camada); a string `MAKE GRID … DISABLED DUE TO LICENSE` exige ArtPro+ Advanced/Layout. Dependência de módulo/licença não adquirida; não implementar. Não implementar e não bloquear a fila. Histórico: recaptura de 2026-11-30 (`CAP-20261130-03`). `Prepress > Step & Repeat > Make Grid` (`Ctrl+Alt+G`) foi acionado 3× (2 teclado, 1 mouse) com `<Path>` selecionado, documento válido aberto e **Layout 24 licenciado**; nenhuma janela, nenhum erro, nada gravado. Não é licença nem render branco: o comando não abre a UI. Campos do `Make Grid` continuam não medidos. | `rag/evidence/F-007/behavior/CAP-20261124-01.md`, `CAP-20261130-03.md`, `docs/behavior/F-007-step-repeat.md` | **MANTIDO BLOQUEADO** por decisão do proprietário (2026-12-01): dependência de módulo/opção Advanced-Layout não adquirida. Não implementar Step & Repeat, não redistribuir; não é falta de medição (CAP-20261201-01 mediu o estado `IsEnabled=False`). |
| BLO-005 | Save Document | Build/Testes | **SUPERADO em 2026-11-24** — CAP real (menu File, Save As, gravação silenciosa), código/testes verdes (D1/D2/D3/E5 corrigidos, 26 casos), laudo de 2026-11-24 APROVADO COM RESSALVAS. Mantido como histórico. | `CAP-20261124-01` | risco residual de E10 com backup **resolvido por rollback (D4, ADR-006)**; teste `needBackupOnSave+E10` **coberto** (`testE10NeedBackupRollbackRestoresOriginalOnSerializerFailure`, 28 casos) |
| BLO-006 | GLOBAL (build) | Build | **RESOLVIDO em 2026-11-21** — o build compila e linka 17 alvos (Release/MSVCRT), inclusive em clone limpo do commit `4b174c3`; ctest 11/11. Evidência: `docs/testing/gates/CLEAN_CLONE_BUILD.md`, `docs/testing/gates/build.json`, `docs/testing/gates/ctest-full.xml` | `build_audit` + logs em `docs/testing/gates/logs/` | nenhum — mantido apenas como histórico |


## Premissas refutadas (2026-11-21)

| Premissa | Status | Evidência |
|---|---|---|
| "HASP v240 impede execução comportamental no ArtPro+ v24.03.10017" (constava no manifest de evidência de Selection Mark) | **REFUTADA** | `docs/behavior/V24_RUNNABILITY_20261121.md`; `ArtPro+.exe` 24.03.10017 (sha256 `9d331661…0b0f03`) abre UI utilizável. O diálogo `ArtPro+ License Info` ("suboptimal combination…", `License Server: localhost`, edições Essentials/Layout/Digital = 24 dias, botão **Continue**) é **informativo**, não bloqueio. Sem serviço HASP, sem erro de DLL. Capturas `rag/evidence/v24_probe/behavior/shot-0{1,2,3}-*.png`. |

Consequência: as features de Mark Set, Selection Mark e Open Document **não** estão bloqueadas por licença. O que falta nelas é captura comportamental **na v24** — as capturas de Cut Mark e Bearer Bar existentes são da versão histórica e não substituem a versão-alvo.

> Nota de manutenção: este arquivo é lido por `scripts/gate.py` (`blocked_features()`), que
> considera bloqueada **somente** a feature cujo identificador `F-###` aparece na coluna
> **Feature** da tabela de bloqueios ativos, e ignora linhas marcadas como `RESOLVIDO` ou
> `SUPERADO`. Citar um identificador em outro campo (motivo, evidência, caminho) **não**
> bloqueia a feature. A tabela `HALT.md` → "Bloqueado" também é lida.

## Observações

- `BLO-003` estava referenciado no `INVENTORY.md` mas **não existia neste arquivo** —
  inconsistência corrigida em 2026-11-21. **Superado em 2026-11-24**: a existência de
  Step & Repeat foi provada na v24 (`CAP-20261124-01`); substituído por BLO-008 (captura de
  campos do diálogo `Make Grid`).
- `BLO-005` citava "permissão shell negada no orquestrador"; a causa real medida agora é
  build quebrado. O bloqueio foi reescrito com a causa verificável.
- Bloqueio não é desculpa para parar o projeto: só impede a feature bloqueada; as demais
  seguem (respeitado o HALT de recuperação).

## Premissas refutadas / achados negativos (2026-11-21)

| Item | Status | Evidência |
|---|---|---|
| Mark Set: o caminho de menu "Marks > Create > Mark Sets" não existe — a funcionalidade **existe**, mas no painel | **CORRIGIDO** | `CAP-20261121-03`: `Document > Marks > engrenagem ▾` traz `Load Mark Set...` e `Save/Delete Mark Set...`; o botão `+ ▾` traz `Add Cut Mark`, `Add Bearer Bar Mark`, `Add Dimensions Mark`, `Add External File Mark`, `Add Position Mark`, `Add Input File Mark` e `Add Repeat for Grid Mark`. O caminho em menu era da versão histórica. |
| Selection Mark: a ação "Selection Mark" não existe na UI | **NEGATIVO nos caminhos medidos** | `CAP-20261121-02` — `File`, `Object`, `Select`, `Prepress` e ribbon sem a ação; `Ctrl+Shift+S` é `Save as...`. `View`/`Window`/`Edit`/`Help` não medidos. |

## Premissas refutadas / achados negativos (2026-11-22)

| Item | Status | Evidência |
|---|---|---|
| Color Management: menu "Color > Color Management" não existe na v24; a UI real é Colors panel (toolbar), Recolor (Object), Convert Separations With (Prepress) | **CORRIGIDO** | `CAP-20261122-02`: UIA tree do diálogo Recolor (Remove/Replace/Convert Separations, lista Cyan/Magenta/Yellow/Black/PANTONE 485 C, botões Remove/Close); ausência confirmada de campos ICC/Rendering Intent/Black Point; Colors panel exibe Document Profile + separações. |
