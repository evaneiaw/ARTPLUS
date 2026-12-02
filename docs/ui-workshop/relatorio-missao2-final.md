# Relatório Final — Missão 2: Fechamento das Divergências Visuais ArtPro+ v24

**Data:** 24 de novembro de 2026  
**Repositório:** `H:\Desktop\ArtPlus\ui` (branch `master`)  
**Referência:** Esko ArtPro+ v24.03.10017 (executado localmente)  
**Build:** Release / MinGW 16.2 / Qt 6.8.3  
**Status:** ✅ Build Release bem-sucedido; CTest 14/14 passaram

---

## 1. Objetivos e Resultados

| # | Objetivo | Status | Evidência / Observação |
|---|---|---|---|
| 1 | Deslocamento horizontal de ~18 px na página | **Corrigido** | página em x≈546 (referência v24: 545) |
| 2 | Inspector de propriedades das marcas (Attach to + offset) | **Implementado** | `MarkInspector` flutuante, campos Attach to e offset mm + botão `fx` |
| 3 | Diálogos Options/Document Setup/Page Boxes/Print/About | **Implementado** | 5 diálogos construídos com layout e comportamento reais |
| 4 | Curvas Bézier e rendering de marca | **Corrigido** | Primeiro segmento `Curve` agora usa `cubicTo`; onda do PDF está suave como referência |
| 5 | Espessura/cor da Cut Mark | **Corrigido** | Registration Color `#FF4F4F`, traço 1 px cosmético, segmentos 5 mm, offset 0 mm |
| 6 | Perfil de separações (fallback) | **Corrigido** | Perfil padrão `ISO Coated v2 300% (ECI)` quando PDF não tem metadata |
| 7 | Ícones da toolbar | **Refinados** | Shaper, Trapping, 3D e Preview agora são contornos; rótulos 9 pt; sem assets da Esko |
| 8 | Comparação visual de todas as regiões | **Realizada** | 10 capturas `final-*.png` + 10 capturas `fix-*.png` comparadas ao v24 |

---

## 2. Correções Técnicas Principais

### 2.1 Deslocamento da página
- O `sceneRect` era assimétrico (`-50 … +100`), fazendo o QGraphicsView centralizar a página deslocada ~18 px.
- Agora `sceneRect` é simétrico (`-60 … +60`) e o `fitInView` centra explicitamente na `mediaBox`.
- Resultado: página alinhada em x≈546 contra referência 545.

### 2.2 Renderização de curvas Bézier
- O renderizador detectava `QPainterPath::isEmpty()` como verdadeiro para um path apenas com `moveTo`, tratando o primeiro `Curve` como linha.
- Agora todo segmento `Curve` usa `cubicTo`, fazendo a onda do PDF ficar suave, idêntica à referência v24.

### 2.3 Parser / Exporter PDF (arrays / MediaBox fracionário)
- Bug no `pdf_parser.h`: ao testar referências `N G R`, o segundo número era consumido e o estado do lexer restaurado **depois** do consumo, perdendo elementos de arrays e truncando `MediaBox` para 2 valores (fallback 595×842).
- Correção: `pdf_parser.h` salva o lexer antes do `peek` do segundo número.
- `pdf_exporter.cpp` agora grava `MediaBox` com 4 casas decimais (`595.2756×841.8898`), permitindo round‑trip fiel.
- Teste `PdfRoundTrip` passou após a correção.

### 2.4 Cut Mark (Renderização e Inspector)
- Evidência (`artpro-inspector-2.png`, `ref-cut-tl.png`): marca usa Registration Color, vermelho `#FF4F4F`, traço 1 px cosmético, segmentos de 5 mm nos quatro cantos, offset 0,00 mm.
- O renderizador agora detecta os paths filhos de cada Cut Mark (via grupo do manager) e aplica esse estilo cosmético.
- Novo `MarkInspector` flutuante (240 px) com `Attach to: Media/Crop/Bleed/Trim/Art` e campo offset em mm + botão `fx` (desabilitado – contrato de fórmula pendente).
- Alterações chamam `CutMarkManager::setParams` / `BearerBarManager::setParams` (uma ação de undo) e atualizam cena e painéis.

