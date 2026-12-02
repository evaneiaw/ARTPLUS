---
modulo: DocumentPlacedArt.dll
versao: 24.03.10017
endereco: 0x180004E50
funcao: DocumentPlacedArt::PlacedArt::PlacedArt
nome_ghidra: PlacedArt
confianca: alta
tamanho_bytes: 0x1C9
id: GHIDRA-DocumentPlacedArt-0x180004E50
xrefs_entrada: [0x18000F390]
xrefs_saida: []
strings: []
---

# DocumentPlacedArt::PlacedArt::PlacedArt — `0x180004E50`

**Binario:** `C:\Esko\bg_prog_artpro+_v240\ArtPro+.app\Contents\Windows\DocumentPlacedArt.dll`
**SHA-256:** `610EBB5D5429BAA2154AE2C941D28B5D4273C1758911CBAC57E0EBDD977FE119`
**Versao de referencia:** 24.03.10017
**Papel:** Construtor de PlacedArt a partir de shared_ptr<const ArtPaint::FormPaint> + PageBox.

## Observacoes

- Recebe shared_ptr<const FormPaint> e W4PageBox@ArtDoc.
- Chama FUN_1800148d8 -> funcao de alocacao/factory comum a todo o modulo.
- Deriva de ArtDoc::Group (Clone@0x180007cd0 chama ArtDoc::Group::Group).

## Xrefs

Chamado por:
- `0x18000F390` PlaceDocument

## Pseudocodigo (Ghidra 12.2, copia literal do export)

```c
* SIG  undefined PlacedArt(PlacedArt * this, shared_ptr<ArtPaint::FormPaint_const_> * param_1, PageBox * param_2)
 * SIZE 0x1c9
 * ============================================================ */

/* public: __cdecl DocumentPlacedArt::PlacedArt::PlacedArt(class std::shared_ptr<class
   ArtPaint::FormPaint const > const & __ptr64,enum ArtDoc::PageBox const & __ptr64) __ptr64 */

PlacedArt * __thiscall
DocumentPlacedArt::PlacedArt::PlacedArt
          (PlacedArt *this,shared_ptr<ArtPaint::FormPaint_const_> *param_1,PageBox *param_2)

{
  int *piVar1;
  Path *pPVar2;
  undefined8 uVar3;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar4;
  undefined8 local_78;
  undefined8 uStack_70;
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_68 [16];
  undefined1 local_58 [16];
  RectangleBase<YAGL::MilliPointCoordinateSystem> local_48 [16];
  undefined1 local_38 [16];
  
                    /* 0x4e50  6
                       ??0PlacedArt@DocumentPlacedArt@@QEAA@AEBV?$shared_ptr@$$CBVFormPaint@ArtPaint@@@std@@AEBW4PageBox@ArtDoc@@@Z
                        */
  ArtDoc::Group::Group((Group *)this,0x8f);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(PageBox *)(this + 0x370) = *param_2;
  *(undefined8 *)(this + 0x378) = 0;
  *(undefined8 *)(this + 0x380) = 0;
  pPVar2 = (Path *)FUN_1800148d8(0x488);
  if (pPVar2 == (Path *)0x0) {
    pPVar2 = (Path *)0x0;
  }
  else {
    DocumentEdit::GetPageBox(*(FormPaint **)param_1,*(PageBox *)(this + 0x370));
    uVar3 = YAGL::GetRectangleCompound(local_68);
    pTVar4 = ArtPaint::FormPaint::GetFormTransformation(*(FormPaint **)param_1);
    uVar3 = YAGL::operator*(local_58,pTVar4,uVar3);
    ArtDoc::Path::Path(pPVar2,uVar3);
    *(undefined ***)pPVar2 = ArtDoc::Path::vftable;
    *(undefined ***)(pPVar2 + 0x20) = ArtDoc::Path::vftable;
  }
  ArtDoc::Path::SetClippingObject(pPVar2,true);
  ArtDoc::Group::AddOnTop((Group *)this,(ContentObject *)pPVar2);
  pPVar2 = (Path *)FUN_1800148d8(0x488);
  if (pPVar2 == (Path *)0x0) {
    pPVar2 = (Path *)0x0;
  }
  else {
    ArtPaint::FormPaint::GetFormBBox(*(FormPaint **)param_1);
    uVar3 = YAGL::GetRectangleCompound(local_48);
    pTVar4 = ArtPaint::FormPaint::GetFormTransformation(*(FormPaint **)param_1);
    uVar3 = YAGL::operator*(local_38,pTVar4,uVar3);
    ArtDoc::Path::Path(pPVar2,uVar3);
    *(undefined ***)pPVar2 = ArtDoc::Path::vftable;
    *(undefined ***)(pPVar2 + 0x20) = ArtDoc::Path::vftable;
  }
  if (*(longlong *)(param_1 + 8) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 8) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  local_78 = *(undefined8 *)param_1;
  uStack_70 = *(undefined8 *)(param_1 + 8);
  ArtDoc::Fillable::SetFillPaint((Fillable *)pPVar2,&local_78);
  ArtDoc::Group::AddOnTop((Group *)this,(ContentObject *)pPVar2);
  return this;
}


/* ============================================================
```
