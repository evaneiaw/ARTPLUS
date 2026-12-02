---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BDF0
nome: GetVariableCompositeComponent
funcao: GetVariableCompositeComponent
confianca: media
xrefs: [18006c7a0, 1800219e0]
strings: []
---

# GetVariableCompositeComponent @ 0x18001BDF0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BDF0`
- nome Ghidra: `GetVariableCompositeComponent`
- assinatura: `basic_string<char,std::char_traits<char>,std::allocator<char>_> GetVariableCompositeComponent(Barcode * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 33 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18006c7a0` `FUN_18006c7a0`
- `1800219e0` `SetVariableCompositeComponent`


## Xrefs de saida (chamadas)

- `18000bbc0` `FUN_18000bbc0`


## Strings associadas

- palavras-chave: `name:GetVariableCompositeComponent`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   __cdecl DocumentVariableData::Barcode::GetVariableCompositeComponent(void)const __ptr64 */

void __thiscall DocumentVariableData::Barcode::GetVariableCompositeComponent(Barcode *this)

{
  undefined8 *in_RDX;
  
                    /* 0x1bdf0  282
                       ?GetVariableCompositeComponent@Barcode@DocumentVariableData@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  FUN_18000bbc0(in_RDX,(undefined8 *)(this + 0x818));
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `GetVariableCompositeComponent`
- evidencias textuais: `name:GetVariableCompositeComponent`
- leitura sugerida: nucleo Variable

