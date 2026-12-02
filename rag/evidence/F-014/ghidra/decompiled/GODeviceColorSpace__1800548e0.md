---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 1800548e0
nome: GODeviceColorSpace
assinatura: undefined GODeviceColorSpace(GODeviceColorSpace * this, GAName * param_1)
parametros: 2
retorno: undefined
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- 180033de0 GOColorSpaceResource

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* protected: __cdecl GODeviceColorSpace::GODeviceColorSpace(class GAName const & __ptr64) __ptr64
    */

GODeviceColorSpace * __thiscall
GODeviceColorSpace::GODeviceColorSpace(GODeviceColorSpace *this,GAName *param_1)

{
                    /* 0x548c0  291  ??0GODeviceColorSpace@@IEAA@AEBVGAName@@@Z */
  GOColorSpaceResource::GOColorSpaceResource((GOColorSpaceResource *)this,(GAObject *)param_1);
  *(undefined ***)this = _vftable__for__GOObjectBase__;
  *(undefined ***)(this + 8) = _vftable__for__GOSelectable__;
  *(undefined ***)(this + 0x18) = _vftable__for__GOUserFlags__;
  *(undefined ***)(this + 0x28) = _vftable_;
  return this;
}


```
