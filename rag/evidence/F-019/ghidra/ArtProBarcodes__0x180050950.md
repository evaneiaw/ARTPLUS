---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x180050950
funcao: barcoupTyp::fromEan128
nome: Ghidra `barcoupTyp` (namespace demangled)
confianca: alta
xrefs: [0x180053b50, 0x18004f8e0]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# barcoupTyp::fromEan128

**Endereço:** `0x180050950`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `bool __thiscall fromEan128(char * param_1)`  
**Confiança:** alta

## Interpretação

Converte um "Coupon Extended Code" EAN-128: exige prefixo "810" (0x3138/0x30), emite debug "not a Coupon Extended Code" e retorna false se não casar. Chamada por setCode — evidência de que código inválido é rejeitado com log, não silenciosamente.

## Xrefs

- chamadores: `180053b50 setCode`
- chamados: `EXTERNAL:000000cd debug; 18004f8e0 FUN_18004f8e0`

## Símbolo demangled (comentário do decompilador)

```
/* 0x50950  975  ?fromEan128@barcoupTyp@@AEAA_NPEBD@Z */
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* private: bool __cdecl barcoupTyp::fromEan128(char const * __ptr64) __ptr64 */

bool __thiscall barcoupTyp::fromEan128(barcoupTyp *this,char *param_1)

{
  char cVar1;
  undefined4 uVar2;
  int iVar3;
  barcoupTyp bVar4;
  uint uVar5;
  char *pcVar6;
  ulonglong uVar7;
  uint *puVar8;
  barcoupTyp *pbVar9;
  
                    /* 0x50950  975  ?fromEan128@barcoupTyp@@AEAA_NPEBD@Z */
  if ((*(short *)param_1 != 0x3138) || (param_1[2] != '0')) {
    ArtSys::debug("barcoupTyp::fromEan128 >> not a Coupon Extended Code");
    return false;
  }
  cVar1 = param_1[3];
  if (cVar1 == '0') {
    uVar2 = 1;
  }
  else {
    if (cVar1 != '1') {
      if (cVar1 != '2') {
        ArtSys::debug("barcoupTyp::fromEan128 >> unknown type");
        return false;
      }
      pcVar6 = param_1 + 3;
      iVar3 = 1000;
      do {
        if (iVar3 < 1) break;
        if (9 < (byte)(*pcVar6 - 0x30U)) goto LAB_180050b72;
        pcVar6 = pcVar6 + 1;
        iVar3 = iVar3 + -1;
      } while (*pcVar6 != '\0');
      *(undefined4 *)(this + 8) = 5;
      if (param_1[4] == '0') {
        this[0x10] = *(barcoupTyp *)(param_1 + 5);
        this[0x11] = (barcoupTyp)0x0;
        return true;
      }
      ArtSys::debug("barcoupTyp::fromEan128 >> \'0\' expected");
      return false;
    }
    uVar2 = 2;
  }
  *(undefined4 *)(this + 8) = uVar2;
  pbVar9 = this + 0x10;
  bVar4 = *(barcoupTyp *)(param_1 + 4);
  *pbVar9 = bVar4;
  this[0x11] = (barcoupTyp)0x0;
  iVar3 = 1000;
  while ((bVar4 != (barcoupTyp)0x0 && (0 < iVar3))) {
    if (9 < (byte)((char)bVar4 - 0x30U)) goto LAB_180050b72;
    bVar4 = pbVar9[1];
    pbVar9 = pbVar9 + 1;
    iVar3 = iVar3 + -1;
  }
  pbVar9 = this + 0x12;
  *(undefined4 *)pbVar9 = *(undefined4 *)(param_1 + 5);
  puVar8 = (uint *)(param_1 + 10);
  this[0x16] = *(barcoupTyp *)(param_1 + 9);
  this[0x17] = (barcoupTyp)0x0;
  bVar4 = *pbVar9;
  iVar3 = 1000;
  while ((bVar4 != (barcoupTyp)0x0 && (0 < iVar3))) {
    if (9 < (byte)((char)bVar4 - 0x30U)) goto LAB_180050b72;
    bVar4 = pbVar9[1];
    pbVar9 = pbVar9 + 1;
    iVar3 = iVar3 + -1;
  }
  if (*(int *)(this + 8) == 2) {
    uVar5 = *puVar8;
    pbVar9 = this + 0x18;
    puVar8 = (uint *)(param_1 + 0xe);
    *(uint *)pbVar9 = uVar5;
    this[0x1c] = (barcoupTyp)0x0;
    bVar4 = SUB41(uVar5,0);
    iVar3 = 1000;
    while ((bVar4 != (barcoupTyp)0x0 && (0 < iVar3))) {
      if (9 < (byte)((char)uVar5 - 0x30U)) goto LAB_180050b72;
      bVar4 = pbVar9[1];
      uVar5 = (uint)(byte)bVar4;
      pbVar9 = pbVar9 + 1;
      iVar3 = iVar3 + -1;
    }
  }
  if ((char)*puVar8 != 'f') {
    return true;
  }
  if (*(short *)((longlong)puVar8 + 1) != 0x3132) {
    ArtSys::debug("barcoupTyp::fromEan128 >> \"21\" expected");
    return false;
  }
  uVar7 = *(ulonglong *)((longlong)puVar8 + 3);
  pbVar9 = this + 0x1d;
  *(ulonglong *)pbVar9 = uVar7;
  this[0x25] = (barcoupTyp)0x30;
  bVar4 = SUB81(uVar7,0);
  iVar3 = 1000;
  while( true ) {
    if ((bVar4 == (barcoupTyp)0x0) || (iVar3 < 1)) {
      *(int *)(this + 8) = *(int *)(this + 8) + 2;
      return true;
    }
    if (9 < (byte)((char)uVar7 - 0x30U)) break;
    bVar4 = pbVar9[1];
    uVar7 = (ulonglong)(byte)bVar4;
    pbVar9 = pbVar9 + 1;
    iVar3 = iVar3 + -1;
  }
LAB_180050b72:
  FUN_18004f8e0();
  return false;
}


```
