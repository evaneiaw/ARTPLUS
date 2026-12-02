# Design System — ArtPlus UI (ArtPro+ v24)

Sistema visual reconstruído a partir de capturas reais do Esko ArtPro+ v24.03.10017
nesta máquina. Todos os valores abaixo foram amostrados nas imagens de referência em
`ui-workshop/SCREENSHOTS/v24-*.png` (ver `EVIDENCE_REGISTER.md`).

## 1. Paleta amostrada

| Propósito | HEX | Origem |
|---|---|---|
| Barra de título | `#F3F3F3` | captura v24, linha superior |
| Menu bar / toolbar / context bar | `#F0F0F0` | captura v24 |
| Faixa de abas de documento | `#6A6A6A` | captura v24 |
| Cabeçalho de seção (sidebar) | `#6A6A6A` | captura v24 |
| Texto sobre cabeçalho | `#F4F4F4` | captura v24 |
| Fundo da sidebar | `#FFFFFF` | captura v24 |
| Fundo de painel lateral | `#F1F1F1` | Object Browser / Colors |
| Área de trabalho (canvas) | `#D6D6D6` | captura v24 |
| Página | `#FFFFFF` | captura v24 |
| Cabeçalho de tabela | `#D0D0D0` | captura v24 |
| Linha alternada de tabela | `#F1F1F1` | captura v24 |
| Seleção de linha | `#2F80CF` (texto branco) | captura v24 (Cut Mark 1) |
| Hover de botão de toolbar | `#E4F2FC` | captura v24 |
| Botão de toolbar ativo | `#CCE8FF`, borda `#98C8E8` | captura v24 |
| Moldura da Media Box | `#EA8E3A` | captura v24 |
| Guias de página (cyan) | `#00AEEF` | captura v24 |
| Texto primário | `#1C1C1C` | captura v24 |
| Texto desabilitado | `#A2A2A2` | menus v24 |

Cores de processo padrão exibidas no painel Separations:
Cyan `#00AEEF`, Magenta `#E6007E`, Yellow `#FFE800`, Black `#231F20`.

## 2. Tipografia e métricas

| Elemento | Valor | Evidência |
|---|---|---|
| Fonte global | Segoe UI 9 pt | UIA v24 (texto de menus 12–13 px) |
| Labels de toolbar | 8,5 pt | UIA botão 93×50 px |
| Títulos de seção | 9 pt, branco | UIA 26 px de altura |
| Cabeçalho de tabela | 8,5 pt bold | UIA 23 px |
| Linhas de tabela | 21 px | UIA DataItem 21–24 px |
| Menu bar | 22–23 px | UIA `MenuBar 0,23,1920,22` |
| Toolbar | 54 px | UIA `ToolBar 0,45,1920,54` |
| Faixa de abas | 26 px | UIA `DocumentTabStrip 0,100,1665,26` |
| Context bar | 29 px | captura v24 (Normal/100%/Registration/Trim Box) |
| Sidebar direita | 255 px | UIA `RightSidebar 1665,99,255,933` |
| Painel lateral esquerdo | 277 px | captura v24 (Object Browser/Colors) |
| Media Box chip | 20 px de altura (67 px + 107 px) | captura v24 |

## 3. Estrutura visual

```
Título nativo do Windows
MenuBar: File Edit Object Select Prepress View Window Help
Toolbar 54 px:
  [Object Browser … Share & Approve]  [Clean Select … Warp]  [3D Preview]
Faixa de abas (26 px, #6A6A6A) sobre a coluna do canvas
Context bar (29 px, apenas com abas abertas)
┌──────────────┬────────────────────────────────────┬──────────────────┐
│ SideDock     │ Canvas (QGraphicsView, #D6D6D6)     │ RightSidebar     │
│ 277 px       │ página branca + moldura Media Box   │ 255 px           │
│ (opcional)   │ + guias cyan + chip de dimensões    │ Document         │
│              │                                     │ Layers           │
│              │                                     │ Marks            │
│              │                                     │ Separations      │
│              │                                     │ Quality Control  │
└──────────────┴────────────────────────────────────┴──────────────────┘
Sem barra de status (v24 não exibe status bar).
```

## 4. Componentes e estados

- **SectionHeader**: 26 px, `#6A6A6A`, triângulo de recolhimento à esquerda,
  título branco, ícones opcionais de cabeçalho.
- **PanelTable**: sem grid, header 23 px `#D0D0D0`, linha 21 px, seleção azul.
- **PanelBottomBar**: 23 px, `#F0F0F0`, borda superior `#C8C8C8`, botões 22×22.
- **Toolbar buttons**: ícone 24 px sobre rótulo, hover/checked conforme tabela.
- **Abas**: ativa branca com texto escuro; inativas `#8A8A8A` com texto claro;
  botão de fechar em cada aba.
- **Chip Media Box**: segmento laranja (`Media Box`) + segmento branco com
  `210,00 x 297,00 mm` (locale pt-BR, vírgula decimal).
- **Seleção de objeto**: moldura laranja 1 px + 8 alças brancas.

## 5. Regras de consistência

1. Nenhum componente usa estilo inline; todo o QSS está em
   `src/ui/styles/styles.qss`.
2. Cabeçalhos de seção, tabelas e barras inferiores usam as mesmas métricas em
   todos os painéis.
3. Controles sem contrato de motor permanecem **desabilitados** com tooltip
   explicando a dependência — nunca simulam operação.
4. Ícones são desenho vetorial próprio (line art) inspirado na iconografia v24;
   nenhum asset proprietário da Esko é redistribuído.

## 5.1 Diálogos (medidos na v24)

| Diálogo | Dimensão | Estrutura |
|---|---|---|
| Options | 794×596 | 9 abas com ícone acima do texto; formulário rótulo→campo |
| Page Boxes Setup | 936×556 | lista de boxes 250 px + grupos Trim/Media + margens |
| Document Setup | 307×120 | dois campos percentuais + OK/Cancel |
| About | 205×233 | logo 64 px, título, versão, copyright, link legal |
| Mark Inspector | ~240×80 | flutuante, Attach to + offset (mm) + `fx` |
