---
feature: F-007
versao_ref: 24.03.10017
data: 2026-11-30
capturas: [CAP-20261130-03, CAP-20261130-04, CAP-20261201-01]
estado: bloqueado — item `Make Grid` medido como `IsEnabled=False` (pré-condição desconhecida)
---

## Step & Repeat — `Make Grid` (v24.03.10017)

- Versão: 24.03.10017 (`ArtPro+.exe`)
- Caminho na UI: `Prepress > Step & Repeat > Make Grid`, atalho declarado **`Ctrl+Alt+G`**
  (texto literal do flyout: `Make Grid	Ctrl+Alt+G`)
- Entrada: `test_input.pdf` (sha256 `ADFD91B4E95BCE3708DB37055885C355880068EE53A1472AB1DC82E0820640D7`),
  1 objeto `<Path>` selecionado (barra de propriedades: `<Path>`, `52,92 × 28,22 mm`, `0,00°`),
  Media Box `210,00 × 297,00 mm`, zoom `97,52%`, documento **modificado** (`*`) por um `Add Cut Mark` anterior.
- Evidência: `CAP-20261130-03`

### Onde o comando está (medido nesta sessão)

Menu `Prepress` transcrição literal, na ordem:

```
Add Barcode                 Ctrl+Shift+B
Convert to Barcode          Ctrl+Alt+Shift+B
Add Dimensions
Add Bleed...                Ctrl+Shift+L
White Underprint...         Ctrl+Shift+W
Rich Black...
Ink Eater Areas             >
Screening...                Ctrl+Alt+S
Ink Coverage...
Convert Separations With    >
Thin Parts                  >
Update Trap Layer           Ctrl+T
Trapping...                 Ctrl+Alt+T
Warp                        >
Preflight...
Manage Preflight Profiles...
Variable Data               >
Step & Repeat               >
Create Seamless Repetition...
Flexo Tools                 >
```

`Step & Repeat` é submenu e contém **um único item**: `Make Grid` (`Ctrl+Alt+G`).
Captura do flyout aberto: `shots/shot-18-makegrid-submenu-20261130.png`.

### Passos executados (clique real)

1. `File > Open` (`Ctrl+O`) → `H:\Desktop\ArtPlus\tools\reference_capture\F-007\input\test_input.pdf`.
2. Clique sobre o retângulo magenta da página em `(660, 285)` → seleção `<Path>` (barra mostra `52,92 × 28,22 mm`).
3. Clique em `Prepress` (menu em `(198, 33)`).
4. `Step & Repeat` é o 18º item; navegação por teclado `Down ×18` → item destacado
   (azul) em `(240, 499)`; captura de confirmação `shot-18` (mesma sessão, `Down ×18` + `Right`).
5. `Right` abre o flyout; o flyout aparece como janela top-level `ArtPro+` em `(461, 499)` tamanho `192×28`
   (é o próprio submenu, não o diálogo).
6. Tentativa A: `Enter` no flyout → **nada** (menu continua aberto).
7. Tentativa B: clique do mouse no item `Make Grid` em `(521, 499)` → menu fecha; **nenhum diálogo**,
   nenhuma janela nova em `list_open_windows`, nenhuma alteração de documento (título sem mudança nova),
   nada desenhado na página.
8. Tentativa C: `Down ×18`, `Right`, `Down`, `Enter` → mesmo resultado: menu volta a ficar aberto
   com o flyout `Make Grid`, e nada é executado.

Estado posterior: `shots/shot-19-after-makegrid-20261130.png` (UI íntegra, documento como antes,
sem grade e sem diálogo).

### Campos do diálogo

**Nenhum campo medido.** Não houve diálogo em 3 acionamentos (2 por teclado, 1 por mouse) nesta sessão,
nem nas sessões de 2026-11-24/26 (que registraram tela branca, `docs/behavior/F-007.md`).
Portanto, para o clone: **não** derivar nomes de campo, abas, defaults, unidades ou faixas de `Make Grid`
a partir desta evidência. O que está comprovado é apenas: rótulo do comando, caminho, atalho e que o
comando **não** produz diálogo utilizável nesta instalação.

### Saída observada

Nada foi gravado. `tools/reference_capture/F-007/output/` continua vazio.

### Erros e limites

