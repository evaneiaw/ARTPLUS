
/* public: class std::optional<struct DocumentVariableData::VariableSeparationName> const & __ptr64
   __cdecl DocumentVariableData::AreaText::GetVariableSeparationName(enum
   DocumentVariableData::PaintAttribute)const __ptr64 */

optional<DocumentVariableData::VariableSeparationName> * __thiscall
DocumentVariableData::AreaText::GetVariableSeparationName(AreaText *this,PaintAttribute param_1)

{
  optional<DocumentVariableData::VariableSeparationName> *poVar1;
  
                    /* 0xfcc0  286
                       ?GetVariableSeparationName@AreaText@DocumentVariableData@@QEBAAEBV?$optional@UVariableSeparationName@DocumentVariableData@@@std@@W4PaintAttribute@2@@Z
                        */
  if ((param_1 == 0) ||
     (poVar1 = (optional<DocumentVariableData::VariableSeparationName> *)(this + 0x808),
     param_1 != 1)) {
    poVar1 = (optional<DocumentVariableData::VariableSeparationName> *)(this + 0x7d8);
  }
  return poVar1;
}

