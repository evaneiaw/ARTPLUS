---
modulo: ArtProBarcodes.dll
versao: 24.03.10017
endereco: 0x18000c330
funcao: DataMatrix::BarECC200::Encode3To2
nome: Ghidra `BarECC200` (namespace demangled)
confianca: alta
xrefs: [0x18005faf8]
binario_sha256: 5FEA6960F18C29E1C2DC276A1CF6DA123D678FAD601CE520A47B6186D9F089F3
---

# DataMatrix::BarECC200::Encode3To2

**Endereço:** `0x18000c330`  
**Módulo:** `ArtProBarcodes.dll`  
**Assinatura (Ghidra):** `int __thiscall Encode3To2(vector<unsigned_char,std::allocator<unsigned_char>_> * param_1, EncodationType param_2)`  
**Confiança:** alta

## Interpretação

Corpo mínimo (return 1): símbolo com aliases de ICF (EncodeBase256, EncodeEDIFACT, getBarCodeID de crebaritf14) resolvidos para o mesmo endereço. Evidência de code folding/ICF: três nomes de função apontam para 0x18000c330 — não inferir comportamento de encodation a partir deste endereço.

## Xrefs

- chamadores: `18005faf8 __scrt_dllmain_after_initialize_c`
- chamados: ``

## Símbolo demangled (comentário do decompilador)

```
?Encode3To2@BarECC200@DataMatrix@@AEBAHAEAV?$vector@EV?$allocator@E@std@@@std@@W4EncodationType@2@@Z
```

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* private: int __cdecl DataMatrix::BarECC200::Encode3To2(class std::vector<unsigned char,class
   std::allocator<unsigned char> > & __ptr64,enum DataMatrix::EncodationType)const __ptr64 */

int __thiscall
DataMatrix::BarECC200::Encode3To2
          (BarECC200 *this,vector<unsigned_char,std::allocator<unsigned_char>_> *param_1,
          EncodationType param_2)

{
                    /* 0xc330  541
                       ?Encode3To2@BarECC200@DataMatrix@@AEBAHAEAV?$vector@EV?$allocator@E@std@@@std@@W4EncodationType@2@@Z
                       0xc330  543
                       ?EncodeBase256@BarECC200@DataMatrix@@AEBAHAEAV?$vector@EV?$allocator@E@std@@@std@@@Z
                       0xc330  546
                       ?EncodeEDIFACT@BarECC200@DataMatrix@@AEBAHAEAV?$vector@EV?$allocator@E@std@@@std@@@Z
                       0xc330  1093  ?getBarCodeID@crebaritf14@@UEBA?AW4BarID@@XZ */
  return 1;
}


```
