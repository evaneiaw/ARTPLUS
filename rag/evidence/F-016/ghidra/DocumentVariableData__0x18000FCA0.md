---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000FCA0
nome: GetVariableColor
funcao: GetVariableColor
confianca: media
xrefs: []
strings: []
---

# GetVariableColor @ 0x18000FCA0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000FCA0`
- nome Ghidra: `GetVariableColor`
- assinatura: `optional<ArtColor::ColorList<DocumentVariableData::VariableColorPolicy>_> GetVariableColor(AreaText * this, PaintAttribute param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 29 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

- `1800175c0` `FUN_1800175c0`


## Strings associadas

- palavras-chave: `name:GetVariableColor`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: class std::optional<class ArtColor::ColorList<struct
   DocumentVariableData::VariableColorPolicy> > const __cdecl
   DocumentVariableData::AreaText::GetVariableColor(enum DocumentVariableData::PaintAttribute)const
   __ptr64 */

undefined8 * __thiscall
DocumentVariableData::AreaText::GetVariableColor(AreaText *this,PaintAttribute param_1)

{
  undefined4 in_register_00000014;
  int in_R8D;
  
                    /* 0xfca0  281
                       ?GetVariableColor@AreaText@DocumentVariableData@@QEBA?BV?$optional@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@W4PaintAttribute@2@@Z
                        */
  FUN_1800175c0((undefined8 *)CONCAT44(in_register_00000014,param_1),(Object *)this,in_R8D);
  return (undefined8 *)CONCAT44(in_register_00000014,param_1);
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `GetVariableColor`
- evidencias textuais: `name:GetVariableColor`
- leitura sugerida: nucleo Variable