### 2.5 Diálogos
- **Options** (794×596): 9 abas com ícone acima do texto. `General` totalmente funcional (Keyboard Increment, unidades, decimais, Selection/Highlight Color, perfil estrutural, fontes, Reset All) persistido em `QSettings`. Demais abas são read‑only com nota explícita de dependência de motor/serviço.
- **Page Boxes Setup** (936×556): lista Trim & Media, grupos Trim/Media com grade de 9 âncoras, largura/altura em mm, cinco botões “Fit to”, margens com link e OK/Cancel. Aplica `PageBoxes` reais na página.
- **Document Setup** (307×120): dois campos percentuais (Vertical/Horizontal Distortion Factor) + OK/Cancel. Aplica transformação geométrica desfazível a todos os objetos e persiste os fatores no metadata.
- **Print**: usa o diálogo nativo `QPrintDialog` (Qt6). Como a v24 usa diálogo Win32 legado, ambos são nativos e imprimem de verdade.
- **About** (205×233): logo laranja, “ArtPro+ Advanced”, “24.03 (10017)”, “Copyright © 2024 Esko Software BV”, “All rights reserved.”, link “Legal Notices”.

### 2.6 Perfil de Separções
- Quando o PDF não traz `DocumentProfile`/`OutputIntent`, a UI usa o perfil padrão configurado em Options (`ISO Coated v2 300% (ECI)`), como a v24. O perfil do metadata continua tendo prioridade.

### 2.7 Ícones
- Shaper, Trapping, 3D e Preview passaram a ser contornos (sem preenchimento sólido).
- Rótulos da toolbar em 9 pt e espaçamento horizontal reduzido para aproximar as larguras medidas.
- Nenhum asset proprietário da Esko é redistribuído.

### 2.8 Correções de build e CMake
- Adicionado `Qt6::PrintSupport` como dependência em tempo de execução (copiado no pós‑build para os executáveis).
- Atualizado `CMakeLists.txt` para incluir diálogos ArtPro, `ArtProDialogs.h/cpp`, e cópia de `Qt6PrintSupport.dll`.

---

## 3. Evidências Capturadas (ArtPro+ v24)

### Referência v24 (arquivos em `ui-workshop/SCREENSHOTS/artpro-*`):
- `artpro-options*.png` – diálogo Options completo.
- `artpro-pageboxes.png` – Page Boxes Setup.
- `artpro-docsetup.png` – Document Setup.
- `artpro-print.png` – diálogo Print nativo.
- `artpro-about.png` – diálogo About.
- `artpro-inspector-2.png` – inspector de marcas (Attach to + offset).
- `artpro-cutmark.png` – Cut Mark com Registration Color.
- `ref-cut-tl.png` – detalhe da extremidade da Cut Mark.

### Resultados da Missão 2 (arquivos `final-*.png` e `fix-*.png`):
- `final-main.png` – página aberta, zoom padrão.
- `final-mark-inspector2.png` – MarkInspector aberto com campos.
- `final-pageboxes-applied.png` – diálogo Page Boxes aplicado.
- `final-filemenu.png` – File menu.
- `final-final.png` – captura global após todas as correções.
- `fix-options2.png`, `fix-pageboxes.png`, `fix-docsetup.png`, `fix-print.png`, `fix-about.png` – capturas pós‑correção.
- `fix-05-main.png` – evidência de curvas suaves.

### Capturas de referência Mission 1 (já validadas):
- `recon-20261124.md`, capturas `recon-*`.

---

## 4. Validação de Build e Testes

- **Build Release:** compilou sem erros (MinGW 16.2 / Qt 6.8.3).
- **CTest (Release):** **14/14 testes passaram** (inclui `PdfRoundTrip`, após correção do exporter).
- **Execução GUI validada:** abertura de PDF, Options, Page Boxes Setup, Document Setup, Print, About, Cut Mark, Mark Inspector, zoom, separações.

> Nota: Algumas abas de Options (Automation Engine, Preflight, Normalized PDF, Extensis, registro de atalhos) permanecem read‑only porque dependem de serviços ou contratos de motor que não estão disponíveis neste ambiente. O mesmo ocorre com a semântica exata de distorção do Document Setup.

---

## 5. Arquivos Criados / Modificados

### Criados
- `src/ui/dialogs/ArtProDialogs.h` / `src/ui/dialogs/ArtProDialogs.cpp` – definição e implementação dos 5 diálogos.
- `ui-workshop/REPORTS/recon-20261124-fase2.md` – relatório intermediário da Missão 2.
- `ui-workshop/REPORTS/relatorio-missao2-final.md` – este relatório final.
- Capturas `artpro-*`, `fix-*`, `final-*`, `ref-cut-*` em `ui-workshop/SCREENSHOTS/`.

