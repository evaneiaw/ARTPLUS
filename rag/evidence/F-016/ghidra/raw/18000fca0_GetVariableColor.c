
/* public: class std::optional<class ArtColor::ColorList<struct
   DocumentVariableData::VariableColorPolicy> > const __cdecl
   DocumentVariableData::AreaText::GetVariableColor(enum DocumentVariableData::PaintAttribute)const
   __ptr64 */

undefined8 * __thiscall
DocumentVariableData::AreaText::GetVariableColor(AreaText *this,PaintAttribute param_1)

{
  undefined4 in_register_00000014;
  int in_R8D;
  
                    /* 0xfca0  281
                       ?GetVariableColor@AreaText@DocumentVariableData@@QEBA?BV?$optional@V?$ColorList@UVariableColorPolicy@DocumentVariableData@@@ArtColor@@@std@@W4PaintAttribute@2@@Z
                        */
  FUN_1800175c0((undefined8 *)CONCAT44(in_register_00000014,param_1),(Object *)this,in_R8D);
  return (undefined8 *)CONCAT44(in_register_00000014,param_1);
}

