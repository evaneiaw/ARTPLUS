---
modulo: DocumentDimensions.dll
versao: 24.03.10017
endereco: 0x18000adb0
funcao: DocumentDimensions::Box::Accept
nome: Accept
assinatura: "void Accept(Box * this, VisitorBase * param_1)"
confianca: media
binario_sha256: c3b59a54db18513934619acc4ea732694a6a6504c1238a104cbb370b11f01dfb
xrefs: [180024088, 18002e750, Entry, 18001e490]
strings: []
---

# DocumentDimensions.dll :: Accept @ 0x18000adb0

**Rotulo de trabalho:** `DocumentDimensions::Box::Accept`  
**Assinatura (Ghidra):** `void Accept(Box * this, VisitorBase * param_1)`  
**Confianca:** media

## Xrefs de entrada

- 180024088 DATA from <data>
- 18002e750 DATA from <data>
- Entry Point EXTERNAL from <data>
- 18001e490 DATA from <data>

## Callees

- 180019484  __RTDynamicCast

## Strings referenciadas no corpo

- (nenhuma)

## Pseudocodigo (Ghidra 12.2, analise padrao)

```c

/* public: virtual void __cdecl DocumentDimensions::Box::Accept(class ArtDoc::VisitorBase & __ptr64)
   __ptr64 */

void __thiscall DocumentDimensions::Box::Accept(Box *this,VisitorBase *param_1)

{
  char cVar1;
  longlong *plVar2;
  
                    /* 0xadb0  29  ?Accept@Box@DocumentDimensions@@UEAAXAEAVVisitorBase@ArtDoc@@@Z
                        */
  plVar2 = (longlong *)
           __RTDynamicCast(param_1,0,&ArtDoc::VisitorBase::RTTI_Type_Descriptor,
                           &ArtDoc::Visitor<DocumentDimensions::Box>::RTTI_Type_Descriptor,0);
  if (plVar2 == (longlong *)0x0) {
    cVar1 = (**(code **)(*(longlong *)param_1 + 0x18))(param_1,this + -0x20);
    if (cVar1 != '\0') {
      (**(code **)(*(longlong *)this + 0x20))(this,param_1);
    }
    (**(code **)(*(longlong *)param_1 + 0xb0))(param_1,this + -0x20);
  }
  else {
    cVar1 = (**(code **)*plVar2)(plVar2);
    if (cVar1 != '\0') {
      (**(code **)(*(longlong *)this + 0x20))(this,param_1);
    }
    (**(code **)(*plVar2 + 8))(plVar2,this + -0x20);
  }
  return;
}

```
