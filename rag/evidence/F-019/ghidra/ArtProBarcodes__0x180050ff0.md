---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180050ff0
funcao: barcoupTyp::getEan13
nome: Ghidra `barcoupTyp` (namespace demangled)
confianca: alta
xrefs: [0x1800216b0, 0x180051230, 0x18005fa70, 0x180046760]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# barcoupTyp::getEan13

**Endereço:** `0x180050ff0`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `barean13Typ __thiscall getEan13(void)`  
**Confiança:** alta

## Interpretação

Extrai a visão EAN-13 de um código UPC/EAN (retorna barean13Typ por valor), usando setCode e debug para inconsistências. Usado por getParameters para preencher o objeto de parâmetros do symbology.

## Xrefs

- chamadores: `1800216b0 FUN_1800216b0; 180051230 getParameters`
- chamados: `18005fa70 __security_check_cookie; EXTERNAL:000000cd debug; 180046760 setCode`

## Símbolo demangled (comentário do decompilador)

```
/* 0x50ff0  1158  ?getEan13@barcoupTyp@@QEBA?AVbarean13Typ@@XZ */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* WARNING: Function: __security_check_cookie replaced with injection: security_check_cookie */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */
/* public: class barean13Typ __cdecl barcoupTyp::getEan13(void)const __ptr64 */

void __thiscall barcoupTyp::getEan13(barcoupTyp *this)

{
  undefined4 uVar1;
  undefined8 uVar2;
  ulonglong uVar3;
  undefined6 uVar4;
  undefined1 auVar5 [12];
  longlong lVar6;
  barean13Typ *in_RDX;
  int iVar7;
  undefined1 uVar12;
  short sVar8;
  undefined2 uVar13;
  undefined1 auVar11 [16];
  undefined1 auVar10 [16];
  undefined1 auVar9 [16];
  undefined1 auStack_78 [32];
  int local_58 [12];
  char local_28 [2];
  undefined4 local_26;
  barcoupTyp local_22;
  undefined2 local_21;
  barcoupTyp local_1f;
  undefined2 local_1e;
  char local_1c;
  undefined1 local_1b;
  ulonglong local_18;
  
                    /* 0x50ff0  1158  ?getEan13@barcoupTyp@@QEBA?AVbarean13Typ@@XZ */
  local_18 = DAT_18009a740 ^ (ulonglong)auStack_78;
  if (*(int *)(this + 0xc) != 6) {
    ArtSys::debug("barcoupTyp::getEan13 >> why?");
  }
  local_26 = *(undefined4 *)(this + 0x26);
  local_22 = this[0x2a];
  local_21 = *(undefined2 *)(this + 0x2c);
  local_1f = this[0x2e];
  local_1e = *(undefined2 *)(this + 0x30);
  lVar6 = 0;
  local_28[0] = '9';
  local_28[1] = '9';
  do {
    uVar1 = *(undefined4 *)(local_28 + lVar6);
    uVar12 = (undefined1)((uint)uVar1 >> 0x18);
    uVar13 = CONCAT11(uVar12,uVar12);
    uVar12 = (undefined1)((uint)uVar1 >> 0x10);
    uVar2 = CONCAT35(CONCAT21(uVar13,uVar12),CONCAT14(uVar12,uVar1));
    uVar12 = (undefined1)((uint)uVar1 >> 8);
    uVar4 = CONCAT51(CONCAT41((int)((ulonglong)uVar2 >> 0x20),uVar12),uVar12);
    sVar8 = CONCAT11((char)uVar1,(char)uVar1);
    uVar3 = CONCAT62(uVar4,sVar8);
    auVar11._8_4_ = 0;
    auVar11._0_8_ = uVar3;
    auVar11._12_2_ = uVar13;
    auVar11._14_2_ = uVar13;
    uVar13 = (undefined2)((ulonglong)uVar2 >> 0x20);
    auVar10._12_4_ = auVar11._12_4_;
    auVar10._8_2_ = 0;
    auVar10._0_8_ = uVar3;
    auVar10._10_2_ = uVar13;
    auVar9._10_6_ = auVar10._10_6_;
    auVar9._8_2_ = uVar13;
    auVar9._0_8_ = uVar3;
    uVar13 = (undefined2)uVar4;
    auVar5._4_8_ = auVar9._8_8_;
    auVar5._2_2_ = uVar13;
    auVar5._0_2_ = uVar13;
    local_58[lVar6] = ((int)sVar8 >> 8) - _DAT_180076900;
    local_58[lVar6 + 1] = (auVar5._0_4_ >> 0x18) - _UNK_180076904;
    local_58[lVar6 + 2] = (auVar9._8_4_ >> 0x18) - _UNK_180076908;
    local_58[lVar6 + 3] = (auVar10._12_4_ >> 0x18) - _UNK_18007690c;
    lVar6 = lVar6 + 4;
  } while (lVar6 < 0xc);
  local_1b = 0;
  in_RDX[8] = (barean13Typ)0x0;
  in_RDX[0x15] = (barean13Typ)0xff;
  iVar7 = (((((((local_58[0xb] + local_58[1] + local_58[3] + local_58[5] + local_58[7] + local_58[9]
                ) * -3 + 1000) - local_58[10]) - local_58[8]) - local_58[6]) - local_58[4]) -
          local_58[2]) - local_58[0];
  *(undefined ***)in_RDX = barean13Typ::_vftable_;
  local_1c = (char)iVar7 + (char)(iVar7 / 10) * -10 + '0';
  barean13Typ::setCode(in_RDX,local_28);
  return;
}


```
