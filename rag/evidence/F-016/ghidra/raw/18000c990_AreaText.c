
/* public: __cdecl DocumentVariableData::AreaText::AreaText(void) __ptr64 */

AreaText * __thiscall DocumentVariableData::AreaText::AreaText(AreaText *this)

{
                    /* 0xc990  22  ??0AreaText@DocumentVariableData@@QEAA@XZ */
  Object::Object((Object *)this);
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  ArtSys::Core::ErrorReporter::ErrorReporter((ErrorReporter *)(this + 0x7b8));
  *(undefined ***)(this + 0x7b8) = AreaTextErrorReporter::vftable;
  *(undefined8 *)(this + 0x7c0) = 0;
  *(undefined8 *)(this + 0x7c8) = 0;
  *(undefined8 *)(this + 2000) = 0;
  this[0x800] = (AreaText)0x0;
  this[0x830] = (AreaText)0x0;
  *(undefined8 *)(this + 0x838) = 0;
  *(undefined8 *)(this + 0x840) = 0;
  *(undefined8 *)(this + 0x848) = 0;
  return this;
}

