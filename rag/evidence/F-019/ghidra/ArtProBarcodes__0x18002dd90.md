---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18002dd90
funcao: GetBarCodeName(BarID)
nome: Ghidra `GetBarCodeName` (namespace demangled)
confianca: alta
xrefs: [0x18003d4a0, 0x180002e20, 0x18002def0]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# GetBarCodeName(BarID)

**Endereço:** `0x18002dd90`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `basic_string<char,std::char_traits<char>,std::allocator<char>_> __cdecl GetBarCodeName(BarID param_1)`  
**Confiança:** alta

## Interpretação

Mapeia BarID -> nome textual: normaliza por GetReusedType, procura o ID na tabela `baridtab` (limite 0x88 = 136 entradas) e copia a string correspondente de `gBarcodeNames` (índice de 4 bytes). Prova de uma enumeração fechada de até 136 IDs de barcode.

## Xrefs

- chamadores: `18003d4a0 getParameters`
- chamados: `180002e20 FUN_180002e20; 18002def0 GetReusedType`

## Símbolo demangled (comentário do decompilador)

```
?GetBarCodeName@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4BarID@@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* class std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > __cdecl
   GetBarCodeName(enum BarID) */

undefined8 * __cdecl GetBarCodeName(BarID param_1)

{
  BarID BVar1;
  undefined4 in_register_0000000c;
  BarID in_EDX;
  ulonglong uVar2;
  ulonglong uVar3;
  
                    /* 0x2dd90  598
                       ?GetBarCodeName@@YA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@W4BarID@@@Z
                        */
  uVar3 = 0;
  BVar1 = GetReusedType(in_EDX);
  uVar2 = 0;
  do {
    if (BVar1 == *(BarID *)((longlong)&baridtab + uVar2 * 4)) {
      uVar3 = uVar2;
      break;
    }
    uVar2 = uVar2 + 1;
  } while (uVar2 < 0x88);
  FUN_180002e20((undefined8 *)CONCAT44(in_register_0000000c,param_1),&gBarcodeNames + uVar3 * 4);
  return (undefined8 *)CONCAT44(in_register_0000000c,param_1);
}


```
