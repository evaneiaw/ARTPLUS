---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BFA0
nome: SetVariableSupplementalDigits
funcao: SetVariableSupplementalDigits
confianca: media
xrefs: [180063360, 180021c40]
strings: []
---

# SetVariableSupplementalDigits @ 0x18001BFA0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BFA0`
- nome Ghidra: `SetVariableSupplementalDigits`
- assinatura: `void SetVariableSupplementalDigits(Barcode * this, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_1)`
- simbolo original: sim (nome resolvido)
- tamanho: 32 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `180063360` `FUN_180063360`
- `180021c40` `SetVariableSupplementalDigits`


## Xrefs de saida (chamadas)

- `1800116a0` `FUN_1800116a0`


## Strings associadas

- palavras-chave: `name:SetVariableSupplementalDigits`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: void __cdecl DocumentVariableData::Barcode::SetVariableSupplementalDigits(class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64) __ptr64 */

void __thiscall
DocumentVariableData::Barcode::SetVariableSupplementalDigits
          (Barcode *this,basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_1)

{
  basic_string<char,std::char_traits<char>,std::allocator<char>_> *pbVar1;
  
                    /* 0x1bfa0  362
                       ?SetVariableSupplementalDigits@Barcode@DocumentVariableData@@QEAAXAEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  if (this + 0x7f8 == (Barcode *)param_1) {
    return;
  }
  pbVar1 = param_1 + 0x10;
  if (0xf < *(ulonglong *)(param_1 + 0x18)) {
    param_1 = *(basic_string<char,std::char_traits<char>,std::allocator<char>_> **)param_1;
  }
  FUN_1800116a0((longlong *)(this + 0x7f8),param_1,*(size_t *)pbVar1);
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `SetVariableSupplementalDigits`
- evidencias textuais: `name:SetVariableSupplementalDigits`
- leitura sugerida: nucleo Variable