| Condição | Resultado |
|---|---|
| `Prepress > Step & Repeat > Make Grid` (mouse, objeto selecionado) | menu fecha, sem diálogo, sem erro, sem alteração |
| `Down ×18, Right, Down, Enter` | flyout permanece aberto; comando não despacha |
| Janela do flyout | registrada como `ArtPro+` `(461,499)` `192×28` — é submenu, não diálogo |
| Janela do menu | registrada como `ArtPro+` `(168,44)` `300×536` — é o popup `Prepress` |
| Licença | `Layout 24` ativa (Required para Step & Repeat) — bloqueio **não** é licença |
| `Window >` | não existe entrada de painel para Step & Repeat |

### Capturas

- `tools/reference_capture/F-007/shots/shot-18-makegrid-submenu-20261130.png`
  (sha256 `D8CE53664CAC5053BE072FFEA155164A003FD9D06103DD04809F37915D6418FF`)
- `tools/reference_capture/F-007/shots/shot-19-after-makegrid-20261130.png`
  (sha256 `846DB190357A7CCCFCEF0CB5E0FF924721881A3A6531E917FE2DE1B6EED46019`)

### HANDOFF de captura

Ponto exato onde parou: comando `Prepress > Step & Repeat > Make Grid` acionado, sem diálogo.
Próximo clique útil: nenhum por GUI nesta instalação — ver § perfil limpo abaixo.

---

## 2026-11-30 — tentativa com perfil de usuário limpo (negativa)

- Captura: **`CAP-20261130-04`** (`rag/evidence/F-007/behavior/CAP-20261130-04.md`)
- App: `ArtPro+.exe` v24.03.10017, PID 73724; log `%APPDATA%\Esko\Logs\ArtPro+.log`:
  `2026-11-30 23:44:08 ... starting ArtPro+ 24.03.10017`.
- Entrada: `tools/reference_capture/F-007/input/test_input.pdf`
  (sha256 `ADFD91B4E95BCE3708DB37055885C355880068EE53A1472AB1DC82E0820640D7`).
- Isolamento: renomear `%APPDATA%\Esko` foi **negado** (`Acesso ao caminho ... foi negado`,
  `RenameItemIOError`) por causa dos serviços Esko ativos; o perfil do aplicativo foi isolado em
  `%APPDATA%\Esko\ArtPro+` → `ArtPro+.bak-20261130-2343`. Ao final, o perfil novo foi movido para
  `%APPDATA%\Esko\ArtPro+.cleantest-20261130-2343` e o original restaurado e conferido.
- Janela de licença: `ArtPro+ License Info` `(565,185) 770×587`, cabeçalho `ArtPro+ Advanced`;
  `ArtPro+ Essentials 24`, `ArtPro+ Layout 24`, `ArtPro+ Digital 24` marcados; botão `Continue`.
- Wizard `ARTPro+ GETTING STARTED` (3 páginas: `WHERE ARE MY TOOLS?`, `WHERE ARE MY INSPECTORS?`,
  `YOU'RE READY!`), fechado pelo `X` em `(1294,214)`; `Esc` não fecha.
- Documento: `test_input.pdf @ 97,52% – ArtPro+` (sem `*`), `Document Profile: ISO Coated v2 300% (ECI)`;
  seleção `<Path>` `52,92 × 28,22 mm` `0,00°`.
- `Prepress > Step & Repeat > Make Grid` (`Ctrl+Alt+G`) — **4 acionamentos, nenhum diálogo**:
  `Ctrl+Alt+G`; clique no item do flyout `(510,510)`; `Down×18 → Enter → Down → Enter`;
  `Ctrl+A` + `Ctrl+Alt+G`. Sem erro, sem janela nova, sem alteração do documento, sem linha no log.
- Janelas do comando (idênticas à instalação anterior): popup `ArtPro+` `(168,44) 300×536`;
  flyout `ArtPro+` `(461,499) 192×28`; item literal `Make Grid	Ctrl+Alt+G`.
- **Achado novo**: com `Prepress` aberto e `Step & Repeat` destacado, `Right` **não entra no flyout** —
  o foco volta para a barra de menus e abre `View` (`Zoom >`, `Rotate View`, `Show Page Boxes Ctrl+B`,
  `Show Crosshair Ctrl+R`, `Switch to Outline Ctrl+Y`, `Color Managed Preview Ctrl+Alt+Y`,
  `Open Next Inspector Ctrl+I`, `Open Previous Inspector Ctrl+Shift+I`, `Go To >`). O flyout só abre
  com `Enter` no item pai; `Down` dentro dele não move o destaque. Isso invalida o roteiro
  "`Down×18, Right, Down, Enter`" como caminho de teclado nesta build.
