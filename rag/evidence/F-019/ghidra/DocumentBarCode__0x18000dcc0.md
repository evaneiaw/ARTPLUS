---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18000dcc0
funcao: DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Type, std::string const&)
nome: Ghidra `BarCode` (namespace demangled)
confianca: alta
xrefs: [0x18000bda0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Type, std::string const&)

**Endereço:** `0x18000dcc0`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `undefined __thiscall BarCode(Type param_1, basic_string<char,std::char_traits<char>,std::allocator<char>_> * param_2)`  
**Confiança:** alta

## Interpretação

Construtor principal (Type, código). Cria Group tipo 0x9d, chama BarCodeWrapper::CreateParameters(+0x370) — este é o ponto de criação do objeto de parâmetros por symbology — e em seguida Parameters::SetCode com a string do código. É a fábrica efetiva de barcode no lado DocumentBarCode.

## Xrefs

- chamadores: ``
- chamados: `EXTERNAL:0000011a Group; EXTERNAL:00000222 SetCode; EXTERNAL:0000021d CreateParameters; 18000bda0 FUN_18000bda0`

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: __cdecl DocumentBarCode::BarCode::BarCode(enum BarCodeWrapper::Type,class
   std::basic_string<char,struct std::char_traits<char>,class std::allocator<char> > const &
   __ptr64) __ptr64 */

BarCode * __thiscall
DocumentBarCode::BarCode::BarCode
          (BarCode *this,Type param_1,
          basic_string<char,std::char_traits<char>,std::allocator<char>_> *param_2)

{
                    /* 0xdcc0  12
                       ??0BarCode@DocumentBarCode@@QEAA@W4Type@BarCodeWrapper@@AEBV?$basic_string@DU?$char_traits@D@std@@V?$allocator@D@2@@std@@@Z
                        */
  ArtDoc::Group::Group((Group *)this,0x9d);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  BarCodeWrapper::CreateParameters((int)this + 0x370);
  *(undefined8 *)(this + 0x380) = 0;
  this[0x448] = (BarCode)0x0;
  this[0x450] = (BarCode)0x0;
  FUN_18000bda0((longlong)(this + 0x458),5);
  BarCodeWrapper::Parameters::SetCode(*(Parameters **)(this + 0x370),param_2);
  return this;
}


```
