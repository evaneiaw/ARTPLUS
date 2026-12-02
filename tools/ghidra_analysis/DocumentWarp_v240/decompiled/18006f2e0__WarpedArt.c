// 18006f2e0  ~WarpedArt
// void ~WarpedArt(WarpedArt * this)

/* public: virtual __cdecl DocumentWarp::WarpedArt::~WarpedArt(void) __ptr64 */

void __thiscall DocumentWarp::WarpedArt::~WarpedArt(WarpedArt *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
                    /* 0x6f2e0  58  ??1WarpedArt@DocumentWarp@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  plVar4 = *(longlong **)(this + 0x378);
  if (plVar4 != (longlong *)0x0) {
    LOCK();
    plVar1 = plVar4 + 1;
    lVar5 = *plVar1;
    *(int *)plVar1 = (int)*plVar1 + -1;
    UNLOCK();
    if ((int)lVar5 == 1) {
      (**(code **)*plVar4)(plVar4);
      LOCK();
      piVar2 = (int *)((longlong)plVar4 + 0xc);
      iVar3 = *piVar2;
      *piVar2 = *piVar2 + -1;
      UNLOCK();
      if (iVar3 == 1) {
        (**(code **)(*plVar4 + 8))(plVar4);
      }
    }
  }
                    /* WARNING: Could not recover jumptable at 0x00018006f351. Too many branches */
                    /* WARNING: Treating indirect jump as call */
  ArtDoc::Group::~Group((Group *)this);
  return;
}

