---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18000f470
funcao: DataMatrix::BarECC200::EncodeASCII
nome: Ghidra `BarECC200` (namespace demangled)
confianca: alta
xrefs: [0x18000f6f0, 0x18005fa70, 0x18005f940, 0x18000dc80]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# DataMatrix::BarECC200::EncodeASCII

**Endereço:** `0x18000f470`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `int __thiscall EncodeASCII(vector<unsigned_char,std::allocator<unsigned_char>_> * param_1)`  
**Confiança:** alta

## Interpretação

Encodation ASCII do ECC200: converte o código de UTF-8 para C-string de plataforma, percorre os caracteres em pares (atoi) e emite os codewords de 2 dígitos. Chamada por EncodeBitstream.

## Xrefs

- chamadores: `18000f6f0 EncodeBitstream`
- chamados: `EXTERNAL:000000c7 CreatePlatformCStringFromUTF8String; 18005fa70 __security_check_cookie; EXTERNAL:00000140 atoi; 18005f940 free; 18000dc80 FUN_18000dc80; EXTERNAL:0000013a _invalid_parameter_noinfo_noreturn`

## Símbolo demangled (comentário do decompilador)

```
?EncodeASCII@BarECC200@DataMatrix@@AEBAHAEAV?$vector@EV?$allocator@E@std@@@std@@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* private: int __cdecl DataMatrix::BarECC200::EncodeASCII(class std::vector<unsigned char,class
   std::allocator<unsigned char> > & __ptr64)const __ptr64 */

int __thiscall
DataMatrix::BarECC200::EncodeASCII
          (BarECC200 *this,vector<unsigned_char,std::allocator<unsigned_char>_> *param_1)

{
  char *pcVar1;
  undefined1 *puVar2;
  bool bVar3;
  int iVar4;
  undefined8 ****ppppuVar5;
  longlong lVar6;
  int iVar7;
  undefined1 auStack_88 [32];
  char local_68 [4];
  char local_64;
  undefined1 local_63;
  undefined1 local_62;
  undefined8 ****local_60 [2];
  int local_50;
  ulonglong local_48;
  ulonglong local_40;
  
                    /* 0xf470  542
                       ?EncodeASCII@BarECC200@DataMatrix@@AEBAHAEAV?$vector@EV?$allocator@E@std@@@std@@@Z
                        */
  local_40 = DAT_18009a740 ^ (ulonglong)auStack_88;
  ArtSys::Core::CreatePlatformCStringFromUTF8String
            ((basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> *)
             local_60);
  iVar7 = 0;
  if (0 < local_50 + -1) {
    lVar6 = 0;
    do {
      bVar3 = local_48 < 0x10;
      ppppuVar5 = local_60;
      if (0xf < local_48) {
        ppppuVar5 = local_60[0];
      }
      if ((byte)(*(char *)(lVar6 + (longlong)ppppuVar5) - 0x30U) < 10) {
        ppppuVar5 = local_60;
        if (!bVar3) {
          ppppuVar5 = local_60[0];
        }
        if (9 < (byte)(*(char *)(lVar6 + 1 + (longlong)ppppuVar5) - 0x30U)) goto LAB_18000f55c;
        if (bVar3) {
          local_64 = *(char *)((longlong)local_60 + lVar6);
          ppppuVar5 = local_60;
        }
        else {
          local_64 = *(char *)(lVar6 + (longlong)local_60[0]);
          ppppuVar5 = local_60[0];
        }
        local_63 = *(undefined1 *)(lVar6 + 1 + (longlong)ppppuVar5);
        local_62 = 0;
        iVar4 = atoi(&local_64);
        local_68[0] = (char)iVar4 + -0x7e;
        pcVar1 = *(char **)(param_1 + 8);
        if (pcVar1 == *(char **)(param_1 + 0x10)) {
          FUN_18000dc80((longlong *)param_1,pcVar1,local_68);
          iVar7 = iVar7 + 1;
          lVar6 = lVar6 + 1;
        }
        else {
          *pcVar1 = local_68[0];
          *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 1;
          iVar7 = iVar7 + 1;
          lVar6 = lVar6 + 1;
        }
      }
      else {
LAB_18000f55c:
        ppppuVar5 = local_60;
        if (!bVar3) {
          ppppuVar5 = local_60[0];
        }
        if (*(char *)(lVar6 + (longlong)ppppuVar5) < '\0') {
          puVar2 = *(undefined1 **)(param_1 + 8);
          if (puVar2 == *(undefined1 **)(param_1 + 0x10)) {
            FUN_18000dc80((longlong *)param_1,puVar2,&DAT_180065a00);
          }
          else {
            *puVar2 = 0xeb;
            *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 1;
          }
          ppppuVar5 = local_60;
          if (0xf < local_48) {
            ppppuVar5 = local_60[0];
          }
          local_68[0] = *(char *)(lVar6 + (longlong)ppppuVar5) + -0x7f;
        }
        else {
          ppppuVar5 = local_60;
          if (!bVar3) {
            ppppuVar5 = local_60[0];
          }
          local_68[0] = *(char *)(lVar6 + (longlong)ppppuVar5) + '\x01';
        }
        pcVar1 = *(char **)(param_1 + 8);
        if (pcVar1 == *(char **)(param_1 + 0x10)) {
          FUN_18000dc80((longlong *)param_1,pcVar1,local_68);
        }
        else {
          *pcVar1 = local_68[0];
          *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 1;
        }
      }
      iVar7 = iVar7 + 1;
      lVar6 = lVar6 + 1;
    } while (lVar6 < local_50 + -1);
  }
  if (iVar7 < local_50) {
    ppppuVar5 = local_60;
    if (0xf < local_48) {
      ppppuVar5 = local_60[0];
    }
    lVar6 = (longlong)iVar7;
    if (*(char *)(lVar6 + (longlong)ppppuVar5) < '\0') {
      puVar2 = *(undefined1 **)(param_1 + 8);
      if (puVar2 == *(undefined1 **)(param_1 + 0x10)) {
        FUN_18000dc80((longlong *)param_1,puVar2,&DAT_180065a00);
      }
      else {
        *puVar2 = 0xeb;
        *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 1;
      }
      ppppuVar5 = local_60;
      if (0xf < local_48) {
        ppppuVar5 = local_60[0];
      }
      local_68[0] = *(char *)(lVar6 + (longlong)ppppuVar5) + -0x7f;
    }
    else {
      ppppuVar5 = local_60;
      if (0xf < local_48) {
        ppppuVar5 = local_60[0];
      }
      local_68[0] = *(char *)(lVar6 + (longlong)ppppuVar5) + '\x01';
    }
    pcVar1 = *(char **)(param_1 + 8);
    if (pcVar1 == *(char **)(param_1 + 0x10)) {
      FUN_18000dc80((longlong *)param_1,pcVar1,local_68);
    }
    else {
      *pcVar1 = local_68[0];
      *(longlong *)(param_1 + 8) = *(longlong *)(param_1 + 8) + 1;
    }
  }
  if (0xf < local_48) {
    ppppuVar5 = local_60[0];
    if ((0xfff < local_48 + 1) &&
       (ppppuVar5 = (undefined8 ****)local_60[0][-1],
       0x1f < (ulonglong)((longlong)local_60[0] + (-8 - (longlong)ppppuVar5)))) {
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(ppppuVar5);
  }
  return 1;
}


```
