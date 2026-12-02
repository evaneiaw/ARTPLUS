---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000dbd0
funcao: DocumentDimensions::DimensionsModule::GetName
nome: GetName
assinatura: "basic_string<char,std::char_traits<char>,std::allocator<char>_> GetName(DimensionsModule * this)"
confianca: alta
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [1800240b4, 18002e87c, Entry, 18000dbc3]
strings: ["Dimensions module"]
---

# DocumentDimensions.dll :: GetName @ 0x18000dbd0

**Rotulo de trabalho:** `DocumentDimensions::DimensionsModule::GetName`  
**Assinatura (Ghidra):** `basic_string<char,std::char_traits<char>,std::allocator<char>_> GetName(DimensionsModule * this)`  
**Confianca:** alta

## Xrefs de entrada

- 1800240b4 DATA from <data>
- 18002e87c DATA from <data>
- Entry Point EXTERNAL from <data>
- 18000dbc3 UNCONDITIONAL_CALL from FUN_18000dbbc@18000dbbc

## Callees

- 180018428  FUN_180018428

## Strings referenciadas no corpo

- `Dimensions module`

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: virtual class std::basic_string<char,struct std::char_traits<char>,class
   std::allocator<char> > __cdecl DocumentDimensions::DimensionsModule::GetName(void)const __ptr64
    */

void __thiscall DocumentDimensions::DimensionsModule::GetName(DimensionsModule *this)

{
  undefined8 uVar1;
  char *pcVar2;
  undefined8 *in_RDX;
  
                    /* 0xdbd0  40
                       ?GetName@DimensionsModule@DocumentDimensions@@UEBA?AV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@XZ
                        */
  *in_RDX = 0;
  in_RDX[1] = 0;
  in_RDX[2] = 0;
  in_RDX[3] = 0xf;
  pcVar2 = (char *)FUN_180018428(0x20);
  *in_RDX = pcVar2;
  in_RDX[2] = 0x11;
  in_RDX[3] = 0x1f;
  uVar1 = s_Dimensions_module_18001e5a0._8_8_;
  *(undefined8 *)pcVar2 = s_Dimensions_module_18001e5a0._0_8_;
  *(undefined8 *)(pcVar2 + 8) = uVar1;
  pcVar2[0x10] = s_Dimensions_module_18001e5a0[0x10];
  pcVar2[0x11] = '\0';
  return;
}

```
