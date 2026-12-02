---
modulo: DocumentAutomationEngine.dll
versao: 24.03.10017
funcao: 0x18000b880
nome: Create
confianca: media
xrefs: [0x1800a7efc, 0x1800c463c]
strings: []
---

# Create @ 0x18000b880

Funcao exportada (RVA 0x8000b880) da DocumentAutomationEngine.dll (ImageBase 0x180000000), analisada em Ghidra 12.2 (projeto F011_DAE, auto-analysis completo). Assinatura Ghidra: unique_ptr<ArtDoc::Module,std::default_delete<ArtDoc::Module>_> Create(void). Evidencia decompilada em rag/evidence/F-011/ghidra/raw/decompiled/Create__18000b880.md. Papel candidato a F-011 (automacao / document automation engine) - inferencia; mapeamento final depende da spec.

## Evidencia

- Decompilado: rag/evidence/F-011/ghidra/raw/decompiled/Create__18000b880.md
- Xrefs de entrada (callers): 3
- Chamadas (callees): 2
- Strings vizinhas: 0

## Confianca

media - motivo: callers=3, strings=0, decompilacao Ghidra disponivel.