// 180041760  ~GridObject
// void ~GridObject(GridObject * this)

/* public: virtual __cdecl DocumentWarp::GridObject::~GridObject(void) __ptr64 */

void __thiscall DocumentWarp::GridObject::~GridObject(GridObject *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  int iVar5;
  longlong lVar6;
  int iVar7;
  GridObject *pGVar8;
  
                    /* 0x41760  54  ??1GridObject@DocumentWarp@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  pGVar8 = this + 0x388;
  do {
    if (pGVar8 == this + 0x3b8) {
      _eh_vector_destructor_iterator_(this + 0x388,0x10,3,(_func_void_void_ptr *)&LAB_180041890);
      plVar4 = *(longlong **)(this + 0x378);
      if (plVar4 != (longlong *)0x0) {
        LOCK();
        plVar1 = plVar4 + 1;
        lVar6 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)*plVar4)(plVar4);
          LOCK();
          piVar2 = (int *)((longlong)plVar4 + 0xc);
          iVar7 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar7 == 1) {
            (**(code **)(*plVar4 + 8))(plVar4);
          }
        }
      }
                    /* WARNING: Could not recover jumptable at 0x00018004187d. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      ArtDoc::Group::~Group((Group *)this);
      return;
    }
    plVar4 = *(longlong **)(pGVar8 + 8);
    if (plVar4 != (longlong *)0x0) {
      iVar7 = (int)plVar4[1];
      do {
        iVar5 = iVar7;
        if (iVar5 == 0) goto LAB_18004180d;
        LOCK();
        iVar3 = (int)plVar4[1];
        if (iVar5 == iVar3) {
          *(int *)(plVar4 + 1) = iVar5 + 1;
          iVar7 = iVar5;
        }
        else {
          iVar7 = iVar3;
        }
        UNLOCK();
      } while (iVar5 != iVar3);
      if (iVar5 != 0) {
        if (*(longlong **)pGVar8 != (longlong *)0x0) {
          FUN_180044100(*(longlong **)pGVar8);
        }
        LOCK();
        plVar1 = plVar4 + 1;
        lVar6 = *plVar1;
        *(int *)plVar1 = (int)*plVar1 + -1;
        UNLOCK();
        if ((int)lVar6 == 1) {
          (**(code **)(*plVar4 + 8))(plVar4);
          LOCK();
          piVar2 = (int *)((longlong)plVar4 + 0xc);
          iVar7 = *piVar2;
          *piVar2 = *piVar2 + -1;
          UNLOCK();
          if (iVar7 == 1) {
            (**(code **)(*plVar4 + 0x10))(plVar4);
          }
        }
      }
    }
LAB_18004180d:
    pGVar8 = pGVar8 + 0x10;
  } while( true );
}

