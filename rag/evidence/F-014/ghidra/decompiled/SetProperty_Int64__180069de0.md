---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 180069de0
nome: SetProperty_Int64
assinatura: void SetProperty_Int64(TXMPMeta<GOXMPString> * this, char * param_1, char * param_2, __int64 param_3, ulong param_4)
parametros: 5
retorno: void
confianca: media

## Callers (xrefs de entrada)
- 1801b9388 -> unknown (DATA)
- 180231660 -> unknown (DATA)
- Entry Point -> unknown (EXTERNAL)

## Callees (xrefs de saida)
- 18005bf80 FUN_18005bf80
- EXTERNAL:00000268 WXMPMeta_SetProperty_Int64_1
- 18014b194 _CxxThrowException

## Strings referenciadas
- 180161170 : 0021a8d6
- 1801b3eb0 : 0x0

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: void __cdecl TXMPMeta<class GOXMPString>::SetProperty_Int64(char const * __ptr64,char
   const * __ptr64,__int64,unsigned long) __ptr64 */

void __thiscall
TXMPMeta<GOXMPString>::SetProperty_Int64
          (TXMPMeta<GOXMPString> *this,char *param_1,char *param_2,__int64 param_3,ulong param_4)

{
  undefined1 local_48 [24];
  longlong local_30;
  undefined8 uStack_28;
  undefined8 local_20;
  undefined8 local_18;
  undefined4 local_10;
  
                    /* 0x69de0  5317  ?SetProperty_Int64@?$TXMPMeta@VGOXMPString@@@@QEAAXPEBD0_JK@Z
                        */
  local_18 = 0;
  local_10 = 0;
  local_20 = 0;
  local_30 = 0;
  uStack_28 = 0;
  WXMPMeta_SetProperty_Int64_1(*(undefined8 *)(this + 8));
  if (local_30 != 0) {
    FUN_18005bf80(local_48,local_10);
                    /* WARNING: Subroutine does not return */
    _CxxThrowException(local_48,(ThrowInfo *)&DAT_1801b3eb0);
  }
  return;
}


```
