---
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x180249b90
nome: TextAreaMark::TextAreaMark
confianca: alta
xrefs: ["18010E0F0"]
strings: ["TextAreaMark"]
---

# Evidência Ghidra: TextAreaMark Constructor (0x180249b90)

## Cabeçalho
```yaml
modulo: DocumentMarks.dll
versao: 24.03.10017
funcao: 0x180249b90
nome: TextAreaMark::TextAreaMark
confianca: alta
xrefs: ["18010E0F0"]
strings: ["TextAreaMark"]
```

## Identificação e Prova
- Programa `DocumentMarks.dll` v240 (`executableSHA256=E47328BD...`).
- Construtor da classe `DocumentMarks::TextAreaMark`.
- Símbolo demangled: `TextAreaMark(TextAreaMark *this)`
- Encontrado no dispatch legacy `FUN_18010E0F0` (0x18010E0F0) que instancia `TextAreaMark`.

## Assinatura Observada
```
TextAreaMark * __thiscall TextAreaMark(TextAreaMark *this)
```

## XRefs de Entrada
- `18010E0F0` — `FUN_18010E0F0` (dispatch legacy): compara nome do objeto por `memcmp` de 22 bytes e instancia `TextAreaMark` quando o nome corresponde.

## XRefs de Saída
- A função construtor deve chamar construtores de classes base (`DynamicMark`, `DynamicObject`, etc.) e instalar vftables.

## Confiança
`alta` — função nomeada pelo Ghidra com demangling, referenciada no dispatch legacy documentado em F-013 R11.

## Rastreabilidade
- F-013 spec R11: dispatch legacy FUN_18010E0F0 instancia TextAreaMark.
- Evidência GHIDRA-DocumentMarks-0x18010E0F0 mostra o caminho para TextAreaMark.