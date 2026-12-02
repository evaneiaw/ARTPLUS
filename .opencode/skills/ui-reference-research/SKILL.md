---
name: ui-reference-research
description: Investigação da UI de referência ArtPro+ v24.03.10017, registro de evidências e prevenção de invenções.
metadata:
  version: "2"
---

# Procedimento de Referência de UI (v24.03.10017)

**Quando usar:** Sempre que validar um comportamento, menu ou elemento visual *no ArtPro+ v24.03.10017*.

**Procedimento:**
1. Usar `artpro-behavior-capture` (MCP `pc-control`) para capturar fluxos reais e screenshots.
2. Consultar `rag/evidence/F-###/` para dados estáticos/comportamentais.
3. Registrar achados em `src/ui/ui-workshop/UI_INVENTORY.md` e `EVIDENCE_REGISTER.md`.
4. As capturas `v24-*.png` em `src/ui/ui-workshop/SCREENSHOTS/` são evidência comportamental (CAP).

**Critérios de conclusão:** Evidência comportamental (CAP) ou estática (GHIDRA) confirmada para o item de UI.

**Verificações:** Comparação estrita com v24.03.10017 (regra EXISTENCE-FIRST).

**Erros a evitar:** Inventar funcionalidades, usar versão fora do escopo como referência, classificar hipótese como fato.
