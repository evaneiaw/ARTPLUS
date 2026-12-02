---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 180032450
nome: PushSelectionNone
assinatura: void PushSelectionNone(GOColorantSelection * this)
parametros: 1
retorno: void
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- 180031790 ForAllColorants
- 1800328c0 FUN_1800328c0
- 18014a260 __security_check_cookie

## Strings referenciadas
- 180221980 : 0x2b992ddfa232

## Pseudocodigo (Ghidra Decompiler)
```c

/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* public: void __cdecl GOColorantSelection::PushSelectionNone(void) __ptr64 */

void __thiscall GOColorantSelection::PushSelectionNone(GOColorantSelection *this)

{
  undefined1 auStack_78 [32];
  undefined **local_58 [7];
  undefined ***local_20;
  ulonglong local_18;
  
                    /* 0x323f0  4554  ?PushSelectionNone@GOColorantSelection@@QEAAXXZ */
  local_18 = DAT_180221980 ^ (ulonglong)auStack_78;
  local_58[0] = std::
                _Func_impl_no_alloc<`public:_void___cdecl_GOColorantSelection::PushSelectionNone(void)___ptr64'::`2'::<lambda_1>,void,GOSelectable&___ptr64>
                ::vftable;
  local_20 = local_58;
  ForAllColorants(this,(function<void___cdecl(GOSelectable&___ptr64)> *)local_58);
  if (local_20 != (undefined ***)0x0) {
    (*(code *)(*local_20)[4])
              (local_20,CONCAT71((int7)((ulonglong)local_58 >> 8),local_20 != local_58));
  }
  return;
}


```
