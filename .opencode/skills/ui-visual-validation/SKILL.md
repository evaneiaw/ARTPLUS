---
name: ui-visual-validation
description: Validação visual, screenshots, inspeção e regressão visual da interface.
metadata:
  version: "2"
---

# Validação Visual e Regressão

**Quando usar:** Ao finalizar um painel, diálogo ou janela para validar conformidade visual.

**Procedimento:**
1. Comparar renderização com screenshots de referência do ArtPro+ v24 (`src/ui/ui-workshop/SCREENSHOTS/`).
2. Verificar espaçamentos, alinhamento e tipografia (usar `visual-regression-testing`).
3. Registrar evidências visuais em `src/ui/ui-workshop/SCREENSHOTS/`.

**Critérios de conclusão:** Sem desalinhamentos, quebras de layout ou discrepâncias em relação à referência.

**Verificações:** Auditoria visual (agente `auditor`) + captura de regressão.

**Erros a evitar:** Ignorar desalinhamentos, aceitar elementos cortados ou fontes incorretas.