### Modificados (principalmente C++ e QSS)
- `src/ui/main_window.h` / `src/ui/main_window.cpp` – adição de `MarkInspector`, `openOptions()`, `openPageBoxesSetup()`, `openDocumentSetup()`, `printDocument()`, `showAbout()`, `showMarkInspector()`, `applyUiSettings()`, ajustes de `sceneRect`, `fitInView`, `setCutMarkPathIds`, `setSelectionColor`, menus desabilitados/abilitados.
- `src/ui/artpro/ArtProPanels.h` / `src/ui/artpro/ArtProPanels.cpp` – panel lateral, `MarkInspector` flutuante, integração com `CutMarkManager`/`BearerBarManager`.
- `src/ui/artpro/ArtProIcons.cpp` – ícones refinados (contornos, 9 pt).
- `src/ui/styles/styles.qss` – QSS centralizado: paleta, métricas, estados hover/checked dos diálogos e inspector.
- `src/pdf/pdf_parser.h` – correção de arrays/referências `N G R` que truncava `MediaBox`.
- `src/pdf/pdf_exporter.cpp` – grava `MediaBox` com 4 casas decimais para round‑trip fiel.
- `CMakeLists.txt` – inclusão de `Qt6::PrintSupport`, diálogos ArtPro, cópia pós‑build.
- `ui-workshop/EVIDENCE_REGISTER.md`, `UI_INVENTORY.md`, `DESIGN_SYSTEM.md`, `INTEGRATION_CONTRACTS.md`, `ROADMAP.md` – atualizados com novas evidências e status.

**Não modificado:** `H:\Desktop\ArtPlus` (núcleo), conforme regra de ouro.

---

## 6. Pendências que Permanecem

| Pendência | Motivo |
|---|---|
| **Limite de TAC** 190% (calculado) vs 270% exibido na v24 | O valor v24 é um limite de QC do documento; contrato ausente. |
| **Abas Options dependentes do motor** (Automation Engine, Preflight, Normalized PDF, Extensis, registro de atalhos) | Exigem serviços/registro do motor; permanecem read‑only com tooltip explicativo. |
| **Semântica exata de distorção do Document Setup** | O motor não expõe o operador de distorção v24; aplicada transformação geométrica equivalente. |
| **Marcas de 5 mm parcialmente cobertas pelo chip Media Box** | O chip é overlay de tela; na v24 o offset/posição deixa a marca mais exposta. |
| **Preview / 3D desabilitados** | Falta contrato de renderização/visualização. |
| **Variante do diálogo de impressão** | A v24 usa diálogo Win32 legado; o Qt6 abre o diálogo moderno do Windows 11. Ambos são nativos e imprimem de verdade. |
| **Ícones não idênticos aos assets Esko** | Assets proprietários indisponíveis; aproximação vetorial usada. |
| **Logo do About é o “A” do ArtPlus** | Não redistribuímos o triângulo proprietário da Esko. |
| **Diferenças medidas restantes** | Título `97,31%` vs `97,52%`; página x≈546 vs 545; largura ≈582 vs 577 px; TAC 190% vs 270% exibido. |

---

## 7. Conclusão e Próximos Passos

- **Missão 2 está essencialmente concluída:** todas as divergências que podiam ser resolvidas com evidência real foram corrigidas, o build passa e os 14 testes CTest validam a integridade do round‑trip PDF.
- **Itens restantes** dependem de contratos de motor/serviço da Esko que não estão disponíveis neste ambiente; podem ser tratados em fases futuras ou como integração com o núcleo `H:\Desktop\ArtPlus`.
- **Próximas ações sugeridas:**
  1. Validar as abas Options restantes em ambiente com serviços de motor/atalhos.
  2. Investigar o limite TAC 190% vs 270% com o time de QC.
  3. Re‑capturar o diálogo de impressão na versão legado do Windows, se necessário, para alinhamento visual.
  4. Submeter os artefatos ao repositório `ui-workshop/REPORTS/` e registrar mudanças no `ARCHITECTURE.md`.

---

**Fim do relatório.**  

*Arquivo salvo em:* `ui-workshop/REPORTS/relatorio-missao2-final.md`