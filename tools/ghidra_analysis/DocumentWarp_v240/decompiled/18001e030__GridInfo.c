// 18001e030  ~GridInfo
// void ~GridInfo(GridInfo * this)

/* public: __cdecl DocumentWarp::GridInfo::~GridInfo(void) __ptr64 */

void __thiscall DocumentWarp::GridInfo::~GridInfo(GridInfo *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  longlong lVar5;
  
                    /* 0x1e030  51  ??1GridInfo@DocumentWarp@@QEAA@XZ */
  plVar4 = *(longlong **)(this + 0xd0);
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
  FUN_18001e240((longlong *)this);
  return;
}

