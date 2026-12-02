---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x180007CD0
funcao: DocumentPlacedArt::PlacedArt::Clone
nome_ghidra: Clone
confianca: alta
tamanho_bytes: 0x97
id: GHIDRA-DocumentPlacedArt-0x180007CD0
xrefs_entrada: []
xrefs_saida: []
strings: []
---

# DocumentPlacedArt::PlacedArt::Clone — `0x180007CD0`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Clona o objeto para o CloneStrategy.

## Observacoes

- Aloca 0x388 bytes e chama ArtDoc::Group::Group(dst, this, strategy).
- Reinstala as duas vftables: ListItem<ContentObject> e Visitable.
- Copia o campo PageBox (+0x370) e zera +0x378/+0x380 (ponteiros de instancia/form).

## Xrefs

- Nenhum chamador dentro de DocumentPlacedArt.dll (API exportada / entrada externa).

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  PlacedArt * Clone(PlacedArt * this, CloneStrategy * param_1)
 * SIZE 0x97
 * ============================================================ */

/* public: virtual class DocumentPlacedArt::PlacedArt * __ptr64 __cdecl
   DocumentPlacedArt::PlacedArt::Clone(class ArtDoc::CloneStrategy & __ptr64)const __ptr64 */

PlacedArt * __thiscall DocumentPlacedArt::PlacedArt::Clone(PlacedArt *this,CloneStrategy *param_1)

{
  Group *this_00;
  
                    /* 0x7cd0  31
                       ?Clone@PlacedArt@DocumentPlacedArt@@UEBAPEAV12@AEAVCloneStrategy@ArtDoc@@@Z
                        */
  this_00 = (Group *)FUN_1800148d8(0x388);
  if (this_00 == (Group *)0x0) {
    return (PlacedArt *)0x0;
  }
  ArtDoc::Group::Group(this_00,(Group *)this,param_1);
  *(undefined ***)this_00 = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this_00 + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(undefined4 *)(this_00 + 0x370) = *(undefined4 *)(this + 0x370);
  *(undefined8 *)(this_00 + 0x378) = 0;
  *(undefined8 *)(this_00 + 0x380) = 0;
  return (PlacedArt *)this_00;
}


/* ============================================================
```
