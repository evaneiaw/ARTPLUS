
/* public: virtual __cdecl DocumentVariableData::AreaText::~AreaText(void) __ptr64 */

void __thiscall DocumentVariableData::AreaText::~AreaText(AreaText *this)

{
                    /* 0xd660  68  ??1AreaText@DocumentVariableData@@UEAA@XZ */
  *(undefined ***)this = _vftable__for__ArtDoc__Detail__ListItem<ArtDoc::ContentObject>__;
  *(undefined ***)(this + 0x20) = _vftable__for__ArtDoc__Visitable__;
  FUN_1800113e0((longlong *)(this + 0x838));
  FUN_18000cf30((longlong *)(this + 0x808));
  FUN_18000cf30((longlong *)(this + 0x7d8));
  FUN_180011370((longlong *)(this + 0x7c0));
  ArtSys::Core::ErrorReporter::~ErrorReporter((ErrorReporter *)(this + 0x7b8));
  Object::~Object((Object *)this);
  return;
}

