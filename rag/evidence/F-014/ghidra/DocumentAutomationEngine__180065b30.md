---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 0x180065b30
nome: SyncResources
confianca: media
xrefs: [0x1800a7fd8, 0x1800c7e58]
strings: []
---

# SyncResources @ 0x180065b30

Funcao exportada (RVA 0x80065b30) da DocumentAutomationEngine.dll (ImageBase 0x180000000), analisada em Ghidra 12.2 (projeto F011_DAE, auto-analysis completo). Assinatura Ghidra: optional<bool> SyncResources(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_2, SyncDirection param_3). Evidencia decompilada em rag/evidence/F-011/ghidra/raw/decompiled/SyncResources__180065b30.md. Papel candidato a F-011 (automacao / document automation engine) - inferencia; mapeamento final depende da spec.

## Evidencia

- Decompilado: rag/evidence/F-011/ghidra/raw/decompiled/SyncResources__180065b30.md
- Xrefs de entrada (callers): 3
- Chamadas (callees): 2
- Strings vizinhas: 0

## Confianca

media - motivo: callers=3, strings=0, decompilacao Ghidra disponivel.