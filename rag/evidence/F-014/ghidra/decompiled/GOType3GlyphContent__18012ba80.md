---
modulo: PDFObjectLayer.dll
versao: 24.03.10017
funcao: 18012ba80
nome: GOType3GlyphContent
assinatura: undefined GOType3GlyphContent(GOType3GlyphContent * this, GOType3GlyphContent * param_1, GOCloneStrategy * param_2)
parametros: 3
retorno: undefined
confianca: media

## Callers (xrefs de entrada)
(nenhum)

## Callees (xrefs de saida)
- EXTERNAL:0000033e GRectBase<double>
- 18003bd20 GOContent

## Strings referenciadas
- 18015f3d8 : 0021c50c

## Pseudocodigo (Ghidra Decompiler)
```c

/* protected: __cdecl GOType3GlyphContent::GOType3GlyphContent(class GOType3GlyphContent const &
   __ptr64,class GOCloneStrategy & __ptr64) __ptr64 */

GOType3GlyphContent * __thiscall
GOType3GlyphContent::GOType3GlyphContent
          (GOType3GlyphContent *this,GOType3GlyphContent *param_1,GOCloneStrategy *param_2)

{
                    /* 0x12ba60  628  ??0GOType3GlyphContent@@IEAA@AEBV0@AEAVGOCloneStrategy@@@Z */
  GOContent::GOContent((GOContent *)this,(GOContent *)param_1,param_2);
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
