---
description: Abre o dashboard HTML com o status do projeto no navegador
agent: orquestrador
---

Painel visual do projeto ArtPlus (ArtPro+ v24.03.10017). Use quando o usuário pedir
"dashboard", "painel", "/dash" ou quiser ver o estado do projeto num painel HTML.

```
ALVO: abrir docs/status/dashboard.html no navegador do OpenCode Desktop
SPEC: não se aplica (somente leitura + visualização)
SAÍDA: aba do navegador com o dashboard atualizado
ACEITE: dashboard regenerado (exit 0) e aba aberta com o HTML renderizado
LIMITE: não corrige nada, não eleva estado, não roda build nem mexe em gate
FALHA: se o navegador não estiver anexado, reporte e mostre o painel --text
```

## Passo 1 — regenerar o dashboard com os dados atuais

Rode (allowed no orquestrador):

```bash
python scripts/status.py --html
```

Isso regrava `docs/status/dashboard.html` com os dados correntes de
`dossiers/*/manifest.json` e `logs/auto/`. Se falhar, reporte o erro exato — nunca
invente números.

## Passo 2 — abrir no navegador

Carregue a skill `browser` se ainda não estiver ativa e abra o arquivo via code mode:

```js
const tab = await tools.browser.tabs.open({ path: "docs/status/dashboard.html" })
await tools.browser.wait({ tabID: tab.id })
return { id: tab.id, url: tab.url, title: tab.title }
```

A aba aparece ao lado da conversa no OpenCode Desktop. Use `tools.browser.tabs.focus`
se o usuário quiser trazer a aba para frente.

Se o navegador não estiver anexado (`[browser.not_attached]`), informe o usuário para
abrir a sessão no Desktop e, como alternativa imediata, rode
`python scripts/status.py --text` e mostre o painel no terminal.

## Leitura rápida

O dashboard mostra: dossiês, funções extraídas, fila de módulos e lacunas abertas.
Para o estado **comprovado por gate** das features F-###, use `/gate` e `/progress`;
o dashboard é o painel de extração estática, não o laudo de auditoria.
