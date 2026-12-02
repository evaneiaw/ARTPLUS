// function: checkBarcode
// address: 180050670
// signature: bool __thiscall checkBarcode(void)
// callers: 
// callees: 1800544f0 toEan128; 180054a30 toHumanReadable


/* public: bool __cdecl barcoupTyp::checkBarcode(void) __ptr64 */

bool __thiscall barcoupTyp::checkBarcode(barcoupTyp *this)

{
  longlong lVar1;
  longlong lVar2;
  longlong lVar3;
  longlong lVar4;
  longlong lVar5;
  longlong lVar6;
  longlong lVar7;
  bool bVar8;
  
                    /* 0x50670  871  ?checkBarcode@barcoupTyp@@QEAA_NXZ */
  if (*(int *)(this + 8) == 6) {
    return true;
  }
  lVar7 = -1;
  do {
    lVar2 = lVar7 + 1;
    lVar1 = lVar7 + 0x11;
    lVar7 = lVar2;
  } while (this[lVar1] != (barcoupTyp)0x0);
  if (lVar2 != 1) {
    *(undefined2 *)(this + 0x10) = 0x30;
  }
  lVar7 = -1;
  do {
    lVar3 = lVar7 + 1;
    lVar1 = lVar7 + 0x13;
    lVar7 = lVar3;
  } while (this[lVar1] != (barcoupTyp)0x0);
  if (lVar3 != 5) {
    *(undefined4 *)(this + 0x12) = 0x30303030;
    *(undefined2 *)(this + 0x16) = 0x30;
  }
  lVar7 = -1;
  do {
    lVar4 = lVar7 + 1;
    lVar1 = lVar7 + 0x19;
    lVar7 = lVar4;
  } while (this[lVar1] != (barcoupTyp)0x0);
  if (lVar4 != 4) {
    *(undefined4 *)(this + 0x18) = 0x30303030;
    this[0x1c] = (barcoupTyp)0x0;
  }
  bVar8 = 0xb < (uint)((char)this[0x18] * 10 + -0x211 + (int)(char)this[0x19]);
  if (bVar8) {
    *(undefined2 *)(this + 0x18) = 0x3130;
  }
  lVar7 = -1;
  do {
    lVar5 = lVar7 + 1;
    lVar1 = lVar7 + 0x1e;
    lVar7 = lVar5;
  } while (this[lVar1] != (barcoupTyp)0x0);
  if (lVar5 != 8) {
    *(undefined4 *)(this + 0x1d) = 0x30303030;
    *(undefined4 *)(this + 0x21) = 0x30303030;
    this[0x25] = (barcoupTyp)0x0;
  }
  lVar7 = -1;
  do {
    lVar6 = lVar7 + 1;
    lVar1 = lVar7 + 0x27;
    lVar7 = lVar6;
  } while (this[lVar1] != (barcoupTyp)0x0);
  if (lVar6 != 5) {
    *(undefined4 *)(this + 0x26) = 0x30303030;
    *(undefined2 *)(this + 0x2a) = 0x30;
  }
  bVar8 = lVar6 == 5 && (lVar5 == 8 && (!bVar8 && (lVar4 == 4 && (lVar3 == 5 && lVar2 == 1))));
  lVar7 = -1;
  do {
    lVar2 = lVar7 + 1;
    lVar1 = lVar7 + 0x2d;
    lVar7 = lVar2;
  } while (this[lVar1] != (barcoupTyp)0x0);
  lVar7 = -1;
  if (lVar2 != 3) {
    *(undefined4 *)(this + 0x2c) = 0x303030;
    bVar8 = false;
  }
  do {
    lVar2 = lVar7 + 1;
    lVar1 = lVar7 + 0x31;
    lVar7 = lVar2;
  } while (this[lVar1] != (barcoupTyp)0x0);
  if (lVar2 != 2) {
    *(undefined2 *)(this + 0x30) = 0x3030;
    this[0x32] = (barcoupTyp)0x0;
  }
  toEan128(this,(char *)(this + 0x33));
  toHumanReadable(this,(char *)(this + 0x76));
  return (bool)(lVar2 == 2 & bVar8);
}