- **Controle de sanidade no mesmo perfil**: `Prepress → Down×13 → Enter` abriu a janela `Trapping`
  `(709,227) 483×560` — diálogos modais abrem normalmente; a falha é específica de `Make Grid`.
  **Ressalva**: o diálogo `Trapping` foi **observado em tela, mas não há screenshot** desta janela
  (registrado em `rag/evidence/F-010/behavior/CAP-20261130-04.md`).
- Capturas: `rag/evidence/F-007/behavior/shots/CAP-20261130-04-2{0..5}-*.png`
  (licença, wizard, documento, flyout, após `Enter`, estado final); hashes no CAP.
- Saída: nada gravado; `output/` vazio.
- Conclusão: **perfil limpo não corrige** o comportamento; `Make Grid` segue sem diálogo e sem
  campos medíveis. BLO-008 permanece.

---

## 2026-12-01 — estado `IsEnabled` medido: o item está DESABILITADO (CAP-20261201-01)

- Captura: **`CAP-20261201-01`** (`rag/evidence/F-007/behavior/CAP-20261201-01.md`)
- Método: leitura da árvore **UI Automation** do Qt (`MenuItemControl`), não clique às cegas —
  scripts `tools/reference_capture/F-007/_uia_probe.py` e `_uia_menu_dump.py` (read-only).
- App: `ArtPro+.exe` v24.03.10017, PID 88808; documento
  `test_input.pdf @ 97,52%* – ArtPro+`, `Document Profile: ISO Coated v2 300% (ECI)`,
  Media Box `210,00 × 297,00 mm`, sha256 do input
  `ADFD91B4E95BCE3708DB37055885C355880068EE53A1472AB1DC82E0820640D7`.

### Achado que muda o diagnóstico

```
MAKEGRID name='Make Grid' aid='prepress.makegrid' enabled=False type=MenuItemControl rect=(464,502,649,524)
STEP&REPEAT FLYOUT ITEMS:
    MenuItemControl 'Make Grid' enabled=False
```

`Make Grid` **existe**, tem `AutomationId='prepress.makegrid'`, atalho `Ctrl+Alt+G` e está
**`IsEnabled=False`**. O texto aparece em cinza no flyout. As 3 sessões anteriores clicaram/
pressionaram `Enter` em um item desabilitado — daí "nada acontece, sem erro, sem log". O comando
**não é morto**: é **condicionado a estado**.

### Prova de que a lógica de habilitação está viva

No mesmo processo, sem seleção, `Prepress` mostra `Convert to Barcode`, `Add Bleed...`,
`White Underprint...` e `Rich Black...` com `enabled=False`; assim que há seleção, os quatro
passam a `enabled=True`. `Make Grid` é o **único** item do `Prepress` que permaneceu `False` em
todos os contextos testados.

### Pré-condições testadas (todas negativas)

| # | Estado | `Make Grid` |
|---|---|---|
| P1 | nada selecionado | False |
| P2 | um `<Path>` (`52,92 × 28,22 mm`) | False |
| P3 | `<All>` / múltiplos objetos (`Ctrl+A`, marquee) | False |
| P4 | `Group` (`Object > Group`, `Ctrl+G`) | False |
| P5 | página/artboard no painel Pages | **não testável — não existe painel Pages** |
| P6 | documento com múltiplas páginas | **não testável — sem UI de páginas** |
| P7 | camada com printing state on (clique na coluna de impressão) | False |

### `Window` (literal) — não há inspetor de páginas

```
Synchronize Views      enabled=True
My Workspace Activity  enabled=False
Arrange                enabled=True
test_input.pdf *       enabled=True
```

Dock direito: `Document`, `Layers`, `Marks`, `Separations`, `Quality Control`. Nenhum
`Pages`/`Artboard`/`Sheet`/`Plate`.

### Campos do diálogo

**Nenhum campo medido** — o diálogo não abre porque o item está desabilitado. Não derivar nomes
de campo/abas/defaults/unidades/faixas desta captura.

### Conclusão

- `Make Grid` está **gated por uma pré-condição não identificada** nesta build/documento.
- Licença `Layout 24` está ativa; não é licença, não é perfil (perfil limpo já testado em
  `CAP-20261130-04`), não é render.
- Próximo caminho útil: (a) documento criado como *layout/imposição* (ArtPro+ Layout) em vez de
  PDF importado, ou (b) pré-condição no handler do comando via REA/Ghidra em `LayoutEngine.dll`
  (`prepress.makegrid`). Não insistir em cliques.
- BLO-008 deve ser **reescrito** com este estado medido (item desabilitado), não com "comando não
  abre a UI".
