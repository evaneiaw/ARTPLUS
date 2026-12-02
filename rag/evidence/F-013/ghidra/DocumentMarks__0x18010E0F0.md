---
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x18010E0F0
nome: FUN_18010E0F0
confianca: media
xrefs: []
strings: ["legacy", "dispatch", "PDFPlus"]

---

# Evidência Ghidra: FUN_18010E0F0 (Dispatch Legacy)

## Cabeçalho
```yaml
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x18010E0F0
nome: FUN_18010E0F0
confianca: media
xrefs: []
strings: ["legacy", "dispatch", "PDFPlus"]
```

## Observações
- **Função**: Dispatch para lógica legacy
- **Descrição**: Função que atua como dispatch para funcionalidades legadas do sistema de marca
- **Localização**: `0x18010E0F0`
- **Função alternativa (v25.03.116)**: Dispatch legacy equivalente em endereço diferente

## Evidência Estática
- Esta função é usada como ponto de entrada para funcionalidades legadas
- Não há strings específicas encontradas para este endereço no escopo

## Strings Relevantes Encontradas
- O endereço está associado com `PDFPlusCutMark::regenerateMarkImp` (v25.03.116)
- Na v240, função `FUN_18010E0F0` é o dispatcher para chamadas legacy

## Referências
- Hash do binário: `e47328bd25b01b6eb36e54d8e5aa5d799f088afc772d4fe06ed0f14b3c0fa102`
- Tamanho: 4,841,904 bytes
- Exportação bruta: `rag/ghidra/exports/DocumentMarks.dll/`