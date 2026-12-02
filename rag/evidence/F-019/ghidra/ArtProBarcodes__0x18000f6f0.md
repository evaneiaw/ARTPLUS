---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18000f6f0
funcao: DataMatrix::BarECC200::EncodeBitstream
nome: Ghidra `BarECC200` (namespace demangled)
confianca: alta
xrefs: [0x180010930, 0x180002e20, 0x180060ac6, 0x18005fa70, 0x1800574c0, 0x18000e8d0, 0x18000f470, 0x18000a740, 0x1800550d0, 0x180005c80, 0x180055450, 0x180002960, 0x18005f904, 0x18005f940, 0x18000dc80]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# DataMatrix::BarECC200::EncodeBitstream

**Endereço:** `0x18000f6f0`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `vector<unsigned_char,std::allocator<unsigned_char>_> * __thiscall EncodeBitstream(void)`  
**Confiança:** alta

## Interpretação

Seleciona a encodation do ECC200 e produz o vector<unsigned char> final; chama EncodeASCII e os helpers de C40/Text/X12/EDIFACT/Base256 e __RTDynamicCast para o tipo de dados. É o encoder de alto nível do DataMatrix.

## Xrefs

- chamadores: `180010930 GenerateCodeString`
- chamados: `180002e20 FUN_180002e20; 180060ac6 __RTDynamicCast; EXTERNAL:000000c7 CreatePlatformCStringFromUTF8String; 18005fa70 __security_check_cookie; 1800574c0 FUN_1800574c0; 18000e8d0 FUN_18000e8d0; 18000f470 EncodeASCII; 18000a740 FUN_18000a740; EXTERNAL:000000cd debug; 1800550d0 FUN_1800550d0; 180005c80 FUN_180005c80; 180055450 FUN_180055450; 180002960 FUN_180002960; 18005f904 FUN_18005f904; 18005f940 free; 18000dc80 FUN_18000dc80; EXTERNAL:0000013a _invalid_parameter_noinfo_noreturn; EXTERNAL:00000080 platformCStringToUtf8`

## Símbolo demangled (comentário do decompilador)

