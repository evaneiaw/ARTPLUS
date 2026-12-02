---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 0x180014310
nome: Connect
confianca: alta
xrefs: [0x1800a7ef4, 0x1800c4e10]
strings: ["0x2b992ddfa232", "000b244c"]
---

# Connect @ 0x180014310

Funcao exportada (RVA 0x80014310) da DocumentAutomationEngine.dll (ImageBase 0x180000000), analisada em Ghidra 12.2 (projeto F011_DAE, auto-analysis completo). Assinatura Ghidra: ConnectionProperties Connect(basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1, ProxyProvider * param_2). Evidencia decompilada em rag/evidence/F-011/ghidra/raw/decompiled/Connect__180014310.md. Papel candidato a F-011 (automacao / document automation engine) - inferencia; mapeamento final depende da spec.

## Evidencia

- Decompilado: rag/evidence/F-011/ghidra/raw/decompiled/Connect__180014310.md
- Xrefs de entrada (callers): 3
- Chamadas (callees): 4
- Strings vizinhas: 2

## Confianca

alta - motivo: callers=3, strings=2, decompilacao Ghidra disponivel.