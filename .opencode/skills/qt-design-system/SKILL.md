---
name: qt-design-system
description: Regras de criação e manutenção do sistema visual (paleta, tipografia, QSS) em src/ui/styles.
metadata:
  version: "2"
---

# Design System — Sistema Visual

**Quando usar:** Ao definir estilos, temas, paletas ou qualquer elemento visual.

**Procedimento:**
1. Definir paleta, tipografia, bordas, raios e espaçamentos em `src/ui/ui-workshop/DESIGN_SYSTEM.md`.
2. Criar classes QSS reutilizáveis em `src/ui/ui/styles/`.
3. Evitar estilos duplicados em componentes individuais.

**Critérios de conclusão:** Elementos visuais consistentes e centralizados.

**Verificações:** Consistência visual, performance, facilidade de manutenção.

**Erros a evitar:** Estilos duplicados, abuso de QSS complexo, inconsistência visual.
