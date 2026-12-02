// 180054db0  IsWarpLayer
// bool IsWarpLayer(variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression> * param_1)

/* bool __cdecl DocumentWarp::IsWarpLayer(class std::variant<class std::shared_ptr<class
   ArtDoc::LayerProperties>,struct ArtDoc::LogicalLayerExpression> const & __ptr64) */

bool __cdecl
DocumentWarp::IsWarpLayer
          (variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression> *param_1
          )

{
  undefined8 *puVar1;
  undefined *_Buf1;
  int iVar2;
  PropertiesWithNotification *pPVar3;
  TypeDescriptor *pTVar4;
  undefined8 *_Buf2;
  undefined8 *puVar5;
  longlong *plVar6;
  bool bVar7;
  
                    /* 0x54db0  151
                       ?IsWarpLayer@DocumentWarp@@YA_NAEBV?$variant@V?$shared_ptr@VLayerProperties@ArtDoc@@@std@@ULogicalLayerExpression@ArtDoc@@@std@@@Z
                        */
  if ((param_1 ==
       (variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression> *)0x0) ||
     (param_1[0x20] !=
      (variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression>)0x0)) {
    return false;
  }
  pPVar3 = ArtDoc::LayerProperties::GetProperties(*(LayerProperties **)param_1);
  _Buf1 = PTR_s_DocumentWarp_WarpLayer_1800a0318;
  puVar5 = *(undefined8 **)pPVar3;
  puVar1 = puVar5 + *(longlong *)(pPVar3 + 8) * 5;
  bVar7 = puVar5 == puVar1;
  if (!bVar7) {
    do {
      _Buf2 = puVar5;
      if (0xf < (ulonglong)puVar5[3]) {
        _Buf2 = (undefined8 *)*puVar5;
      }
    } while (((puVar5[2] != 0x16) || (iVar2 = memcmp(_Buf1,_Buf2,0x16), iVar2 != 0)) &&
            (puVar5 = puVar5 + 5, puVar5 != puVar1));
    bVar7 = puVar5 == puVar1;
  }
  if ((!bVar7) && (plVar6 = puVar5 + 4, plVar6 != (longlong *)0x0)) {
    if ((longlong *)*plVar6 == (longlong *)0x0) {
      pTVar4 = &.X::RTTI_Type_Descriptor;
    }
    else {
      pTVar4 = (TypeDescriptor *)(**(code **)(*(longlong *)*plVar6 + 8))();
    }
    iVar2 = __std_type_info_compare(&pTVar4->spare,0x1800d0b80);
    if (iVar2 == 0) {
      return *plVar6 != -8;
    }
  }
  return false;
}

