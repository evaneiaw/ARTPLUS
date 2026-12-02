---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x18000E280
funcao: DocumentPlacedArt::SetClippingCompound
nome_ghidra: SetClippingCompound
confianca: alta
tamanho_bytes: 0x105
id: GHIDRA-DocumentPlacedArt-0x18000E280
xrefs_entrada: [0x1800064A0, 0x18000E390]
xrefs_saida: [0x1800157DA]
strings: []
---

# DocumentPlacedArt::SetClippingCompound — `0x18000E280`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Define o recorte (clipping) do PlacedArt a partir de um YAGL::Compound.

## Observacoes

- Percorre a lista de filhos em this+0x360 procurando o filho cujo slot virtual +0x20 retorna true (IsClippingObject).
- Se nao existe, aloca 0x488 bytes e constroi um ArtDoc::Path a partir do shared_ptr<const Compound> (incrementa refcount).
- Marca o Path com ArtDoc::Path::SetClippingObject(true) e insere com DocumentEdit::InsertNewObjectOnTop(...,true) -> entra por cima e dentro do grupo.
- Se ja existe, resolve por __RTDynamicCast para ArtDoc::Path e aplica DocumentEdit::SetTransformedOutlines(path, compound, false).

## Xrefs

Chamado por:
- `0x1800064A0` FUN_1800064a0
- `0x18000E390` SetClippingPageBox

Chama:
- `0x1800157DA` __RTDynamicCast

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  void SetClippingCompound(PlacedArt * param_1, shared_ptr<YAGL::Compound_const_> * param_2)
 * SIZE 0x105
 * ============================================================ */

/* void __cdecl DocumentPlacedArt::SetClippingCompound(class DocumentPlacedArt::PlacedArt &
   __ptr64,class std::shared_ptr<class YAGL::Compound const > const & __ptr64) */

void __cdecl
DocumentPlacedArt::SetClippingCompound
          (PlacedArt *param_1,shared_ptr<YAGL::Compound_const_> *param_2)

{
  int *piVar1;
  longlong *plVar2;
  char cVar3;
  Path *pPVar4;
  undefined8 local_28;
  undefined8 uStack_20;
  
                    /* 0xe280  48
                       ?SetClippingCompound@DocumentPlacedArt@@YAXAEAVPlacedArt@1@AEBV?$shared_ptr@$$CBVCompound@YAGL@@@std@@@Z
                        */
  plVar2 = *(longlong **)(param_1 + 0x360);
  while( true ) {
    if (plVar2 == (longlong *)0x0) {
      pPVar4 = (Path *)FUN_1800148d8(0x488);
      if (pPVar4 == (Path *)0x0) {
        pPVar4 = (Path *)0x0;
      }
      else {
        if (*(longlong *)(param_2 + 8) != 0) {
          LOCK();
          piVar1 = (int *)(*(longlong *)(param_2 + 8) + 8);
          *piVar1 = *piVar1 + 1;
          UNLOCK();
        }
        local_28 = *(undefined8 *)param_2;
        uStack_20 = *(undefined8 *)(param_2 + 8);
        ArtDoc::Path::Path(pPVar4,&local_28);
        *(undefined ***)pPVar4 = ArtDoc::Path::vftable;
        *(undefined ***)(pPVar4 + 0x20) = ArtDoc::Path::vftable;
      }
      ArtDoc::Path::SetClippingObject(pPVar4,true);
      DocumentEdit::InsertNewObjectOnTop((ContentObject *)pPVar4,(Group *)param_1,true);
      return;
    }
    cVar3 = (**(code **)(*plVar2 + 0x20))(plVar2);
    if (cVar3 != '\0') break;
    plVar2 = (longlong *)plVar2[1];
  }
  pPVar4 = (Path *)__RTDynamicCast(plVar2,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                                   &ArtDoc::Path::RTTI_Type_Descriptor,0);
  if (pPVar4 == (Path *)0x0) {
    return;
  }
                    /* WARNING: Could not recover jumptable at 0x00018000e355. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  DocumentEdit::SetTransformedOutlines(pPVar4,param_2,false);
  return;
}


/* ============================================================
```
