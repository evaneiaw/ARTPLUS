# F-009 - Gerenciamento de Objetos (Object Manager, Select, Group, Properties)
## Status: Triagem Estática Leve (Orfã)
## Versão de Referência: v24.03.10017
## Objetivo: Mapear funções candidatas de gerenciamento de objetos em Document.dll e ArtPro.exe.

**Observação:** O binário `ArtPro+.exe` não foi importado para análise estática devido à sua natureza de arquivo grande (≈31MB) e à diretriz de "triagem estática leve" (evitar importações longas). A análise focou em `Document.dll` (importado no projeto `ArtProPlus_Document.rep`).

**Funções Candidatas Mapeadas:**
| Endereço | Nome (Demangling) | Descrição | Confiança | Evidência |
|---|---|---|---|---|
| 0x180017220 | EndVisit@VisitorBase@ArtDoc | Ponto de travessia do objeto (Visitor Pattern) | alta | rag/evidence/F-009/ghidra/Document__0x180017220.md |
| 0x1800196B0 | GetProperties@ActionGroup@ArtDoc | Recupera propriedades de um grupo de ação (Objeto) | alta | rag/evidence/F-009/ghidra/Document__0x1800196B0.md |
| 0x1800197E0 | Object@ElementAttribute@DocumentGraph | Referência de objeto em atributo de elemento | media | rag/evidence/F-009/ghidra/Document__0x1800197E0.md |
| 0x180019900 | GetObjectIndex@Location@ArtDoc | Obtém índice de um objeto em sua localização | alta | rag/evidence/F-009/ghidra/Document__0x180019900.md |
| 0x18001A2B0 | CreateGroupAttribute@OpaqueAttributeCreator@DocumentGraph | Cria um atributo de grupo (Agrupar) | alta | rag/evidence/F-009/ghidra/Document__0x18001A2B0.md |
| 0x18003A7F0 | DoSelectStroke@ElementAttribute@DocumentGraph | Realiza seleção via traçado (Selecionar) | alta | rag/evidence/F-009/ghidra/Document__0x18003A7F0.md |
| 0x18003BB50 | ActionGroup | Ponto de entrada/estrutura para ações de grupo | alta | rag/evidence/F-009/ghidra/Document__0x18003BB50.md |

**Próximos Passos:**
1. Validar se estas funções correspondem a comportamento de "Object Manager" na v24.03.10017 (via CAP negativo/positivo).
2. Se confirmadas, avançar para a fase `spec` (F-009.md) e depois `ADR-###`.
3. O binário ArtPro+.exe deve ser importado (se necessário) para cobrir escopo total.

---
*Gerado por subagente Ghidra.*