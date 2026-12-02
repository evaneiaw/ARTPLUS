---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18001BDC0
nome: GetVariableCode
funcao: GetVariableCode
confianca: media
xrefs: [18006c7a0, 1800218b0]
strings: []
---

# GetVariableCode @ 0x18001BDC0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18001BDC0`
- nome Ghidra: `GetVariableCode`
- assinatura: `basic_string<char,std::char_traits<char>,std::allocator<char>_> GetVariableCode(Barcode * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 33 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18006c7a0` `FUN_18006c7a0`
- `1800218b0` `SetVariableCode`


## Xrefs de saida (chamadas)

- `18000bbc0` `FUN_18000bbc0`


## Strings associadas

- palavras-chave: `name:GetVariableCode`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   __cdecl DocumentVariableData::Barcode::GetVariableCode(void)const __ptr64 */

void __thiscall DocumentVariableData::Barcode::GetVariableCode(Barcode *this)

{
  undefined8 *in_RDX;
  
                    /* 0x1bdc0  280
                       ?GetVariableCode@Barcode@DocumentVariableData@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  FUN_18000bbc0(in_RDX,(undefined8 *)(this + 0x7b8));
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `GetVariableCode`
- evidencias textuais: `name:GetVariableCode`
- leitura sugerida: nucleo Variable

