---
modulo: DocumentMarks.dll
versao: 25.0
funcao: 0x1800ADB10
nome: DocumentMarks::SetCutMarkOffset(DocumentMarks::PDFPlusCutMark&, variant<...> const&)
confianca: alta
xrefs: [0x18013D0A5, 0x1800ADB66, 0x1800ADB6D]
strings: []
---

# GHIDRA-DocumentMarks-0x1800ADB10 — setter de offset com undo (caminho de UI)

## Observado

`void SetCutMarkOffset(PDFPlusCutMark & mark, variant<CoordinateBase<MilliPointCoordinateSystem,1>, std::string> const& value)` (export não-membro, namespace `DocumentMarks`).

O corpo monta dois `std::function`:
- getter → `PDFPlusCutMark::GetOffset` (endereço carregado `0x18001C690`);
- setter → `PDFPlusCutMark::SetOffset` (`0x18013D160`).

Depois chama `FUN_1800AB640` (fábrica da ação) e executa
`ArtDoc::Action::GetActionList(...)->DoAction(...)` — imports `DOCUMENT.DLL::ArtDoc::Action::GetActionList`
e `ArtDoc::ActionList::DoAction` (endereços de import citados em `0x1800ADC04` e `0x1800ADC1D`).

Há uma variante irmã `0x1800AD910` que recebe `Content&` + predicado `function<bool(const PDFPlusCutMark&)>`
e aplica o setter a todas as marcas que casam com o predicado (mesmo padrão de ação).

Chamador interno: `PDFPlusCutMark::RemoveInvalidCustomFormulasImp` `0x18013CEF0` em
`0x18013D0A5` — quando uma fórmula de offset é inválida, o próprio código a remove usando
este setter.

## Interpretação

É a porta de entrada usada por comandos de UI/inspector: toda alteração de offset vira uma
ação undoable (`ActionList::DoAction`). O valor aceito é quantidade **ou** fórmula — o
variant é idêntico ao de `0x18013D160`.

## Confiança

Alta. Imports e chamadas aparecem no descompilado. O nome "inspector" é inferência
arquitetural (o padrão getter/setter + ActionList é o usado pelas ações do produto), não
string do binário.
