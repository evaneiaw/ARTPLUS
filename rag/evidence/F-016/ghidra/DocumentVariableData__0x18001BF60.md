---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BF60
nome: SetVariableCompositeComponent
funcao: SetVariableCompositeComponent
confianca: media
xrefs: [18006b310, 1800219e0]
strings: []
---

# SetVariableCompositeComponent @ 0x18001BF60

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BF60`
- nome Ghidra: `SetVariableCompositeComponent`
- assinatura: `void SetVariableCompositeComponent(Barcode * this, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 32 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18006b310` `FUN_18006b310`
- `1800219e0` `SetVariableCompositeComponent`


## Xrefs de saida (chamadas)

- `1800116a0` `FUN_1800116a0`


## Strings associadas

- palavras-chave: `name:SetVariableCompositeComponent`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: void __cdecl DocumentVariableData::Barcode::SetVariableCompositeComponent(class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64) __ptr64 */

void __thiscall
DocumentVariableData::Barcode::SetVariableCompositeComponent
          (Barcode *this,basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar1;
  
                    /* 0x1bf60  356
                       ?SetVariableCompositeComponent@Barcode@DocumentVariableData@@QEAAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  if (this + 0x818 == (Barcode *)param_1) {
    return;
  }
  pbVar1 = param_1 + 0x10;
  if (0xf < *(ulonglong *)(param_1 + 0x18)) {
    param_1 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)param_1;
  }
  FUN_1800116a0((longlong *)(this + 0x818),param_1,*(size_t *)pbVar1);
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `SetVariableCompositeComponent`
- evidencias textuais: `name:SetVariableCompositeComponent`
- leitura sugerida: nucleo Variable

