---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x1800077E0
funcao: DocumentPlacedArt::PlacedArt::Accept
nome_ghidra: Accept
confianca: alta
tamanho_bytes: 0xAD
id: GHIDRA-DocumentPlacedArt-0x1800077E0
xrefs_entrada: []
xrefs_saida: [0x1800157DA]
strings: []
---

# DocumentPlacedArt::PlacedArt::Accept — `0x1800077E0`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Despacho de visitante duplo (Visitor/ConstVisitor).

## Observacoes

- __RTDynamicCast do VisitorBase para ArtDoc::Visitor<PlacedArt>; se falhar cai no caminho generico.
- Chama slot +0x18 do visitante (BeginVisit) -> se true chama +0x20 do proprio objeto (AcceptSelf) -> chama +0xb0 (EndVisit).
- this+ -0x20 aparece porque a vftable de Visitable e um subobjeto deslocado.

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

Chama:
- `0x1800157DA` __RTDynamicCast

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  void Accept(PlacedArt * this, VisitorBase * param_1)
 * SIZE 0xad
 * ============================================================ */

/* public: virtual void __cdecl DocumentPlacedArt::PlacedArt::Accept(class ArtDoc::VisitorBase &
   __ptr64) __ptr64 */

void __thiscall DocumentPlacedArt::PlacedArt::Accept(PlacedArt *this,VisitorBase *param_1)

{
  char cVar1;
  longlong *plVar2;
  
                    /* 0x77e0  29
                       ?Accept@PlacedArt@DocumentPlacedArt@@UEAAXAEAVVisitorBase@ArtDoc@@@Z */
  plVar2 = (longlong *)
           __RTDynamicCast(param_1,0,&ArtDoc::VisitorBase::RTTI_Type_Descriptor,
                           &ArtDoc::Visitor<DocumentPlacedArt::PlacedArt>::RTTI_Type_Descriptor,0);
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


/* ============================================================
```
