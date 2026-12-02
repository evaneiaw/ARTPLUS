---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 0x1800666a0
nome: GetWorkflowParameters
confianca: media
xrefs: [0x1800a7f70, 0x1800c7f30]
strings: []
---

# GetWorkflowParameters @ 0x1800666a0

Funcao exportada (RVA 0x800666a0) da DocumentAutomationEngine.dll (ImageBase 0x180000000), analisada em Ghidra 12.2 (projeto F011_DAE, auto-analysis completo). Assinatura Ghidra: vector<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>,std::allocator<std::pair<std::basic_string<char,std::char_traits<char>,std::allocator<char>_>,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_>_>_> GetWorkflowParameters(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1). Evidencia decompilada em rag/evidence/F-011/ghidra/raw/decompiled/GetWorkflowParameters__1800666a0.md. Papel candidato a F-011 (automacao / document automation engine) - inferencia; mapeamento final depende da spec.

## Evidencia

- Decompilado: rag/evidence/F-011/ghidra/raw/decompiled/GetWorkflowParameters__1800666a0.md
- Xrefs de entrada (callers): 3
- Chamadas (callees): 2
- Strings vizinhas: 0

## Confianca

media - motivo: callers=3, strings=0, decompilacao Ghidra disponivel.