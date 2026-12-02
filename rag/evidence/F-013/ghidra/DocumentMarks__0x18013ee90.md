---
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x18013ee90
nome: regenerateMarkImp_PDFPlusCutMark
confianca: alta
xrefs: []
strings: ["PDFPlusCutMark", "regenerateMarkImp", "rebuild"]

---

# Evidência Ghidra: regenerateMarkImp PDFPlusCutMark (0x18013ee90)

## Cabeçalho
```yaml
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x18013ee90
nome: regenerateMarkImp_PDFPlusCutMark
confianca: alta
xrefs: []
strings: ["PDFPlusCutMark", "regenerateMarkImp", "rebuild"]
```

## Observações
- **Função**: `regenerateMarkImp(void *this)`
- **Descrição**: Implementação de regeneração de marca PDFPlusCutMark.
- **Localização**: `0x18013ee90`
- **Equivalente v25.03.116**: `0x18013EE90` (mesmo endereço, mesma função)

## Evidência Estática
- Esta função é uma das implementações específicas de `regenerateMarkImp` para a classe `PDFPlusCutMark`
- Referenciada como equivalente direto na documentação de F-001

## Strings Relevantes
- `"PDFPlusCutMark"` - Tipo de marca
- `"regenerateMarkImp"` - Método de regeneração
- `"rebuild"` - Sinônimo de regeneração

## Comparação de Versões
| Versão | Endereço | Função |
|--------|----------|--------|
| v25.03.116 | 0x18013EE90 | PDFPlusCutMark::regenerateMarkImp |
| v24.03.10017 | 0x18013ee90 | PDFPlusCutMark::regenerateMarkImp |

O endereço é idêntico nas duas versões, indicando que esta função tem implementação estável.

## Referências
- Hash do binário: `e47328bd25b01b6eb36e54d8e5aa5d799f088afc772d4fe06ed0f14b3c0fa102`
- Tamanho: 4,841,904 bytes
- Exportação bruta: `rag/ghidra/exports/DocumentMarks.dll/`
- Conflito com spec: F-001 menciona endereços v25.03.116 diferentes para algumas funções