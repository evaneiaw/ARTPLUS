---
description: Abre o painel HTML do pipeline /auto (luzes vermelho/amarelo/verde) ou mostra o resultado no terminal
agent: orquestrador
---

Painel visual do pipeline `/auto` do ArtPlus (ArtPro+ v24.03.10017). Use quando o usuário pedir "processo", "/html" ou quiser ver o que está acontecendo durante a execução do `/auto F-###`.

```
ALVO: abrir docs/status/pipeline.html no navegador do OpenCode Desktop
SPEC: nao se aplica (somente leitura + visualizacao)
SAIDA: aba do navegador com o painel atualizado em tempo real
ACEITE: painel regenerado (exit 0) e aba aberta com HTML renderizado; luzes e barras visiveis
LIMITE: nao corrige nada, nao eleva estado, nao roda build nem mexe em gate
FALHA: se o navegador nao estiver anexado, reporte e mostre o painel --text
```

## Passo 0 — geração do painel (uma única vez)

O painel é gerado uma única vez ao executar o comando. O estado atual do pipeline é lido do arquivo `logs/auto/pipeline-engine-state.json` (preferido) ou `logs/auto/pipeline-state.json` (legacy) e renderizado em `docs/status/pipeline.html`.

Rode (allowed no orquestrador):

```bash
python scripts/pipeline_status.py --html
```

Isso regrava `docs/status/pipeline.html` com os dados correntes e abre o arquivo no navegador padrão do sistema. O painel se atualiza a cada 2 segundos automaticamente via meta refresh, mas o arquivo é gerado apenas uma vez.

## Passo 1 — abrir no navegador (ou no terminal)

Carregue a skill `browser` se ainda nao estiver ativa e abra o arquivo via code mode:

```js
const tab = await tools.browser.tabs.open({ path: "docs/status/pipeline.html" })
await tools.browser.wait({ tabID: tab.id })
return { id: tab.id, url: tab.url, title: tab.title }
```

A aba aparece ao lado da conversa no OpenCode Desktop. Use `tools.browser.tabs.focus` se o usuário quiser trazer a aba para frente. O HTML tem meta refresh 2s e é atualizado automaticamente a cada 2 segundos.

Se o navegador nao estiver anexado (`[browser.not_attached]`), rode:

```bash
python scripts/pipeline_status.py --text
```

E o painel será mostrado no terminal com as mesmas cores e estrutura.

## Passo 2 — encerrar o painel (opcional)

Para parar o processo que gera o HTML (se estiver rodando em background):

```bash
python scripts/pipeline_status.py --watch 0
```

Este comando para imediatamente qualquer processo de watch ativo.

## Leitura rapida

O painel mostra: feature atual, estado geral, barra de progresso, luzes por etapa (verde = ja fez, amarelo = acontecendo agora, vermelho = ainda nao fez nada), agente dono de cada etapa, descricao e log recente. Para o estado comprovado por gate das features F-###, use `/gate` e `/progress`.