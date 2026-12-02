// 18005f6f0  FUN_18005f6f0
// undefined FUN_18005f6f0(longlong param_1, GAObject * param_2)

void FUN_18005f6f0(longlong param_1,GAObject *param_2)

{
  bool bVar1;
  GAPersistenceType GVar2;
  GADict *pGVar3;
  GridObject *this;
  path *ppVar4;
  GADoc *pGVar5;
  Content *this_00;
  Document *pDVar6;
  undefined8 *puVar7;
  GADoc local_res8 [8];
  GADict local_res18 [8];
  GADoc local_res20 [8];
  undefined8 in_stack_ffffffffffffff78;
  uint uVar8;
  GADict local_78 [8];
  GADoc *local_70;
  GADeepCloneStrategy local_50 [40];
  
  uVar8 = (uint)((ulonglong)in_stack_ffffffffffffff78 >> 0x20);
  GAObject::GetDoc(param_2);
  GVar2 = GAObject::GetPersistenceType(param_2);
  pGVar3 = (GADict *)GADict::GADict(local_res18,local_res8,GVar2);
  GADict::operator=((GADict *)param_2,pGVar3);
  GADict::~GADict(local_res18);
  GADoc::DelayedUpdateLastModified(local_res8,(GADict *)param_2,(GName *)&DAT_1800deae0);
  this = (GridObject *)
         __RTDynamicCast(*(undefined8 *)(param_1 + 8),0,&ArtDoc::ContentObject::RTTI_Type_Descriptor
                         ,&DocumentWarp::GridObject::RTTI_Type_Descriptor,(ulonglong)uVar8 << 0x20);
  if (this != (GridObject *)0x0) {
    GADict::GADict(local_78,local_res8,0);
    ppVar4 = (path *)(**(code **)(**(longlong **)(param_1 + 0x10) + 8))();
    local_70 = local_res20;
    pGVar5 = (GADoc *)GADoc::GADoc(local_res20,local_res8);
    this_00 = ArtDoc::ContentObject::GetContent(*(ContentObject **)(param_1 + 8));
    pDVar6 = ArtDoc::Content::GetDocument(this_00);
    puVar7 = (undefined8 *)DocumentWarp::GridObject::GetGridInfo(this);
    FUN_180061820(local_res18,puVar7,pDVar6,pGVar5,ppVar4);
    bVar1 = GAObject::IsIndirect((GAObject *)local_res18);
    if (!bVar1) {
      GADeepCloneStrategy::GADeepCloneStrategy(local_50);
      GAObject::Clone((GAObject *)local_res18,(GACloneStrategy *)local_50,local_res8);
      GADeepCloneStrategy::~GADeepCloneStrategy(local_50);
    }
    GADict::Put((GADict *)param_2,(GName *)&DAT_1800deae8,(GAObject *)local_res18);
    GADict::~GADict(local_res18);
    GADict::~GADict(local_78);
  }
  GADoc::~GADoc(local_res8);
  return;
}

