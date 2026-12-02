---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BBA0
nome: GetFillColor
funcao: GetFillColor
confianca: alta
xrefs: [180032b00, 18006c7a0, 180021570]
strings: []
---

# GetFillColor @ 0x18001BBA0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BBA0`
- nome Ghidra: `GetFillColor`
- assinatura: `variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_> * GetFillColor(Barcode * this)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 8 bytes
- thunk: false

## Xrefs de entrada

- `180032b00` `FUN_180032b00`
- `18006c7a0` `FUN_18006c7a0`
- `180021570` `SetFillColor`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* public: class std::variant<struct std::monostate,struct
   DocumentVariableData::VariableSeparationName,class ArtColor::ColorList<struct
   DocumentVariableData::VariableColorPolicy> > const & __ptr64 __cdecl
   DocumentVariableData::Barcode::GetFillColor(void)const __ptr64 */

variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
* __thiscall DocumentVariableData::Barcode::GetFillColor(Barcode *this)

{
                    /* 0x1bba0  242
                       ?GetFillColor@Barcode@DocumentVariableData@@QEBAAEBV?$variant@Umonostate@std@@UVariableSeparationName@DocumentVariableData@@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@XZ
                        */
  return (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
          *)(this + 0x840);
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.

## Justificativa de confianca

export Barcode::GetFillColor; tipo variant<monostate,VariableSeparationName,ColorList<VariableColorPolicy>>.
