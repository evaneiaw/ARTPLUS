// 1800410b0  GridObject
// undefined GridObject(GridObject * this, GridObject * param_1, CloneStrategy * param_2)

/* private: __cdecl DocumentWarp::GridObject::GridObject(class DocumentWarp::GridObject const &
   __ptr64,class ArtDoc::CloneStrategy & __ptr64) __ptr64 */

GridObject * __thiscall
DocumentWarp::GridObject::GridObject(GridObject *this,GridObject *param_1,CloneStrategy *param_2)

{
  int *piVar1;
  longlong lVar2;
  Layer *this_00;
  variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression> *pvVar3;
  
                    /* 0x410b0  31
                       ??0GridObject@DocumentWarp@@AEAA@AEBV01@AEAVCloneStrategy@ArtDoc@@@Z */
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
  this[0x380] = (GridObject)0x0;
  FUN_18003f9c0((longlong)(this + 0x388),3);
  lVar2 = *(longlong *)(this + 0x360);
  while( true ) {
    if (lVar2 == 0) {
      return this;
    }
    this_00 = (Layer *)__RTDynamicCast(lVar2,0,&ArtDoc::ContentObject::RTTI_Type_Descriptor,
                                       &ArtDoc::Layer::RTTI_Type_Descriptor,0);
    if (((this_00 != (Layer *)0x0) &&
        (pvVar3 = ArtDoc::Layer::GetExpression(this_00),
        pvVar3 != (variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression>
                   *)0x0)) &&
       (pvVar3[0x20] ==
        (variant<std::shared_ptr<ArtDoc::LayerProperties>,ArtDoc::LogicalLayerExpression>)0x0))
    break;
    lVar2 = *(longlong *)(lVar2 + 8);
  }
  FUN_180054ea0((undefined8 *)pvVar3);
  return this;
}

