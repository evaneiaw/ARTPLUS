---
description: Orquestra trabalho de interface (src/ui) dentro do pipeline unido lógico + visual
agent: orquestrador
---

# Comando `/ui` — trabalho de interface unido ao pipeline lógico

A UI não é uma trilha separada. Qualquer mudança de interface (menu, toolbar, painel, diálogo, QSS, `main_window`) segue o **mesmo pipeline por F-###** da lógica:

```
evidência (CAP + screenshot em src/ui/ui-workshop/SCREENSHOTS/)
→ spec (docs/features/F-###.md + UI_INVENTORY/DESIGN_SYSTEM)
→ ADR (contrato UI↔lógica em INTEGRATION_CONTRACTS.md)
→ código (src/ui/** + CMakeLists.txt)
→ teste (build Release + ctest + regressão visual se houver referência)
→ auditoria (fidelidade visual contra v24.03.10017)
```

## Quando usar
- `F-###` com componente de UI faltante (ex.: novo painel, diálogo, menu, QSS).
- Trazer o `ui-workshop` para `src/ui/ui-workshop/` (ajuste de estado/regra 8).
- Validar fidelidade visual de um componente contra o ArtPro+ v24.

## Despacho por dono
| Etapa | Dono | Skill |
|---|---|---|
| Captura visual CAP | `comportamento` | `ui-reference-research` |
| Spec | `documentacao` | `technical-specification` |
| ADR + contrato UI↔lógica | `arquitetura` | `cpp-architecture-adr`, `ui-integration-contract` |
| Código Qt | `implementacao` | `qt-component-development`, `qt-design-system` |
| Build + ctest + regressão | `testes` | `ui-build-and-test`, `visual-regression-testing` |
| Auditoria de fidelidade | `auditor` | `evidence-verification`, `ui-visual-validation` |

## Diretórios UI no núcleo
- `src/ui/` — código Qt, QSS, painéis, diálogos, `main_window` (lar oficial da UI)
- `src/ui/ui-workshop/` — design system, inventário, capturas, relatórios
- `src/ui/styles/` — classes QSS reutilizáveis
- `tests/unit/` — testes Qt Test de componentes UI

## Exceção
Nunca criar hierarquia paralela de agentes de UI (`ui-architect`, `qt-implementer`, etc.) nem repositório separado. A UI é assunto do orquestrador via este comando e das skills `ui-*`.
