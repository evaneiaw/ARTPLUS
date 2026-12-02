
/* public: class DocumentBarCode::BarCode & __ptr64 __cdecl
   DocumentVariableData::Barcode::GetSourceBarcode(void) __ptr64 */

BarCode * __thiscall DocumentVariableData::Barcode::GetSourceBarcode(Barcode *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  BarCode *pBVar4;
  longlong lVar5;
  undefined8 *puVar6;
  Content *this_00;
  List<ArtDoc::ContentObject> *pLVar7;
  longlong *local_10;
  
                    /* 0xfc20  267
                       ?GetSourceBarcode@Barcode@DocumentVariableData@@QEAAAEAVBarCode@DocumentBarCode@@XZ
                       0xfc20  268
                       ?GetSourceBarcode@Barcode@DocumentVariableData@@QEBAAEBVBarCode@DocumentBarCode@@XZ
                       0xfc20  271
                       ?GetSourceTypesettingGroup@AreaText@DocumentVariableData@@QEAAAEAVTextGroup@ArtDoc@@XZ
                       0xfc20  272
                       ?GetSourceTypesettingGroup@AreaText@DocumentVariableData@@QEBAAEBVTextGroup@ArtDoc@@XZ
                        */
  puVar6 = (undefined8 *)Object::GetSourceContent((Object *)this);
  this_00 = ArtPaint::FormPaint::GetContent((FormPaint *)*puVar6);
  pLVar7 = ArtDoc::Content::GetChildren(this_00);
  pBVar4 = *(BarCode **)pLVar7;
  if (local_10 != (longlong *)0x0) {
    LOCK();
    plVar1 = local_10 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*local_10)(local_10);
      LOCK();
      piVar2 = (int *)((longlong)local_10 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*local_10 + 8))(local_10);
      }
    }
  }
  return pBVar4;
}

