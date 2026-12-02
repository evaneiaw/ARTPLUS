---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 0x180065dd0
nome: SetTaskID
confianca: media
xrefs: [0x1800a7fd4, 0x1800c7eb8]
strings: []
---

# SetTaskID @ 0x180065dd0

Funcao exportada (RVA 0x80065dd0) da DocumentAutomationEngine.dll (ImageBase 0x180000000), analisada em Ghidra 12.2 (projeto F011_DAE, auto-analysis completo). Assinatura Ghidra: void SetTaskID(optional<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_> param_1). Evidencia decompilada em rag/evidence/F-011/ghidra/raw/decompiled/SetTaskID__180065dd0.md. Papel candidato a F-011 (automacao / document automation engine) - inferencia; mapeamento final depende da spec.

## Evidencia

- Decompilado: rag/evidence/F-011/ghidra/raw/decompiled/SetTaskID__180065dd0.md
- Xrefs de entrada (callers): 3
- Chamadas (callees): 4
- Strings vizinhas: 0

## Confianca

media - motivo: callers=3, strings=0, decompilacao Ghidra disponivel.