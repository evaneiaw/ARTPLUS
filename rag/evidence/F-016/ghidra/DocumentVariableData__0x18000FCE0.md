---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x18000FCE0
nome: GetVariableText
funcao: GetVariableText
confianca: alta
xrefs: [18000ed00, 180011e60]
strings: []
---

# GetVariableText @ 0x18000FCE0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x18000FCE0`
- nome Ghidra: `GetVariableText`
- assinatura: `basic_string<char,std::char_traits<char>,std::allocator<char>_> GetVariableText(AreaText * this)`
- simbolo original: sim (nome resolvido)
- tamanho: 177 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

- `18000ed00` `CheckEmptyValue`
- `180011e60` `getFormulas`


## Xrefs de saida (chamadas)

- `180052cb0` `GetSourceContent`
- `180017510` `FUN_180017510`
- `1800106e0` `FUN_1800106e0`


## Strings associadas

- palavras-chave: `name:GetVariableText`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* public: class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   __cdecl DocumentVariableData::AreaText::GetVariableText(void)const __ptr64 */

void __thiscall DocumentVariableData::AreaText::GetVariableText(AreaText *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong lVar4;
  undefined8 *puVar5;
  TextGroup *pTVar6;
  longlong *in_RDX;
  longlong *local_18;
  
                    /* 0xfce0  288
                       ?GetVariableText@AreaText@DocumentVariableData@@QEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  puVar5 = (undefined8 *)Object::GetSourceContent((Object *)this);
  pTVar6 = FUN_180017510(puVar5);
  if (local_18 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_18 + 1;
    lVar4 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar4 == 1) {
      (**(code **)*local_18)(local_18);
      LOCK();
      piVar2 = (int *)((longlong)local_18 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_18 + 8))(local_18);
      }
    }
  }
  if (pTVar6 == (TextGroup *)0x0) {
    *in_RDX = 0;
    in_RDX[1] = 0;
    in_RDX[2] = 0;
    in_RDX[3] = 0xf;
    *(undefined1 *)in_RDX = 0;
  }
  else {
    FUN_1800106e0(in_RDX,(basic_string<char,std::char_traits<char>,std::allocator<char>_> *)pTVar6);
  }
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `GetVariableText`
- evidencias textuais: `name:GetVariableText`
- leitura sugerida: nucleo Variable

## Justificativa de confianca

export AreaText::GetVariableText; le TextGroup do source content e devolve o texto da variavel.
