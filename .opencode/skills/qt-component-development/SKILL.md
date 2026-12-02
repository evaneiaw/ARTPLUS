---
name: qt-component-development
description: Padrões e melhores práticas para componentes C++/Qt 6.8.3 em src/ui (painéis, diálogos, menus, widgets).
metadata:
  version: "2"
---

# Padrões de Desenvolvimento de Componentes Qt

**Quando usar:** Ao implementar qualquer componente de interface (widgets, diálogos, painéis, menus) em `src/ui/**`.

**Procedimento:**
1. Seguir `src/ui/ui-workshop/DESIGN_SYSTEM.md` para consistência visual.
2. `QAction` para ações; signals/slots para comunicação UI↔lógica.
3. Model/View para dados complexos (camadas, propriedades, objetos).
4. Teste unitário Qt Test por componente isolado em `tests/unit/`.
5. Atualizar `CMakeLists.txt` (unidades e alvos) a cada arquivo novo.
6. Gestão de memória via parent-child do Qt ou `deleteLater()`.

**Critérios de conclusão:** Componente compilável, testável, visualmente consistente, com contrato de integração documentado (ver `ui-integration-contract`).

**Verificações:** Build Release limpo + `ctest`; aderência a `DESIGN_SYSTEM.md`.

**Erros a evitar:** Hardcoding de estilos, vazamentos, duplicação de lógica, implementação fictícia.
