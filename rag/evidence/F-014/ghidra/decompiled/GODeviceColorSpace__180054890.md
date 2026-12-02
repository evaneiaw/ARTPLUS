---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 180054890
nome: GODeviceColorSpace
assinatura: undefined GODeviceColorSpace(GODeviceColorSpace * this, GODeviceColorSpace * param_1, GOCloneStrategy * param_2)
parametros: 3
retorno: undefined
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- 18012c920 GOUniformColorSpace

## Strings referenciadas
(nenhuma)

## Pseudocodigo (Ghidra Decompiler)
```c

/* protected: __cdecl GODeviceColorSpace::GODeviceColorSpace(class GODeviceColorSpace const &
   __ptr64,class GOCloneStrategy & __ptr64) __ptr64 */

GODeviceColorSpace * __thiscall
GODeviceColorSpace::GODeviceColorSpace
          (GODeviceColorSpace *this,GODeviceColorSpace *param_1,GOCloneStrategy *param_2)

{
                    /* 0x54870  290  ??0GODeviceColorSpace@@IEAA@AEBV0@AEAVGOCloneStrategy@@@Z */
  GOUniformColorSpace::GOUniformColorSpace
            ((GOUniformColorSpace *)this,(GOUniformColorSpace *)param_1,param_2);
  *(undefined ***)this = _vftable__for__GOObjectBase__;
  *(undefined ***)(this + 8) = _vftable__for__GOSelectable__;
  *(undefined ***)(this + 0x18) = _vftable__for__GOUserFlags__;
  *(undefined ***)(this + 0x28) = _vftable_;
  return this;
}


```
