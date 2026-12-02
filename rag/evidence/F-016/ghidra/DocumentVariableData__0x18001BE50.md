---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BE50
nome: GetVariableSupplementalDigits
funcao: GetVariableSupplementalDigits
confianca: media
xrefs: [18006c7a0, 180021c40]
strings: []
---

# GetVariableSupplementalDigits @ 0x18001BE50

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BE50`
- nome Ghidra: `GetVariableSupplementalDigits`
- assinatura: `basic_string<char,std::char_traits<char>,std::allocator<char>_> GetVariableSupplementalDigits(Barcode * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 33 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18006c7a0` `FUN_18006c7a0`
- `180021c40` `SetVariableSupplementalDigits`


## Xrefs de saida (chamadas)

- `18000bbc0` `FUN_18000bbc0`


## Strings associadas

- palavras-chave: `name:GetVariableSupplementalDigits`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   __cdecl DocumentVariableData::Barcode::GetVariableSupplementalDigits(void)const __ptr64 */

void __thiscall DocumentVariableData::Barcode::GetVariableSupplementalDigits(Barcode *this)

{
  undefined8 *in_RDX;
  
                    /* 0x1be50  287
                       ?GetVariableSupplementalDigits@Barcode@DocumentVariableData@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  FUN_18000bbc0(in_RDX,(undefined8 *)(this + 0x7f8));
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `GetVariableSupplementalDigits`
- evidencias textuais: `name:GetVariableSupplementalDigits`
- leitura sugerida: nucleo Variable

