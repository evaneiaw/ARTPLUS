---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 18012bae0
nome: GOType3GlyphContent
assinatura: undefined GOType3GlyphContent(GOType3GlyphContent * this, GOType3FontResource * param_1)
parametros: 2
retorno: undefined
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- 18003bea0 GOContent
- EXTERNAL:0000033e GRectBase<double>

## Strings referenciadas
- 18015f3d8 : 0021c50c

## Pseudocodigo (Ghidra Decompiler)
```c

/* public: __cdecl GOType3GlyphContent::GOType3GlyphContent(class GOType3FontResource * __ptr64)
   __ptr64 */

GOType3GlyphContent * __thiscall
GOType3GlyphContent::GOType3GlyphContent(GOType3GlyphContent *this,GOType3FontResource *param_1)

{
  GOContainer *pGVar1;
  
                    /* 0x12bad0  629  ??0GOType3GlyphContent@@QEAA@PEAVGOType3FontResource@@@Z */
  pGVar1 = (GOContainer *)(param_1 + 0x88);
  if (param_1 == (GOType3FontResource *)0x0) {
    pGVar1 = (GOContainer *)0x0;
  }
  GOContent::GOContent((GOContent *)this,pGVar1);
  *(undefined ***)this = _vftable__for__GOObjectBase__;
  *(undefined ***)(this + 8) = _vftable__for__GOSelectable__;
  *(undefined ***)(this + 0x18) = _vftable__for__GOUserFlags__;
  GRectBase<double>::GRectBase<double>((GRectBase<double> *)(this + 0x88));
  this[0xa8] = (GOType3GlyphContent)0x1;
  this[0xb0] = (GOType3GlyphContent)0x0;
  *(undefined8 *)(this + 0xb8) = 0;
  return this;
}


```
