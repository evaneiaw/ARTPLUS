---
name: ui-integration-contract
description: Regras para contratos de integração entre interface (src/ui) e lógica existente no ArtPlus.
metadata:
  version: "2"
---

# Contrato de Integração UI ↔ Lógica

**Quando usar:** Ao desenvolver um componente que interage com lógica de negócio.

**Procedimento:**
1. Definir interfaces C++ para serviços existentes (`src/document/`, `src/prepress/`, `src/pdf/`).
2. `QAction` para ações; signals/slots para comunicação.
3. Adaptadores desacoplam apresentação da lógica.
4. Estado de UI separado do estado do documento.
5. Documentar o contrato em `src/ui/ui-workshop/INTEGRATION_CONTRACTS.md` (sinais emitidos, slots, dados, operações).

**Critérios de conclusão:** Contrato claro, documentado e implementado sem reescrita futura.

**Verificações:** Componente não assume dados/operacoes fictícias; prevê conexão com APIs reais.

**Erros a evitar:** Implementações fictícias, acoplamento direto à lógica, contrato não documentado.
