---
modulo: DocumentVariableData.dll
versao: 24.03.10017
endereco: 0x1800218B0
nome: SetVariableCode
funcao: SetVariableCode
confianca: media
xrefs: []
strings: []
---

# SetVariableCode @ 0x1800218B0

## Identidade

- modulo: `DocumentVariableData.dll` (v24.03.10017)
- endereco: `0x1800218B0`
- nome Ghidra: `SetVariableCode`
- assinatura: `void SetVariableCode(Content * param_1, function<bool___cdecl(DocumentVariableData::Barcode_const&___ptr64)> * param_2, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_3)`
- simbolo original: sim (nome resolvido)
- tamanho: 293 bytes
- thunk: false
- chamadas ao decompilador: DecompInterface/decompile

## Xrefs de entrada

(nenhum chamador interno; provavel export/vtable)

## Xrefs de saida (chamadas)

- `18000bbc0` `FUN_18000bbc0`
- `18001f560` `FUN_18001f560`
- `180017120` `FUN_180017120`
- `1800bed00` `__security_check_cookie`


## Strings associadas

- palavras-chave: `name:SetVariableCode`


## Pseudocodigo (Ghidra decompiler, sem simplificacao aplicada a mao)

```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* void __cdecl DocumentVariableData::SetVariableCode(class ArtDoc::Content & __ptr64,class
   std::function<bool __cdecl(class DocumentVariableData::Barcode const & __ptr64)> const &
   __ptr64,class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> >
   const & __ptr64) */

void __cdecl
DocumentVariableData::SetVariableCode
          (Content *param_1,
          function<bool___cdecl(DocumentVariableData::Barcode_const&___ptr64)> *param_2,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_3)

{
  longlong *plVar1;
  undefined1 auStackY_f8 [32];
  uint uStack_bc;
  undefined8 local_b8 [4];
  undefined **local_98;
  code *local_90;
  longlong lStack_88;
  undefined ***local_60;
  undefined **local_58;
  code *local_50;
  longlong lStack_48;
  undefined ***local_20;
  ulonglong local_18;
  
                    /* 0x218b0  355
                       ?SetVariableCode@DocumentVariableData@@YAXAEAVContent@ArtDoc@@AEBV?$function@$$A6A_NAEBVBarcode@DocumentVariableData@@@Z@std@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@5@@Z
                        */
  local_18 = DAT_180120940 ^ (ulonglong)auStackY_f8;
  local_58 = std::
             _Func_impl_no_alloc<class_std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_(__cdecl_DocumentVariableData::Barcode::*)(void)const___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>,DocumentVariableData::Barcode_const&___ptr64>
             ::vftable;
  lStack_48 = (ulonglong)uStack_bc << 0x20;
  local_50 = Barcode::GetVariableCode;
  local_20 = &local_58;
  local_98 = std::
             _Func_impl_no_alloc<void_(__cdecl_DocumentVariableData::Barcode::*)(std::basic_string<char,std::char_traits<char>,std::allocator<char>_>_const&___ptr64)___ptr64,void,DocumentVariableData::Barcode&___ptr64,std::basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>_const&___ptr64>
             ::vftable;
  lStack_88 = (ulonglong)uStack_bc << 0x20;
  local_90 = Barcode::SetVariableCode;
  local_60 = &local_98;
  plVar1 = FUN_18000bbc0(local_b8,(undefined8 *)param_3);
  FUN_18001f560((longlong *)param_1,param_2,plVar1,(longlong)&local_98,(longlong)&local_58);
  if (local_60 != (undefined ***)0x0) {
    (*(code *)(*local_60)[4])
              (local_60,CONCAT71((int7)((ulonglong)&local_98 >> 8),local_60 != &local_98));
    local_60 = (undefined ***)0x0;
  }
  if (local_20 != (undefined ***)0x0) {
    (*(code *)(*local_20)[4])
              (local_20,CONCAT71((int7)((ulonglong)&local_58 >> 8),local_20 != &local_58));
  }
  return;
}


```

## Interpretacao (inferencia)

Classificacao automatica por nome/strings; revisar antes de virar spec.

- nome: `SetVariableCode`
- evidencias textuais: `name:SetVariableCode`
- leitura sugerida: nucleo Variable

