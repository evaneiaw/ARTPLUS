---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BF00
nome: SetFillColor
funcao: SetFillColor
confianca: alta
xrefs: [180063360, 180021570]
strings: []
---

# SetFillColor @ 0x18001BF00

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BF00`
- nome Ghidra: `SetFillColor`
- assinatura: `void SetFillColor(Barcode * this, variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_> * param_1)`
- simbolo original: sim (export MSVC demangled)
- tamanho: 45 bytes
- thunk: false

## Xrefs de entrada

- `180063360` `FUN_180063360`
- `180021570` `SetFillColor`


## Xrefs de saida (chamadas)

- `180019020` `FUN_180019020`


## Strings referenciadas

(nenhuma string literal referenciada diretamente)

## Pseudocodigo (Ghidra decompiler)

```c

/* public: void __cdecl DocumentVariableData::Barcode::SetFillColor(class std::variant<struct
   std::monostate,struct DocumentVariableData::VariableSeparationName,class
   ArtColor::ColorList<struct DocumentVariableData::VariableColorPolicy> > const & __ptr64) __ptr64
    */

void __thiscall
DocumentVariableData::Barcode::SetFillColor
          (Barcode *this,
          variant<std::monostate,DocumentVariableData::VariableSeparationName,ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_>
          *param_1)

{
  Barcode *local_res8 [4];
  
                    /* 0x1bf00  330
                       ?SetFillColor@Barcode@DocumentVariableData@@QEAAXAEBV?$variant@Umonostate@std@@UVariableSeparationName@DocumentVariableData@@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@@Z
                        */
  local_res8[0] = this + 0x840;
  FUN_180019020((longlong)(char)param_1[0xc0] + 1,(longlong *)local_res8,(longlong *)param_1);
  return;
}


```

## Interpretacao (inferencia)

Nome vem da export table MSVC (demangled). Comportamento descrito e leitura do pseudocodigo.

## Justificativa de confianca

export Barcode::SetFillColor; contraparte de GetFillColor.