```
?EncodeBitstream@BarECC200@DataMatrix@@AEBAPEAV?$vector@EV?$allocator@E@std@@@std@@XZ
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* private: class std::vector<unsigned char,class std::allocator<unsigned char> > * __ptr64 __cdecl
   DataMatrix::BarECC200::EncodeBitstream(void)const __ptr64 */

vector<unsigned_char,std::allocator<unsigned_char>_> * __thiscall
DataMatrix::BarECC200::EncodeBitstream(BarECC200 *this)

{
  BarECC200 *pBVar1;
  undefined1 *puVar2;
  char *pcVar3;
  void *pvVar4;
  vector<unsigned_char,std::allocator<unsigned_char>_> *pvVar5;
  longlong lVar6;
  undefined8 *puVar7;
  longlong *plVar8;
  uint uVar9;
  void *pvVar10;
  ulonglong uVar11;
  undefined8 ****ppppuVar12;
  char cVar13;
  ushort uVar14;
  uint *puVar15;
  char cVar16;
  uint uVar17;
  vector<unsigned_char,std::allocator<unsigned_char>_> *pvVar18;
  uint uVar19;
  size_t sVar20;
  int iVar21;
  undefined1 auStack_228 [32];
  undefined4 local_208;
  char local_1f8 [16];
  undefined8 local_1e8 [2];
  void *local_1d8;
  undefined1 *local_1c8;
  basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_> local_98;
  undefined7 uStack_97;
  undefined8 local_88;
  ulonglong uStack_80;
  BarECC200 *local_78;
  undefined8 ****local_70 [2];
  size_t local_60;
  ulonglong local_58;
  void *local_50;
  undefined8 uStack_48;
  undefined8 local_40;
  ulonglong uStack_38;
  ulonglong local_30;
  
                    /* 0xf6f0  544
                       ?EncodeBitstream@BarECC200@DataMatrix@@AEBAPEAV?$vector@EV?$allocator@E@std@@@std@@XZ
                        */
  local_30 = DAT_18009a740 ^ (ulonglong)auStack_228;
  pvVar5 = (vector<unsigned_char,std::allocator<unsigned_char>_> *)FUN_18005f904(0x18);
  if (pvVar5 == (vector<unsigned_char,std::allocator<unsigned_char>_> *)0x0) {
    pvVar5 = (vector<unsigned_char,std::allocator<unsigned_char>_> *)0x0;
  }
  else {
    *(undefined8 *)pvVar5 = 0;
    *(undefined8 *)(pvVar5 + 8) = 0;
    *(undefined8 *)(pvVar5 + 0x10) = 0;
  }
  cVar16 = -0x7f;
  local_1f8[0] = -0x7f;
  pBVar1 = this + 8;
  local_78 = pBVar1;
  FUN_180002e20(local_70,(undefined8 *)pBVar1);
  local_208 = 0;
  lVar6 = __RTDynamicCast(this,0,&RTTI_Type_Descriptor,&GS1DataMatrixCode::RTTI_Type_Descriptor);
  if (lVar6 != 0) {
    FUN_1800550d0(local_1e8,0);
    FUN_1800574c0((longlong)local_1e8,0x1d);
    puVar7 = (undefined8 *)ArtSys::Core::CreatePlatformCStringFromUTF8String(&local_98);
    if (0xf < (ulonglong)puVar7[3]) {
      puVar7 = (undefined8 *)*puVar7;
    }
    FUN_180055450((longlong)local_1e8,(longlong)puVar7);
    if (0xf < uStack_80) {
      pvVar4 = (void *)CONCAT71(uStack_97,local_98);
      pvVar10 = pvVar4;
      if ((0xfff < uStack_80 + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar4 + -8),
         0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar10)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar10);
    }
    *local_1c8 = 0;
    local_50 = (void *)0x0;
    uStack_48 = 0;
    local_40 = 0;
    uStack_38 = 0;
    sVar20 = 0xffffffffffffffff;
    do {
      sVar20 = sVar20 + 1;
    } while (*(char *)((longlong)local_1d8 + sVar20) != '\0');
    FUN_180002960(&local_50,local_1d8,sVar20);
    plVar8 = (longlong *)ArtSys::platformCStringToUtf8(&local_98);
    FUN_180005c80((longlong *)pBVar1,plVar8);
    if (0xf < uStack_80) {
      pvVar4 = (void *)CONCAT71(uStack_97,local_98);
      pvVar10 = pvVar4;
      if ((0xfff < uStack_80 + 1) &&
         (pvVar10 = *(void **)((longlong)pvVar4 + -8),
         0x1f < (ulonglong)((longlong)pvVar4 + (-8 - (longlong)pvVar10)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar10);
    }
    local_88 = _DAT_1800659f0;
    uStack_80 = _UNK_1800659f8;
    local_98 = (basic_string<char,struct_std::char_traits<char>,class_std::allocator<char>_>)0x0;
    if (0xf < uStack_38) {
      pvVar10 = local_50;
      if ((0xfff < uStack_38 + 1) &&
         (pvVar10 = *(void **)((longlong)local_50 + -8),
         0x1f < (ulonglong)((longlong)local_50 + (-8 - (longlong)pvVar10)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(pvVar10);
    }
    local_1f8[1] = 0xe8;
    puVar2 = *(undefined1 **)(pvVar5 + 8);
    if (puVar2 == *(undefined1 **)(pvVar5 + 0x10)) {
      FUN_18000dc80((longlong *)pvVar5,puVar2,local_1f8 + 1);
    }
    else {
      *puVar2 = 0xe8;
      *(longlong *)(pvVar5 + 8) = *(longlong *)(pvVar5 + 8) + 1;
    }
    FUN_18000e8d0(local_1e8);
  }
  pvVar18 = (vector<unsigned_char,std::allocator<unsigned_char>_> *)0x0;
  switch(*(undefined4 *)(this + 0x30)) {
  case 1:
    EncodeASCII(this,pvVar5);
  default:
    if (pvVar5 == (vector<unsigned_char,std::allocator<unsigned_char>_> *)0x0) {
      ArtSys::debug("encoding failed");
    }
    else {
      uVar9 = *(uint *)(this + 0x34);
      uVar11 = (ulonglong)(int)uVar9;
      if (this[0x28] == (BarECC200)0x0) {
        if ((int)uVar9 < 6) {
          puVar15 = (uint *)(&DAT_180065a70 + uVar11 * 4);
          do {
            uVar9 = (uint)uVar11;
            if ((ulonglong)(*(longlong *)(pvVar5 + 8) - *(longlong *)pvVar5) <= (ulonglong)*puVar15)
            break;
            uVar9 = uVar9 + 1;
            uVar11 = (ulonglong)uVar9;
            puVar15 = puVar15 + 1;
          } while ((longlong)puVar15 < 0x180065a88);
        }
        if (uVar9 == 6) {
          uVar9 = 5;
        }
        *(uint *)(this + 0x58) = uVar9;
        uVar11 = *(longlong *)(pvVar5 + 8) - *(longlong *)pvVar5;
        uVar19 = *(uint *)(&DAT_180065a70 + (longlong)(int)uVar9 * 4);
        if ((uint)uVar11 < uVar19) {
          iVar21 = ((uint)uVar11 + 2) * 0x95;
          do {
            pcVar3 = *(char **)(pvVar5 + 8);
            if (pcVar3 == *(char **)(pvVar5 + 0x10)) {
              FUN_18000dc80((longlong *)pvVar5,pcVar3,local_1f8);
              uVar19 = *(uint *)(&DAT_180065a70 + (longlong)(int)uVar9 * 4);
            }
            else {
              *pcVar3 = cVar16;
              *(longlong *)(pvVar5 + 8) = *(longlong *)(pvVar5 + 8) + 1;
            }
            uVar14 = (short)iVar21 + (short)(iVar21 / 0xfd) * -0xfd + 0x82;
            cVar13 = (char)uVar14;
            cVar16 = cVar13 + '\x02';
            if (uVar14 < 0xff) {
              cVar16 = cVar13;
            }
            uVar17 = (int)uVar11 + 1;
            uVar11 = (ulonglong)uVar17;
            iVar21 = iVar21 + 0x95;
            local_1f8[0] = cVar16;
          } while (uVar17 < uVar19);
        }
      }
      else {
        if ((int)uVar9 < 0x18) {
          puVar15 = (uint *)(&DAT_180065a10 + uVar11 * 4);
          do {
            uVar9 = (uint)uVar11;
            if ((ulonglong)(*(longlong *)(pvVar5 + 8) - *(longlong *)pvVar5) <= (ulonglong)*puVar15)
            break;
            uVar9 = uVar9 + 1;
            uVar11 = (ulonglong)uVar9;
            puVar15 = puVar15 + 1;
          } while ((longlong)puVar15 < 0x180065a70);
        }
        if (uVar9 == 0x18) {
          uVar9 = 0x17;
        }
        *(uint *)(this + 0x58) = uVar9;
        uVar11 = *(longlong *)(pvVar5 + 8) - *(longlong *)pvVar5;
        uVar19 = *(uint *)(&DAT_180065a10 + (longlong)(int)uVar9 * 4);
        if ((uint)uVar11 < uVar19) {
          iVar21 = ((uint)uVar11 + 2) * 0x95;
          do {
            pcVar3 = *(char **)(pvVar5 + 8);
            if (pcVar3 == *(char **)(pvVar5 + 0x10)) {
              FUN_18000dc80((longlong *)pvVar5,pcVar3,local_1f8);
              uVar19 = *(uint *)(&DAT_180065a10 + (longlong)(int)uVar9 * 4);
            }
            else {
              *pcVar3 = cVar16;
              *(longlong *)(pvVar5 + 8) = *(longlong *)(pvVar5 + 8) + 1;
            }
            uVar14 = (short)iVar21 + (short)(iVar21 / 0xfd) * -0xfd + 0x82;
            cVar13 = (char)uVar14;
            cVar16 = cVar13 + '\x02';
            if (uVar14 < 0xff) {
              cVar16 = cVar13;
            }
            uVar17 = (int)uVar11 + 1;
            uVar11 = (ulonglong)uVar17;
            iVar21 = iVar21 + 0x95;
            local_1f8[0] = cVar16;
          } while (uVar17 < uVar19);
        }
      }
      pvVar18 = pvVar5;
    }
  case 0:
    if (local_78 != (BarECC200 *)local_70) {
      ppppuVar12 = local_70;
      if (0xf < local_58) {
        ppppuVar12 = local_70[0];
      }
      FUN_18000a740((longlong *)local_78,ppppuVar12,local_60);
    }
    if (0xf < local_58) {
      ppppuVar12 = local_70[0];
      if ((0xfff < local_58 + 1) &&
         (ppppuVar12 = (undefined8 ****)local_70[0][-1],
         0x1f < (ulonglong)((longlong)local_70[0] + (-8 - (longlong)ppppuVar12)))) {
                    /* WARNING: Subroutine does not return */
        _invalid_parameter_noinfo_noreturn();
      }
      free(ppppuVar12);
    }
    return pvVar18;
  }
}


```
