---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x180042480
nome: GetColor
funcao: GetColor
confianca: media
xrefs: [180032bf0, 18006d110, 180048bb0, 180048d80]
strings: []
---

# GetColor @ 0x180042480

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x180042480`
- nome Ghidra: `GetColor`
- assinatura: `variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_> * GetColor(ExternalFile * this)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 8 bytes
- thunk: false

## Xrefs de entrada

- `180032bf0` `FUN_180032bf0`
- `18006d110` `FUN_18006d110`
- `180048bb0` `SetColor`
- `180048d80` `SetColor`


## Xrefs de saida (chamadas)

(nenhuma chamada direta)

## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* public: class std::variant<struct std::monostate,struct
   DocumentVariableData::VariableSeparationName,class ArtColor::ColorList<struct
   DocumentVariableData::VariableColorPolicy> > const & __ptr64 __cdecl
   DocumentVariableData::ExternalFile::GetColor(void)const __ptr64 */

variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
* __thiscall DocumentVariableData::ExternalFile::GetColor(ExternalFile *this)

{
                    /* 0x42480  220
                       ?GetColor@ExternalFile@DocumentVariableData@@QEBAAEBV?$variant@Umonostate@std@@UVariableSeparationName@DocumentVariableData@@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@XZ
                        */
  return (variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
          *)(this + 0x8a0);
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.
