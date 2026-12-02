// 18006f0c0  WarpedArt
// undefined WarpedArt(WarpedArt * this, WarpedArt * param_1, CloneStrategy * param_2)

/* private: __cdecl DocumentWarp::WarpedArt::WarpedArt(class DocumentWarp::WarpedArt const &
   __ptr64,class ArtDoc::CloneStrategy & __ptr64) __ptr64 */

WarpedArt * __thiscall
DocumentWarp::WarpedArt::WarpedArt(WarpedArt *this,WarpedArt *param_1,CloneStrategy *param_2)

{
  int *piVar1;
  longlong lVar2;
  undefined8 uVar3;
  Layer *this_00;
  variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression> *pvVar4;
  
                    /* 0x6f0c0  39
                       ??0WarpedArt@DocumentWarp@@AEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z */
  ArtDoc::Group::Group((Group *)this,(Group *)param_1,param_2);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  *(undefined8 *)(this + 0x370) = 0;
  *(undefined8 *)(this + 0x378) = 0;
  if (*(longlong *)(param_1 + 0x378) != 0) {
    LOCK();
    piVar1 = (int *)(*(longlong *)(param_1 + 0x378) + 8);
    *piVar1 = *piVar1 + 1;
    UNLOCK();
  }
  *(undefined8 *)(this + 0x370) = *(undefined8 *)(param_1 + 0x370);
  *(undefined8 *)(this + 0x378) = *(undefined8 *)(param_1 + 0x378);
  uVar3 = *(undefined8 *)(param_1 + 0x388);
  *(undefined8 *)(this + 0x380) = *(undefined8 *)(param_1 + 0x380);
  *(undefined8 *)(this + 0x388) = uVar3;
  uVar3 = *(undefined8 *)(param_1 + 0x398);
  *(undefined8 *)(this + 0x390) = *(undefined8 *)(param_1 + 0x390);
  *(undefined8 *)(this + 0x398) = uVar3;
  uVar3 = *(undefined8 *)(param_1 + 0x3a8);
  *(undefined8 *)(this + 0x3a0) = *(undefined8 *)(param_1 + 0x3a0);
  *(undefined8 *)(this + 0x3a8) = uVar3;
  uVar3 = *(undefined8 *)(param_1 + 0x3b8);
  *(undefined8 *)(this + 0x3b0) = *(undefined8 *)(param_1 + 0x3b0);
  *(undefined8 *)(this + 0x3b8) = uVar3;
  uVar3 = *(undefined8 *)(param_1 + 0x3c8);
  *(undefined8 *)(this + 0x3c0) = *(undefined8 *)(param_1 + 0x3c0);
  *(undefined8 *)(this + 0x3c8) = uVar3;
  lVar2 = *(longlong *)(this + 0x360);
  while( true ) {
    if (lVar2 == 0) {
      return this;
    }
    this_00 = (Layer *)__RTDynamicCast(lVar2,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                                       &ArtDoc::Layer::RTTI_Type_Descriptor,0);
    if (((this_00 != (Layer *)0x0) &&
        (pvVar4 = ArtDoc::Layer::GetExpression(this_00),
        pvVar4 != (variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression>
                   *)0x0)) &&
       (pvVar4[0x20] ==
        (variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression>)0x0))
    break;
    lVar2 = *(longlong *)(lVar2 + 8);
  }
  FUN_180054ea0((undefined8 *)pvVar4);
  return this;
}

