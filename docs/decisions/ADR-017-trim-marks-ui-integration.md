---
id: ADR-017
feature: F-014
titulo: Integração UI de Trapping e Color Management
Estado: aprovado
data: 2026-12-01
versao_ref: 24.03.10017
autor: arquitetura
---

# ADR-017 — Integração UI de Trapping e Color Management (F-014)

## Contexto

A referência documental desta decisão é o par **spec `docs/features/F-014.md` (`id: F-014`,
`versao_ref: 24.03.10017`) + esta ADR (`id: ADR-017`, `feature: F-014`, `Estado: aprovado`)**.
O vínculo está no frontmatter dos dois arquivos e é checado por
`python scripts/gate.py --feature F-014 --stage adr`; ele não depende de a spec declarar um
campo `adr:` — o frontmatter atual da spec (linhas 1-38) não contém esse campo e, portanto, esta
ADR não o afirma. A spec define como os núcleos de pré-impressão
`TrappingManager` (F-010, ADR-015) e `ColorManipulationLayer` (F-008) são expostos na janela
principal `ArtPlusMainWindow` (§1 Resumo, §3 UI, §4 R1/R2).

Esta ADR é a decisão de arquitetura de F-014. A revisão anterior deste arquivo decidia o
posicionamento de **Trim Mark no painel Marks** — assunto de F-001 (Cut Mark) e F-013 (Trim
Marks, `DocumentMarks.dll`) — e não a ligação trapping/cor de F-014 (laudo
`docs/audit/F-014-audit-20261201-r1.md`, divergência 9). O conteúdo foi substituído; as decisões
de marca de corte permanecem em ADR-012 (geometria), ADR-015-trim-marks-regenerate e
ADR-016-trim-marks-ui-integration, que não são alteradas aqui. O nome do arquivo é mantido por
rastreabilidade histórica — foi o caminho de ADR-017 quando este documento tratava de marca de
corte — e não deve ser renomeado; a identidade do contrato é `id: ADR-017` + `feature: F-014`,
não o nome do arquivo.

Estado medido em 2026-12-01 no código real (`src/ui/main_window.cpp`/`.h`) e no laudo r2:

- `TrappingManager m_trappingManager{m_document}` existe (`src/ui/main_window.h:335`) e está
  ligado aos controles que já existiam (`src/ui/main_window.cpp:844-848`, `:1203-1206`,
  `:1478-1481`, `:2884-2895`).
- `ColorManipulationLayer` é inicializado uma vez no startup, sem superfície visual
  (`src/ui/main_window.cpp:819-827`).
- A status bar existe como objeto, mas está oculta (`src/ui/main_window.cpp:1123-1135`), e
  `updateStatusBar()` (`:3441+`) só trata página, zoom, seleção e indicador de modificação.
- `Object > Recolor...`, `Object > Remove Color Profile` e `Prepress > Convert Separations With`
  estão desabilitados (`:1199`, `:1400-1402`, `:1471-1472`).

A lei de interface do projeto (`AGENTS.md`, LEI MÁXIMA) proíbe criar, mover ou reestilizar
controles: esta ADR só autoriza ligar controles existentes.

## Decisão

### D1 — Escopo v1: o que fica ligado

| Superfície | Controle existente | Ligação v1 |
|---|---|---|
| Toolbar principal | ação `Trapping` checkable | `triggered` → `ArtPlusMainWindow::toggleTrapping()`; estado refletido por `TrappingManager::trappingStateChanged(bool)` |
| Menu `Prepress` | ação `Trapping...` checkable | idem (mesmo slot, mesmo sinal) |
| Startup da janela | — | `ColorManipulationLayer::initialize()` uma vez, guardado por `isInitialized()` |

Regras:

1. O estado de trapping é lido e gravado em `metadata["Trapping"]` pelo `TrappingManager`; a UI
   não escreve metadata diretamente.
2. `trappingStateChanged(bool)` é o único canal de sincronização dos dois `QAction` (toolbar e
   menu). O slot usa `QSignalBlocker` para não reentrar em `toggleTrapping`
   (`main_window.cpp:2884-2895`).
3. Undo/redo também passam pelo sinal, porque o `TrappingToggleCommand` é empilhado no
   `m_history` (`:844`).
4. `saveArtPlus()`/`saveArtPlusAs()` chamam `m_trappingManager.saveToMetadata()` antes de gravar
   (`:2510`, `:2527`). A gravação das flags no PDF (Info/XMP) é do exportador
   (`src/pdf/pdf_exporter.cpp:472`), não da UI.
5. Falha de `ColorManipulationLayer::initialize()` no startup é declarada apenas em log
   (`qWarning`, `:822-826`); não há widget novo nem alteração de layout.

### D2 — Fora do escopo v1 (limitações declaradas, não stubs silenciosos)

| Item | Estado real medido | Consequência |
|---|---|---|
| Status bar com `Trapping: ON/OFF` e `Color Management: Not initialized` (spec §3.4, R1d) | status bar oculta; `updateStatusBar()` não tem texto de trapping/cor | **não ligado na v1**; §3.4/R1h da spec já descrevem a status bar oculta — o texto de trapping/cor nela continua fora do escopo |
| `Object > Recolor...` (R2c) | ação desabilitada | inerte na v1 |
| `Object > Remove Color Profile ▸` (R2d) | submenu desabilitado | inerte na v1 |
| `Prepress > Convert Separations With ▸` (R2e) | submenu desabilitado | inerte na v1 |
| Diálogo modal `Prepress > Trapping...` | não existe; o item de menu é um toggle | fora da v1 |
| Painel Colors aplicando perfil ICC ao documento | apenas exibição; nenhum perfil é aplicado | fora da v1 |

