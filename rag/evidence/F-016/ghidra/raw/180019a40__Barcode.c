
/* public: virtual __cdecl DocumentVariableData::Barcode::~Barcode(void) __ptr64 */

void __thiscall DocumentVariableData::Barcode::~Barcode(Barcode *this)

{
  void *pvVar1;
  void *pvVar2;
  
                    /* 0x19a40  69  ??1Barcode@DocumentVariableData@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_1800113e0((longlong *)(this + 0x908));
  FUN_18000d270((longlong *)(this + 0x840));
  if (0xf < *(ulonglong *)(this + 0x830)) {
    pvVar1 = *(void **)(this + 0x818);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 0x830) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180019bf2;
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x830) = 0xf;
  *(undefined8 *)(this + 0x828) = 0;
  this[0x818] = (Barcode)0x0;
  if (0xf < *(ulonglong *)(this + 0x810)) {
    pvVar1 = *(void **)(this + 0x7f8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 0x810) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180019bf2;
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x808) = 0;
  *(undefined8 *)(this + 0x810) = 0xf;
  this[0x7f8] = (Barcode)0x0;
  if (0xf < *(ulonglong *)(this + 0x7f0)) {
    pvVar1 = *(void **)(this + 0x7d8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 0x7f0) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) goto LAB_180019bf2;
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x7e8) = 0;
  *(undefined8 *)(this + 0x7f0) = 0xf;
  this[0x7d8] = (Barcode)0x0;
  if (0xf < *(ulonglong *)(this + 2000)) {
    pvVar1 = *(void **)(this + 0x7b8);
    pvVar2 = pvVar1;
    if ((0xfff < *(ulonglong *)(this + 2000) + 1) &&
       (pvVar2 = *(void **)((longlong)pvVar1 + -8),
       0x1f < (ulonglong)((longlong)pvVar1 + (-8 - (longlong)pvVar2)))) {
LAB_180019bf2:
                    /* WARNING: Subroutine does not return */
      _invalid_parameter_noinfo_noreturn();
    }
    free(pvVar2);
  }
  *(undefined8 *)(this + 0x7c8) = 0;
  *(undefined8 *)(this + 2000) = 0xf;
  this[0x7b8] = (Barcode)0x0;
  Object::~Object((Object *)this);
  return;
}

