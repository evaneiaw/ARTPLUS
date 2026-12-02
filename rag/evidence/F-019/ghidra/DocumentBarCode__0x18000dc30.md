---
modulo: DocumentBarCode.dll
versao: 24.03.10017
endereco: 0x18000dc30
funcao: DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Parameters const&)
nome: Ghidra `BarCode` (namespace demangled)
confianca: alta
xrefs: [0x1800293f0, 0x180006460, 0x1800337f0, 0x18004a030, 0x18000bda0]
binario_sha256: 8DFA89CE2150766A0E9AE48403EF1BA39EBDD0794DA81B52BBD7643CE694CB8E
---

# DocumentBarCode::BarCode::BarCode(BarCodeWrapper::Parameters const&)

**Endereço:** `0x18000dc30`  
**Módulo:** `DocumentBarCode.dll`  
**Assinatura (Ghidra):** `undefined __thiscall BarCode(Parameters * param_1)`  
**Confiança:** alta

## Interpretação

Construtor a partir de um Parameters já existente. Cria Group com tipo 0x9d, clona Parameters em +0x370 via vtable slot +8, zera FontID, zera flags de multicolor (+0x448/+0x450) e inicializa o vetor de 5 elementos em +0x458. Usado por AddBarCodeAction e pela conversão.

## Xrefs

- chamadores: `1800293f0 FUN_1800293f0; 180006460 AddBarCodeAction; 1800337f0 FUN_1800337f0; 18004a030 FUN_18004a030`
- chamados: `EXTERNAL:0000011a Group; 18000bda0 FUN_18000bda0`

## Pseudocódigo (Ghidra 12.2 / JDK 25, integral)

```c


/* public: __cdecl DocumentBarCode::BarCode::BarCode(class BarCodeWrapper::Parameters const &
   __ptr64) __ptr64 */

BarCode * __thiscall DocumentBarCode::BarCode::BarCode(BarCode *this,Parameters *param_1)

{
                    /* 0xdc30  11
                       ??0BarCode@DocumentBarCode@@QEAA@AEBVParameters@BarCodeWrapper@@@Z */
  ArtDoc::Group::Group((Group *)this,0x9d);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  (**(code **)(*(longlong *)param_1 + 8))(param_1,this + 0x370);
  *(undefined8 *)(this + 0x380) = 0;
  this[0x448] = (BarCode)0x0;
  this[0x450] = (BarCode)0x0;
  FUN_18000bda0((longlong)(this + 0x458),5);
  return this;
}


```