Nenhum desses itens ganha widget novo. Enquanto não houver evidência comportamental da
v24.03.10017 e implementação correspondente, eles permanecem limitação declarada. A captura
`CAP-20261127-01` não sustenta esses textos de UI (laudo r1, divergência 10); por isso não é
usada como prova do contrato.

### D3 — Contrato de interface

Não há classe nova. A UI consome apenas as APIs existentes:

```cpp
// src/prepress/trapping_flag.h (F-010, ADR-015)
class TrappingManager {
public:
    void setUndoStack(QUndoStack* stack);
    void loadFromMetadata();
    void saveToMetadata();
    void setTrapped(bool trapped);
    bool isTrapped() const;
signals:
    void trappingStateChanged(bool trapped);
};

// src/color_management/color_manipulation_layer.h (F-008)
class ColorManipulationLayer {
public:
    static bool initialize();
    static bool isInitialized();
    static void shutdown();
};
```

`ColorManipulationLayer` é usado apenas para inicialização; nenhuma decisão de perfil é tomada
pela UI na v1.

### D4 — Mapeamento binário → ArtPlus

| Função (Ghidra, v24.03.10017) | Classe/método ArtPlus | Observação |
|---|---|---|
| `GCColorManipulationLayer::Initialize` (`0x180014b80`, `ColorManipulationLayer.dll`) | `ColorManipulationLayer::initialize()` | singleton com `sInitialized`; evidência `GHIDRA-ColorManipulationLayer-0x180014b80` |
| `GCColorManipulation::GetInstance` (`0x1800132f0`) | `ColorManipulationLayer::isInitialized()` (acesso estático) | o ArtPlus não expõe `GetInstance()` público; `isInitialized()` é a superfície equivalente |
| `FUN_18001be70` (`0x18001bf40`, `PDFObjectLayer.dll`) | `TrappingManager::loadFromPdfTokens` | mapeamento de ADR-015; evidência `GHIDRA-PDFObjectLayer-0x18001bf40` |
| `GODeviceCMYKSpace::GetClassType` (`0x18001bf80`, `PDFObjectLayer.dll`) | RTTI de espaço CMYK | mapeamento de ADR-015; não é ligação de UI |

O mapeamento de trapping e de geometria de marca não é redefinido aqui: ADR-015 mantém
`TrappingManager` e ADR-012 mantém a geometria.

## Alternativas descartadas

- **Manter a ADR-017 como decisão de Trim Mark no painel Marks.** Descartada: a spec F-014 e esta
  ADR formam o par de contrato de F-014, mas o assunto de marca de corte pertence a F-001/F-013;
  manter deixava F-014 sem ADR de integração trapping/cor (laudo r1, divergência 9).
- **Criar painel ou diálogo novo de cor para "ligar" Color Management na v1.** Descartada: viola
  a LEI MÁXIMA da interface e não há CAP que prove essa superfície na v24.03.10017.
- **Exibir o estado de trapping/cor na status bar mesmo oculta.** Descartada: texto invisível não
  é funcionalidade observável; seria alegação sem efeito.
- **Chamar `saveToPdfTokens()` na UI.** Descartada: o exportador já grava as flags
  (`src/pdf/pdf_exporter.cpp:472`); duplicar criaria dois escritores do mesmo token.

## Consequências

**Arquivos afetados (somente leitura nesta ADR):**

- `src/ui/main_window.h` (`:335`, `:354-355`) — membros e `QAction` existentes.
- `src/ui/main_window.cpp` (`:819-827`, `:844-848`, `:1123-1135`, `:1203-1206`, `:1471-1472`,
  `:1478-1481`, `:2510`, `:2527`, `:2884-2895`, `:3441+`).
- `docs/features/F-014.md` — as divergências remanescentes são §2, §4 R2a, §5, §9 e §8: as quatro
  primeiras afirmam que `ColorManipulationLayer` não é referenciado nem chamado em `src/ui`,
  quando `src/ui/main_window.cpp:819-827` o inicializa no startup, e §8 descreve esta ADR como
  decisão de marca de corte. §3.4 e R1h estão alinhadas ao código (status bar oculta em `:1135`,
  sem labels de trapping/cor). O alinhamento da spec é do dono da spec, não desta ADR (laudo r2,
  divergências 1-6).

**Migração de dados:** nenhuma. O estado de trapping continua em `metadata["Trapping"]`; não há
bump de schema.

**Riscos:**

- `ColorManipulationLayer::initialize()` depende de perfis ICC instalados; sem
  `ISOcoated_v2_eci.icc`/`Enfocus XYZ Profile.icc`, `builtinCMYKProfile()`/`builtinXYZProfile()`
  devolvem `nullptr` (spec §2). A v1 não promete perfil.
- O atalho `Ctrl+Alt+T` do item `Trapping...` (`main_window.cpp:1479`) não tem CAP na
  v24.03.10017 (laudo r1, divergência 8). Permanece como está por não haver autorização para
  alterar a UI, mas **não** é requisito desta ADR.
- O laudo vigente (`docs/audit/F-014-audit-20261201-r2.md`) é REPROVADO, mas não por falta
  funcional: a ligação de trapping está verde e as limitações de cor/UI estão declaradas. O que
  reprova é o contrato documental — a spec ainda afirma que `ColorManipulationLayer` não é
  chamado em `src/ui` (§2, §4 R2a, §5, §9) e descreve mal esta ADR (§8). Correção pertence ao
  dono da spec; esta ADR registra o que está ligado (D1) e o que não está (D2).

## Estado

**aprovado** — ADR de integração UI de Trapping e Color Management (F-014). Cobre D1 (ligado),
D2 (fora da v1) e D3/D4 (contrato e mapeamento).
