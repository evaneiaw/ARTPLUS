# AGENTS — Repositório UI (ArtPlus UI Architect)

## LEI MÁXIMA DO PROPRIETÁRIO — `src/ui` É A INTERFACE ÚNICA

A única interface oficial é `H:\Desktop\ArtPlus\src\ui\`. A pasta antiga `src/UI_PERFEITA`
foi removida. A aparência existente em `src/ui` é imutável: não redesenhar/reorganizar telas,
mover/adicionar/remover/renomear controles, nem mudar hierarquia, layout, dimensões,
espaçamentos, cores, fontes, textos (salvo a exceção de marca abaixo), ícones, menus, barras,
diálogos, navegação, estilos/QSS ou fluxo visual.

O único trabalho permitido na interface é conectar funções/controles que já existem à lógica
correspondente, usando ligações/adaptadores mínimos e sem mudança visual. Se faltar um controle,
não o crie; reporte o bloqueio. Não crie uma segunda pasta de interface.

**Exceção explícita do proprietário:** só para branding visível, substitua `ArtPro+` por
`ArtPlus` no nome/título do programa e no diálogo “Sobre”. Não mude referências técnicas à
aplicação de referência nem outros textos.
Esta lei e a exceção prevalecem sobre qualquer regra conflitante abaixo.

## Contrato deste repositório

Este arquivo define o comportamento dos agentes neste ambiente `H:\Desktop\ArtPlus\ui\ui-workshop` (branch `master` do repositório de UI), separado do repositório do núcleo em `H:\Desktop\ArtPlus`.

- **UI Architect (`ui-architect`)**: Agente principal. Arquiteto da interface. Opera no repositório `H:\Desktop\ArtPlus\ui`.
- **UI Researcher (`ui-researcher`)**: Subagente de leitura. Pesquisa UI do ArtPro+ v24.03.10017. Apenas leitura.
- **Qt Implementer (`qt-implementer`)**: Subagente de implementação. Escreve C++/Qt real.
- **UI Auditor (`ui-auditor`)**: Subagente de auditoria. Apenas leitura + relatórios.

## Regra de ouro

> **Nenhum agente modifica arquivos do repositório do núcleo (`H:\Desktop\ArtPlus`).**

## Diretórios críticos

| Diretório | Finalidade |
|---|---|
| `AGENTS.md` | Este contrato |
| `DESIGN_SYSTEM.md` | Paleta, tipografia, espaçamentos, QSS |
| `UI_INVENTORY.md` | Inventário de componentes UI |
| `ROADMAP.md` | Roadmap de desenvolvimento |
| `INTEGRATION_CONTRACTS.md` | Contratos de integração com lógica |
| `ARCHITECTURE.md` | Arquitetura de componentes |
| `EVIDENCE_REGISTER.md` | Evidências comportamentais (CAPs) |
| `SCREENSHOTS/` | Capturas de referência |
| `PROTOTYPES/` | Protótipos parciais |
| `REPORTS/` | Relatórios de auditoria |

## Commits e Publicação

- Commits apenas na branch `master` deste repositório
- Núcleo consultado somente leitura via remote `artplus` (`git fetch artplus`)
- **Nunca** commitar no repositório do núcleo, **nunca** merge/rebase automático com `artplus`

## Como selecionar um agente

No OpenCode, selecione o agente pelo nome (`ui-architect`, `ui-researcher`, etc.) via comando `/selecionar-agente` ou configuração do ambiente. Cada agente carrega seu próprio `.opencode/agents/*.md`, `.opencode/skills/*.md` e `.opencode/commands/*.md`.

## Skills carregadas automaticamente (em `/auto` ou manual)

- `ui-reference-research`
- `qt-component-development`
- `qt-design-system`
- `ui-integration-contract`
- `ui-visual-validation`
- `ui-build-and-test`
- `ui-git-isolation`
