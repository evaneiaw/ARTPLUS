// 180065080  FUN_180065080
// undefined FUN_180065080(longlong param_1, GAObject * param_2)

void FUN_180065080(longlong param_1,GAObject *param_2)

{
  int *piVar1;
  longlong *plVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  bool bVar6;
  GAPersistenceType GVar7;
  GADict *pGVar8;
  GridObject *this;
  Content *this_00;
  Document *pDVar9;
  path *ppVar10;
  undefined8 *puVar11;
  GADoc *pGVar12;
  TransformationBase<YAGL::MilliPointCoordinateSystem> *pTVar13;
  GADict local_res8 [16];
  GADict local_res18 [8];
  GADoc local_res20 [8];
  undefined8 in_stack_ffffffffffffff58;
  uint uVar14;
  GADoc local_98 [8];
  GADoc local_90 [8];
  undefined8 local_88;
  undefined8 uStack_80;
  GADict local_78 [8];
  undefined8 *local_70;
  GADeepCloneStrategy local_58 [48];
  
  uVar14 = (uint)((ulonglong)in_stack_ffffffffffffff58 >> 0x20);
  GAObject::GetDoc(param_2);
  GVar7 = GAObject::GetPersistenceType(param_2);
  pGVar8 = (GADict *)GADict::GADict(local_78,local_res20,GVar7);
  GADict::operator=((GADict *)param_2,pGVar8);
  GADict::~GADict(local_78);
  GADoc::DelayedUpdateLastModified(local_res20,(GADict *)param_2,(GName *)&DAT_1800decb0);
  this = (GridObject *)
         __RTDynamicCast(*(undefined8 *)(param_1 + 8),0,&ArtDoc::ContentObject::RTTI_Type_Descriptor
                         ,&DocumentWarp::WarpedArt::RTTI_Type_Descriptor,(ulonglong)uVar14 << 0x20);
  if (this != (GridObject *)0x0) {
    GADict::GADict(local_res8,local_res20,0);
    GADict::Put((GADict *)param_2,(GName *)&DAT_1800decb8,(GAObject *)local_res8);
    this_00 = ArtDoc::ContentObject::GetContent(*(ContentObject **)(param_1 + 8));
    pDVar9 = ArtDoc::Content::GetDocument(this_00);
    ppVar10 = (path *)(**(code **)(**(longlong **)(param_1 + 0x10) + 8))();
    puVar11 = (undefined8 *)DocumentWarp::GridObject::GetGridInfo(this);
    local_70 = puVar11;
    GAObject::GetDoc((GAObject *)local_res8);
    pGVar12 = (GADoc *)GADoc::GADoc(local_90,local_98);
    if (puVar11[1] != 0) {
      LOCK();
      piVar1 = (int *)(puVar11[1] + 8);
      *piVar1 = *piVar1 + 1;
      UNLOCK();
    }
    local_88 = *puVar11;
    uStack_80 = puVar11[1];
    FUN_180061820(local_res18,&local_88,pDVar9,pGVar12,ppVar10);
    bVar6 = GAObject::IsIndirect((GAObject *)local_res18);
    if (!bVar6) {
      GADeepCloneStrategy::GADeepCloneStrategy(local_58);
      GAObject::Clone((GAObject *)local_res18,(GACloneStrategy *)local_58,local_98);
      GADeepCloneStrategy::~GADeepCloneStrategy(local_58);
    }
    GADict::Put(local_res8,(GName *)&DAT_1800decc8,(GAObject *)local_res18);
    GADict::~GADict(local_res18);
    GADoc::~GADoc(local_98);
    plVar4 = (longlong *)puVar11[1];
    if (plVar4 != (longlong *)0x0) {
      LOCK();
      plVar2 = plVar4 + 1;
      lVar5 = *plVar2;
      *(int *)plVar2 = (int)*plVar2 + -1;
      UNLOCK();
      if ((int)lVar5 == 1) {
        (**(code **)*plVar4)(plVar4);
        LOCK();
        piVar1 = (int *)((longlong)plVar4 + 0xc);
        iVar3 = *piVar1;
        *piVar1 = *piVar1 + -1;
        UNLOCK();
        if (iVar3 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
        }
      }
    }
    pTVar13 = DocumentWarp::WarpedArt::GetTransformation((WarpedArt *)this);
    FUN_180065570((double *)pTVar13,(GAObject *)local_res8);
    DocumentWarp::WarpedArt::GetWarpInfo((WarpedArt *)this);
    GADict::~GADict(local_res8);
  }
  GADoc::~GADoc(local_res20);
  return;
}

