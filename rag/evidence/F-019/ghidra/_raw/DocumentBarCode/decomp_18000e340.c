// function: ~BarCode
// address: 18000e340
// signature: void __thiscall ~BarCode(void)
// callers: 180028b40 ConvertToBarCode; 18000eb00 FUN_18000eb00; 180006ea0 ~AddBarCodeAction; 180028810 FUN_180028810
// callees: 180011a40 FUN_180011a40; 1800654a4 `eh_vector_destructor_iterator'; 180006a10 FUN_180006a10; 1800109b0 FUN_1800109b0


/* public: virtual __cdecl DocumentBarCode::BarCode::~BarCode(void) __ptr64 */

void __thiscall DocumentBarCode::BarCode::~BarCode(BarCode *this)

{
  longlong *plVar1;
  int *piVar2;
  int iVar3;
  longlong *plVar4;
  int iVar5;
  longlong lVar6;
  int iVar7;
  BarCode *pBVar8;
  
                    /* 0xe340  45  ??1BarCode@DocumentBarCode@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  pBVar8 = this + 0x458;
  do {
    if (pBVar8 == this + 0x4a8) {
      _eh_vector_destructor_iterator_(this + 0x458,0x10,5,(_func_void_void_ptr *)&LAB_18000e490);
      if (this[0x448] != (BarCode)0x0) {
        FUN_180006a10((longlong)(this + 0x3a8));
        FUN_1800109b0((longlong *)(this + 0x390));
      }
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
                    /* WARNING: Could not recover jumptable at 0x00018000e47f. Too many branches */
                    /* WARNING: Treating indirect jump as call */
      ArtDoc::Group::~Group((Group *)this);
      return;
    }
    plVar4 = *(longlong **)(pBVar8 + 8);
    if (plVar4 != (longlong *)0x0) {
      iVar7 = (int)plVar4[1];
      do {
        iVar5 = iVar7;
        if (iVar5 == 0) goto LAB_18000e3ed;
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
        if (*(longlong **)pBVar8 != (longlong *)0x0) {
          FUN_180011a40(*(longlong **)pBVar8);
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
LAB_18000e3ed:
    pBVar8 = pBVar8 + 0x10;
  } while( true );
}


